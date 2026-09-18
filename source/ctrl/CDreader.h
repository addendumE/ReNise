#pragma once
#include <cdio/cdio.h>
#include <cdio/read.h>
#include <alsa/asoundlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string>
#include <cstring>


#define SECTOR_SIZE CD_FRAMESIZE_RAW  // 2352 byte
#define BUFFER_SECTORS 64               // Dimensione del tampone (circa 1 secondo di audio precaricato

class CDreader
{
public:
    CDreader();
    ~CDreader();
    int open();
    int playTrack(track_t trtarget_track);
    int play();
    int playNext();
    int stop();
private:
    typedef struct {
        char data[BUFFER_SECTORS][SECTOR_SIZE];
        int head; // Indice di scrittura (Thread CD)
        int tail; // Indice di lettura (Thread ALSA)
        int count;
        pthread_mutex_t mutex;
        pthread_cond_t not_full;
        pthread_cond_t not_empty;
        int playback_done;
        int abort_read;
        int playing;
    } ring_buffer_t;
    ring_buffer_t shared_buffer;
    CdIo_t *p_cdio;
    snd_pcm_t *p_alsa;
    track_t i_tracks, i_first_track;
    lsn_t start_lsn, end_lsn, current_lsn;
    pthread_t reader_tid;
    pthread_t player_tid;
    track_t track;
    void* reader_loop();
    void* player_loop();
    int alsaInit();
    static void * cd_reader_thread(void* arg);
    static void * alsa_player_thread(void* arg);
};