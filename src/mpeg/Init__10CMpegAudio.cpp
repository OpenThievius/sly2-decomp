// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"
#include "sdk_api.h"
extern "C" void snd_PauseAllSoundsInGroup(unsigned int);
struct SNDSYSTEM;
extern "C" void StopStream(SNDSYSTEM *stream);
extern "C" void ResetSubtitle(SUBTITLE *psubtitle);
extern "C" void snd_StopAllStreams(void);
extern "C" int snd_FlushSoundCommands(void);
extern "C" int snd_StreamSafeCheckCDIdle(int);
extern "C" int snd_GetMasterVolume(int);
extern "C" SNDSYSTEM g_sndsystem;
extern "C" SUBTITLE g_subtitle;
extern CMpeg g_mpeg;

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
    StopStream(&g_sndsystem);
    ResetSubtitle(&g_subtitle);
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
    qData.Init(AUDIO_RING_BYTES, g_mpeg.pbBuffer + MOVIE_BUFFER_AUDIO_RING);
}
