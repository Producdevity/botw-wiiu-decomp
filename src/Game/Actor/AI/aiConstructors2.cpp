// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void* ctor_GolemFireREnemyBattle_0265aecc(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101023f0u);
#endif
    fieldAt<be<f32>>(self, 0x50u) = 0.0f;
    fieldAt<be<f32>>(self, 0x58u) = -1.0f;
    fieldAt<be<f32>>(self, 0x54u) = 0.0f;
    return self;
}

void* ctor_GolemNormal_0265b4f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2a4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10102688u);
#endif
    return self;
}

void* ctor_GolemRWeakPointRoot_02664438(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x17cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0266615cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10103aa4u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x178u) = gptr<const void>::from_raw(0x10103a3cu);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x158u));
    fieldAt<be<u32>>(self, 0x16cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x170u) = 0x0u;
    fieldAt<be<u32>>(self, 0x168u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x164u) = 0xffffffffu;
    fieldAt<u8>(self, 0x174u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x178u) = gptr<const void>::from_raw(0x10103a7cu);
#endif
    return self;
}

void* ctor_GolemSleepTypeSelect_02665654(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10103f50u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_GoronCannon_026699d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025121a4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101047b8u);
#endif
    return self;
}

void* ctor_GoronHeroSoulGiftRoot_0266f8bc(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x70u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026a7e70u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101053acu);
#endif
    fieldAt<be<f32>>(self, 0x64u) = 0.0f;
    fieldAt<be<f32>>(self, 0x6cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x68u) = 0.0f;
    return self;
}

void* ctor_GroundHitSelect_026704f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101056ecu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_GrudgeEyeball_02670aa8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10105920u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x1010581cu);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<gptr<void>>(self, 0x38u) = self;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10105a30u);
#endif
    fieldAt<u8>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_GuardianBattleBeamAttack_0267536c(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026749c0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101065a8u);
#endif
    return self;
}

void* ctor_GuardianChase_02679450(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026749c0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10106ed4u);
#endif
    return self;
}

void* ctor_GuardianCloseBattle_0267a518(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026749c0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101070ccu);
#endif
    return self;
}

void* ctor_GuardianDown_0267b18c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026749c0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101073b4u);
#endif
    return self;
}

void* ctor_GuardianMini2ndBattle_0267c558(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x124u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0267e05cu, self, arg);
    fieldAt<be<u32>>(self, 0x10cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10107da0u);
#endif
    fieldAt<be<u32>>(self, 0x108u) = 0x0u;
    fieldAt<be<u32>>(self, 0x110u) = 0x0u;
    fieldAt<u8>(self, 0x114u) = 0x1u;
    fieldAt<be<f32>>(self, 0x118u) = 0.0f;
    fieldAt<be<f32>>(self, 0x120u) = -1.0f;
    fieldAt<be<f32>>(self, 0x11cu) = 0.0f;
    return self;
}

void* ctor_GuardianMiniBeam_02682974(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a1e9cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10108a68u);
#endif
    return self;
}

void* ctor_GuardianMiniBeamAttackNoWait_02686888(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1b8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02682d48u, self, arg);
    fieldAt<be<u32>>(self, 0x1b0u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10109188u);
#endif
    fieldAt<u8>(self, 0x1b4u) = 0x1u;
    return self;
}

void* ctor_GuardianMiniBeamToExplosives_02686ed0(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1b8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02682d48u, self, arg);
    fieldAt<be<u32>>(self, 0x1b4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101093f8u);
#endif
    fieldAt<be<u32>>(self, 0x1b0u) = 0x0u;
    return self;
}

void* ctor_GuardianMiniGroggy_0268b904(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010a128u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<be<f32>>(self, 0x40u) = -1.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<u8>(self, 0x44u) = 0x0u;
    fieldAt<u8>(self, 0x45u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    return self;
}

void* ctor_GuardianMiniOnNoNavMesh_0268df6c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010a750u);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x24u));
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<f32>>(self, 0x38u) = -1.0f;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<u16>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_GuardianMiniRangeKeepMove_0268eeb8(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xa4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d7af0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010a954u);
#endif
    return self;
}

void* ctor_GuardianRoam_026a0ac8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026749c0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010c834u);
#endif
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    return self;
}

void* ctor_GuardianRoot_026a16a0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026749c0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010cb10u);
#endif
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x4cu) = gptr<const void>::from_raw(0x1010c97cu);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x2cu));
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
    fieldAt<u8>(self, 0x48u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x4cu) = gptr<const void>::from_raw(0x1010c99cu);
#endif
    return self;
}

void* ctor_GuardianWait_026a41fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026749c0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010cfd0u);
#endif
    return self;
}

void* ctor_HangedLamp_026a63a0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010d6e4u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x1010d638u);
#endif
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x1010d7f4u);
#endif
    return self;
}

void* ctor_HeightSelectTwoAction_026a6fe4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010dbb0u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<f32>>(self, 0x38u) = -1.0f;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    return self;
}

void* ctor_HiddenOctarockNormal_026ac90c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2d4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010e8f0u);
#endif
    fieldAt<be<u32>>(self, 0x2a4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2acu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2a8u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2b4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2b0u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2bcu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2b8u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2c0u) = 0x0u;
    fieldAt<u8>(self, 0x2c4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2ccu) = 0x0u;
    fieldAt<be<f32>>(self, 0x2c8u) = 0.0f;
    fieldAt<be<u32>>(self, 0x2d0u) = 0x0u;
    return self;
}

void* ctor_Horse_026afa2c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010f27cu);
#endif
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_HorseCheckLineOfSightSelector_026b2de8(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0253b034u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010f3d8u);
#endif
    return self;
}

void* ctor_HorseRideChaseBattleMove_026c29f0(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026c3064u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10110f48u);
#endif
    return self;
}

void* ctor_HorseRideEnemyFindPlayer_026c532c(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xbcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025918dcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101116e0u);
#endif
    return self;
}

void* ctor_HorseRideEnemyNormal_026c592c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2a8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
    fieldAt<be<u32>>(self, 0x2a4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011190cu);
#endif
    return self;
}

void* ctor_HorseRideShooterFindPlayer_026c7cac(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a67e0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10112024u);
#endif
    return self;
}

