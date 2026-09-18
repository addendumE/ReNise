#include "CDreader.h"

CDreader::CDreader():
    track(0)
{
    shared_buffer.playing = 0;
    alsaInit();
}

CDreader::~CDreader()
{

}

int CDreader::alsaInit()
{
    snd_pcm_hw_params_t *params;
    int err;

    // Apri dispositivo di default
    err = snd_pcm_open(&p_alsa, "default", SND_PCM_STREAM_PLAYBACK, 0);
    if (err < 0) {
        fprintf(stderr, "ALSA: impossibile aprire dispositivo: %s\n", snd_strerror(err));
        return err;
    }

    snd_pcm_hw_params_alloca(&params);

    // Configura parametri hardware
    snd_pcm_hw_params_any(p_alsa, params);

    // Modalità interleaved
    snd_pcm_hw_params_set_access(p_alsa, params, SND_PCM_ACCESS_RW_INTERLEAVED);

    // Formato 16 bit little endian (CD audio)
    snd_pcm_hw_params_set_format(p_alsa, params, SND_PCM_FORMAT_S16_LE);

    // 2 canali (stereo)
    snd_pcm_hw_params_set_channels(p_alsa, params, 2);

    // Frequenza campionamento CD: 44100 Hz
    unsigned int rate = 44100;
    snd_pcm_hw_params_set_rate_near(p_alsa, params, &rate, 0);

    // Dimensione del buffer ALSA (in frames)
    snd_pcm_uframes_t buffer_size = 4096;
    snd_pcm_hw_params_set_buffer_size_near(p_alsa, params, &buffer_size);

    // Dimensione del periodo (in frames)
    snd_pcm_uframes_t period_size = 1024;
    snd_pcm_hw_params_set_period_size_near(p_alsa, params, &period_size, 0);

    // Applica i parametri
    err = snd_pcm_hw_params(p_alsa, params);
    if (err < 0) {
        fprintf(stderr, "ALSA: errore set_hw_params: %s\n", snd_strerror(err));
        snd_pcm_close(p_alsa);
        return err;
    }

    // Prepara il dispositivo
    err = snd_pcm_prepare(p_alsa);
    if (err < 0) {
        fprintf(stderr, "ALSA: errore prepare: %s\n", snd_strerror(err));
        snd_pcm_close(p_alsa);
        return err;
    }

    printf("[ALSA] Inizializzazione completata: 44100 Hz, S16_LE, stereo\n");
    return 0;
}

int CDreader::open()
{
    p_cdio = cdio_open(NULL, DRIVER_DEVICE); // NULL seleziona automaticamente /dev/srX
    if (p_cdio == NULL) {
        fprintf(stderr, "Errore: Impossibile trovare o aprire un lettore CD.\n");
        return 1;
    }
    i_tracks = cdio_get_num_tracks(p_cdio);
    i_first_track = cdio_get_first_track_num(p_cdio);
    if (i_tracks == CDIO_INVALID_TRACK || i_tracks == 0) {
        fprintf(stderr, "Errore: Nessuna traccia rilevata sul CD.\n");
        cdio_destroy(p_cdio);
        return 2;
    }
    printf("[CDIO] TOC Rilevata correttamente! Numero tracce: %d\n", i_tracks);
    track = i_first_track;
    return 0;
}

int CDreader::stop()
{
    if (shared_buffer.playing == 0)
    {
        track = 1;
        return 0;
    }
    pthread_mutex_lock(&shared_buffer.mutex);
    shared_buffer.abort_read = 1;
    pthread_cond_signal(&shared_buffer.not_full);
    pthread_cond_signal(&shared_buffer.not_empty);
    pthread_mutex_unlock(&shared_buffer.mutex);

    pthread_join(reader_tid, NULL);
    pthread_join(player_tid, NULL);

    shared_buffer.playing = 0;

    // opzionale: destroy, se non riusi il buffer
    pthread_mutex_destroy(&shared_buffer.mutex);
    pthread_cond_destroy(&shared_buffer.not_full);
    pthread_cond_destroy(&shared_buffer.not_empty);

    return 0;
}
int CDreader::playTrack(track_t target_track)
{
    if (shared_buffer.playing) return -1;

    start_lsn = cdio_get_track_lsn(p_cdio, target_track);
    end_lsn   = cdio_get_track_last_lsn(p_cdio, target_track);

    shared_buffer.head          = 0;
    shared_buffer.tail          = 0;
    shared_buffer.count         = 0;
    shared_buffer.playback_done = 0;
    shared_buffer.abort_read    = 0;
    shared_buffer.playing       = 1;

    pthread_mutex_init(&shared_buffer.mutex, NULL);
    pthread_cond_init(&shared_buffer.not_full, NULL);
    pthread_cond_init(&shared_buffer.not_empty, NULL);

    pthread_create(&reader_tid, NULL, cd_reader_thread, this);
    pthread_create(&player_tid, NULL, alsa_player_thread, this);

    track = target_track;
    return 0;
}

