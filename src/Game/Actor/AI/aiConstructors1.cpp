// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void* ctor_LynelRodeo_022ee488(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1007b37cu);
#endif
    fieldAt<be<u32>>(self, 0x1cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x10u) = 0x0u;
    fieldAt<be<u32>>(self, 0x18u) = 0x0u;
    fieldAt<be<u32>>(self, 0x14u) = 0x0u;
    return self;
}

void* ctor_AddCarried_024bdb84(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xf4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024bdefcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c6ab8u);
#endif
    botw::abi::call<void>(0x0312534cu, (reinterpret_cast<u8*>(self) + 0x84u));
    return self;
}

void* ctor_AddNodeNodeCarried_024c0114(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xecu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024bdefcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c7268u);
#endif
    botw::abi::call<void>(0x02b04cfcu, (reinterpret_cast<u8*>(self) + 0x84u));
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xe4u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xe0u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0xe8u) = 0x0u;
    return self;
}

void* ctor_AddNoiseToTargetPos_024c0690(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c7474u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_AddViewTargetPos_024c307c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024c2d50u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c7ae8u);
#endif
    return self;
}

void* ctor_AirOctaBurnReaction_024c3be8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c7ed0u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_AirOctaFlyUp_024c4a4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c80ccu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_AirOctaWait_024ca1a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c8a90u);
#endif
    fieldAt<u8>(self, 0x28u) = 0x1u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_AlertCreationNestOnTree_024cb008(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x15cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0255a404u, self, arg);
    fieldAt<be<u32>>(self, 0x158u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c8c1cu);
#endif
    return self;
}

void* ctor_AnchorRangeSelectTwoAction_024cbfb8(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02851ab8u, self, arg);
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c8fa4u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x44u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_AnimalAttackOtherTarget_024cde3c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c9498u);
#endif
    return self;
}

void* ctor_AnimalEscapeAfterDamage_024d1210(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xd8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024d18dcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100c9b20u);
#endif
    return self;
}

void* ctor_AnimalLineOfSightSelector_024d4cfc(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ca2c4u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<u8>(self, 0x40u) = 0x1u;
    return self;
}

void* ctor_AnimalPreAttack_024d5fd0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ca4f4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_AnimalRangeKeepMove_024d7244(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ca748u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_AnimalRndMove_024da2d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cad10u);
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
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<u8>(self, 0x58u) = 0x1u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    return self;
}

void* ctor_AnimalRoam_024db3ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x90u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024da2d8u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100caf78u);
#endif
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    fieldAt<be<f32>>(self, 0x84u) = 0.0f;
    fieldAt<be<f32>>(self, 0x8cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x88u) = 0.0f;
    return self;
}

void* ctor_AnimalRoamCheckWater_024dcb4c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xa8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024db3ecu, self, arg);
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<u8>(self, 0x98u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cb170u);
#endif
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    return self;
}

void* ctor_AnimalRushAttack_024dd77c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cb368u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<u8>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_AppearFromTargetFrontAfterChase_024e1d18(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024df708u, self, arg);
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cbd90u);
#endif
    fieldAt<be<f32>>(self, 0x54u) = 0.0f;
    fieldAt<be<f32>>(self, 0x5cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    return self;
}

void* ctor_AppearFromTargetFrontGround_024e2a90(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024df708u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cbf08u);
#endif
    return self;
}

void* ctor_AppearNearTargetOutOfScrnGnd_024e2cf0(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024df708u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cc098u);
#endif
    return self;
}

void* ctor_ArrowStickAndPick_024e5a8c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xa0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02550308u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ccbe4u);
#endif
    fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x98u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x94u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<u8>(self, 0x9cu) = 0x0u;
    return self;
}

void* ctor_AssassinBattle_024e69f0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ccf28u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<f32>>(self, 0x4cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<u8>(self, 0x59u) = 0x0u;
    fieldAt<u8>(self, 0x58u) = 0x0u;
    fieldAt<u8>(self, 0x5au) = 0x0u;
    return self;
}

void* ctor_AssassinBattleMove_024e8664(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xa8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d7af0u, self, arg);
    fieldAt<be<u32>>(self, 0xa4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cd0e4u);
#endif
    return self;
}

void* ctor_AssassinBattleRange_024e91d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x6cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cd380u);
#endif
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<u8>(self, 0x68u) = 0x0u;
    fieldAt<be<f32>>(self, 0x64u) = 0.0f;
    fieldAt<be<f32>>(self, 0x60u) = 0.0f;
    return self;
}

void* ctor_AssassinBossBattle_024ea970(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cd838u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x3cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_AssassinBossEscapeFromTarget_024ec410(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a2d28u, self, arg);
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cdb6cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x44u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_AssassinBossFirstBattle_024ed918(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x74u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cde48u);
#endif
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x5cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x58u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x68u) = 0.0f;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    return self;
}

void* ctor_AssassinBossFirstBattleMove_024eed00(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ce09cu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_AssassinBossFirstRangeKeepMove_024f01e0(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xbcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d7af0u, self, arg);
    fieldAt<be<u32>>(self, 0xa4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ce26cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xacu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xa8u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_AssassinBossFirstRoot_024f0ea4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1d0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024f5b70u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ce4dcu);
#endif
    fieldAt<be<u32>>(self, 0x1c0u) = 0x0u;
    fieldAt<be<u32>>(self, 0x1b8u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x1c4u) = gptr<const void>::from_raw(0x100ce410u);
#endif
    fieldAt<be<u32>>(self, 0x1bcu) = 0x0u;
    fieldAt<be<u32>>(self, 0x1b4u) = 0x0u;
    fieldAt<u8>(self, 0x1c9u) = 0x0u;
    fieldAt<u8>(self, 0x1c8u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x1c4u) = gptr<const void>::from_raw(0x100ce65cu);
#endif
    fieldAt<u8>(self, 0x1ccu) = 0x0u;
    return self;
}

void* ctor_AssassinBossLastAttack_024f2450(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024f192cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cea54u);
#endif
    return self;
}

void* ctor_AssassinFieldShooterBattle_024f8af0(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02501d20u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cf930u);
#endif
    return self;
}

void* ctor_AssassinMiddleAzitoDlcRoot_024f92ec(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3bcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024faf5cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100cfc7cu);
#endif
    return self;
}

void* ctor_AssassinMiddleDlcGrabAdapter_024ff414(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0291887cu, self, arg);
    fieldAt<u8>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d0e64u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_AssassinMiddleMagicAfter_025001e0(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02920facu, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d0ff4u);