void* ctor_HorseRideShootingEnemyBattle_026c811c(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x9cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0289d338u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101122d8u);
#endif
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x80u) = 0.0f;
    fieldAt<be<f32>>(self, 0x88u) = 0.0f;
    fieldAt<be<f32>>(self, 0x84u) = 0.0f;
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    return self;
}

void* ctor_IAIAttack_026c9df8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101127d4u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_IbutsuWaterFallRoot_026cafdc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101129ecu);
#endif
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<u8>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_InDemoSelect_026d0c80(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101133f0u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<u8>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    return self;
}

void* ctor_InsectEscape_026d1dd4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101138f0u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_InsectRoot_026d42ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xb4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02534038u, self, arg);
    fieldAt<be<u32>>(self, 0xa0u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10113efcu);
#endif
    fieldAt<be<f32>>(self, 0xa4u) = 0.0f;
    fieldAt<be<f32>>(self, 0xacu) = 0.0f;
    fieldAt<be<f32>>(self, 0xa8u) = 0.0f;
    fieldAt<u8>(self, 0xb0u) = 0x0u;
    return self;
}

void* ctor_InvincibleHiddenOctarock_026d5554(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10114280u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x1011420cu);
#endif
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x35u) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x101b1d44u);
#endif
    fieldAt<u8>(self, 0x34u) = 0x1u;
    return self;
}

void* ctor_InvincibleNearTarget_026d5ad8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026d6500u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10114434u);
#endif
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_InvisibleKorokRailMove_026d7a24(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026ee284u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011489cu);
#endif
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    return self;
}

void* ctor_ItemConductor_026da2d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101152e8u);
#endif
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0x20u), 0x10u);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0x30u), 0x10u);
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    return self;
}

void* ctor_ItemOnTree_026dbaa4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026dc4a8u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101154f4u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x44u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x48u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x4cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x50u) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<u8>(self, 0x65u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x60u) = 0.0f;
    fieldAt<u8>(self, 0x64u) = 0x0u;
    return self;
}

void* ctor_ItemRoot_026dc4a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101156a4u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_KeepBackSelect_026de264(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10115d7cu);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    botw::abi::call<void>(0x039886b4u, (reinterpret_cast<u8*>(self) + 0x3cu));
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    return self;
}

void* ctor_KeeseRoam_026e2998(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10116760u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<u8>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x8u;
    return self;
}

void* ctor_KeeseSwarmNormal_026e39f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2a4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101168c8u);
#endif
    return self;
}

void* ctor_KokkoAngry_026e59e4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xa0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025583a8u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10117098u);
#endif
    return self;
}

void* ctor_KokkoEscapeAI_026e6af8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xdcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024d18dcu, self, arg);
    fieldAt<u8>(self, 0xd8u) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101173d0u);
#endif
    return self;
}

void* ctor_KorokAnswerResponceRoot_026e9060(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10117cc4u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<u8>(self, 0x34u) = 0x0u;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    fieldAt<u8>(self, 0x41u) = 0x0u;
    fieldAt<u8>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_KorokFlowerColorRoot_026e9d78(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10117ec0u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_KorokFlowerRoot_026ea498(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101180a8u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_KorokPinWheelRoot_026ed188(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011870cu);
#endif
    botw::abi::call<void>(0x03793f2cu, (reinterpret_cast<u8*>(self) + 0x28u));
    return self;
}

void* ctor_KorokStartStandRoot_026efed4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10118da4u);
#endif
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_KorokTargetRailMove_026f1e2c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xe8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026ee284u, self, arg);
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101191a4u);
#endif
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
    fieldAt<u8>(self, 0x8cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x90u) = 0x2u;
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    fieldAt<be<u32>>(self, 0x9cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<be<u32>>(self, 0xa0u) = 0x0u;
    fieldAt<u8>(self, 0xa4u) = 0x0u;
    botw::abi::call<void>(0x03793f2cu, (reinterpret_cast<u8*>(self) + 0xa8u));
    fieldAt<u8>(self, 0xd8u) = 0x0u;
    fieldAt<u8>(self, 0xe0u) = 0x1u;
    fieldAt<be<f32>>(self, 0xe4u) = -1.0f;
    fieldAt<be<u32>>(self, 0xdcu) = 0x0u;
    return self;
}

void* ctor_LandHumEnemyFindPlayer_026f70fc(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x11cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025918dcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10119c84u);
#endif
    fieldAt<be<u32>>(self, 0xf4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xe4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xecu) = 0x0u;
    fieldAt<be<u32>>(self, 0xd4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xdcu) = 0x0u;
    fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xccu) = 0x0u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
    fieldAt<be<u32>>(self, 0xd0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xe0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xd8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xf0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xe8u) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0xf8u));
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x104u));
    fieldAt<u8>(self, 0x118u) = 0x0u;
    fieldAt<be<f32>>(self, 0x110u) = 0.0f;
    fieldAt<be<f32>>(self, 0x114u) = 0.0f;
    fieldAt<u8>(self, 0x119u) = 0x0u;
    return self;
}

void* ctor_LandHumEnemyNormal_026faccc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2c0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011a018u);
#endif
    fieldAt<be<u32>>(self, 0x2b0u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2a4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2acu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2a8u) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x2b4u));
    return self;
}

void* ctor_LandHumEnemyThrowWeapon_0270769c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011ac78u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<f32>>(self, 0x38u) = -1.0f;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<u8>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_LandingChemicalBall_027140d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011b920u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x3cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_LargeCannonAttackRoot_02714a88(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011baa8u);
#endif
    return self;
}

void* ctor_LargeCannonRoot_02714e98(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011bca0u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x2cu) = 0x0u;
    fieldAt<u8>(self, 0x2du) = 0x0u;
    return self;
}

void* ctor_LastBossNormalWarpRoot_0271b454(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011ce34u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    return self;
}

void* ctor_LastBossRailWarpRoot_0271ceb4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0271b454u, self, arg);
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011cfc4u);
#endif
    return self;
}

void* ctor_LastBossRecognizeRoot_0271d498(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011d310u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_LastBossShootGaleArrowRoot_02721ee8(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x190u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02722d70u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011db20u);
#endif
    return self;
}

void* ctor_LastBossThunderRoot_02726d28(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xa0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011e2d4u);
#endif
    botw::abi::call<void>(0x0312534cu, (reinterpret_cast<u8*>(self) + 0x24u));
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x94u));
    return self;
}