int CDreader::play()
{
    return playTrack(track);
}


int CDreader::playNext()
{
    stop();
    return playTrack(++track);
}

void* CDreader::cd_reader_thread(void* arg)
{
    CDreader *me = (CDreader *)arg;
    return me->reader_loop();
}

void* CDreader::reader_loop()
{
    lsn_t current_lsn = start_lsn;
    printf("read loop\n");

    while (current_lsn <= end_lsn) {
        pthread_mutex_lock(&shared_buffer.mutex);

        // se abort, esci subito
        if (shared_buffer.abort_read) {
            pthread_mutex_unlock(&shared_buffer.mutex);
            printf("stop, esco (reader)\n");
            return nullptr;
        }

        // se buffer pieno, aspetta che si svuoti
        while (shared_buffer.count == BUFFER_SECTORS && !shared_buffer.abort_read) {
            pthread_cond_wait(&shared_buffer.not_full, &shared_buffer.mutex);
        }

        if (shared_buffer.abort_read) {
            pthread_mutex_unlock(&shared_buffer.mutex);
            printf("stop, esco (reader)\n");
            return nullptr;
        }

        pthread_mutex_unlock(&shared_buffer.mutex);

        // lettura settore fuori dal mutex
        char temp_sector[SECTOR_SIZE];
        if (cdio_read_audio_sector(p_cdio, temp_sector, current_lsn) != DRIVER_OP_SUCCESS) {
            fprintf(stderr, "[CD_THREAD] Errore di lettura al settore %d\n", current_lsn);
            break;
        }
        pthread_mutex_lock(&shared_buffer.mutex);

        memcpy(shared_buffer.data[shared_buffer.head], temp_sector, SECTOR_SIZE);
        shared_buffer.head = (shared_buffer.head + 1) % BUFFER_SECTORS;
        shared_buffer.count++;
        if (shared_buffer.count>BUFFER_SECTORS/2)
        {
            pthread_cond_signal(&shared_buffer.not_empty);
        }
        pthread_mutex_unlock(&shared_buffer.mutex);

        current_lsn++;
    }

    pthread_mutex_lock(&shared_buffer.mutex);
    shared_buffer.playback_done = 1;
    pthread_cond_signal(&shared_buffer.not_empty);
    pthread_mutex_unlock(&shared_buffer.mutex);

    printf("[CD_THREAD] Lettura CD completata.\n");
    return nullptr;
}

void* CDreader::alsa_player_thread(void* arg)
{
    CDreader *me = (CDreader *)arg;
    return me->player_loop();
}

void* CDreader::player_loop()
{

    while (true) {
        pthread_mutex_lock(&shared_buffer.mutex);

        // se abort, esci
        if (shared_buffer.abort_read) {
            pthread_mutex_unlock(&shared_buffer.mutex);
            printf("play exit (abort)\n");
            return nullptr;
        }

        // se buffer vuoto
        while (shared_buffer.count == 0 && !shared_buffer.abort_read && !shared_buffer.playback_done) {
            pthread_cond_wait(&shared_buffer.not_empty, &shared_buffer.mutex);
        }

        if (shared_buffer.abort_read) {
            pthread_mutex_unlock(&shared_buffer.mutex);
            printf("play exit (abort)\n");
            return nullptr;
        }

        // se playback finito e buffer vuoto → esci
        if (shared_buffer.playback_done && shared_buffer.count == 0) {
            pthread_mutex_unlock(&shared_buffer.mutex);
            printf("play exit (done)\n");
            return nullptr;
        }

        // c'è almeno un settore da riprodurre
        // qui leggi da shared_buffer.data[tail]
        // e invii ad ALSA

        // esempio minimale:
        shared_buffer.tail = (shared_buffer.tail + 1) % BUFFER_SECTORS;
        shared_buffer.count--;

        pthread_cond_signal(&shared_buffer.not_full);
        pthread_mutex_unlock(&shared_buffer.mutex);

        //usleep(100000); // simulazione tempo di playback
        int frames = 588;
        snd_pcm_sframes_t written = snd_pcm_writei(p_alsa, shared_buffer.data[shared_buffer.tail], frames);
        if (written < 0) {
            snd_pcm_recover(p_alsa, written, 1);
        }
    }

    return nullptr;
}