#endif
    fieldAt<u8>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_AssassinShooterBattle_02501d20(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d173cu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_AttackGraveChase_02505bc0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d1ff0u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    return self;
}

void* ctor_AwnSeal_02507a70(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2bcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d25bcu);
#endif
    fieldAt<be<u32>>(self, 0x2a8u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2acu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2a4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2b0u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2b4u) = 0x0u;
    fieldAt<u8>(self, 0x2b8u) = 0x0u;
    return self;
}

void* ctor_BackAttackEnemyBattle_02508158(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d2958u);
#endif
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x60u) = gptr<const void>::from_raw(0x100d2884u);
#endif
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<u8>(self, 0x64u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x60u) = gptr<const void>::from_raw(0x101b21bcu);
#endif
    return self;
}

void* ctor_BackStepAndAttack_0250941c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d2bfcu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_BarrelBomb_0250c1f0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x88u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a4abcu, self, arg);
    fieldAt<u8>(self, 0x84u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d30b0u);
#endif
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    return self;
}

void* ctor_BeamExplode_0250c71c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a1e9cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d3238u);
#endif
    return self;
}

void* ctor_BeeSwarmReaction_0250f174(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d4068u);
#endif
    return self;
}

void* ctor_BirdDead_025139fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 1.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d4abcu);
#endif
    return self;
}

void* ctor_BirdEscape_02513eac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d4cd4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    botw::abi::call<void>(0x02b614e0u, (reinterpret_cast<u8*>(self) + 0x34u));
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<u8>(self, 0x48u) = 0x0u;
    return self;
}

void* ctor_BokoblinArrowAttack_02516f74(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d534cu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_BokoblinNoise_0251b9c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d5a20u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    return self;
}

void* ctor_BokoblinRestraint_0251c70c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d5c30u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x38u));
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x48u) = -1.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<u8>(self, 0x4cu) = 0x1u;
    return self;
}

void* ctor_BowEquiped_02523ee8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d6710u);
#endif
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x20u));
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x29u) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x2cu));
    return self;
}

void* ctor_BowlPin_02525b28(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d68ecu);
#endif
    fieldAt<u8>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_BoxWaterRoot_0252bd7c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d7078u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    return self;
}

void* ctor_BreathAttackEnemyBattle_0252deac(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d7384u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x48u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x44u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x4cu));
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x54u));
    return self;
}

void* ctor_BreathEnemyRangeKeepMove_0252f8a4(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xdcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d7af0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d76acu);
#endif
    fieldAt<be<u32>>(self, 0xa4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xa8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xacu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xb0u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xb4u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xb8u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xbcu) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc8u) = 0x0u;
    fieldAt<be<f32>>(self, 0xccu) = 0.0f;
    fieldAt<be<f32>>(self, 0xd4u) = -1.0f;
    fieldAt<be<f32>>(self, 0xd0u) = 0.0f;
    fieldAt<u8>(self, 0xd8u) = 0x0u;
    return self;
}

void* ctor_CapturedActorReaction_02532eec(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d7d94u);
#endif
    return self;
}

void* ctor_CastleLynelBattle_02537acc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x80u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0273c8d4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d8708u);
#endif
    return self;
}

void* ctor_ChangeWeatherTagRoot_02537ed0(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d8ba0u);
#endif
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<u8>(self, 0x50u) = 0x0u;
    return self;
}

void* ctor_ChemicalEnemyFindPlayer_0253ba38(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x120u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026f70fcu, self, arg);
    fieldAt<u8>(self, 0x11cu) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d9390u);
#endif
    return self;
}

void* ctor_ChemicalEnemyRoot_0253c4a0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x144u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d9608u);
#endif
    fieldAt<be<u32>>(self, 0x130u) = 0x0u;
    fieldAt<be<u32>>(self, 0x134u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x13cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x138u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<u8>(self, 0x141u) = 0x0u;
    fieldAt<u8>(self, 0x140u) = 0x0u;
    return self;
}

void* ctor_ChemicalGiantArmorRoot_0253d228(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0265216cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d9968u);
#endif
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_ChemicalStayObjectRoot_0253d8a8(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d9af0u);
#endif
    fieldAt<u8>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_ChemicalWeaponRoot_0253dd60(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xb0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0327a614u, self, arg);
    fieldAt<u8>(self, 0xa8u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100d9cecu);
#endif
    fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
    return self;
}

void* ctor_ChmVolRateCheck_02541870(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xd8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100da7d8u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x3cu) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x44u) = -3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x38u) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x48u) = -3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x40u) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x4cu) = -3.40282347e+38f;
    fieldAt<be<u32>>(self, 0x50u) = 0x1u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x54u), 0x8u, 0xcu,
                          0x25422f0u);
    fieldAt<u8>(self, 0xd4u) = 0x1u;
    fieldAt<be<f32>>(self, 0xd0u) = 0.0f;
    fieldAt<be<f32>>(self, 0xccu) = 0.0f;
    return self;
}

void* ctor_ChmVolRateCheckBlankOk_0254246c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xd8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100da998u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x3cu) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x44u) = -3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x38u) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x48u) = -3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x40u) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x4cu) = -3.40282347e+38f;
    fieldAt<be<u32>>(self, 0x50u) = 0x1u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x54u), 0x8u, 0xcu,
                          0x2542f04u);
    fieldAt<u8>(self, 0xd4u) = 0x1u;
    fieldAt<be<f32>>(self, 0xd0u) = 0.0f;
    fieldAt<be<f32>>(self, 0xccu) = 0.0f;
    return self;
}

void* ctor_ChuchuNavMoveTarget_025439c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x318u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02780660u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100daea8u);
#endif
    fieldAt<be<u32>>(self, 0x26cu) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x270u), 0xau, 0xcu,
                          0x25447d4u);
    fieldAt<u8>(self, 0x2fcu) = 0x0u;
    fieldAt<be<f32>>(self, 0x2f4u) = 1.0f;
    fieldAt<be<f32>>(self, 0x2f8u) = 10.0f;
    fieldAt<be<f32>>(self, 0x2e8u) = 10.0f;
    fieldAt<be<u32>>(self, 0x2ecu) = 0x0u;
    fieldAt<be<f32>>(self, 0x2f0u) = 0.0f;
    fieldAt<be<f32>>(self, 0x304u) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x30cu) = -3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x300u) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x310u) = -3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x308u) = 3.40282347e+38f;
    fieldAt<be<f32>>(self, 0x314u) = -3.40282347e+38f;
    return self;
}