void* ctor_LastBossWeaponAttackRoot_027272a4(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011e598u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_LifeChangeDemoCaller_0272c4d4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1b8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011f130u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x10263910u);
#endif
    botw::abi::call<void>(0x02b270bcu, (reinterpret_cast<u8*>(self) + 0x3cu));
    fieldAt<u8>(self, 0x1b4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x1b0u) = 0x0u;
    return self;
}

void* ctor_LineCheckTag_0272f6d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011f8e8u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_LizalfosBreathAttack_02730e30(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1011ff94u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x34u) = 1.0f;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    return self;
}

void* ctor_LynelArrowAttackSelect_02738ec8(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02739274u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10120b90u);
#endif
    return self;
}

void* ctor_LynelArrowAttackSelectOnce_02739628(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02739274u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10120e60u);
#endif
    return self;
}

void* ctor_LynelArrowBattle_02739924(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012100cu);
#endif
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x58u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x54u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_LynelAttackThroughMove_0273a324(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101212b0u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_LynelBackStepFromTarget_0273bcb0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012147cu);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_LynelBattle_0273c8d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x80u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10121854u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x50u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x4cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x54u), 0x3u, 0x8u,
                          0x273ec50u);
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    return self;
}

void* ctor_LynelDirSelect_02740f7c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10121e70u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_LynelDistanceLostCheck_02741eb4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025653d4u, self, arg);
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10121fe0u);
#endif
    return self;
}

void* ctor_LynelEscapeFromTarget_027422c4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101221e8u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_LynelFindPlayer_02743284(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025918dcu, self, arg);
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10122358u);
#endif
    return self;
}

void* ctor_LynelLineMoveAttack_027436ac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10122648u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_LynelNoticeTerror_02748e58(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d15e4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101231d0u);
#endif
    return self;
}

void* ctor_LynelRepeatAttack_0274d030(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10123a58u);
#endif
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_LynelTackleMove_0275317c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101245dcu);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    return self;
}

void* ctor_LynelThreeBreathAttack_0275484c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101247e0u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_MagneGrabbedPartsRangeSelector_02757fdc(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02787bb0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101251bcu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_MagneShaftRoot_02758d3c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02759400u, self, arg);
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10125558u);
#endif
    return self;
}

void* ctor_Magnetglove_0275c9fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x90u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012602cu);
#endif
    botw::abi::call<void>(0x0312534cu, (reinterpret_cast<u8*>(self) + 0x20u));
    return self;
}

void* ctor_MasterSwordBase100EnemyRoot_0275ea4c(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012683cu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x44u) = gptr<const void>::from_raw(0x101265a8u);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x24u));
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    fieldAt<u8>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x1800029u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x44u) = gptr<const void>::from_raw(0x101ad020u);
#endif
    fieldAt<be<f32>>(self, 0x50u) = 0.0f;
    return self;
}

void* ctor_MasterSwordRoot_0275f880(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xfcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0327a614u, self, arg);
    fieldAt<u8>(self, 0xa8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xacu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10126b18u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xb0u) = gptr<const void>::from_raw(0x10126980u);
#endif
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0xb4u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0xbcu), 0x8u, 0x8u,
                          0x378c550u);
    return self;
}

void* ctor_MergedDungeonPartsRoot_02760e7c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xa0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101270d8u);
#endif
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x9cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    return self;
}

void* ctor_MessageReceiveCheckBasic_02761d18(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10127428u);
#endif
    return self;
}

void* ctor_MessageReceiveCheckEveryFrame_02762224(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02761d18u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101275a0u);
#endif
    return self;
}

void* ctor_MetalObjectFixed_02763abc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10127940u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_MimicCliffStopEnemyNormal_02763fc0(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x158u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0254be28u, self, arg);
    fieldAt<be<u32>>(self, 0x140u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10127b54u);
#endif
    fieldAt<be<u32>>(self, 0x150u) = 0x0u;
    fieldAt<be<u32>>(self, 0x148u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x154u) = gptr<const void>::from_raw(0x10127a80u);
#endif
    fieldAt<be<u32>>(self, 0x14cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x144u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x154u) = gptr<const void>::from_raw(0x101b1cccu);
#endif
    return self;
}

void* ctor_MimicEnemyFindPlayer_02764c78(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025918dcu, self, arg);
    fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10127d7cu);
#endif
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
    return self;
}

void* ctor_MimicEnemyNormal_02765c84(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2b0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
    fieldAt<be<u32>>(self, 0x2acu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101280b8u);
#endif
    fieldAt<be<u32>>(self, 0x2a4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2a8u) = 0x0u;
    return self;
}

void* ctor_MimicryResetCheck_02767808(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101284e8u);
#endif
    fieldAt<be<f32>>(self, 0x2cu) = 1.0f;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_MiniGolemRoot_02768b4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1e4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02661fe0u, self, arg);
    fieldAt<u8>(self, 0x1d4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x1d0u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10128ab4u);
#endif
    fieldAt<be<u32>>(self, 0x1ccu) = 0x0u;
    fieldAt<be<f32>>(self, 0x1d8u) = 0.0f;
    fieldAt<be<f32>>(self, 0x1e0u) = 0.0f;
    fieldAt<be<f32>>(self, 0x1dcu) = 0.0f;
    return self;
}

void* ctor_MoriblinSpearBattle_0276a63c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012941cu);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x60u) = gptr<const void>::from_raw(0x10129260u);
#endif
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<u8>(self, 0x64u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x60u) = gptr<const void>::from_raw(0x101b21bcu);
#endif
    return self;
}

void* ctor_MoriblinSpearNearBattle_0276c6c0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10129664u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_MoveLOSFeedback_02775820(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012a520u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    return self;
}

void* ctor_NavMoveNearTarget_0277ff18(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x280u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02780660u, self, arg);
    fieldAt<be<u32>>(self, 0x270u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012b7f0u);
#endif
    fieldAt<be<u32>>(self, 0x26cu) = 0x0u;
    return self;
}

void* ctor_NavMoveTargetClosestPoint_027843b0(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x284u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0277ff18u, self, arg);
    fieldAt<be<u32>>(self, 0x280u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012bd94u);
#endif
    return self;
}

