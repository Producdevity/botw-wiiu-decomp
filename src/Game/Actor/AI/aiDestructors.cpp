// Dual-mode Wii U / native layout.
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void dtor_AddBasicLinkOn(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x38u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AddCarried(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0xa0u, 0x2u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x84u);
    botw::abi::call<void>(0x024bdfc8u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AddCarriedBase(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c6cd4u);
#endif
    botw::abi::call<void>(0x02b1b0dcu, reinterpret_cast<u8*>(self) + 0x38u, delete_flags);
    botw::abi::call<void>(0x02b1b04cu, reinterpret_cast<u8*>(self) + 0x38u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AddDemoCall(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AddNodeNodeCarried(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x84u);
    botw::abi::call<void>(0x024bdfc8u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AncientNecklaceBall(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x10cu);
    fieldAt<be<u32>>(self, 0xf4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x100u) = 0x0u;
    fieldAt<be<u32>>(self, 0xf8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xfcu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xe8u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xd8u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xbcu);
    botw::abi::call<void>(0x027e8e38u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AssassinMiddleAzitoNoMemberDemo(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x58u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x4cu);
    fieldAt<be<u32>>(self, 0x34u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x28u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AssassinMiddleAzitoRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x340u, 0xau, 0xcu, 0x24fd968u,
                          0x0u, 0x0u);
    fieldAt<be<u32>>(self, 0x328u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x334u) = 0x0u;
    fieldAt<be<u32>>(self, 0x32cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x330u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x31cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2f0u);
    botw::abi::call<void>(0x02672facu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AssassinMiddleAzitoRootAccept(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x248u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x254u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x250u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x23cu);
    botw::abi::call<void>(0x02500818u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AssassinRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x220u, 0x20u, 0x2cu,
                          0x2501b88u, 0x0u, 0x0u);
    botw::abi::call<void>(0x027b8364u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_AssassinShooterJuniorAzitoRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x1a8u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x19cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x17cu);
    botw::abi::call<void>(0x02870fc0u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_BalloonPlantNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_BeeSwarmNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2d8u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2ccu);
    fieldAt<be<u32>>(self, 0x2b4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x2c0u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2b8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x2bcu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2a8u);
    botw::abi::call<void>(0x025c21d0u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_BirdEscape(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b61568u, reinterpret_cast<u8*>(self) + 0x34u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_BokoblinRestraint(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x38u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_BowEquiped(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_BreathAttackEnemyBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x54u);
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x4cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_CalledEnemyMove(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_CarryBox(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02a07650u, reinterpret_cast<u8*>(self) + 0x54u, 0x2u);
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_CliffStopEnemyNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0xdcu, 0x2u);
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x68u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_CreateActor(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_CreateActorWithTarget(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x74u, 0x3u, 0x8u, 0x2559774u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_CreationNestOnTree(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b3e41cu, reinterpret_cast<u8*>(self) + 0x74u, 0x2u);
    botw::abi::call<void>(0x026dc51cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_DgnObj_DLC_SliderBlock(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x100e07bcu);
#endif
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_DoChangeOneTime(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_DoorRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x64u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<be<u32>>(self, 0x68u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x58u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_DragonFireRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e29a0u);
#endif
    botw::abi::call<void>(0x0256dee8u, self, delete_flags);
    botw::abi::call<void>(0x0257937cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyDemoSumonRecgTgt(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xe8u);
    botw::abi::call<void>(0x025df250u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyFortressChat(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x44u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x28u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyFortressMgrTag(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b0f69cu, reinterpret_cast<u8*>(self) + 0x30u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyFortressWait(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x2c0u);
    botw::abi::call<void>(0x025afc10u, reinterpret_cast<u8*>(self) + 0x3cu, 0x2u);
    botw::abi::call<void>(0x025fe478u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyFortressWatchKeepingWait(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x025afc10u, reinterpret_cast<u8*>(self) + 0x50u, 0x2u);
    botw::abi::call<void>(0x0260332cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyNoiseTarget(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x7cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyNoticeSoundWithUI(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyNoticeTerror(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x50u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x34u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyRecognizeTargetBase(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xa8u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x9cu);
    fieldAt<be<u32>>(self, 0x84u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    fieldAt<be<u32>>(self, 0x88u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x78u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x68u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x4cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyRoamSelect(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x38u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemySearch(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0277e850u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemySearchHorse(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xb8u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x4cu, 0x8u, 0xcu, 0x25eff18u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemySearchShieldItemFindPlayer(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x144u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x138u);
    botw::abi::call<void>(0x026f7208u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyShieldSearchOrBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemySomeIgniteBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x64u, 0x5u, 0x8u, 0x25f62acu,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0252dfa4u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyTreeWeaponSearchOrBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_EnemyWarnNoticeSelect(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x9cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x90u);
    fieldAt<be<u32>>(self, 0x78u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x6cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ForestGiantRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f9facu);
#endif
    botw::abi::call<void>(0x02625064u, self, delete_flags);
    botw::abi::call<void>(0x02b2e380u, reinterpret_cast<u8*>(self) + 0x15cu, 0x2u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x134u, 0x4u, 0x8u, 0x2627988u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x025e7324u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_FriendCallAction(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x78u);
    fieldAt<be<u32>>(self, 0x60u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x64u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x54u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x44u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GambleTreasureBoxRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x34u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x28u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GanonApproachOnFloorRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x1e0u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GanonBeastRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xa8u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GanonNormalRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x40u, 0x4u, 0xcu, 0x26447b0u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x20u, 0x4u, 0x8u, 0x2644718u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GerudoHeroSoulGiftRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x90u);
    botw::abi::call<void>(0x026a7f3cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GolemPartsSelect(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0398849cu, reinterpret_cast<u8*>(self) + 0x50u, 0x2u);
    botw::abi::call<void>(0x0398849cu, reinterpret_cast<u8*>(self) + 0x30u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GolemReaction(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xa8u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GolemRWeakPointRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x164u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x170u) = 0x0u;
    fieldAt<be<u32>>(self, 0x168u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x16cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x158u);
    botw::abi::call<void>(0x02666440u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GolemWeakPointRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10104144u);
#endif
    botw::abi::call<void>(0x026662e4u, self, delete_flags);
    fieldAt<be<u32>>(self, 0x11cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x128u) = 0x0u;
    fieldAt<be<u32>>(self, 0x120u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x124u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x110u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0xecu, 0x3u, 0xcu, 0x2667070u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0296ddb0u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GoronHeroDescendentRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10105240u);
#endif
    botw::abi::call<void>(0x03077db4u, 0x0u, delete_flags);
    fieldAt<be<u32>>(self, 0x184u) = 0x0u;
    fieldAt<be<u32>>(self, 0x188u) = 0x0u;
    fieldAt<be<u32>>(self, 0x180u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x17cu) = 0xffffffffu;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x170u);
    fieldAt<be<u32>>(self, 0x160u) = 0x0u;
    fieldAt<be<u32>>(self, 0x164u) = 0x0u;
    fieldAt<be<u32>>(self, 0x15cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x158u) = 0xffffffffu;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x14cu);
    fieldAt<be<u32>>(self, 0x13cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x140u) = 0x0u;
    fieldAt<be<u32>>(self, 0x138u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x134u) = 0xffffffffu;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x128u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x118u);
    fieldAt<be<u32>>(self, 0xf0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xf4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xecu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xe8u) = 0xffffffffu;
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GuardianMiniBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0xb8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xacu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GuardianMiniBeamAttackMove(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x54u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GuardianMiniOnNoNavMesh(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x24u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GuardianMiniReaction(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x8cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GuardianRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x02674a24u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_GyroActivateTerminal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_HorseRideChargeAttack(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x40u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x34u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_IbutsuWaterFallRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101129ecu);
#endif
    botw::abi::call<void>(0x026cb06cu, self, delete_flags);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ItemConductor(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101152e8u);
#endif
    botw::abi::call<void>(0x0383f67cu, reinterpret_cast<u8*>(self) + 0x20u, delete_flags);
    botw::abi::call<void>(0x026da3a8u, self);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_KeepBackSelect(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x3cu, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_KeeseHangOnCeil(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x94u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x88u);
    fieldAt<be<u32>>(self, 0x70u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x64u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_KeyLockedShutter(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_KorokAnswerResponceRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x031f9d70u, reinterpret_cast<u8*>(self) + 0x34u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LandHumEnemyFindBait(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x5cu);
    botw::abi::call<void>(0x0277e850u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LandHumEnemyFindPlayer(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x104u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xf8u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LandHumEnemyNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2b4u);
    botw::abi::call<void>(0x025c21d0u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_Arrow(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011a8d0u);
#endif
    botw::abi::call<void>(0x026fc870u, self, delete_flags);
    botw::abi::call<void>(0x026fc8a8u, self);
    botw::abi::call<void>(0x026fc8b0u, self);
    botw::abi::call<void>(0x026fc8b8u, self);
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x11cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x110u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x98u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LandHumEnemyUnarmedBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xb0u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xa4u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x98u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x8cu);
    botw::abi::call<void>(0x0277e850u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LandHumGourmandEnemyNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2f0u);
    botw::abi::call<void>(0x026fad78u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LastBossThunderRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x94u);
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x40u, 0x2u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x24u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LifeChangeDemoCaller(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b27110u, reinterpret_cast<u8*>(self) + 0x3cu, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_Lifted(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x50u);
    fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LinkageEnemyNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2c8u);
    fieldAt<be<u32>>(self, 0x2b0u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x2bcu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2b4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x2b8u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2a4u);
    botw::abi::call<void>(0x025c21d0u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LynelBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x54u, 0x3u, 0x8u, 0x273ec3cu,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_LynelNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x2d8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x2e4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2dcu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x2e0u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2ccu);
    botw::abi::call<void>(0x026fad78u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_MagicBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x68u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_Magnetglove(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x3cu, 0x2u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_MasterSwordBase100EnemyRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x24u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_MasterSwordRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0xbcu, 0x8u, 0x8u, 0x276086cu,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0xb4u);
    botw::abi::call<void>(0x0327a840u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_MessageReceiveCheck(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x5cu);
    fieldAt<be<u32>>(self, 0x34u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x28u);
    botw::abi::call<void>(0x02761d84u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_MiniGolemSleep(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x70u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x64u);
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x40u);
    botw::abi::call<void>(0x028e7f84u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_MoveAndFreeFallGondola(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x90u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x74u);
    botw::abi::call<void>(0x0251090cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NewMannequinRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x34u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x28u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCAvoid(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0xc4u, 0xau, 0xcu, 0x2793984u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xb4u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x78u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCClerkRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b27110u, reinterpret_cast<u8*>(self) + 0x1a4u, 0x2u);
    botw::abi::call<void>(0x027b8364u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCConfrontEnemy(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x150u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x114u, 0x2u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x9cu, 0xau, 0xcu, 0x279f084u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x90u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCHorseRide(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x1d4u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x198u, 0x2u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x150u, 0x2u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x108u, 0x2u);
    fieldAt<be<u32>>(self, 0xf8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x104u) = 0x0u;
    fieldAt<be<u32>>(self, 0xfcu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x100u) = 0x0u;
    botw::abi::call<void>(0x032dd7a4u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCHorseRideWait(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x68u, 0x2u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x20u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCMove(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x1d0u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x1dcu) = 0x0u;
    fieldAt<be<u32>>(self, 0x1d4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x1d8u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x1c4u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x1b4u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x198u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x12cu);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x54u, 0x3u, 0x48u, 0x27c047cu,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCRunaway(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x158u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x11cu, 0x2u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0xa4u, 0xau, 0xcu, 0x27c42d4u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x98u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NpcTebaRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b565bcu, reinterpret_cast<u8*>(self) + 0x48u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NpcTebaTrainingRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b565bcu, reinterpret_cast<u8*>(self) + 0x1a0u, 0x2u);
    botw::abi::call<void>(0x027b8364u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCTravel(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x1f0u, 0x20u, 0x2cu,
                          0x27d0168u, 0x0u, 0x0u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x11cu, 0x2u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x10cu);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0xd0u, 0x2u);
    fieldAt<be<u32>>(self, 0xc0u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xccu) = 0x0u;
    fieldAt<be<u32>>(self, 0xc4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xc8u) = 0x0u;
    botw::abi::call<void>(0x027c4bd0u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCTravelerRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x1e8u);
    botw::abi::call<void>(0x030bb614u, reinterpret_cast<u8*>(self) + 0x1acu, 0x2u);
    botw::abi::call<void>(0x027b8364u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PrevSomeASSelect(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x28u, 0x6u, 0x8u, 0x27ec758u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PreyDead(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x38u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossActorEnemyRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x154u);
    botw::abi::call<void>(0x025e7324u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossActorGiantFouthRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xd4u);
    botw::abi::call<void>(0x0280195cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossActorNormalRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0280c3ccu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossBananaMode(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x40u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    botw::abi::call<void>(0x027fe828u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossBlowoffReadyReaction(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x4cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossCloneBulletRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xa8u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x74u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x68u);
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x40u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x34u);
    botw::abi::call<void>(0x027fe828u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossGiantDownSeq(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x74u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    fieldAt<be<u32>>(self, 0x78u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x68u);
    botw::abi::call<void>(0x027fe828u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossGiantStageRotate(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xbcu);
    fieldAt<be<u32>>(self, 0x60u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x64u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x54u);
    botw::abi::call<void>(0x027fe828u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossGiantStageRotRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x348u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x58u, 0x8u, 0x5cu, 0x2823f08u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x027fe828u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossIronBall(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x524u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x4e4u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x334u, 0x8u, 0x34u,
                          0x2827524u, 0x0u, 0x0u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x54u, 0x8u, 0x5cu, 0x2827574u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossPhaseFourth(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b4db88u, reinterpret_cast<u8*>(self) + 0x2f8u, 0x2u);
    botw::abi::call<void>(0x02b4ec78u, reinterpret_cast<u8*>(self) + 0x5cu, 0x2u);
    botw::abi::call<void>(0x02834298u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PriestBossShadowCloneThrow(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2b4u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x28cu);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x78u, 0x8u, 0x40u, 0x283ec28u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PullOutTree(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x54u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x38u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ReferenceNPCViewWithDynAS(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ReflectableThrown(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x44u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_RemainsFireBattleMove(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x40u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_RemainsWaterBattleRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x02b27110u, reinterpret_cast<u8*>(self) + 0x74u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_RemainsWaterBulletController(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101494bcu);
#endif
    botw::abi::call<void>(0x0286507cu, self, delete_flags);
    botw::abi::call<void>(0x028650bcu, self, 0xffffffffu);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x11cu, 0x5u, 0x1cu,
                          0x28682c0u, 0x0u, 0x0u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x90u, 0x5u, 0x1cu, 0x28682c0u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_RemainsWindBatteryRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x4cu, 0x2u);
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x2cu, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_RemainsWindRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x02862dd4u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ReuseBulletPartsRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x44u);
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_RitoHeroSoulGiftRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014b3dcu);
#endif
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x70u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x70u);
    botw::abi::call<void>(0x026a7f3cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_RopeRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x28u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SandwormAttackMove(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0287c468u, reinterpret_cast<u8*>(self) + 0x3cu, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SandwormNoticeSound(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x68u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SeqNextMessage(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ShootingEnemyFindPlayer(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0xdcu);
    botw::abi::call<void>(0x028a6850u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SimpleKokkoRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossApproachRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x1a4u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossAttackRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x34u, 0x2u, 0xcu, 0x28ab390u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x24u, 0x2u, 0x8u, 0x28ab1ecu,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossLswordAttackRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x6cu, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossLswordFireBallRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x9cu, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossLswordTornadoRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x50u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossShootNormalArrowRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x028cad88u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossReflectArrowRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0x21cu, 0x14u, 0xcu,
                          0x28c4b00u, 0x0u, 0x0u);
    botw::abi::call<void>(0x028cad88u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossShootArrowRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0xa4u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossShootNormalArrowRoot_028cad88(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x1f4u, 0x2u);
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x1d4u, 0x2u);
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x178u, 0x2u);
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x104u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SiteBossSpearAttackRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x84u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SleepBedRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x031cf8d0u, reinterpret_cast<u8*>(self) + 0x5cu, 0x2u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x50u);
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_StalGiantSleepNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x5cu);
    fieldAt<be<u32>>(self, 0x44u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x38u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_StalHeadLifted(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x50u);
    fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x2cu);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_StalPartNormal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x80u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x60u);
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_StoneShootEnemyBattle(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x54u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SunazarashiRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x170u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x17cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x174u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x178u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x164u);
    botw::abi::call<void>(0x027fb01cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_SwarmStopTimerEscape(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x50u);
    botw::abi::call<void>(0x0290bafcu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_TargetBeatGetDrop(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x24u);
    botw::abi::call<void>(0x0291c5c0u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_TerminalEnduranceWarpRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_TowingPlayer(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x037d6a30u, reinterpret_cast<u8*>(self) + 0xb0u, 0x2u);
    botw::abi::call<void>(0x02938210u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_UnarmedEnemyNoiseTarget(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x8cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x74u);
    botw::abi::call<void>(0x0277e850u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ViewWaitEndWhenAimed(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x5cu, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_WarpActivateTerminal(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    fieldAt<be<u32>>(self, 0x44u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x38u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_WillBallOperated(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x70u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x64u);
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x40u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_WindBoxPlace(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0366fea8u, reinterpret_cast<u8*>(self) + 0x30u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_WolfLinkWarp(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10177360u);
#endif
    botw::abi::call<void>(0x029a0a30u, self, delete_flags);
    botw::abi::call<void>(0x029a0a78u, self);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_YunBoCannon(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x168u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x158u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x104u);
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0xd4u, 0x2u);
    botw::abi::call<void>(0x0251238cu, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ZokuchoSunazarashi(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x037d6a30u, reinterpret_cast<u8*>(self) + 0x70u, 0x2u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x34u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ZoraHeroRelicBattleRidePlayer(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x6cu);
    fieldAt<be<u32>>(self, 0x54u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x24u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_ZoraHeroRelicBattleRoot(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, reinterpret_cast<u8*>(self) + 0xfcu, 0x7u, 0xbu, 0x29ac044u,
                          0x0u, 0x0u);
    botw::abi::call<void>(0x02b565bcu, reinterpret_cast<u8*>(self) + 0x34u, 0x2u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PlayerBarrierBlow(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PlayerRideHorse(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_PlayerZoraRide(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x039883bcu, reinterpret_cast<u8*>(self) + 0x3cu, 0x2u);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x20u);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_WeaponEquipedAI(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1029dd70u);
#endif
    botw::abi::call<void>(0x032775f0u, self, delete_flags);
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_HorseRiddenByNPCBase(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_HorseEscapeRouteRailAI(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_HorseRiddenByEnemyAI(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x38u);
    fieldAt<be<u32>>(self, 0x28u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

void dtor_NPCTerrorAI(ksys::act::ai::Ai* self, s32 delete_flags) {
    if (!self)
        return;
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if (delete_flags & 1)
        botw::abi::call<void>(0x0308e6d0u, self);
}

BOTW_EXPORT(0x024bd550, &dtor_AddBasicLinkOn);
BOTW_EXPORT(0x024bdbf0, &dtor_AddCarried);
BOTW_EXPORT(0x024bdfc8, &dtor_AddCarriedBase);
BOTW_EXPORT(0x024bf1e4, &dtor_AddDemoCall);
BOTW_EXPORT(0x024c01b8, &dtor_AddNodeNodeCarried);
BOTW_EXPORT(0x024cc7e4, &dtor_AncientNecklaceBall);
BOTW_EXPORT(0x024fa328, &dtor_AssassinMiddleAzitoNoMemberDemo);
BOTW_EXPORT(0x024fb1c4, &dtor_AssassinMiddleAzitoRoot);
BOTW_EXPORT(0x024fe0cc, &dtor_AssassinMiddleAzitoRootAccept);
BOTW_EXPORT(0x02501778, &dtor_AssassinRoot);
BOTW_EXPORT(0x025034f8, &dtor_AssassinShooterJuniorAzitoRoot);
BOTW_EXPORT(0x0250aed0, &dtor_BalloonPlantNormal);
BOTW_EXPORT(0x0250e420, &dtor_BeeSwarmNormal);
BOTW_EXPORT(0x02513f78, &dtor_BirdEscape);
BOTW_EXPORT(0x0251d928, &dtor_BokoblinRestraint);
BOTW_EXPORT(0x02525ac4, &dtor_BowEquiped);
BOTW_EXPORT(0x0252dfa4, &dtor_BreathAttackEnemyBattle);
BOTW_EXPORT(0x0253145c, &dtor_CalledEnemyMove);
BOTW_EXPORT(0x02536384, &dtor_CarryBox);
BOTW_EXPORT(0x0254bf30, &dtor_CliffStopEnemyNormal);
BOTW_EXPORT(0x02557bbc, &dtor_CreateActor);
BOTW_EXPORT(0x02558558, &dtor_CreateActorWithTarget);
BOTW_EXPORT(0x0255a49c, &dtor_CreationNestOnTree);
BOTW_EXPORT(0x02562d6c, &dtor_DgnObj_DLC_SliderBlock);
BOTW_EXPORT(0x02566794, &dtor_DoChangeOneTime);
BOTW_EXPORT(0x0256cc48, &dtor_DoorRoot);
BOTW_EXPORT(0x0256df34, &dtor_DragonFireRoot);
BOTW_EXPORT(0x025a2a44, &dtor_EnemyDemoSumonRecgTgt);
BOTW_EXPORT(0x025ace94, &dtor_EnemyFortressChat);
BOTW_EXPORT(0x025ada10, &dtor_EnemyFortressMgrTag);
BOTW_EXPORT(0x025ae29c, &dtor_EnemyFortressWait);
BOTW_EXPORT(0x025b3358, &dtor_EnemyFortressWatchKeepingWait);
BOTW_EXPORT(0x025c19a0, &dtor_EnemyNoiseTarget);
BOTW_EXPORT(0x025d0b50, &dtor_EnemyNoticeSoundWithUI);
BOTW_EXPORT(0x025d176c, &dtor_EnemyNoticeTerror);
BOTW_EXPORT(0x025df250, &dtor_EnemyRecognizeTargetBase);
BOTW_EXPORT(0x025e5e74, &dtor_EnemyRoamSelect);
BOTW_EXPORT(0x025e9764, &dtor_EnemySearch);
BOTW_EXPORT(0x025ee1dc, &dtor_EnemySearchHorse);
BOTW_EXPORT(0x025f0418, &dtor_EnemySearchShieldItemFindPlayer);
BOTW_EXPORT(0x025f1ff0, &dtor_EnemyShieldSearchOrBattle);
BOTW_EXPORT(0x025f5900, &dtor_EnemySomeIgniteBattle);
BOTW_EXPORT(0x025fb584, &dtor_EnemyTreeWeaponSearchOrBattle);
BOTW_EXPORT(0x02600a98, &dtor_EnemyWarnNoticeSelect);
BOTW_EXPORT(0x02625268, &dtor_ForestGiantRoot);
BOTW_EXPORT(0x0262abc0, &dtor_FriendCallAction);
BOTW_EXPORT(0x0262b134, &dtor_GambleTreasureBoxRoot);
BOTW_EXPORT(0x0262c400, &dtor_GanonApproachOnFloorRoot);
BOTW_EXPORT(0x02637fd4, &dtor_GanonBeastRoot);
BOTW_EXPORT(0x02643c38, &dtor_GanonNormalRoot);
BOTW_EXPORT(0x0264d780, &dtor_GerudoHeroSoulGiftRoot);
BOTW_EXPORT(0x0265de60, &dtor_GolemPartsSelect);
BOTW_EXPORT(0x0265e7e4, &dtor_GolemReaction);
BOTW_EXPORT(0x02664544, &dtor_GolemRWeakPointRoot);
BOTW_EXPORT(0x02666440, &dtor_GolemWeakPointRoot);
BOTW_EXPORT(0x0266a544, &dtor_GoronHeroDescendentRoot);
BOTW_EXPORT(0x0267e344, &dtor_GuardianMiniBattle);
BOTW_EXPORT(0x0268508c, &dtor_GuardianMiniBeamAttackMove);
BOTW_EXPORT(0x0268e044, &dtor_GuardianMiniOnNoNavMesh);
BOTW_EXPORT(0x0268fa1c, &dtor_GuardianMiniReaction);
BOTW_EXPORT(0x026a17b0, &dtor_GuardianRoot);
BOTW_EXPORT(0x026a5c38, &dtor_GyroActivateTerminal);
BOTW_EXPORT(0x026c113c, &dtor_HorseRideChargeAttack);
BOTW_EXPORT(0x026cb0dc, &dtor_IbutsuWaterFallRoot);
BOTW_EXPORT(0x026da3e8, &dtor_ItemConductor);
BOTW_EXPORT(0x026de364, &dtor_KeepBackSelect);
BOTW_EXPORT(0x026df844, &dtor_KeeseHangOnCeil);
BOTW_EXPORT(0x026e56e8, &dtor_KeyLockedShutter);
BOTW_EXPORT(0x026e91a0, &dtor_KorokAnswerResponceRoot);
BOTW_EXPORT(0x026f34b4, &dtor_LandHumEnemyFindBait);
BOTW_EXPORT(0x026f7208, &dtor_LandHumEnemyFindPlayer);
BOTW_EXPORT(0x026fad78, &dtor_LandHumEnemyNormal);
BOTW_EXPORT(0x026fc970, &dtor_Arrow);
BOTW_EXPORT(0x02709550, &dtor_LandHumEnemyUnarmedBattle);
BOTW_EXPORT(0x02711e70, &dtor_LandHumGourmandEnemyNormal);
BOTW_EXPORT(0x02726db8, &dtor_LastBossThunderRoot);
BOTW_EXPORT(0x0272c5b8, &dtor_LifeChangeDemoCaller);
BOTW_EXPORT(0x0272e6ec, &dtor_Lifted);
BOTW_EXPORT(0x0272ff48, &dtor_LinkageEnemyNormal);
BOTW_EXPORT(0x0273c9e4, &dtor_LynelBattle);
BOTW_EXPORT(0x02747360, &dtor_LynelNormal);
BOTW_EXPORT(0x0275673c, &dtor_MagicBattle);
BOTW_EXPORT(0x0275d1f4, &dtor_Magnetglove);
BOTW_EXPORT(0x0275eb78, &dtor_MasterSwordBase100EnemyRoot);
BOTW_EXPORT(0x0275f934, &dtor_MasterSwordRoot);
BOTW_EXPORT(0x0276173c, &dtor_MessageReceiveCheck);
BOTW_EXPORT(0x02769428, &dtor_MiniGolemSleep);
BOTW_EXPORT(0x02772e7c, &dtor_MoveAndFreeFallGondola);
BOTW_EXPORT(0x02787644, &dtor_NewMannequinRoot);
BOTW_EXPORT(0x02790944, &dtor_NPCAvoid);
BOTW_EXPORT(0x02795bac, &dtor_NPCClerkRoot);
BOTW_EXPORT(0x0279a5f0, &dtor_NPCConfrontEnemy);
BOTW_EXPORT(0x027a0f3c, &dtor_NPCHorseRide);
BOTW_EXPORT(0x027a47d0, &dtor_NPCHorseRideWait);
BOTW_EXPORT(0x027a7158, &dtor_NPCMove);
BOTW_EXPORT(0x027b8364, &dtor_NPCRoot);
BOTW_EXPORT(0x027c0758, &dtor_NPCRunaway);
BOTW_EXPORT(0x027caf48, &dtor_NpcTebaRoot);
BOTW_EXPORT(0x027cbbfc, &dtor_NpcTebaTrainingRoot);
BOTW_EXPORT(0x027cc9a4, &dtor_NPCTravel);
BOTW_EXPORT(0x027d06c4, &dtor_NPCTravelerRoot);
BOTW_EXPORT(0x027ec3e8, &dtor_PrevSomeASSelect);
BOTW_EXPORT(0x027ee20c, &dtor_PreyDead);
BOTW_EXPORT(0x027ff6bc, &dtor_PriestBossActorEnemyRoot);
BOTW_EXPORT(0x02800dd4, &dtor_PriestBossActorGiantFouthRoot);
BOTW_EXPORT(0x0280ad8c, &dtor_PriestBossActorNormalRoot);
BOTW_EXPORT(0x0280d134, &dtor_PriestBossBananaMode);
BOTW_EXPORT(0x0280f6a4, &dtor_PriestBossBlowoffReadyReaction);
BOTW_EXPORT(0x02813508, &dtor_PriestBossCloneBulletRoot);
BOTW_EXPORT(0x0281d71c, &dtor_PriestBossGiantDownSeq);
BOTW_EXPORT(0x0282164c, &dtor_PriestBossGiantStageRotate);
BOTW_EXPORT(0x02822b70, &dtor_PriestBossGiantStageRotRoot);
BOTW_EXPORT(0x028249c8, &dtor_PriestBossIronBall);
BOTW_EXPORT(0x028381ac, &dtor_PriestBossPhaseFourth);
BOTW_EXPORT(0x0283d118, &dtor_PriestBossShadowCloneThrow);
BOTW_EXPORT(0x02844aac, &dtor_PullOutTree);
BOTW_EXPORT(0x02853aec, &dtor_ReferenceNPCViewWithDynAS);
BOTW_EXPORT(0x02857880, &dtor_ReflectableThrown);
BOTW_EXPORT(0x0285cb1c, &dtor_RemainsFireBattleMove);
BOTW_EXPORT(0x02863894, &dtor_RemainsWaterBattleRoot);
BOTW_EXPORT(0x028651b0, &dtor_RemainsWaterBulletController);
BOTW_EXPORT(0x0286e2c4, &dtor_RemainsWindBatteryRoot);
BOTW_EXPORT(0x02870980, &dtor_RemainsWindRoot);
BOTW_EXPORT(0x02874bc8, &dtor_ReuseBulletPartsRoot);
BOTW_EXPORT(0x02875448, &dtor_RitoHeroSoulGiftRoot);
BOTW_EXPORT(0x02879110, &dtor_RopeRoot);
BOTW_EXPORT(0x0287c4f0, &dtor_SandwormAttackMove);
BOTW_EXPORT(0x02885858, &dtor_SandwormNoticeSound);
BOTW_EXPORT(0x028927f4, &dtor_SeqNextMessage);
BOTW_EXPORT(0x0289e74c, &dtor_ShootingEnemyFindPlayer);
BOTW_EXPORT(0x028a410c, &dtor_SimpleKokkoRoot);
BOTW_EXPORT(0x028a727c, &dtor_SiteBossApproachRoot);
BOTW_EXPORT(0x028aa3d4, &dtor_SiteBossAttackRoot);
BOTW_EXPORT(0x028b66c0, &dtor_SiteBossLswordAttackRoot);
BOTW_EXPORT(0x028b8d14, &dtor_SiteBossLswordFireBallRoot);
BOTW_EXPORT(0x028bcb40, &dtor_SiteBossLswordTornadoRoot);
BOTW_EXPORT(0x028be96c, &dtor_SiteBossShootNormalArrowRoot);
BOTW_EXPORT(0x028c32d4, &dtor_SiteBossReflectArrowRoot);
BOTW_EXPORT(0x028c7314, &dtor_SiteBossShootArrowRoot);
BOTW_EXPORT(0x028cad88, &dtor_SiteBossShootNormalArrowRoot_028cad88);
BOTW_EXPORT(0x028cf5f8, &dtor_SiteBossSpearAttackRoot);
BOTW_EXPORT(0x028e7354, &dtor_SleepBedRoot);
BOTW_EXPORT(0x028f9a88, &dtor_StalGiantSleepNormal);
BOTW_EXPORT(0x028fb09c, &dtor_StalHeadLifted);
BOTW_EXPORT(0x028fcae0, &dtor_StalPartNormal);
BOTW_EXPORT(0x029022ac, &dtor_StoneShootEnemyBattle);
BOTW_EXPORT(0x0290849c, &dtor_SunazarashiRoot);
BOTW_EXPORT(0x0290e934, &dtor_SwarmStopTimerEscape);
BOTW_EXPORT(0x0291d100, &dtor_TargetBeatGetDrop);
BOTW_EXPORT(0x02933900, &dtor_TerminalEnduranceWarpRoot);
BOTW_EXPORT(0x0293ad0c, &dtor_TowingPlayer);
BOTW_EXPORT(0x0294a9b4, &dtor_UnarmedEnemyNoiseTarget);
BOTW_EXPORT(0x029609dc, &dtor_ViewWaitEndWhenAimed);
BOTW_EXPORT(0x02969ca8, &dtor_WarpActivateTerminal);
BOTW_EXPORT(0x02977154, &dtor_WillBallOperated);
BOTW_EXPORT(0x0297b4f8, &dtor_WindBoxPlace);
BOTW_EXPORT(0x029a0ab8, &dtor_WolfLinkWarp);
BOTW_EXPORT(0x029a326c, &dtor_YunBoCannon);
BOTW_EXPORT(0x029a4a30, &dtor_ZokuchoSunazarashi);
BOTW_EXPORT(0x029a9e48, &dtor_ZoraHeroRelicBattleRidePlayer);
BOTW_EXPORT(0x029ab21c, &dtor_ZoraHeroRelicBattleRoot);
BOTW_EXPORT(0x02d00688, &dtor_PlayerBarrierBlow);
BOTW_EXPORT(0x02d2b998, &dtor_PlayerRideHorse);
BOTW_EXPORT(0x02d318a0, &dtor_PlayerZoraRide);
BOTW_EXPORT(0x0327a564, &dtor_WeaponEquipedAI);
BOTW_EXPORT(0x032c1f74, &dtor_HorseRiddenByNPCBase);
BOTW_EXPORT(0x032d67c4, &dtor_HorseEscapeRouteRailAI);
BOTW_EXPORT(0x032da688, &dtor_HorseRiddenByEnemyAI);
BOTW_EXPORT(0x0332bc64, &dtor_NPCTerrorAI);

} // namespace uking::ai