void* ctor_ChuchuRoot_02544aa4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x16cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100db1a0u);
#endif
    fieldAt<be<u32>>(self, 0x138u) = 0x0u;
    fieldAt<be<u32>>(self, 0x130u) = 0x0u;
    fieldAt<be<u32>>(self, 0x134u) = 0x0u;
    fieldAt<be<u32>>(self, 0x13cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x140u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x144u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x148u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x14cu) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x150u) = 0x0u;
    fieldAt<be<u32>>(self, 0x160u) = 0x0u;
    fieldAt<be<u32>>(self, 0x158u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x164u) = gptr<const void>::from_raw(0x100db038u);
#endif
    fieldAt<be<u32>>(self, 0x15cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x154u) = 0x0u;
    fieldAt<u8>(self, 0x168u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x164u) = gptr<const void>::from_raw(0x101ab8bcu);
#endif
    return self;
}

void* ctor_CircleMoveFlying_02548bc4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x94u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025479d4u, self, arg);
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dba84u);
#endif
    fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
    return self;
}

void* ctor_CircleMoveInWater_02548ff8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x94u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025479d4u, self, arg);
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dbc28u);
#endif
    fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
    return self;
}

void* ctor_CircleMovePos_02549678(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02545fecu, self, arg);
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dbdacu);
#endif
    return self;
}

void* ctor_CircleMoveTarget_02549c4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02545fecu, self, arg);
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dbf30u);
#endif
    return self;
}

void* ctor_CliffCheckTargetDirSelect_0254a994(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0254a220u, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dc290u);
#endif
    return self;
}

void* ctor_CliffCheckToTargetPosDirSelect_0254b42c(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0254a220u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dc3fcu);
#endif
    return self;
}

void* ctor_CloseSmallAttack_0254ea34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0254da84u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dcbc8u);
#endif
    return self;
}

void* ctor_ClusterRenderCheckTag_0254ee68(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dcd78u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u16>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x100dcd28u);
#endif
    fieldAt<be<u16>>(self, 0x2au) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x100dcd40u);
#endif
    fieldAt<u8>(self, 0x31u) = 0x0u;
    fieldAt<u8>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_CollaborationShootingStarRoot_0254f8dc(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dd0c0u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_ConditionMoveActionSelect_02551d24(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dd614u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<u8>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_CreateCarryActor_02559dac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02557afcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100de4f0u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x3cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_DashAndAttack_0255b894(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100deefcu);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_DeadlyBlowWeaponRoot_0255ce10(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xbcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0327a614u, self, arg);
    fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100df364u);
#endif
    fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xb4u) = 0x0u;
    fieldAt<be<f32>>(self, 0xb0u) = 0.0f;
    fieldAt<u8>(self, 0xa8u) = 0x0u;
    return self;
}

void* ctor_DgnObj_DLC_CogWheel2_0255fa8c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    botw::abi::call<void>(0x03125a58u, (reinterpret_cast<u8*>(self) + 0x20u));
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100dfb10u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x100dfc50u);
#endif
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    return self;
}

void* ctor_DgnObj_DLC_CW_WithEntityBody00_025614fc(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0255fa8cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e0110u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x100e0250u);
#endif
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_DgnObj_DLC_SliderBlock_0256304c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    botw::abi::call<void>(0x03125a58u, (reinterpret_cast<u8*>(self) + 0x20u));
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x100e07bcu);
#endif
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e069cu);
#endif
    return self;
}

void* ctor_DoChangeOneTime_02566678(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e14e0u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x100e1470u);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x20u));
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
    fieldAt<u8>(self, 0x3cu) = 0x0u;
    fieldAt<u8>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x1800029u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x101ad020u);
#endif
    return self;
}

void* ctor_DominoRoot_0256a46c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e1f7cu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<u8>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_DragonElecRoot_0256d86c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x164u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02579030u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e26f0u);
#endif
    return self;
}

void* ctor_DragonFireRoot_0256de44(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x164u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02579030u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e29a0u);
#endif
    return self;
}

void* ctor_DuckRoot_02582354(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x14cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fac3cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e4be0u);
#endif
    return self;
}

void* ctor_DungeonCannonBallAutoDelete_025829cc(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e4df0u);
#endif
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    return self;
}

void* ctor_DungeonMoveTag_025834f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e5130u);
#endif
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x29u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_DungeonMoveTagCont_02583bfc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e52fcu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x2du) = 0x0u;
    fieldAt<u8>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_DungeonRemainsFire_0258449c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xb8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e54d0u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x28u), 0x3u, 0x30u,
                          0x2585754u);
    return self;
}

void* ctor_DungeonRotateTag4ElecApp_0258770c(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e5c7cu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_DungeonRotateTag4FireApp_025880fc(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02589a64u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e5decu);
#endif
    return self;
}

void* ctor_DungeonRotateTag4WaterApp_02588840(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e600cu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    return self;
}

void* ctor_DungeonRotateTag4WindApp_02589258(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02589a64u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e61d0u);
#endif
    return self;
}

void* ctor_DungeonRotateTagInOrder_0258a4a0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e6720u);
#endif
    fieldAt<u8>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_DungeonRotateTagShuttle_0258a938(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e694cu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_DungeonRotateTagWaterChemical_0258aeac(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e6bf0u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x30u) = 0xffu;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    return self;
}

void* ctor_DynTargetStoneShootEnemyBattle_0258bcec(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02902210u, self, arg);
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e6dd4u);
#endif
    return self;
}

void* ctor_DynTgBreathAttackEnemyBattle_0258c388(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0252deacu, self, arg);
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e6f90u);
#endif
    return self;
}

void* ctor_EarthReleaseAttack_0258c97c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e7258u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x3cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263910u);
#endif
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x44u));
    return self;
}

void* ctor_ElectricBall_0258d6ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x84u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a4abcu, self, arg);
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e73d8u);
#endif
    return self;
}

void* ctor_EnemyAttackAndAway_0258f668(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e7990u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_EnemyBattle_02596418(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e8444u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x48u) = 0x0u;
    return self;
}

void* ctor_EnemyBattleWithAreaCheck_025981a0(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e861cu);
#endif
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    return self;
}

void* ctor_EnemyChaseShield_02598d8c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e8afcu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_EnemyChaseTargetAndAction_0259b4d0(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0277e77cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e8cecu);
#endif
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<f32>>(self, 0x50u) = 0.0f;
    fieldAt<be<f32>>(self, 0x58u) = -1.0f;
    fieldAt<be<f32>>(self, 0x54u) = 0.0f;
    return self;
}

void* ctor_EnemyChemicalSelect_0259d148(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e90f8u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_EnemyConfuse_0259ded4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e941cu);
#endif
    return self;
}