void* ctor_NavMoveTargetWithJumpWater_02784708(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x27cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02780660u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012bfa8u);
#endif
    fieldAt<be<u32>>(self, 0x278u) = 0x0u;
    fieldAt<be<u32>>(self, 0x26cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x274u) = 0x0u;
    fieldAt<be<u32>>(self, 0x270u) = 0x0u;
    return self;
}

void* ctor_NavViewMove_027858e4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012c1acu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_NoticePartsRangeSelector_02788a3c(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02787bb0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012cc3cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_NPCClerkRoot_02795b34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x318u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027b80bcu, self, arg);
    fieldAt<u8>(self, 0x1a0u) = 0x0u;
    fieldAt<u8>(self, 0x1a1u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012e1a0u);
#endif
    botw::abi::call<void>(0x02b270bcu, (reinterpret_cast<u8*>(self) + 0x1a4u));
    return self;
}

void* ctor_NPCGerudoQueenRoot_0279fe24(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1acu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027b80bcu, self, arg);
    fieldAt<u8>(self, 0x1a8u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012ec9cu);
#endif
    fieldAt<be<u32>>(self, 0x1a0u) = 0x0u;
    fieldAt<be<u32>>(self, 0x1a4u) = 0x0u;
    return self;
}

void* ctor_NPCHeartsRoot_027a0a0c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1a0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027b80bcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012ee20u);
#endif
    return self;
}

void* ctor_NPCHorseRideWait_027a4720(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xb8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012f344u);
#endif
    botw::abi::call<void>(0x030bb49cu, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x030bb49cu, (reinterpret_cast<u8*>(self) + 0x68u));
    fieldAt<u8>(self, 0xb1u) = 0x0u;
    fieldAt<be<u32>>(self, 0xb4u) = 0x1u;
    fieldAt<u8>(self, 0xb0u) = 0x0u;
    return self;
}

void* ctor_NPCMamonoShopRoot_027a5f74(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1acu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027b80bcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1012f5a8u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x1a4u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x1a0u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<u8>(self, 0x1a8u) = 0x0u;
    return self;
}

void* ctor_NPCMoveToRailPoint_027b2030(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10130190u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x10263910u);
#endif
    return self;
}

void* ctor_NPCReaction_027b3678(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101303b4u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_NPCSearch_027c6084(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10131dccu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_NpcTebaTrainingRoot_027cbb90(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x25cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027b80bcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101328ecu);
#endif
    botw::abi::call<void>(0x02b563e0u, (reinterpret_cast<u8*>(self) + 0x1a0u));
    return self;
}

void* ctor_OctarockBattle_027d727c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x9cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0289d338u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10133dd4u);
#endif
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x88u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x8cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x90u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x94u) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    return self;
}

void* ctor_OctarockHideEscape_027d88e4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027d9214u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10133fc0u);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_OctarockOptionRoot_027da6e4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x88u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a4abcu, self, arg);
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10134394u);
#endif
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    return self;
}

void* ctor_OctarockServiceHideWait_027dd890(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10134d2cu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    fieldAt<u8>(self, 0x39u) = 0x0u;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    return self;
}

void* ctor_OffsetTargetPos_027e09cc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101351f8u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_OnCliffEnemyBattle_027e119c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10135460u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    return self;
}

void* ctor_OneMemoryMagicBattle_027e3518(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x7cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0275666cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013599cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x78u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x74u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_OutOfScreen_027e4840(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10136064u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    return self;
}

void* ctor_PartHaveSelect_027e5590(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10136310u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_PartsNoticeSelect_027e5d60(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101364f8u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_PartsSleepSelect_027e656c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101366d0u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_PauseMenuPlayerRoot_027e6d6c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x21u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101368f4u);
#endif
    fieldAt<u8>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_PickShootItemRoot_027e7894(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10136a8cu);
#endif
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    return self;
}

void* ctor_PillarCrack_027e7e00(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10136c04u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10136bbcu);
#endif
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x101b24a8u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_PointWindTagRoot_027e9988(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101373acu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_PrevASEndSeq_027eae64(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101378fcu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_PrevASSelect_027eba38(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10137bc4u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_PrevASSkipSeq_027ebe6c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898410u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10137d28u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_PrevSomeASSelect_027ec348(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10137f24u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x28u), 0x6u, 0x8u,
                          0x27ec76cu);
    return self;
}

void* ctor_PreyDefWanderAI_027ee5d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x032c205cu, self, arg);
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10138698u);
#endif
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    return self;
}

void* ctor_PreyDropItemRoot_027eeb94(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x16cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fac3cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10138880u);
#endif
    fieldAt<be<u32>>(self, 0x150u) = 0x0u;
    fieldAt<be<u32>>(self, 0x14cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x154u) = 0x0u;
    fieldAt<be<f32>>(self, 0x158u) = 0.0f;
    fieldAt<be<f32>>(self, 0x160u) = 0.0f;
    fieldAt<be<f32>>(self, 0x15cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x168u) = 0x0u;
    fieldAt<u8>(self, 0x164u) = 0x0u;
    return self;
}

void* ctor_PreyLookAtTarget_027ef2f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10138ae4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_PreyReaction_027f9968(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101395fcu);
#endif
    return self;
}

void* ctor_PriestBossActorCloneRoot_027fedf4(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0280ac24u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013a118u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x54u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x50u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_PriestBossAfterImageRoot_0280c604(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013b8a8u);
#endif
    return self;
}

void* ctor_PriestBossAttackGrave_0280c978(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02504c2cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013ba48u);
#endif
    return self;
}

void* ctor_PriestBossBlowoffDamageSelect_0280ee48(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x24u) = 0xffffffffu;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013c16cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x1013c0dcu);
#endif
    return self;
}

void* ctor_PriestBossCircleFormationRush_0281046c(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0281b668u, self, arg);
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013c73cu);
#endif
    fieldAt<be<f32>>(self, 0x54u) = 0.0f;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    return self;
}

void* ctor_PriestBossCircleFormationShoot_028114ec(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0281b668u, self, arg);
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013c9dcu);
#endif
    fieldAt<be<f32>>(self, 0x54u) = 0.0f;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    return self;
}

void* ctor_PriestBossCloneBananaMode_028124ac(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0280cf80u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013cc0cu);
#endif
    return self;
}

