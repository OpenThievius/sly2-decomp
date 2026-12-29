#include "clock.h"
#include "types.h"
#include "gamesave.h"
#include "sw.h"
#include "epsel.h"
#include "cref.h"
#include "joy.h"
#include "job.h"
struct EPISODEDESC;
struct AMB;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
int CGc_FFindScreen(void *);
int FBlotLabelPlaying(BLOT *, int);
int FJoyButtonPressed(JOY *, int);
int IrowLastEpselReplay(EPSEL *);
struct AMB;
AMB *NewEmitter(s32 sfxid);
struct EPISODEDESC *PdescFromEpisode(s32 episode);
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
struct MOVIE;
void QueueMovie(CMpeg *mpeg, const MOVIE *movie);
struct SAVEPATH;
struct SAVEDATA;
void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
struct AMB;
struct LO;
void UpdateBlotMovie(BLOT *);
int UpdateJoyNavX(JOY *);
int UpdateJoyNavY(JOY *);
void Warp_SetState(WARP *pwarp, int state);
void Warp_Start(WARP *pwarp);
extern JOY g_joy;
extern char g_memcardmenu[];
extern char g_mpeg[];
extern char g_pausemenu[];
extern char B_003DA4F0[];
extern SW g_sw;
extern const MOVIE *g_apmovieEpselRow[];
extern const MOVIE *g_apmovieEpisodeHint[];
extern int D_002BE26C;
extern int D_002BE270;
extern int g_amodeEpselNext[];
extern int g_aoidEpisodeWarp[];
static inline int GetSaveInt(SAVEPATH *path)
{
    return RefGetGameSaveValue(path, &g_savedata).m_tag.m_n;
}
static inline float GetSaveFloat(SAVEPATH *path)
{
    return RefGetGameSaveValue(path, &g_savedata).m_tag.m_g;
}
void UpdateEpsel(EPSEL *pepsel)
{
    UpdateBlotMovie(pepsel);
    if (CGc_FFindScreen(g_pausemenu) || CGc_FFindScreen(g_memcardmenu) || CGc_FFindScreen(B_003DA4F0))
        return;
    int label = LabelFromEpselMode(pepsel);
    switch (pepsel->mode) {
    case 2: {
        float nav = (float)UpdateJoyNavY(&g_joy);
        if ((nav < 0.0f && pepsel->episode <= 0) || (nav > 0.0f && !(pepsel->episode < pepsel->last))) {
            SetEmitterUnpositioned(NewEmitter(0x36), 0);
            break;
        }
        if (nav != 0.0f) {
            if (nav < 0.0f)
                pepsel->episodeNext = pepsel->episode - 1;
            else
                pepsel->episodeNext = pepsel->episode + 1;
            int mode = 6;
            if (nav > 0.0f)
                mode = 4;
            SetEpselMode(pepsel, mode, -1);
            break;
        }
        if (FJoyButtonPressed(&g_joy, JOYBTN_Cross)) {
            SetEpselMode(pepsel, 7, -1);
            break;
        }
        if (pepsel->episode != 0 && FJoyButtonPressed(&g_joy, JOYBTN_Triangle)) {
            pepsel->episodeNext = 0;
            SetEpselMode(pepsel, 6, -1);
            break;
        }
        switch (pepsel->hint) {
        case 0: {
            const MOVIE *movieHint = g_apmovieEpisodeHint[pepsel->episode];
            SAVEPATH *path = g_sw.apsavepathEpisodePercent[pepsel->episode];
            int fShow = 0;
            if ((path != 0 && !(GetSaveInt(path) < 100)) || D_002BE26C != 0)
                fShow = 1;
            if (movieHint != 0 && fShow != 0 && g_2dded0.tReal - pepsel->tHint > 10.0f)
                SetEpselHint(pepsel, 1);
            break;
        }
        case 1:
            if (FJoyButtonPressed(&g_joy, JOYBTN_Square)) {
                QueueMovie((CMpeg *)g_mpeg, g_apmovieEpisodeHint[pepsel->episode]);
                RequestTransition(&g_sw, 0, OID_SPAWN_DEFAULT, -1, 0, -1);
                SetEmitterUnpositioned(NewEmitter(0x34), 0);
                break;
            }
            if (g_2dded0.tReal - pepsel->tHint > 2.0f)
                SetEpselHint(pepsel, 0);
            break;
        }
        break;
    }
    case 8:
        switch (pepsel->sub) {
        case -1:
            if (FJoyButtonPressed(&g_joy, JOYBTN_Cross)) {
                SetEpselMode(pepsel, 0xA, -1);
                break;
            }
            if (FJoyButtonPressed(&g_joy, JOYBTN_Triangle))
                SetEpselMode(pepsel, 9, -1);
            break;
        case 0: {
            if (FJoyButtonPressed(&g_joy, JOYBTN_Cross)) {
                int irow = pepsel->irowReplay;
                D_002BE270 = irow;
                QueueMovie((CMpeg *)g_mpeg, g_apmovieEpselRow[irow]);
                RequestTransition(&g_sw, 0, OID_SPAWN_DEFAULT, -1, 0, -1);
                SetEmitterUnpositioned(NewEmitter(0x34), 0);
                break;
            }
            if (FJoyButtonPressed(&g_joy, JOYBTN_Triangle)) {
                SetEpselMode(pepsel, 9, -1);
                break;
            }
            float nav = (float)UpdateJoyNavX(&g_joy);
            if ((nav < 0.0f && pepsel->irowReplay <= 0) || (nav > 0.0f && !(pepsel->irowReplay < IrowLastEpselReplay(pepsel)))) {
                SetEmitterUnpositioned(NewEmitter(0x36), 0);
                break;
            }
            if (nav != 0.0f) {
                if (nav < 0.0f)
                    pepsel->irowReplay -= 1;
                else
                    pepsel->irowReplay += 1;
                int sub = 1;
                if (nav > 0.0f)
                    sub = 2;
                SetEpselMode(pepsel, 8, sub);
            }
            break;
        }
        case 1:
        case 2:
            if (!FBlotLabelPlaying(pepsel, label))
                SetEpselMode(pepsel, 8, 0);
            break;
        }
        break;
    case 10:
        if (!FBlotLabelPlaying(pepsel, label)) {
            SAVEPATH *path = g_sw.apsavepathEpisodeDt[pepsel->episode];
            int fWarp = 0;
            if (path != 0) {
                fWarp = 1;
                if (GetSaveFloat(path) != 0.0f)
                    fWarp = 0;
            }
            if (fWarp != 0) {
                LO *pwarp = PloFindSwObject_thunk(&g_sw, 5, g_aoidEpisodeWarp[pepsel->episode], 0);
                if (pwarp != 0) {
                    Warp_SetState((WARP *)pwarp, 3);
                    Warp_Start((WARP *)pwarp);
                } else {
                    fWarp = 0;
                }
            }
            if (fWarp == 0) {
                EPISODEDESC *pdesc = PdescFromEpisode(pepsel->episode);
                RequestTransition(&g_sw, pdesc, OID_SPAWN_DEFAULT, -1, 0, 0x30A);
            }
            SetEpselMode(pepsel, -1, -1);
        }
        break;
    case -1:
        break;
    default:
        if (!FBlotLabelPlaying(pepsel, label)) {
            int modeNext = g_amodeEpselNext[pepsel->mode];
            int sub = -1;
            if (modeNext == 8 && pepsel->episode == 0) {
                pepsel->irowReplay = 0;
                sub = 0;
            }
            SetEpselMode(pepsel, modeNext, sub);
        }
        break;
    }
}
}