void* ctor_EnemyCutRope_0259e49c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e9630u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x3u;
    return self;
}

void* ctor_EnemyDefaultReaction_025a0360(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100e9a6cu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<u8>(self, 0x3au) = 0x1u;
    fieldAt<u8>(self, 0x39u) = 0x0u;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_EnemyFindShootable_025ab708(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100eae24u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_EnemyFortressMgrTag_025ad938(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2d4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100eb21cu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x100eb180u);
#endif
    botw::abi::call<void>(0x02b0f11cu, (reinterpret_cast<u8*>(self) + 0x30u));
    fieldAt<u8>(self, 0x2ccu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2c8u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2c4u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2c0u) = 0.0f;
    fieldAt<be<u32>>(self, 0x2d0u) = 0xffffffffu;
    return self;
}

void* ctor_EnemyFortressWait_025ae1c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2ccu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025fe40cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100eb3f0u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x10263910u);
#endif
    botw::abi::call<void>(0x025af09cu, (reinterpret_cast<u8*>(self) + 0x3cu), arg, self);
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x2c0u));
    fieldAt<u8>(self, 0x2c9u) = 0x0u;
    fieldAt<u8>(self, 0x2c8u) = 0x0u;
    return self;
}

void* ctor_EnemyFortressWatchKeepingWait_025b32e4(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2d4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02603238u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100eb9bcu);
#endif
    botw::abi::call<void>(0x025af09cu, (reinterpret_cast<u8*>(self) + 0x50u), arg, self);
    return self;
}

void* ctor_EnemyHideGrass_025b50bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ebd5cu);
#endif
    fieldAt<be<f32>>(self, 0x28u) = 1.0f;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 1.0f;
    return self;
}

void* ctor_EnemyHideShootingBattle_025b5654(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ebf00u);
#endif
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    fieldAt<be<f32>>(self, 0x30u) = -1.0f;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    return self;
}

void* ctor_EnemyHorseRide_025b620c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xdcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x032dd72cu, self, arg);
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<u8>(self, 0x9cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ec158u);
#endif
    fieldAt<be<u32>>(self, 0xacu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xb0u) = gptr<const void>::from_raw(0x100ec060u);
#endif
    fieldAt<be<u32>>(self, 0xa4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xa8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xa0u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xb0u) = gptr<const void>::from_raw(0x100ec280u);
#endif
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xc4u) = gptr<const void>::from_raw(0x100ec060u);
#endif
    fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
    fieldAt<be<u32>>(self, 0xb4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xc4u) = gptr<const void>::from_raw(0x100ec2a8u);
#endif
    fieldAt<be<u32>>(self, 0xd4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xd8u) = gptr<const void>::from_raw(0x100ec060u);
#endif
    fieldAt<be<u32>>(self, 0xccu) = 0x0u;
    fieldAt<be<u32>>(self, 0xd0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc8u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xd8u) = gptr<const void>::from_raw(0x100ec2d0u);
#endif
    return self;
}

void* ctor_EnemyLiftShootItem_025b8b90(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ec7e4u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_EnemyLost_025ba5dc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ec9c8u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    return self;
}

void* ctor_EnemyMimicrySelect_025bb4d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ecbd4u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x2cu) = 0xffu;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_EnemyNoticeFearfulLastAttacker_025cdce4(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d15e4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ee42cu);
#endif
    return self;
}

void* ctor_EnemyNoticeFearfulTarget_025ce250(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d15e4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ee59cu);
#endif
    return self;
}

void* ctor_EnemyNoticeSound_025cf150(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ee918u);
#endif
    return self;
}

void* ctor_EnemyNoticeSoundSensitiveTimer_025d0558(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025cff48u, self, arg);
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100eec64u);
#endif
    return self;
}

void* ctor_EnemyNoticeSoundWithUI_025d0ac8(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025cf150u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100eee0cu);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x2cu));
    return self;
}

void* ctor_EnemyPursuingArrowBattle_025d3cf4(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xd4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02518a80u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ef484u);
#endif
    fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
    fieldAt<be<f32>>(self, 0xc8u) = 0.0f;
    fieldAt<be<f32>>(self, 0xd0u) = -1.0f;
    fieldAt<be<f32>>(self, 0xccu) = 0.0f;
    return self;
}

void* ctor_EnemyPursuingAttackCheck_025d461c(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ef6ccu);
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

void* ctor_EnemyPursuingBattle_025d56f0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ef8e8u);
#endif
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    fieldAt<be<f32>>(self, 0x60u) = -1.0f;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    return self;
}

void* ctor_EnemyRandomRepeatSideStep_025d64f4(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100efb54u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    return self;
}

void* ctor_EnemyRoam_025e3068(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f0e1cu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_EnemyRoamSelect_025e461c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f10e8u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x2cu));
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x38u));
    fieldAt<u8>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    return self;
}

void* ctor_EnemySearchShieldItemFindPlayer_025f033c(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x154u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026f70fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f1fc4u);
#endif
    fieldAt<be<u32>>(self, 0x130u) = 0x0u;
    fieldAt<be<u32>>(self, 0x124u) = 0x0u;
    fieldAt<be<u32>>(self, 0x134u) = 0x0u;
    fieldAt<be<u32>>(self, 0x12cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x120u) = 0x0u;
    fieldAt<be<u32>>(self, 0x11cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x128u) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x138u));
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x144u));
    fieldAt<u8>(self, 0x150u) = 0x1u;
    return self;
}

void* ctor_EnemyShieldSearchOrBattle_025f1f30(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f22d0u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x3cu));
    fieldAt<u8>(self, 0x48u) = 0x1u;
    return self;
}

void* ctor_EnemyShootAttackExplosives_025f37b0(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025906d0u, self, arg);
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f24d0u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_EnemySomeIgniteBattle_025f5870(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0252deacu, self, arg);
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f2a98u);
#endif
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0x64u), 0x28u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x64u), 0x5u, 0x8u,
                          0x378c550u);
    return self;
}

void* ctor_EnemyTargetAction_025f7b90(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f2fb4u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_EnemyTargetInAreaSelect_025f933c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02921fe0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f333cu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_EnemyVacuumBombSelect_025fcb54(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025fd1ecu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f3c6cu);
#endif
    return self;
}

void* ctor_EnemyVacuumChangeItemSelect_025fce6c(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025fcb54u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f3ddcu);
#endif
    return self;
}