void* ctor_PriestBossEyeBeamFourth_02817644(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xa4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028153c8u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013d818u);
#endif
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
    fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    fieldAt<be<u32>>(self, 0x9cu) = 0x0u;
    fieldAt<u8>(self, 0xa1u) = 0x0u;
    fieldAt<u8>(self, 0xa0u) = 0x0u;
    return self;
}

void* ctor_PriestBossEyeBeamStandAim_02818d20(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013da88u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_PriestBossEyeBeamThird_02819f1c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x7cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028153c8u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013dc6cu);
#endif
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<u8>(self, 0x79u) = 0x0u;
    fieldAt<u8>(self, 0x78u) = 0x0u;
    return self;
}

void* ctor_PriestBossFastWarpAttack_0281ab28(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xbcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028da218u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013dee0u);
#endif
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x88u), 0x4u, 0xcu,
                          0x281b388u);
    fieldAt<u8>(self, 0xb8u) = 0x0u;
    return self;
}

void* ctor_PriestBossGiantReaction_02820be8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025a0360u, self, arg);
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013ecbcu);
#endif
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<u8>(self, 0x50u) = 0x0u;
    return self;
}

void* ctor_PriestBossIronBallStageRotate_0282aecc(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x560u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02824664u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1013ff24u);
#endif
    fieldAt<be<u32>>(self, 0x550u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x554u) = 0x0u;
    fieldAt<be<u32>>(self, 0x55cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x558u) = 0x0u;
    return self;
}

void* ctor_PriestBossLineFormationAppear_0282b958(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898410u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10140098u);
#endif
    return self;
}

void* ctor_PriestBossLineFormationFall_0282bdbc(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0281b668u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10140318u);
#endif
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<u8>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_PriestBossLineFormationRush_0282cfa8(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0281b668u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101405b8u);
#endif
    return self;
}

void* ctor_PriestBossNormalMoveSelector_02831ea4(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10140fb4u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_PriestBossNormalQuickRecover_02832bbc(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10141158u);
#endif
    return self;
}

void* ctor_PriestBossNormalReaction_028332b4(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x70u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025a0360u, self, arg);
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10141430u);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x58u) = gptr<const void>::from_raw(0x101412a0u);
#endif
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x58u) = gptr<const void>::from_raw(0x101415a0u);
#endif
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0x5cu), 0x10u);
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    fieldAt<u8>(self, 0x6du) = 0x0u;
    fieldAt<u8>(self, 0x6cu) = 0x0u;
    return self;
}

void* ctor_PriestBossPhaseFinish_02836570(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0283417cu, self, arg);
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10141d5cu);
#endif
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    fieldAt<be<f32>>(self, 0x60u) = -1.0f;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    fieldAt<u8>(self, 0x64u) = 0x0u;
    return self;
}

void* ctor_PriestBossPhaseFirst_02837660(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0283417cu, self, arg);
    fieldAt<u8>(self, 0x50u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10141f1cu);
#endif
    return self;
}

void* ctor_PriestBossPhaseFourth_0283810c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x45cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0283417cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10142134u);
#endif
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    botw::abi::call<void>(0x02b4eb0cu, (reinterpret_cast<u8*>(self) + 0x5cu));
    botw::abi::call<void>(0x02b4d8c8u, (reinterpret_cast<u8*>(self) + 0x2f8u));
    fieldAt<u8>(self, 0x458u) = 0x0u;
    return self;
}

void* ctor_PriestBossPhaseSelector_0283acb0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101426d4u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x4u;
    fieldAt<be<u32>>(self, 0x28u) = 0x4u;
    fieldAt<u8>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_PriestBossShadowClonesReaction_0283c704(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025a0360u, self, arg);
    fieldAt<u8>(self, 0x40u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10142e1cu);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_PriestBossSlowWarpMove_0283ed9c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x70u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101433e4u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0x44u), 0x24u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x44u), 0x3u, 0xcu,
                          0x2840020u);
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    fieldAt<u8>(self, 0x6cu) = 0x0u;
    return self;
}

void* ctor_PriestBossStageRotationSelector_02840804(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    fieldAt<u8>(self, 0x25u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014355cu);
#endif
    fieldAt<u8>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_PriestBossSynchroMode_02840bf0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101437d8u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_PriestBossWalkAttack_02841b48(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10143a78u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<u8>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    return self;
}

void* ctor_PriestBossWarpToSafePos_028431d0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10143c64u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_PriestIronBallAttack_02843ba8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10143e30u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_RailMoveObject_02846024(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10144370u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<u8>(self, 0x44u) = 0xffu;
    return self;
}

void* ctor_RailMoveObjectOneWay_028474f4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10144568u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<u8>(self, 0x41u) = 0x0u;
    fieldAt<u8>(self, 0x42u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_RailMoveRandomIgnoreStop_02848830(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x7cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0284bb90u, self, arg);
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101446dcu);
#endif
    return self;
}

void* ctor_RailMoveRemains_02848bdc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101449bcu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<be<f32>>(self, 0x4cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    return self;
}

void* ctor_RailMoveRndIgnrStopPlayAS_0284b528(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x7cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02848830u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10144e7cu);
#endif
    return self;
}

void* ctor_RailMoveWithClose_0284bb90(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02510898u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10145090u);
#endif
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    return self;
}

void* ctor_RandomSelectThreeAction_0284c4d0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0284c8c0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014523cu);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_RandomSelectThreeActionBase_0284c8c0(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101453f8u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_RandomSelectTwoActionBase_0284d304(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10145704u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_RangeAttackSelect_0284d890(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10145948u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x1014588cu);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<u8>(self, 0x44u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x101b21bcu);
#endif
    return self;
}

void* ctor_RangeHeightSelectTwoAction_0284ecf0(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02851ab8u, self, arg);
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10145c50u);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_RangeLineReachSelectTwoAction_0284f174(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02851ab8u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10145dd0u);
#endif
    return self;
}

void* ctor_RangeSelectAction_02850628(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10146174u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_ReduceDistanceToTargetPos_02852d80(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101469a0u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_ReferenceNPCViewWithDynAS_02853a18(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10146b88u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x30u));
    return self;
}

