// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"
extern "C" void snd_CloseMovieSound();
extern "C" void snd_ContinueAllSoundsInGroup(u32);
extern "C" void snd_SetMasterVolume(int, int);

/* CMpegAudio::state */
enum {
    MOVIE_STREAM_CLOSED = 0
};

#define MOVIE_SOUND_CHANNEL 2
#define MOVIE_MUSIC_CHANNEL 0x10
#define ALL_SOUND_GROUPS 0xFFFFFFFFu

/* Stops the movie's sound, puts back the volumes Init saved and lets the paused sounds go on. */
void CMpegAudio::Close()
{
    state = MOVIE_STREAM_CLOSED;
    snd_CloseMovieSound();
    snd_SetMasterVolume(MOVIE_SOUND_CHANNEL, volumeMovie);
    snd_SetMasterVolume(MOVIE_MUSIC_CHANNEL, volumeMusic);
    snd_ContinueAllSoundsInGroup(ALL_SOUND_GROUPS);
}
