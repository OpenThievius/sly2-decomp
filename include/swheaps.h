/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The slot sizes and link offsets Sw_Construct gives the world's slot heaps (CreateSlotheapSwAlign) and lists (InitDl, InitSl), as
   swcb.h does for the callbacks. Under `__mips__` each is retail's constant, so the PS2 build compiles exactly what it did; on a host
   (64-bit, no `__mips__`) a node that holds a pointer is larger and its links move, so each is the sizeof or offsetof of the node's
   shared type. The MIPS value of every sizeof and offsetof below equals the constant (measured with the build's compiler, 2026-12-01;
   the node headers' own size checks hold most of them). A type's gaps (u8 unknown_...) stay retail-sized on a host: a size here is as
   right as the type's header. The heaps and lists Sw_Construct still writes as numbers have no shared type that covers their node.
   Node types: ROOT (sw.h), TIMEDCALL (timedcall.h), RIPSUB (rip.h: the subscriber slot SubscribeLoObject and AddEffectListener share),
   OXA and OX (oxa.h), XP (xp.h), ASEGA and PARTLINK (asega.h), ACT1 to ACTVAL (act.h), SMA (sma.h), HITFX (hitfx.h), RIPG and RIP
   (rip.h), BLIPG and BLIP (blip.h), XA (xa.h), WKR (wkr.h), SHDFRAMES (shdframes.h), SAA (saa.h), HBSK (hbsk.h), LO and SCOPE (lo.h). C++ only. */
#ifndef SLY2_SWHEAPS_H
#define SLY2_SWHEAPS_H

#ifdef __mips__
#define ROOT_SIZE 0x14
#define ROOT_DLE_ROOT_OFFSET 0x4
#define ROOT_DLE_ROOT_NEXT_OFFSET 0xC
#define TIMEDCALL_SIZE 0x14
#define TIMEDCALL_NEXT_OFFSET 0x10
#define SUBSCRIBER_SIZE 0xC
#define OXA_SIZE 0x80
#define OXA_DLE_WORLD_OFFSET 0x40
#define OXA_DLE_OFFSET 0x48
#define OXA_DLE_RECALC_OFFSET 0x50
#define OXA_DLE_DIRTY_OFFSET 0x58
#define OX_SIZE 0x14
#define XP_SIZE 0xC0
#define ASEGA_SIZE 0x60
#define ASEGA_NEXT_ALL_OFFSET 0x24
#define ACT_SLOT_SIZE 0x80
#define PARTLINK_SIZE 0x14
#define SMA_SIZE 0x50
#define SMA_NEXT_ALL_OFFSET 0x1C
#define HITFX_SIZE 0x60
#define HITFX_NEXT_OFFSET 0x58
#define RIPG_SIZE 0x1B0
#define RIP_SIZE 0xF0
#define BLIPG_SIZE 0x460
#define BLIP_SIZE 0x10C0
#define BLIPG_DLE_OFFSET 0x454
#define BLIP_DLE_OFFSET 0x1090
#define XA_SIZE 0x10
#define WKR_SIZE 0x60
#define WKR_DLE_OFFSET 0x50
#define SHDFRAMES_NEXT_OFFSET 0x18
#define SAA_NEXT_OFFSET 0x40
#define HBSK_DLE_OFFSET 0x174
#define LO_NEXT_OID_OFFSET 0x1C
#define LO_NEXT_CID_OFFSET 0x20
#define SCOPE_NEXT_OID_OFFSET 0xC
#define SCOPE_NEXT_SIBLING_OFFSET 0x14
#define ASEGA_NEXT_OFFSET 0x2C
#define GEOM_NEXT_OFFSET 0x60
#define STEPGUARD_NEXT_OFFSET 0xFE0
#define JOY_NEXT_OFFSET 0x84
#define SWARMRIDER_DLE_OFFSET 0x60
#else
#include "sw.h"
#include "lo.h"
#include "timedcall.h"
#include "rip.h"
#include "oxa.h"
#include "xp.h"
#include "asega.h"
#include "act.h"
#include "sma.h"
#include "hitfx.h"
#include "blip.h"
#include "xa.h"
#include "wkr.h"
#include "shdframes.h"
#include "saa.h"
#include "hbsk.h"
#include "geom.h"
#include "stepguard.h"
#include "joy.h"
#include "pzo_hide.h"

#define SWHEAPS_SIZE(type) ((int)sizeof(type))
#define SWHEAPS_OFFSET(type, field) ((int)__builtin_offsetof(type, field))
#define SWHEAPS_MAX(a, b) ((a) > (b) ? (a) : (b))

/* SW::slotheapRoot and the two root lists: ROOT (sw.h) */
#define ROOT_SIZE SWHEAPS_SIZE(struct ROOT)
#define ROOT_DLE_ROOT_OFFSET SWHEAPS_OFFSET(struct ROOT, dleRoot)
#define ROOT_DLE_ROOT_NEXT_OFFSET SWHEAPS_OFFSET(struct ROOT, dleRootNext)
/* SW::slotheapTimedcall and the SL at ptimedcallFirst */
#define TIMEDCALL_SIZE SWHEAPS_SIZE(struct TIMEDCALL)
#define TIMEDCALL_NEXT_OFFSET SWHEAPS_OFFSET(struct TIMEDCALL, pnext)
/* SW::slotheapSubscriber: SubscribeLoObject (object 0, count 4, next 8) and AddEffectListener fill the same slot */
#define SUBSCRIBER_SIZE SWHEAPS_SIZE(struct RIPSUB)
/* SW::slotheapOxa, slotheapOx and the four OXA lists */
#define OXA_SIZE SWHEAPS_SIZE(struct OXA)
#define OXA_DLE_WORLD_OFFSET SWHEAPS_OFFSET(struct OXA, dleWorld)
#define OXA_DLE_OFFSET SWHEAPS_OFFSET(struct OXA, dle)
#define OXA_DLE_RECALC_OFFSET SWHEAPS_OFFSET(struct OXA, dleRecalc)
#define OXA_DLE_DIRTY_OFFSET SWHEAPS_OFFSET(struct OXA, dleDirty)
#define OX_SIZE SWHEAPS_SIZE(struct OX)
/* SW::slotheapMq */
#define XP_SIZE SWHEAPS_SIZE(struct XP)
/* SW::slotheapAsega and dlAsega (ASEGA's DLE at 0x24 is declared as its next pointer and four bytes; on a host the prev word lands in
   those bytes and the padding after them) */
#define ASEGA_SIZE SWHEAPS_SIZE(struct ASEGA)
#define ASEGA_NEXT_ALL_OFFSET SWHEAPS_OFFSET(struct ASEGA, pasegaNextAll)
/* SW::slotheapAct: one slot holds an act of any kind, the largest retail's is ACT2 (0x80) */
#define ACT_SLOT_SIZE \
    SWHEAPS_MAX(SWHEAPS_MAX(SWHEAPS_MAX(SWHEAPS_SIZE(struct ACT1), SWHEAPS_SIZE(struct ACT2)), \
                            SWHEAPS_MAX(SWHEAPS_SIZE(struct ACT4), SWHEAPS_SIZE(struct ACT9))), \
                SWHEAPS_MAX(SWHEAPS_SIZE(struct ACTVAL), SWHEAPS_SIZE(struct ACTASEG)))
/* SW::field_0x3DC4: func_0012CE50 allocates the part links ApplyAseg hangs on a handle */
#define PARTLINK_SIZE SWHEAPS_SIZE(struct PARTLINK)
/* SW::slotheapSma and dlSma (the same note as ASEGA on the DLE at 0x1C) */
#define SMA_SIZE SWHEAPS_SIZE(struct SMA)
#define SMA_NEXT_ALL_OFFSET SWHEAPS_OFFSET(struct SMA, psmaNextAll)
/* SW::slotheapHitfx and dlHitfx (the DLE at 0x58 is declared as its next pointer; its prev word is the tail of the slot) */
#define HITFX_SIZE SWHEAPS_SIZE(struct HITFX)
#define HITFX_NEXT_OFFSET SWHEAPS_OFFSET(struct HITFX, pnext)
/* SW::slotheapRipg, slotheapRip (RIP_SIZE: the fallback when GetEffectSlotSize returns 0), slotheapBlipg, slotheapBlip */
#define RIPG_SIZE SWHEAPS_SIZE(struct RIPG)
#define RIP_SIZE SWHEAPS_SIZE(struct RIP)
#define BLIPG_SIZE SWHEAPS_SIZE(struct BLIPG)
#define BLIP_SIZE SWHEAPS_SIZE(struct BLIP)
#define BLIPG_DLE_OFFSET SWHEAPS_OFFSET(struct BLIPG, dle)
#define BLIP_DLE_OFFSET SWHEAPS_OFFSET(struct BLIP, dle)
/* SW::slotheapXa */
#define XA_SIZE SWHEAPS_SIZE(struct XA)
/* SW::slotheapWkr and dlWkr */
#define WKR_SIZE SWHEAPS_SIZE(struct WKR)
#define WKR_DLE_OFFSET SWHEAPS_OFFSET(struct WKR, dle)
/* SW::slShdframes, slSaa */
#define SHDFRAMES_NEXT_OFFSET SWHEAPS_OFFSET(struct SHDFRAMES, next)
#define SAA_NEXT_OFFSET SWHEAPS_OFFSET(struct SAA, next)
/* SW::dlHbsk */
#define HBSK_DLE_OFFSET SWHEAPS_OFFSET(struct HBSK, dle)
/* SW::aslOid, aslCid (LO's hash links) and field_0x1838 (SCOPE's) */
#define LO_NEXT_OID_OFFSET SWHEAPS_OFFSET(struct LO, ploNextOid)
#define LO_NEXT_CID_OFFSET SWHEAPS_OFFSET(struct LO, ploNextCid)
#define SCOPE_NEXT_OID_OFFSET SWHEAPS_OFFSET(struct SCOPE, pscopeNextOid)
/* SCOPE's sibling chain (AllocSwBuffers), the lists that link ASEGA (ASEG::dlAsega), GEOM (OXA::dlGeom), STEPGUARD (SW::dlStepguard),
   JOY (SW::pvjoyFirst) and SWARMRIDER (the swarm's lists) through the member that holds the link */
#define SCOPE_NEXT_SIBLING_OFFSET SWHEAPS_OFFSET(struct SCOPE, pscopeNextSibling)
#define ASEGA_NEXT_OFFSET SWHEAPS_OFFSET(struct ASEGA, pasegaNext)
#define GEOM_NEXT_OFFSET SWHEAPS_OFFSET(struct GEOM, pgeomNext)
#define STEPGUARD_NEXT_OFFSET SWHEAPS_OFFSET(struct STEPGUARD, pnext)
#define JOY_NEXT_OFFSET SWHEAPS_OFFSET(struct JOY, pjoyNext)
#define SWARMRIDER_DLE_OFFSET SWHEAPS_OFFSET(struct SWARMRIDER, dle)
#endif

#endif