BOTW_EXPORT(0x0265aecc, &ctor_GolemFireREnemyBattle_0265aecc);
BOTW_EXPORT(0x0265b4f8, &ctor_GolemNormal_0265b4f8);
BOTW_EXPORT(0x02664438, &ctor_GolemRWeakPointRoot_02664438);
BOTW_EXPORT(0x02665654, &ctor_GolemSleepTypeSelect_02665654);
BOTW_EXPORT(0x026699d0, &ctor_GoronCannon_026699d0);
BOTW_EXPORT(0x0266f8bc, &ctor_GoronHeroSoulGiftRoot_0266f8bc);
BOTW_EXPORT(0x026704f4, &ctor_GroundHitSelect_026704f4);
BOTW_EXPORT(0x02670aa8, &ctor_GrudgeEyeball_02670aa8);
BOTW_EXPORT(0x0267536c, &ctor_GuardianBattleBeamAttack_0267536c);
BOTW_EXPORT(0x02679450, &ctor_GuardianChase_02679450);
BOTW_EXPORT(0x0267a518, &ctor_GuardianCloseBattle_0267a518);
BOTW_EXPORT(0x0267b18c, &ctor_GuardianDown_0267b18c);
BOTW_EXPORT(0x0267c558, &ctor_GuardianMini2ndBattle_0267c558);
BOTW_EXPORT(0x02682974, &ctor_GuardianMiniBeam_02682974);
BOTW_EXPORT(0x02686888, &ctor_GuardianMiniBeamAttackNoWait_02686888);
BOTW_EXPORT(0x02686ed0, &ctor_GuardianMiniBeamToExplosives_02686ed0);
BOTW_EXPORT(0x0268b904, &ctor_GuardianMiniGroggy_0268b904);
BOTW_EXPORT(0x0268df6c, &ctor_GuardianMiniOnNoNavMesh_0268df6c);
BOTW_EXPORT(0x0268eeb8, &ctor_GuardianMiniRangeKeepMove_0268eeb8);
BOTW_EXPORT(0x026a0ac8, &ctor_GuardianRoam_026a0ac8);
BOTW_EXPORT(0x026a16a0, &ctor_GuardianRoot_026a16a0);
BOTW_EXPORT(0x026a41fc, &ctor_GuardianWait_026a41fc);
BOTW_EXPORT(0x026a63a0, &ctor_HangedLamp_026a63a0);
BOTW_EXPORT(0x026a6fe4, &ctor_HeightSelectTwoAction_026a6fe4);
BOTW_EXPORT(0x026ac90c, &ctor_HiddenOctarockNormal_026ac90c);
BOTW_EXPORT(0x026afa2c, &ctor_Horse_026afa2c);
BOTW_EXPORT(0x026b2de8, &ctor_HorseCheckLineOfSightSelector_026b2de8);
BOTW_EXPORT(0x026c29f0, &ctor_HorseRideChaseBattleMove_026c29f0);
BOTW_EXPORT(0x026c532c, &ctor_HorseRideEnemyFindPlayer_026c532c);
BOTW_EXPORT(0x026c592c, &ctor_HorseRideEnemyNormal_026c592c);
BOTW_EXPORT(0x026c7cac, &ctor_HorseRideShooterFindPlayer_026c7cac);
BOTW_EXPORT(0x026c811c, &ctor_HorseRideShootingEnemyBattle_026c811c);
BOTW_EXPORT(0x026c9df8, &ctor_IAIAttack_026c9df8);
BOTW_EXPORT(0x026cafdc, &ctor_IbutsuWaterFallRoot_026cafdc);
BOTW_EXPORT(0x026d0c80, &ctor_InDemoSelect_026d0c80);
BOTW_EXPORT(0x026d1dd4, &ctor_InsectEscape_026d1dd4);
BOTW_EXPORT(0x026d42ec, &ctor_InsectRoot_026d42ec);
BOTW_EXPORT(0x026d5554, &ctor_InvincibleHiddenOctarock_026d5554);
BOTW_EXPORT(0x026d5ad8, &ctor_InvincibleNearTarget_026d5ad8);
BOTW_EXPORT(0x026d7a24, &ctor_InvisibleKorokRailMove_026d7a24);
BOTW_EXPORT(0x026da2d4, &ctor_ItemConductor_026da2d4);
BOTW_EXPORT(0x026dbaa4, &ctor_ItemOnTree_026dbaa4);
BOTW_EXPORT(0x026dc4a8, &ctor_ItemRoot_026dc4a8);
BOTW_EXPORT(0x026de264, &ctor_KeepBackSelect_026de264);
BOTW_EXPORT(0x026e2998, &ctor_KeeseRoam_026e2998);
BOTW_EXPORT(0x026e39f4, &ctor_KeeseSwarmNormal_026e39f4);
BOTW_EXPORT(0x026e59e4, &ctor_KokkoAngry_026e59e4);
BOTW_EXPORT(0x026e6af8, &ctor_KokkoEscapeAI_026e6af8);
BOTW_EXPORT(0x026e9060, &ctor_KorokAnswerResponceRoot_026e9060);
BOTW_EXPORT(0x026e9d78, &ctor_KorokFlowerColorRoot_026e9d78);
BOTW_EXPORT(0x026ea498, &ctor_KorokFlowerRoot_026ea498);
BOTW_EXPORT(0x026ed188, &ctor_KorokPinWheelRoot_026ed188);
BOTW_EXPORT(0x026efed4, &ctor_KorokStartStandRoot_026efed4);
BOTW_EXPORT(0x026f1e2c, &ctor_KorokTargetRailMove_026f1e2c);
BOTW_EXPORT(0x026f70fc, &ctor_LandHumEnemyFindPlayer_026f70fc);
BOTW_EXPORT(0x026faccc, &ctor_LandHumEnemyNormal_026faccc);
BOTW_EXPORT(0x0270769c, &ctor_LandHumEnemyThrowWeapon_0270769c);
BOTW_EXPORT(0x027140d4, &ctor_LandingChemicalBall_027140d4);
BOTW_EXPORT(0x02714a88, &ctor_LargeCannonAttackRoot_02714a88);
BOTW_EXPORT(0x02714e98, &ctor_LargeCannonRoot_02714e98);
BOTW_EXPORT(0x0271b454, &ctor_LastBossNormalWarpRoot_0271b454);
BOTW_EXPORT(0x0271ceb4, &ctor_LastBossRailWarpRoot_0271ceb4);
BOTW_EXPORT(0x0271d498, &ctor_LastBossRecognizeRoot_0271d498);
BOTW_EXPORT(0x02721ee8, &ctor_LastBossShootGaleArrowRoot_02721ee8);
BOTW_EXPORT(0x02726d28, &ctor_LastBossThunderRoot_02726d28);
BOTW_EXPORT(0x027272a4, &ctor_LastBossWeaponAttackRoot_027272a4);
BOTW_EXPORT(0x0272c4d4, &ctor_LifeChangeDemoCaller_0272c4d4);
BOTW_EXPORT(0x0272f6d8, &ctor_LineCheckTag_0272f6d8);
BOTW_EXPORT(0x02730e30, &ctor_LizalfosBreathAttack_02730e30);
BOTW_EXPORT(0x02738ec8, &ctor_LynelArrowAttackSelect_02738ec8);
BOTW_EXPORT(0x02739628, &ctor_LynelArrowAttackSelectOnce_02739628);
BOTW_EXPORT(0x02739924, &ctor_LynelArrowBattle_02739924);
BOTW_EXPORT(0x0273a324, &ctor_LynelAttackThroughMove_0273a324);
BOTW_EXPORT(0x0273bcb0, &ctor_LynelBackStepFromTarget_0273bcb0);
BOTW_EXPORT(0x0273c8d4, &ctor_LynelBattle_0273c8d4);
BOTW_EXPORT(0x02740f7c, &ctor_LynelDirSelect_02740f7c);
BOTW_EXPORT(0x02741eb4, &ctor_LynelDistanceLostCheck_02741eb4);
BOTW_EXPORT(0x027422c4, &ctor_LynelEscapeFromTarget_027422c4);
BOTW_EXPORT(0x02743284, &ctor_LynelFindPlayer_02743284);
BOTW_EXPORT(0x027436ac, &ctor_LynelLineMoveAttack_027436ac);
BOTW_EXPORT(0x02748e58, &ctor_LynelNoticeTerror_02748e58);
BOTW_EXPORT(0x0274d030, &ctor_LynelRepeatAttack_0274d030);
BOTW_EXPORT(0x0275317c, &ctor_LynelTackleMove_0275317c);
BOTW_EXPORT(0x0275484c, &ctor_LynelThreeBreathAttack_0275484c);
BOTW_EXPORT(0x02757fdc, &ctor_MagneGrabbedPartsRangeSelector_02757fdc);
BOTW_EXPORT(0x02758d3c, &ctor_MagneShaftRoot_02758d3c);
BOTW_EXPORT(0x0275c9fc, &ctor_Magnetglove_0275c9fc);
BOTW_EXPORT(0x0275ea4c, &ctor_MasterSwordBase100EnemyRoot_0275ea4c);
BOTW_EXPORT(0x0275f880, &ctor_MasterSwordRoot_0275f880);
BOTW_EXPORT(0x02760e7c, &ctor_MergedDungeonPartsRoot_02760e7c);
BOTW_EXPORT(0x02761d18, &ctor_MessageReceiveCheckBasic_02761d18);
BOTW_EXPORT(0x02762224, &ctor_MessageReceiveCheckEveryFrame_02762224);
BOTW_EXPORT(0x02763abc, &ctor_MetalObjectFixed_02763abc);
BOTW_EXPORT(0x02763fc0, &ctor_MimicCliffStopEnemyNormal_02763fc0);
BOTW_EXPORT(0x02764c78, &ctor_MimicEnemyFindPlayer_02764c78);
BOTW_EXPORT(0x02765c84, &ctor_MimicEnemyNormal_02765c84);
BOTW_EXPORT(0x02767808, &ctor_MimicryResetCheck_02767808);
BOTW_EXPORT(0x02768b4c, &ctor_MiniGolemRoot_02768b4c);
BOTW_EXPORT(0x0276a63c, &ctor_MoriblinSpearBattle_0276a63c);
BOTW_EXPORT(0x0276c6c0, &ctor_MoriblinSpearNearBattle_0276c6c0);
BOTW_EXPORT(0x02775820, &ctor_MoveLOSFeedback_02775820);
BOTW_EXPORT(0x0277ff18, &ctor_NavMoveNearTarget_0277ff18);
BOTW_EXPORT(0x027843b0, &ctor_NavMoveTargetClosestPoint_027843b0);
BOTW_EXPORT(0x02784708, &ctor_NavMoveTargetWithJumpWater_02784708);
BOTW_EXPORT(0x027858e4, &ctor_NavViewMove_027858e4);
BOTW_EXPORT(0x02788a3c, &ctor_NoticePartsRangeSelector_02788a3c);
BOTW_EXPORT(0x02795b34, &ctor_NPCClerkRoot_02795b34);
BOTW_EXPORT(0x0279fe24, &ctor_NPCGerudoQueenRoot_0279fe24);
BOTW_EXPORT(0x027a0a0c, &ctor_NPCHeartsRoot_027a0a0c);
BOTW_EXPORT(0x027a4720, &ctor_NPCHorseRideWait_027a4720);
BOTW_EXPORT(0x027a5f74, &ctor_NPCMamonoShopRoot_027a5f74);
BOTW_EXPORT(0x027b2030, &ctor_NPCMoveToRailPoint_027b2030);
BOTW_EXPORT(0x027b3678, &ctor_NPCReaction_027b3678);
BOTW_EXPORT(0x027c6084, &ctor_NPCSearch_027c6084);
BOTW_EXPORT(0x027cbb90, &ctor_NpcTebaTrainingRoot_027cbb90);
BOTW_EXPORT(0x027d727c, &ctor_OctarockBattle_027d727c);
BOTW_EXPORT(0x027d88e4, &ctor_OctarockHideEscape_027d88e4);
BOTW_EXPORT(0x027da6e4, &ctor_OctarockOptionRoot_027da6e4);
BOTW_EXPORT(0x027dd890, &ctor_OctarockServiceHideWait_027dd890);
BOTW_EXPORT(0x027e09cc, &ctor_OffsetTargetPos_027e09cc);
BOTW_EXPORT(0x027e119c, &ctor_OnCliffEnemyBattle_027e119c);
BOTW_EXPORT(0x027e3518, &ctor_OneMemoryMagicBattle_027e3518);
BOTW_EXPORT(0x027e4840, &ctor_OutOfScreen_027e4840);
BOTW_EXPORT(0x027e5590, &ctor_PartHaveSelect_027e5590);
BOTW_EXPORT(0x027e5d60, &ctor_PartsNoticeSelect_027e5d60);
BOTW_EXPORT(0x027e656c, &ctor_PartsSleepSelect_027e656c);
BOTW_EXPORT(0x027e6d6c, &ctor_PauseMenuPlayerRoot_027e6d6c);
BOTW_EXPORT(0x027e7894, &ctor_PickShootItemRoot_027e7894);
BOTW_EXPORT(0x027e7e00, &ctor_PillarCrack_027e7e00);
BOTW_EXPORT(0x027e9988, &ctor_PointWindTagRoot_027e9988);
BOTW_EXPORT(0x027eae64, &ctor_PrevASEndSeq_027eae64);
BOTW_EXPORT(0x027eba38, &ctor_PrevASSelect_027eba38);
BOTW_EXPORT(0x027ebe6c, &ctor_PrevASSkipSeq_027ebe6c);
BOTW_EXPORT(0x027ec348, &ctor_PrevSomeASSelect_027ec348);
BOTW_EXPORT(0x027ee5d0, &ctor_PreyDefWanderAI_027ee5d0);
BOTW_EXPORT(0x027eeb94, &ctor_PreyDropItemRoot_027eeb94);
BOTW_EXPORT(0x027ef2f4, &ctor_PreyLookAtTarget_027ef2f4);
BOTW_EXPORT(0x027f9968, &ctor_PreyReaction_027f9968);
BOTW_EXPORT(0x027fedf4, &ctor_PriestBossActorCloneRoot_027fedf4);
BOTW_EXPORT(0x0280c604, &ctor_PriestBossAfterImageRoot_0280c604);
BOTW_EXPORT(0x0280c978, &ctor_PriestBossAttackGrave_0280c978);
BOTW_EXPORT(0x0280ee48, &ctor_PriestBossBlowoffDamageSelect_0280ee48);
BOTW_EXPORT(0x0281046c, &ctor_PriestBossCircleFormationRush_0281046c);
BOTW_EXPORT(0x028114ec, &ctor_PriestBossCircleFormationShoot_028114ec);
BOTW_EXPORT(0x028124ac, &ctor_PriestBossCloneBananaMode_028124ac);
BOTW_EXPORT(0x02817644, &ctor_PriestBossEyeBeamFourth_02817644);
BOTW_EXPORT(0x02818d20, &ctor_PriestBossEyeBeamStandAim_02818d20);
BOTW_EXPORT(0x02819f1c, &ctor_PriestBossEyeBeamThird_02819f1c);
BOTW_EXPORT(0x0281ab28, &ctor_PriestBossFastWarpAttack_0281ab28);
BOTW_EXPORT(0x02820be8, &ctor_PriestBossGiantReaction_02820be8);
BOTW_EXPORT(0x0282aecc, &ctor_PriestBossIronBallStageRotate_0282aecc);
BOTW_EXPORT(0x0282b958, &ctor_PriestBossLineFormationAppear_0282b958);
BOTW_EXPORT(0x0282bdbc, &ctor_PriestBossLineFormationFall_0282bdbc);
BOTW_EXPORT(0x0282cfa8, &ctor_PriestBossLineFormationRush_0282cfa8);
BOTW_EXPORT(0x02831ea4, &ctor_PriestBossNormalMoveSelector_02831ea4);
BOTW_EXPORT(0x02832bbc, &ctor_PriestBossNormalQuickRecover_02832bbc);
BOTW_EXPORT(0x028332b4, &ctor_PriestBossNormalReaction_028332b4);
BOTW_EXPORT(0x02836570, &ctor_PriestBossPhaseFinish_02836570);
BOTW_EXPORT(0x02837660, &ctor_PriestBossPhaseFirst_02837660);
BOTW_EXPORT(0x0283810c, &ctor_PriestBossPhaseFourth_0283810c);
BOTW_EXPORT(0x0283acb0, &ctor_PriestBossPhaseSelector_0283acb0);
BOTW_EXPORT(0x0283c704, &ctor_PriestBossShadowClonesReaction_0283c704);
BOTW_EXPORT(0x0283ed9c, &ctor_PriestBossSlowWarpMove_0283ed9c);
BOTW_EXPORT(0x02840804, &ctor_PriestBossStageRotationSelector_02840804);
BOTW_EXPORT(0x02840bf0, &ctor_PriestBossSynchroMode_02840bf0);
BOTW_EXPORT(0x02841b48, &ctor_PriestBossWalkAttack_02841b48);
BOTW_EXPORT(0x028431d0, &ctor_PriestBossWarpToSafePos_028431d0);
BOTW_EXPORT(0x02843ba8, &ctor_PriestIronBallAttack_02843ba8);
BOTW_EXPORT(0x02846024, &ctor_RailMoveObject_02846024);
BOTW_EXPORT(0x028474f4, &ctor_RailMoveObjectOneWay_028474f4);
BOTW_EXPORT(0x02848830, &ctor_RailMoveRandomIgnoreStop_02848830);
BOTW_EXPORT(0x02848bdc, &ctor_RailMoveRemains_02848bdc);
BOTW_EXPORT(0x0284b528, &ctor_RailMoveRndIgnrStopPlayAS_0284b528);
BOTW_EXPORT(0x0284bb90, &ctor_RailMoveWithClose_0284bb90);
BOTW_EXPORT(0x0284c4d0, &ctor_RandomSelectThreeAction_0284c4d0);
BOTW_EXPORT(0x0284c8c0, &ctor_RandomSelectThreeActionBase_0284c8c0);
BOTW_EXPORT(0x0284d304, &ctor_RandomSelectTwoActionBase_0284d304);
BOTW_EXPORT(0x0284d890, &ctor_RangeAttackSelect_0284d890);
BOTW_EXPORT(0x0284ecf0, &ctor_RangeHeightSelectTwoAction_0284ecf0);
BOTW_EXPORT(0x0284f174, &ctor_RangeLineReachSelectTwoAction_0284f174);
BOTW_EXPORT(0x02850628, &ctor_RangeSelectAction_02850628);
BOTW_EXPORT(0x02852d80, &ctor_ReduceDistanceToTargetPos_02852d80);
BOTW_EXPORT(0x02853a18, &ctor_ReferenceNPCViewWithDynAS_02853a18);

} // namespace uking::ai
