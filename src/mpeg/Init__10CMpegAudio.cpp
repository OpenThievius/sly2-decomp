// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"
extern "C" void snd_PauseAllSoundsInGroup(unsigned int);
extern "C" void StopStream(void *);
extern "C" void func_00227788(void *);
extern "C" void snd_StopAllStreams(void);
extern "C" int snd_FlushSoundCommands(void);
extern "C" int snd_StreamSafeCheckCDIdle(int);
extern "C" int snd_StreamSafeCdSync(int);
extern "C" int snd_GetMasterVolume(int);
extern "C" void snd_SetMasterVolume(int, int);
extern "C" char B_003DD040;
extern "C" char B_004435F0;
extern CMpeg B_002F66B0;

/* CMpegAudio::state */
enum {
    MOVIE_STREAM_HEADER = 1
};

#define MOVIE_SOUND_CHANNEL 2
#define MOVIE_MUSIC_CHANNEL 0x10
#define ALL_SOUND_GROUPS 0xFFFFFFFFu
#define MOVIE_VOLUME 0x400
#define AUDIO_RING_BYTES 0x18000
/* where the parts of the movie buffer (CMpeg::pbBuffer) are */
#define MOVIE_BUFFER_AUDIO_RING 0x80000

/* Silences the game, sets the volumes for the movie and gets ready for its audio stream, whose header comes first. */
void CMpegAudio::Init()
{
    snd_PauseAllSoundsInGroup(ALL_SOUND_GROUPS);
    StopStream(&B_003DD040);
    func_00227788(&B_004435F0);
    snd_StopAllStreams();
    while (snd_FlushSoundCommands() != 0) {
    }
    snd_StreamSafeCheckCDIdle(1);
    snd_StreamSafeCdSync(0);
    volumeMovie = snd_GetMasterVolume(MOVIE_SOUND_CHANNEL);
    volumeMusic = snd_GetMasterVolume(MOVIE_MUSIC_CHANNEL);
    snd_SetMasterVolume(MOVIE_SOUND_CHANNEL, MOVIE_VOLUME);
    snd_SetMasterVolume(MOVIE_MUSIC_CHANNEL, MOVIE_VOLUME);
    state = MOVIE_STREAM_HEADER;
    idStream = -1;
    qHeader.Init(sizeof(header), header);
    qData.Init(AUDIO_RING_BYTES, B_002F66B0.pbBuffer + MOVIE_BUFFER_AUDIO_RING);
}