void* ctor_EnemyVacuumWeaponTypeSelect_025fdc08(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f41b0u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_EnemyWarnNoticeEndChase_025ffae0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xe4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02600810u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f4564u);
#endif
    fieldAt<u8>(self, 0xe0u) = 0x0u;
    fieldAt<be<f32>>(self, 0xdcu) = 0.0f;
    return self;
}

void* ctor_EquipShieldEnemySearchWeapon_02604f6c(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5c8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e95d4u, self, arg);
    fieldAt<u8>(self, 0x5c4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f50e0u);
#endif
    return self;
}

void* ctor_EscapeFromTargetFront_02606964(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f55ccu);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    return self;
}

void* ctor_EscapeFromTargetFrontRandomDir_02607744(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02606964u, self, arg);
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f573cu);
#endif
    return self;
}

void* ctor_EscapeOrWaitSelect_02608898(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f5b14u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_EventTimeRoot_02609da8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f5e84u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_FirstSelect_0260aa88(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f6300u);
#endif
    fieldAt<u8>(self, 0x24u) = 0x1u;
    return self;
}

void* ctor_FixableLiftable_02614c20(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a4abcu, self, arg);
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    fieldAt<be<f32>>(self, 0x88u) = 1.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f7030u);
#endif
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    return self;
}

void* ctor_FlyingEnemyBackKeepMove_02615f10(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02616778u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f74d4u);
#endif
    return self;
}

void* ctor_FlyingEnemyDiagonallyKeepMove_02616210(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0261928cu, self, arg);
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f7660u);
#endif
    return self;
}

void* ctor_FlyingEnemyFindPlayer_02618854(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xbcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025918dcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f7a9cu);
#endif
    return self;
}

void* ctor_FlyingEnemyFrontKeepMove_02618fd0(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02616778u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f7c8cu);
#endif
    return self;
}

void* ctor_FlyingEnemySideKeepMove_0261928c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02616778u, self, arg);
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f7e14u);
#endif
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    return self;
}

void* ctor_ForestGiantBattleMove_0261db58(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029661f0u, self, arg);
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f88d4u);
#endif
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    return self;
}

void* ctor_ForestGiantChanceWait_0261e09c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f8b0cu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<u8>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_ForestGiantClosestAttackSelect_0261f778(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f8cacu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_ForestGiantFindPlayer_0261ff8c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xbcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02652f6cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f8e38u);
#endif
    return self;
}

void* ctor_ForestGiantNormal_02620680(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2b8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
    fieldAt<be<u32>>(self, 0x2a4u) = 0x0u;
    fieldAt<u8>(self, 0x2a8u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f9180u);
#endif
    fieldAt<be<u32>>(self, 0x2b0u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2acu) = 0.0f;
    fieldAt<be<u32>>(self, 0x2b4u) = 0x0u;
    return self;
}

void* ctor_ForestGiantRoam_02624128(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x90u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0251d984u, self, arg);
    fieldAt<u8>(self, 0x8cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100f9c28u);
#endif
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
    return self;
}

void* ctor_ForestGiantStoneShootBattle_0262799c(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x6cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02902210u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fa1e0u);
#endif
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x68u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x64u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_Fork2AIUpperLowerBody_026282f4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0315a034u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fa390u);
#endif
    return self;
}

void* ctor_ForkBeastGanonRoot_02628a3c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0315a034u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fa660u);
#endif
    return self;
}

void* ctor_FreezeInWaterSelect_02628f84(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026d82d0u, self, arg);
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fa9b4u);
#endif
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<be<f32>>(self, 0x40u) = -1.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    return self;
}

void* ctor_GameDataFlagSelector_0262be80(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fb370u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_GanonApproachOnWallRoot_0262f880(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fb954u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x3u;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    fieldAt<be<f32>>(self, 0x50u) = 0.0f;
    fieldAt<be<f32>>(self, 0x4cu) = 0.0f;
    return self;
}

void* ctor_GanonBattleOnFloorRoot_026314ec(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fbbb8u);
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

void* ctor_GanonBattleOnWallRoot_02632a60(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fbe50u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    return self;
}

void* ctor_GanonBattleRoot_026345d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fc064u);
#endif
    return self;
}

void* ctor_GanonBeamOnFloor_0263572c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x1ecu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02722d70u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fc290u);
#endif
    fieldAt<be<u32>>(self, 0x190u) = 0x0u;
    fieldAt<be<u32>>(self, 0x194u) = 0x0u;
    fieldAt<be<u32>>(self, 0x198u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x19cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x1a0u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x1a4u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x1a8u) = gptr<const void>::from_raw(0x10263910u);
#endif
    botw::abi::call<void>(0x03793f2cu, (reinterpret_cast<u8*>(self) + 0x1d0u));
    botw::abi::call<void>(0x03793f2cu, (reinterpret_cast<u8*>(self) + 0x1dcu));
    fieldAt<u8>(self, 0x1e9u) = 0x0u;
    fieldAt<u8>(self, 0x1e8u) = 0x0u;
    return self;
}

void* ctor_GanonBeamOnWall_026364c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x190u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02722d70u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fc420u);
#endif
    return self;
}

void* ctor_GanonBeastMoveSelect_02636b58(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fc7ecu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_GanonBeastWait_0263aed8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x25u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fd438u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_GanonNormalRoot_02643ba4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x70u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fe644u);
#endif
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x20u), 0x4u, 0x8u,
                          0x378c550u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x40u), 0x4u, 0xcu,
                          0x2644768u);
    return self;
}

void* ctor_GanonReaction_02644950(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025a0360u, self, arg);
    fieldAt<u8>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100fe87cu);
#endif
    return self;
}

void* ctor_GanonStateChangeRoot_02646254(void* self,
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
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100feee0u);
#endif
    return self;
}

void* ctor_GanonThrowActorRoot_02647370(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x100ff268u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x3cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x44u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x48u) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<u8>(self, 0x54u) = 0x0u;
    return self;
}

void* ctor_GetItemNormal_026512cc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101004ecu);
#endif
    return self;
}

void* ctor_GiantEarthReleaseAttack_02652aec(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0258c97cu, self, arg);
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10100a68u);
#endif
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    return self;
}

void* ctor_GiantNavMoveWithFirstAction_02656820(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026546dcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10101238u);
#endif
    return self;
}

void* ctor_GiantSleepNormal_02657214(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028e7ec0u, self, arg);
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1010162cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x44u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    return self;
}

void* ctor_GiantSleepReaction_02658280(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101017c0u);
#endif
    return self;
}

void* ctor_GiantStoneShootAngrySelect_02658768(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10101964u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_GolemFindPlayer_0265a698(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02652f6cu, self, arg);
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101021d0u);
#endif
    return self;
}

BOTW_EXPORT(0x022ee488, &ctor_LynelRodeo_022ee488);
BOTW_EXPORT(0x024bdb84, &ctor_AddCarried_024bdb84);
BOTW_EXPORT(0x024c0114, &ctor_AddNodeNodeCarried_024c0114);
BOTW_EXPORT(0x024c0690, &ctor_AddNoiseToTargetPos_024c0690);
BOTW_EXPORT(0x024c307c, &ctor_AddViewTargetPos_024c307c);
BOTW_EXPORT(0x024c3be8, &ctor_AirOctaBurnReaction_024c3be8);
BOTW_EXPORT(0x024c4a4c, &ctor_AirOctaFlyUp_024c4a4c);
BOTW_EXPORT(0x024ca1a4, &ctor_AirOctaWait_024ca1a4);
BOTW_EXPORT(0x024cb008, &ctor_AlertCreationNestOnTree_024cb008);
BOTW_EXPORT(0x024cbfb8, &ctor_AnchorRangeSelectTwoAction_024cbfb8);
BOTW_EXPORT(0x024cde3c, &ctor_AnimalAttackOtherTarget_024cde3c);
BOTW_EXPORT(0x024d1210, &ctor_AnimalEscapeAfterDamage_024d1210);
BOTW_EXPORT(0x024d4cfc, &ctor_AnimalLineOfSightSelector_024d4cfc);
BOTW_EXPORT(0x024d5fd0, &ctor_AnimalPreAttack_024d5fd0);
BOTW_EXPORT(0x024d7244, &ctor_AnimalRangeKeepMove_024d7244);
BOTW_EXPORT(0x024da2d8, &ctor_AnimalRndMove_024da2d8);
BOTW_EXPORT(0x024db3ec, &ctor_AnimalRoam_024db3ec);
BOTW_EXPORT(0x024dcb4c, &ctor_AnimalRoamCheckWater_024dcb4c);
BOTW_EXPORT(0x024dd77c, &ctor_AnimalRushAttack_024dd77c);
BOTW_EXPORT(0x024e1d18, &ctor_AppearFromTargetFrontAfterChase_024e1d18);
BOTW_EXPORT(0x024e2a90, &ctor_AppearFromTargetFrontGround_024e2a90);
BOTW_EXPORT(0x024e2cf0, &ctor_AppearNearTargetOutOfScrnGnd_024e2cf0);
BOTW_EXPORT(0x024e5a8c, &ctor_ArrowStickAndPick_024e5a8c);
BOTW_EXPORT(0x024e69f0, &ctor_AssassinBattle_024e69f0);
BOTW_EXPORT(0x024e8664, &ctor_AssassinBattleMove_024e8664);
BOTW_EXPORT(0x024e91d8, &ctor_AssassinBattleRange_024e91d8);
BOTW_EXPORT(0x024ea970, &ctor_AssassinBossBattle_024ea970);
BOTW_EXPORT(0x024ec410, &ctor_AssassinBossEscapeFromTarget_024ec410);
BOTW_EXPORT(0x024ed918, &ctor_AssassinBossFirstBattle_024ed918);
BOTW_EXPORT(0x024eed00, &ctor_AssassinBossFirstBattleMove_024eed00);
BOTW_EXPORT(0x024f01e0, &ctor_AssassinBossFirstRangeKeepMove_024f01e0);
BOTW_EXPORT(0x024f0ea4, &ctor_AssassinBossFirstRoot_024f0ea4);
BOTW_EXPORT(0x024f2450, &ctor_AssassinBossLastAttack_024f2450);
BOTW_EXPORT(0x024f8af0, &ctor_AssassinFieldShooterBattle_024f8af0);
BOTW_EXPORT(0x024f92ec, &ctor_AssassinMiddleAzitoDlcRoot_024f92ec);
BOTW_EXPORT(0x024ff414, &ctor_AssassinMiddleDlcGrabAdapter_024ff414);
BOTW_EXPORT(0x025001e0, &ctor_AssassinMiddleMagicAfter_025001e0);
BOTW_EXPORT(0x02501d20, &ctor_AssassinShooterBattle_02501d20);
BOTW_EXPORT(0x02505bc0, &ctor_AttackGraveChase_02505bc0);
BOTW_EXPORT(0x02507a70, &ctor_AwnSeal_02507a70);
BOTW_EXPORT(0x02508158, &ctor_BackAttackEnemyBattle_02508158);
BOTW_EXPORT(0x0250941c, &ctor_BackStepAndAttack_0250941c);
BOTW_EXPORT(0x0250c1f0, &ctor_BarrelBomb_0250c1f0);
BOTW_EXPORT(0x0250c71c, &ctor_BeamExplode_0250c71c);
BOTW_EXPORT(0x0250f174, &ctor_BeeSwarmReaction_0250f174);
BOTW_EXPORT(0x025139fc, &ctor_BirdDead_025139fc);
BOTW_EXPORT(0x02513eac, &ctor_BirdEscape_02513eac);
BOTW_EXPORT(0x02516f74, &ctor_BokoblinArrowAttack_02516f74);
BOTW_EXPORT(0x0251b9c0, &ctor_BokoblinNoise_0251b9c0);
BOTW_EXPORT(0x0251c70c, &ctor_BokoblinRestraint_0251c70c);
BOTW_EXPORT(0x02523ee8, &ctor_BowEquiped_02523ee8);
BOTW_EXPORT(0x02525b28, &ctor_BowlPin_02525b28);
BOTW_EXPORT(0x0252bd7c, &ctor_BoxWaterRoot_0252bd7c);
BOTW_EXPORT(0x0252deac, &ctor_BreathAttackEnemyBattle_0252deac);
BOTW_EXPORT(0x0252f8a4, &ctor_BreathEnemyRangeKeepMove_0252f8a4);
BOTW_EXPORT(0x02532eec, &ctor_CapturedActorReaction_02532eec);
BOTW_EXPORT(0x02537acc, &ctor_CastleLynelBattle_02537acc);
BOTW_EXPORT(0x02537ed0, &ctor_ChangeWeatherTagRoot_02537ed0);
BOTW_EXPORT(0x0253ba38, &ctor_ChemicalEnemyFindPlayer_0253ba38);
BOTW_EXPORT(0x0253c4a0, &ctor_ChemicalEnemyRoot_0253c4a0);
BOTW_EXPORT(0x0253d228, &ctor_ChemicalGiantArmorRoot_0253d228);
BOTW_EXPORT(0x0253d8a8, &ctor_ChemicalStayObjectRoot_0253d8a8);
BOTW_EXPORT(0x0253dd60, &ctor_ChemicalWeaponRoot_0253dd60);
BOTW_EXPORT(0x02541870, &ctor_ChmVolRateCheck_02541870);
BOTW_EXPORT(0x0254246c, &ctor_ChmVolRateCheckBlankOk_0254246c);
BOTW_EXPORT(0x025439c8, &ctor_ChuchuNavMoveTarget_025439c8);
BOTW_EXPORT(0x02544aa4, &ctor_ChuchuRoot_02544aa4);
BOTW_EXPORT(0x02548bc4, &ctor_CircleMoveFlying_02548bc4);
BOTW_EXPORT(0x02548ff8, &ctor_CircleMoveInWater_02548ff8);
BOTW_EXPORT(0x02549678, &ctor_CircleMovePos_02549678);
BOTW_EXPORT(0x02549c4c, &ctor_CircleMoveTarget_02549c4c);
BOTW_EXPORT(0x0254a994, &ctor_CliffCheckTargetDirSelect_0254a994);
BOTW_EXPORT(0x0254b42c, &ctor_CliffCheckToTargetPosDirSelect_0254b42c);
BOTW_EXPORT(0x0254ea34, &ctor_CloseSmallAttack_0254ea34);
BOTW_EXPORT(0x0254ee68, &ctor_ClusterRenderCheckTag_0254ee68);
BOTW_EXPORT(0x0254f8dc, &ctor_CollaborationShootingStarRoot_0254f8dc);
BOTW_EXPORT(0x02551d24, &ctor_ConditionMoveActionSelect_02551d24);
BOTW_EXPORT(0x02559dac, &ctor_CreateCarryActor_02559dac);
BOTW_EXPORT(0x0255b894, &ctor_DashAndAttack_0255b894);
BOTW_EXPORT(0x0255ce10, &ctor_DeadlyBlowWeaponRoot_0255ce10);
BOTW_EXPORT(0x0255fa8c, &ctor_DgnObj_DLC_CogWheel2_0255fa8c);
BOTW_EXPORT(0x025614fc, &ctor_DgnObj_DLC_CW_WithEntityBody00_025614fc);
BOTW_EXPORT(0x0256304c, &ctor_DgnObj_DLC_SliderBlock_0256304c);
BOTW_EXPORT(0x02566678, &ctor_DoChangeOneTime_02566678);
BOTW_EXPORT(0x0256a46c, &ctor_DominoRoot_0256a46c);
BOTW_EXPORT(0x0256d86c, &ctor_DragonElecRoot_0256d86c);
BOTW_EXPORT(0x0256de44, &ctor_DragonFireRoot_0256de44);
BOTW_EXPORT(0x02582354, &ctor_DuckRoot_02582354);
BOTW_EXPORT(0x025829cc, &ctor_DungeonCannonBallAutoDelete_025829cc);
BOTW_EXPORT(0x025834f8, &ctor_DungeonMoveTag_025834f8);
BOTW_EXPORT(0x02583bfc, &ctor_DungeonMoveTagCont_02583bfc);
BOTW_EXPORT(0x0258449c, &ctor_DungeonRemainsFire_0258449c);
BOTW_EXPORT(0x0258770c, &ctor_DungeonRotateTag4ElecApp_0258770c);
BOTW_EXPORT(0x025880fc, &ctor_DungeonRotateTag4FireApp_025880fc);
BOTW_EXPORT(0x02588840, &ctor_DungeonRotateTag4WaterApp_02588840);
BOTW_EXPORT(0x02589258, &ctor_DungeonRotateTag4WindApp_02589258);
BOTW_EXPORT(0x0258a4a0, &ctor_DungeonRotateTagInOrder_0258a4a0);
BOTW_EXPORT(0x0258a938, &ctor_DungeonRotateTagShuttle_0258a938);
BOTW_EXPORT(0x0258aeac, &ctor_DungeonRotateTagWaterChemical_0258aeac);
BOTW_EXPORT(0x0258bcec, &ctor_DynTargetStoneShootEnemyBattle_0258bcec);
BOTW_EXPORT(0x0258c388, &ctor_DynTgBreathAttackEnemyBattle_0258c388);
BOTW_EXPORT(0x0258c97c, &ctor_EarthReleaseAttack_0258c97c);
BOTW_EXPORT(0x0258d6ec, &ctor_ElectricBall_0258d6ec);
BOTW_EXPORT(0x0258f668, &ctor_EnemyAttackAndAway_0258f668);
BOTW_EXPORT(0x02596418, &ctor_EnemyBattle_02596418);
BOTW_EXPORT(0x025981a0, &ctor_EnemyBattleWithAreaCheck_025981a0);
BOTW_EXPORT(0x02598d8c, &ctor_EnemyChaseShield_02598d8c);
BOTW_EXPORT(0x0259b4d0, &ctor_EnemyChaseTargetAndAction_0259b4d0);
BOTW_EXPORT(0x0259d148, &ctor_EnemyChemicalSelect_0259d148);
BOTW_EXPORT(0x0259ded4, &ctor_EnemyConfuse_0259ded4);
BOTW_EXPORT(0x0259e49c, &ctor_EnemyCutRope_0259e49c);
BOTW_EXPORT(0x025a0360, &ctor_EnemyDefaultReaction_025a0360);
BOTW_EXPORT(0x025ab708, &ctor_EnemyFindShootable_025ab708);
BOTW_EXPORT(0x025ad938, &ctor_EnemyFortressMgrTag_025ad938);
BOTW_EXPORT(0x025ae1c0, &ctor_EnemyFortressWait_025ae1c0);
BOTW_EXPORT(0x025b32e4, &ctor_EnemyFortressWatchKeepingWait_025b32e4);
BOTW_EXPORT(0x025b50bc, &ctor_EnemyHideGrass_025b50bc);
BOTW_EXPORT(0x025b5654, &ctor_EnemyHideShootingBattle_025b5654);
BOTW_EXPORT(0x025b620c, &ctor_EnemyHorseRide_025b620c);
BOTW_EXPORT(0x025b8b90, &ctor_EnemyLiftShootItem_025b8b90);
BOTW_EXPORT(0x025ba5dc, &ctor_EnemyLost_025ba5dc);
BOTW_EXPORT(0x025bb4d4, &ctor_EnemyMimicrySelect_025bb4d4);
BOTW_EXPORT(0x025cdce4, &ctor_EnemyNoticeFearfulLastAttacker_025cdce4);
BOTW_EXPORT(0x025ce250, &ctor_EnemyNoticeFearfulTarget_025ce250);
BOTW_EXPORT(0x025cf150, &ctor_EnemyNoticeSound_025cf150);
BOTW_EXPORT(0x025d0558, &ctor_EnemyNoticeSoundSensitiveTimer_025d0558);
BOTW_EXPORT(0x025d0ac8, &ctor_EnemyNoticeSoundWithUI_025d0ac8);
BOTW_EXPORT(0x025d3cf4, &ctor_EnemyPursuingArrowBattle_025d3cf4);
BOTW_EXPORT(0x025d461c, &ctor_EnemyPursuingAttackCheck_025d461c);
BOTW_EXPORT(0x025d56f0, &ctor_EnemyPursuingBattle_025d56f0);
BOTW_EXPORT(0x025d64f4, &ctor_EnemyRandomRepeatSideStep_025d64f4);
BOTW_EXPORT(0x025e3068, &ctor_EnemyRoam_025e3068);
BOTW_EXPORT(0x025e461c, &ctor_EnemyRoamSelect_025e461c);
BOTW_EXPORT(0x025f033c, &ctor_EnemySearchShieldItemFindPlayer_025f033c);
BOTW_EXPORT(0x025f1f30, &ctor_EnemyShieldSearchOrBattle_025f1f30);
BOTW_EXPORT(0x025f37b0, &ctor_EnemyShootAttackExplosives_025f37b0);
BOTW_EXPORT(0x025f5870, &ctor_EnemySomeIgniteBattle_025f5870);
BOTW_EXPORT(0x025f7b90, &ctor_EnemyTargetAction_025f7b90);
BOTW_EXPORT(0x025f933c, &ctor_EnemyTargetInAreaSelect_025f933c);
BOTW_EXPORT(0x025fcb54, &ctor_EnemyVacuumBombSelect_025fcb54);
BOTW_EXPORT(0x025fce6c, &ctor_EnemyVacuumChangeItemSelect_025fce6c);
BOTW_EXPORT(0x025fdc08, &ctor_EnemyVacuumWeaponTypeSelect_025fdc08);
BOTW_EXPORT(0x025ffae0, &ctor_EnemyWarnNoticeEndChase_025ffae0);
BOTW_EXPORT(0x02604f6c, &ctor_EquipShieldEnemySearchWeapon_02604f6c);
BOTW_EXPORT(0x02606964, &ctor_EscapeFromTargetFront_02606964);
BOTW_EXPORT(0x02607744, &ctor_EscapeFromTargetFrontRandomDir_02607744);
BOTW_EXPORT(0x02608898, &ctor_EscapeOrWaitSelect_02608898);
BOTW_EXPORT(0x02609da8, &ctor_EventTimeRoot_02609da8);
BOTW_EXPORT(0x0260aa88, &ctor_FirstSelect_0260aa88);
BOTW_EXPORT(0x02614c20, &ctor_FixableLiftable_02614c20);
BOTW_EXPORT(0x02615f10, &ctor_FlyingEnemyBackKeepMove_02615f10);
BOTW_EXPORT(0x02616210, &ctor_FlyingEnemyDiagonallyKeepMove_02616210);
BOTW_EXPORT(0x02618854, &ctor_FlyingEnemyFindPlayer_02618854);
BOTW_EXPORT(0x02618fd0, &ctor_FlyingEnemyFrontKeepMove_02618fd0);
BOTW_EXPORT(0x0261928c, &ctor_FlyingEnemySideKeepMove_0261928c);
BOTW_EXPORT(0x0261db58, &ctor_ForestGiantBattleMove_0261db58);
BOTW_EXPORT(0x0261e09c, &ctor_ForestGiantChanceWait_0261e09c);
BOTW_EXPORT(0x0261f778, &ctor_ForestGiantClosestAttackSelect_0261f778);
BOTW_EXPORT(0x0261ff8c, &ctor_ForestGiantFindPlayer_0261ff8c);
BOTW_EXPORT(0x02620680, &ctor_ForestGiantNormal_02620680);
BOTW_EXPORT(0x02624128, &ctor_ForestGiantRoam_02624128);
BOTW_EXPORT(0x0262799c, &ctor_ForestGiantStoneShootBattle_0262799c);
BOTW_EXPORT(0x026282f4, &ctor_Fork2AIUpperLowerBody_026282f4);
BOTW_EXPORT(0x02628a3c, &ctor_ForkBeastGanonRoot_02628a3c);
BOTW_EXPORT(0x02628f84, &ctor_FreezeInWaterSelect_02628f84);
BOTW_EXPORT(0x0262be80, &ctor_GameDataFlagSelector_0262be80);
BOTW_EXPORT(0x0262f880, &ctor_GanonApproachOnWallRoot_0262f880);
BOTW_EXPORT(0x026314ec, &ctor_GanonBattleOnFloorRoot_026314ec);
BOTW_EXPORT(0x02632a60, &ctor_GanonBattleOnWallRoot_02632a60);
BOTW_EXPORT(0x026345d8, &ctor_GanonBattleRoot_026345d8);
BOTW_EXPORT(0x0263572c, &ctor_GanonBeamOnFloor_0263572c);
BOTW_EXPORT(0x026364c0, &ctor_GanonBeamOnWall_026364c0);
BOTW_EXPORT(0x02636b58, &ctor_GanonBeastMoveSelect_02636b58);
BOTW_EXPORT(0x0263aed8, &ctor_GanonBeastWait_0263aed8);
BOTW_EXPORT(0x02643ba4, &ctor_GanonNormalRoot_02643ba4);
BOTW_EXPORT(0x02644950, &ctor_GanonReaction_02644950);
BOTW_EXPORT(0x02646254, &ctor_GanonStateChangeRoot_02646254);
BOTW_EXPORT(0x02647370, &ctor_GanonThrowActorRoot_02647370);
BOTW_EXPORT(0x026512cc, &ctor_GetItemNormal_026512cc);
BOTW_EXPORT(0x02652aec, &ctor_GiantEarthReleaseAttack_02652aec);
BOTW_EXPORT(0x02656820, &ctor_GiantNavMoveWithFirstAction_02656820);
BOTW_EXPORT(0x02657214, &ctor_GiantSleepNormal_02657214);
BOTW_EXPORT(0x02658280, &ctor_GiantSleepReaction_02658280);
BOTW_EXPORT(0x02658768, &ctor_GiantStoneShootAngrySelect_02658768);
BOTW_EXPORT(0x0265a698, &ctor_GolemFindPlayer_0265a698);

} // namespace uking::ai
