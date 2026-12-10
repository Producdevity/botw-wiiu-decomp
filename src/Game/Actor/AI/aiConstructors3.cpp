// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void* ctor_ReflectableBulletThrown_02854fcc(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02857718u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10146d84u);
#endif
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    return self;
}

void* ctor_ReflectableIgnitedThrown_028573d8(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02857718u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101470b8u);
#endif
    return self;
}

void* ctor_RegistedActorNumTwoSelect_028587bc(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02858374u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101475ccu);
#endif
    return self;
}

void* ctor_RemainElectricCannonRoot_0285aba8(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02714e98u, self, arg);
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101479fcu);
#endif
    return self;
}

void* ctor_RemainsFireRoot_0286178c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02862d5cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10148a6cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    return self;
}

void* ctor_RemainsRoot_02862d5c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10148dd4u);
#endif
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x29u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_RemainsWaterChaseBulletRoot_02868568(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x23u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10149794u);
#endif
    fieldAt<u8>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x21u) = 0x0u;
    fieldAt<u8>(self, 0x22u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x4cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x48u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_RemainsWaterNormal_0286a684(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10149988u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<u8>(self, 0x30u) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x34u), 0x2u, 0x18u,
                          0x286af00u);
    return self;
}

void* ctor_RemainsWindBatteryAttack_0286ca84(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x80u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0267aba8u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014a054u);
#endif
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x20u), 0x5u, 0xcu,
                          0x286dbdcu);
    botw::abi::call<void>(0x039886b4u, (reinterpret_cast<u8*>(self) + 0x5cu));
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    return self;
}

void* ctor_RemainsWindRoot_028708f0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02862d5cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014a4c0u);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x2cu));
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_RepeatByLargeDamage_02872c30(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014aae4u);
#endif
    return self;
}

void* ctor_RestLifeSelect_02872fa0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014ac78u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_RitoHeroSoulGiftRoot_0287538c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x80u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026a7e70u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014b3dcu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x68u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x64u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x70u));
    fieldAt<u8>(self, 0x7cu) = 0x0u;
    return self;
}

void* ctor_RodEnemyFindPlayer_02875e30(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x134u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026f70fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014b6a4u);
#endif
    fieldAt<be<u32>>(self, 0x12cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x11cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x128u) = 0x0u;
    fieldAt<be<u32>>(self, 0x120u) = 0x0u;
    fieldAt<be<u32>>(self, 0x124u) = 0x0u;
    fieldAt<be<f32>>(self, 0x130u) = 0.0f;
    return self;
}

void* ctor_RodRoot_02876f60(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x110u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0327a614u, self, arg);
    fieldAt<be<u32>>(self, 0xa8u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014ba5cu);
#endif
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0xacu), 0x10u);
    fieldAt<be<u32>>(self, 0xb0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xb4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xacu) = 0x0u;
    fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0xffffffffu;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xc4u) = gptr<const void>::from_raw(0x1014b8a0u);
#endif
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0xc8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0xd0u), 0x8u, 0x8u,
                          0x378c550u);
    return self;
}

void* ctor_RopeRoot_02878c20(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014bc84u);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x28u));
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_RuinGuardianRoot_0287916c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014bde8u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_RupeeRabbitNormal_02879608(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x270u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027f04ecu, self, arg);
    fieldAt<be<u32>>(self, 0x260u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014bfd0u);
#endif
    fieldAt<be<f32>>(self, 0x264u) = 0.0f;
    fieldAt<be<f32>>(self, 0x26cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x268u) = 0.0f;
    return self;
}

void* ctor_SandwormBlownOff_0287ec2c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014cb2cu);
#endif
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    return self;
}

void* ctor_SandwormLost_0288368c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025ba5dcu, self, arg);
    fieldAt<u8>(self, 0x38u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014d1acu);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_SeqAnimalAttack_0288d5bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014ef44u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_SeqAtHitAction_0288ebf0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898410u, self, arg);
    fieldAt<u8>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014f09cu);
#endif
    return self;
}

void* ctor_SeqCloseDistTwoAction_0288f09c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898410u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014f29cu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_SeqDynamicTimeredTwoAction_0288f9fc(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02897408u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014f448u);
#endif
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    return self;
}

void* ctor_SeqFirstPointTwo_02890220(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014f600u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_SeqGroundHitAssassinBoss_028911a8(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02890b2cu, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014f904u);
#endif
    return self;
}

void* ctor_SeqHiddenOctarockSearch_028915ec(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x21u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014faa8u);
#endif
    fieldAt<u8>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_SeqNextMessage_028926b4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898410u, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1014ffc0u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x50u) = gptr<const void>::from_raw(0x1014ff38u);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x30u));
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
    fieldAt<u8>(self, 0x4cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x50u) = gptr<const void>::from_raw(0x1014ff68u);
#endif
    fieldAt<u8>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<f32>>(self, 0x54u) = 0.0f;
    return self;
}

void* ctor_SeqPredictOctarockAttack_02893708(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x28u) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101504bcu);
#endif
    return self;
}

void* ctor_SeqPursuit_02894a50(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898410u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10150674u);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<u8>(self, 0x41u) = 0x0u;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    return self;
}

void* ctor_SeqRandomRepeat_0289523c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10150804u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_SeqTimeredAction_02896b84(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10150e10u);
#endif
    return self;
}

void* ctor_SeqTimeredPlusRandomTwoAction_02896f2c(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02897408u, self, arg);
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10150f9cu);
#endif
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    return self;
}

void* ctor_SeqTrgPartsNotice_02897a98(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898410u, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10151364u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x34u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_SeqTwoLineReachableTargetAction_02899184(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898becu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101518a8u);
#endif
    return self;
}

void* ctor_SeqTwoWeakPointOnFirstDo_02899660(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02898410u, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10151ad0u);
#endif
    return self;
}

void* ctor_SetTargetPosForFlyThroughMove_0289b4ac(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101520f0u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_SetTargetPosToPlayer_0289c57c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101522e0u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_ShootingEnemyBattle_0289d338(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x70u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10152554u);
#endif
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<u8>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_ShootingEnemyFindPlayer_0289e664(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xf4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028a67e0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10152930u);
#endif
    fieldAt<be<u32>>(self, 0xc8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xd8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xd0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xd4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xccu) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0xdcu));
    fieldAt<be<f32>>(self, 0xe8u) = 0.0f;
    fieldAt<be<f32>>(self, 0xf0u) = -1.0f;
    fieldAt<be<f32>>(self, 0xecu) = 0.0f;
    return self;
}

void* ctor_SimpleASBridge_028a19f0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101531e4u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x20u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_SimpleEnemyNormal_028a2a70(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2a4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101534f4u);
#endif
    return self;
}

void* ctor_SimpleShootingEnemyFindPlayer_028a67e0(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025918dcu, self, arg);
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101541d0u);
#endif
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
    return self;
}

void* ctor_SiteBossArrowRainAttack_028a99a4(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3a0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028c323cu, self, arg);
    fieldAt<u8>(self, 0x390u) = 0x0u;
    fieldAt<u8>(self, 0x391u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10154768u);
#endif
    fieldAt<be<f32>>(self, 0x394u) = 0.0f;
    fieldAt<be<f32>>(self, 0x39cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x398u) = 0.0f;
    return self;
}

void* ctor_SiteBossAttackRoot_028aa338(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10154ac8u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x24u), 0x2u, 0x8u,
                          0x378c550u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x34u), 0x2u, 0xcu,
                          0x28ab23cu);
    return self;
}

void* ctor_SiteBossBigFlameBall_028ab530(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x170u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028b161cu, self, arg);
    fieldAt<be<u32>>(self, 0x140u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10154cb0u);
#endif
    fieldAt<be<u32>>(self, 0x144u) = 0x0u;
    fieldAt<be<f32>>(self, 0x148u) = 0.0f;
    fieldAt<be<u32>>(self, 0x13cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x138u) = 0x0u;
    return self;
}

void* ctor_SiteBossBowRoot_028af910(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xb8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028c5028u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101555b0u);
#endif
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xa0u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x9cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0xa4u) = 0x0u;
    fieldAt<u8>(self, 0xa8u) = 0x0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0xacu));
    return self;
}

void* ctor_SiteBossFlameBall_028b161c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x138u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0263e0c8u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10155860u);
#endif
    fieldAt<be<u32>>(self, 0x10cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x11cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x120u) = 0x0u;
    fieldAt<be<u32>>(self, 0x118u) = 0x0u;
    fieldAt<be<u32>>(self, 0x114u) = 0x0u;
    fieldAt<be<u32>>(self, 0x110u) = 0x0u;
    fieldAt<u8>(self, 0x135u) = 0x0u;
    fieldAt<be<u32>>(self, 0x128u) = 0x0u;
    fieldAt<be<u32>>(self, 0x124u) = 0x0u;
    fieldAt<be<f32>>(self, 0x12cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x130u) = 0.0f;
    fieldAt<u8>(self, 0x134u) = 0x0u;
    return self;
}

void* ctor_SiteBossGaleArrowRoot_028b2910(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0297c4b0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10155aa8u);
#endif
    return self;
}

void* ctor_SiteBossLswordRoot_028bae90(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028c5028u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10156c28u);
#endif
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xacu) = 0x0u;
    fieldAt<be<u32>>(self, 0xa0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xb4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xa4u) = 0x0u;
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
    fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<be<u32>>(self, 0xa8u) = 0x0u;
    fieldAt<be<u32>>(self, 0xb0u) = 0x0u;
    fieldAt<be<u32>>(self, 0x9cu) = 0x0u;
    fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
    return self;
}

void* ctor_SiteBossLswordTornadoRoot_028bca70(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x64u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10156f9cu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    fieldAt<be<f32>>(self, 0x60u) = 0.0f;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    return self;
}

void* ctor_SiteBossPierceBulletAttack_028be900(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x218u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028cab78u, self, arg);
    fieldAt<u8>(self, 0x214u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015730cu);
#endif
    return self;
}

void* ctor_SiteBossReaction_028bf6a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x6cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025a0360u, self, arg);
    fieldAt<u8>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015777cu);
#endif
    fieldAt<u8>(self, 0x43u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<u8>(self, 0x41u) = 0x0u;
    fieldAt<u8>(self, 0x42u) = 0x0u;
    return self;
}

void* ctor_SiteBossRecognizeRoot_028c1ad8(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0271d498u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10157b84u);
#endif
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<u8>(self, 0x50u) = 0x0u;
    return self;
}

void* ctor_SiteBossReflectArrowRoot_028c323c(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x390u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028cab78u, self, arg);
    fieldAt<be<u32>>(self, 0x214u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10157decu);
#endif
    fieldAt<be<u32>>(self, 0x218u) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x21cu), 0x14u, 0xcu,
                          0x28c49acu);
    fieldAt<be<u32>>(self, 0x384u) = 0x0u;
    fieldAt<be<u32>>(self, 0x388u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x38cu) = 0xffffffffu;
    return self;
}

void* ctor_SiteBossShootArrowRoot_028c71a4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x244u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101589fcu);
#endif
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x74u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x70u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x8cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x94u) = 0.0f;
    fieldAt<be<f32>>(self, 0x90u) = 0.0f;
    fieldAt<u8>(self, 0x9du) = 0x0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    fieldAt<u8>(self, 0x9cu) = 0x0u;
    fieldAt<be<u32>>(self, 0xa0u) = 0x0u;
    fieldAt<u8>(self, 0x9eu) = 0x0u;
    botw::abi::call<void>(0x039886b4u, (reinterpret_cast<u8*>(self) + 0xa4u));
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0xc4u), 0x180u);
    return self;
}

void* ctor_SiteBossSpearAttackRoot_028cf49c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xb0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10159604u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x54u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x58u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x5cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x60u) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    fieldAt<u8>(self, 0x73u) = 0x0u;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<u8>(self, 0x70u) = 0x0u;
    fieldAt<u8>(self, 0x71u) = 0x0u;
    fieldAt<u8>(self, 0x72u) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<u8>(self, 0x74u) = 0x0u;
    botw::abi::call<void>(0x039886b4u, (reinterpret_cast<u8*>(self) + 0x84u));
    fieldAt<be<f32>>(self, 0xa4u) = 0.0f;
    fieldAt<be<f32>>(self, 0xacu) = 0.0f;
    fieldAt<be<f32>>(self, 0xa8u) = 0.0f;
    return self;
}

void* ctor_SiteBossSpearLifeSelector_028d2ca8(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10159878u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_SiteBossSpearRoot_028d3b34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2a4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028c5028u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10159cc8u);
#endif
    fieldAt<be<u32>>(self, 0x94u) = 0x0u;
    fieldAt<be<u32>>(self, 0x98u) = 0x0u;
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    fieldAt<be<u32>>(self, 0x9cu) = 0x0u;
    fieldAt<u8>(self, 0xa0u) = 0x0u;
    botw::abi::call<void>(0x0312496cu, (reinterpret_cast<u8*>(self) + 0xa4u));
    botw::abi::call<void>(0x0312496cu, (reinterpret_cast<u8*>(self) + 0x118u));
    botw::abi::call<void>(0x0312496cu, (reinterpret_cast<u8*>(self) + 0x18cu));
    botw::abi::call<void>(0x0312496cu, (reinterpret_cast<u8*>(self) + 0x200u));
    return self;
}

void* ctor_SiteBossSpearThrow_028d870c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10159fa8u);
#endif
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x30u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x38u));
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    return self;
}

void* ctor_SiteBossSwordRailApproach_028e29d8(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x94u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028da218u, self, arg);
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015af40u);
#endif
    fieldAt<be<u32>>(self, 0x8cu) = 0xffffffffu;
    fieldAt<u8>(self, 0x90u) = 0x0u;
    return self;
}

void* ctor_SiteBossSwordRoot_028e3218(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x90u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028c5028u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015b130u);
#endif
    return self;
}

void* ctor_SiteBossSwordSeqThreeAI_028e3ad8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015b408u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_SiteBossSwordWeapon_028e53b4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xb4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0253dd60u, self, arg);
    fieldAt<u8>(self, 0xb0u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015b570u);
#endif
    return self;
}

void* ctor_SiteBossThrowIceRoot_028e584c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015b83cu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<u8>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x64u) = 0.0f;
    fieldAt<be<f32>>(self, 0x60u) = 0.0f;
    return self;
}

void* ctor_StalGiantEnemyReaction_028f695c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x6cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02621ebcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015de84u);
#endif
    return self;
}

void* ctor_StalHeadLifted_028fb02c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0272d584u, self, arg);
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015e6e8u);
#endif
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_StalHeadPartRoot_028fb9ac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x130u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015e8a8u);
#endif
    return self;
}

void* ctor_StoneOctarockGuardNearTarget_02900eec(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x6cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026d5ad8u, self, arg);
    fieldAt<u8>(self, 0x68u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015f8b0u);
#endif
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    return self;
}

void* ctor_StoneOctarockWait_02901524(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015fb48u);
#endif
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x1015fa10u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x3du) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x38u) = gptr<const void>::from_raw(0x101b1d44u);
#endif
    fieldAt<u8>(self, 0x3cu) = 0x1u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    return self;
}

void* ctor_StoneShootEnemyBattle_02902210(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015fcf0u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x50u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x4cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x54u));
    return self;
}

void* ctor_StoneStickRoot_029028a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1015ff18u);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<u8>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_StunWithDamageReaction_02904ed4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10160688u);
#endif
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_SunazarashiNormal_02907718(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x260u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027f04ecu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10160cacu);
#endif
    return self;
}

void* ctor_SunazarashiReturn_029079bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10160eecu);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_SwarmBattle_0290a6b4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10161758u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_SwarmEscapeDie_0290ba30(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10161938u);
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

void* ctor_SwarmRangeKeepCircleMove_0290c6a8(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10161af4u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x1u;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    return self;
}

void* ctor_SwarmReaction_0290d61c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10161d24u);
#endif
    return self;
}

void* ctor_SwarmRoot_0290e0d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x138u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10161f2cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x134u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x130u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_SwarmStopTimerEscape_0290e898(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0290ba30u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10162170u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x4cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x48u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x50u));
    return self;
}

void* ctor_SwimEnemyFindPlayer_0290f224(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xd8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025918dcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101623bcu);
#endif
    fieldAt<be<u32>>(self, 0xd0u) = 0x0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
    fieldAt<be<u32>>(self, 0xccu) = 0x0u;
    fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
    fieldAt<be<u32>>(self, 0xc8u) = 0x0u;
    fieldAt<be<f32>>(self, 0xd4u) = 0.0f;
    return self;
}

void* ctor_SwimEnemyNormal_02910870(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2a8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025c19fcu, self, arg);
    fieldAt<u8>(self, 0x2a4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101626b0u);
#endif
    return self;
}

void* ctor_SwitchDistance_02912d28(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029128b4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10162d74u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_SwitchHit_02913bdc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029128b4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10163118u);
#endif
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x29u) = 0x0u;
    return self;
}

void* ctor_SwitchLinkTagCheck_02914734(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029128b4u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10163528u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_SwitchRightAndWrong_02914d08(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029128b4u, self, arg);
    fieldAt<u8>(self, 0x2au) = 0x0u;
    fieldAt<u8>(self, 0x2bu) = 0x1u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x29u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10163750u);
#endif
    return self;
}

void* ctor_SwitchTimeLag_02915520(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10163928u);
#endif
    return self;
}

void* ctor_SwitchTimeLimited_02915978(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10163aa0u);
#endif
    return self;
}

void* ctor_SwitchTimer_02915dd4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10163c58u);
#endif
    return self;
}

void* ctor_SwitchWheel_02916a8c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10164050u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    return self;
}

void* ctor_SwitchWindHit_029174ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029128b4u, self, arg);
    fieldAt<u8>(self, 0x2au) = 0x0u;
    fieldAt<u8>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10164240u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    fieldAt<u8>(self, 0x29u) = 0x0u;
    return self;
}

void* ctor_TargetAbsolutePos_02917d80(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016451cu);
#endif
    return self;
}

void* ctor_TargetActorDistanceSelect_029180f4(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0291f0f4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101646a0u);
#endif
    return self;
}

void* ctor_TargetAttackAttitudeTgtSelect_0291b478(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0291a900u, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10164f50u);
#endif
    return self;
}

void* ctor_TargetBaitTypeSelect_0291bf8c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101650fcu);
#endif
    return self;
}

void* ctor_TargetBeatGetDrop_0291d048(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0291c55cu, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016546cu);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x24u));
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x30u));
    fieldAt<u8>(self, 0x48u) = 0x0u;
    return self;
}

void* ctor_TargetDirLRInHideSelect_0291e560(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0291eae4u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10165784u);
#endif
    return self;
}

void* ctor_TargetDistanceSelect_0291f0f4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10165ae4u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_TargetDynamicActorPos_0292004c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10165c60u);
#endif
    return self;
}

void* ctor_TargetHomeDir_029214b4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10166214u);
#endif
    return self;
}

void* ctor_TargetHomePos_0292189c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016637cu);
#endif
    return self;
}

void* ctor_TargetHomeRangeSelect_02921ba0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02787bb0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101664f0u);
#endif
    return self;
}

void* ctor_TargetInFanAreaSelect_02922720(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02921fe0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101668bcu);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_TargetKnockBackBasePos_0292417c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10166c38u);
#endif
    return self;
}

void* ctor_TargetLastAttackedPos_0292458c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10166dfcu);
#endif
    return self;
}

void* ctor_TargetLastAttackerPos_02925890(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10167170u);
#endif
    return self;
}

void* ctor_TargetLastDamagedPos_02925f80(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10167324u);
#endif
    return self;
}

void* ctor_TargetLostCheck_02926520(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101674d8u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_TargetPartsPos_02928808(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10167c48u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_TargetPickedItem_02929074(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02550308u, self, arg);
    fieldAt<be<u32>>(self, 0x88u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10167de4u);
#endif
    return self;
}

void* ctor_TargetPlayerPos_02929b8c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10167f64u);
#endif
    return self;
}

void* ctor_TargetPosAnchorOffsetSelf_02929ee0(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101680ecu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_TargetPosAnchorOffsetTarget_0292a5b8(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10168268u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

void* ctor_TargetPosDynParamRotFromCtrPos_0292b754(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0292bdf8u, self, arg);
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10168594u);
#endif
    return self;
}

void* ctor_TargetPosOffsetFromMyPos_0292d570(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027e09ccu, self, arg);
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10168a80u);
#endif
    return self;
}

void* ctor_TargetPosTracking_0292f17c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10168f9cu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    return self;
}

void* ctor_TargetPredictRotSpdTargetPos_0292fff8(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10169114u);
#endif
    return self;
}

void* ctor_TargetRangeSelect_029306b0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02787bb0u, self, arg);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10169294u);
#endif
    return self;
}

void* ctor_TargetTargetPos_029322c4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02919844u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101697fcu);
#endif
    return self;
}

void* ctor_TargetTypeSelector_029326e0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10169a10u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0xffffffffu;
    return self;
}

void* ctor_TerminalEnduranceWarpRoot_029337e4(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10169f68u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10169d14u);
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

void* ctor_TimeredViewWait_029359bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0295f56cu, self, arg);
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016a870u);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_TimidityEnemyDrawback_02935edc(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x48u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016ab00u);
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
    fieldAt<u8>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_TreasureBoxRoot_0293de90(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016bb28u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x42u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<u8>(self, 0x40u) = 0x0u;
    fieldAt<u8>(self, 0x41u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    return self;
}

void* ctor_TreasureSpot_0293f038(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x94u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02550308u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016bcc4u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x8cu) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x88u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    return self;
}

void* ctor_TrolleyGrabbedByMagnet_0293f8d0(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016bff4u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_TrolleyOnRail_029407a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016c1c0u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    return self;
}

void* ctor_TurnForLookingAround_029445b8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016c5e0u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_TwnObjDlcFlightTrainingTarget_02945cb4(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x29u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016c950u);
#endif
    fieldAt<u8>(self, 0x28u) = 0x1u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_UnarmedWeaponEquipableEnemyAct_0294aa18(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5c8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e95d4u, self, arg);
    fieldAt<u8>(self, 0x5c4u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016ce9cu);
#endif
    return self;
}

void* ctor_ViewfrustumCheckTagRoot_0295dab4(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016e064u);
#endif
    fieldAt<u8>(self, 0x28u) = 0x1u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_ViewMove_0295e294(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016e244u);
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

void* ctor_ViewWait_0295f56c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016e454u);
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

void* ctor_ViewWaitEndWhenAimed_02960918(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x7cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x029359bcu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016e62cu);
#endif
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x58u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x54u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    botw::abi::call<void>(0x039886b4u, (reinterpret_cast<u8*>(self) + 0x5cu));
    return self;
}

void* ctor_ViewWaitRiskAvoid_02960f68(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0295f56cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016e890u);
#endif
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<f32>>(self, 0x4cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x54u) = 0.0f;
    fieldAt<be<f32>>(self, 0x50u) = 0.0f;
    return self;
}

void* ctor_ViewWaitWithInstDynActor_02963064(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0295f56cu, self, arg);
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016ebf8u);
#endif
    return self;
}

void* ctor_WaitForCloseOrWaterSide_02964f08(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02965340u, self, arg);
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016f1a4u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_WaitForTargetClose_02965340(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016f364u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_WaitNearTarget_029661f0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016f5b4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_WaitNearTargetAwarenessRange_02967178(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x44u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016f868u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    return self;
}

void* ctor_WarpActivateTerminal_02968ff4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016fcc4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x58u) = gptr<const void>::from_raw(0x1016fb7cu);
#endif
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(self) + 0x38u));
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x44u) = 0xffffffffu;
    fieldAt<u8>(self, 0x54u) = 0x0u;
    fieldAt<u8>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x1800029u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x58u) = gptr<const void>::from_raw(0x101ad020u);
#endif
    fieldAt<u8>(self, 0x64u) = 0x0u;
    return self;
}

void* ctor_WarpSafeTagRoot_02969d94(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1016feacu);
#endif
    botw::abi::call<void>(0x03793f2cu, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0x2cu), 0x10u);
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<u8>(self, 0x3eu) = 0x0u;
    fieldAt<u8>(self, 0x3cu) = 0x0u;
    fieldAt<u8>(self, 0x3du) = 0x0u;
    fieldAt<be<f32>>(self, 0x20u) = 0.0f;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    return self;
}

void* ctor_WarpTagRoot_0296a768(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10170024u);
#endif
    botw::abi::call<void>(0x03793f2cu, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x04211384u, (reinterpret_cast<u8*>(self) + 0x2cu), 0x10u);
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<u8>(self, 0x4du) = 0x0u;
    fieldAt<u8>(self, 0x4cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 999999.875f;
    fieldAt<be<f32>>(self, 0x20u) = 0.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    return self;
}

void* ctor_WaterSurface_0296b948(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x60u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0296c9d0u, self, arg);
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10170444u);
#endif
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    return self;
}

void* ctor_WaterSurface4RemainsLava_0296c4f4(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0296b948u, self, arg);
    fieldAt<u8>(self, 0x64u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101705c4u);
#endif
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_WeatherReactionCheck_02974174(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10171f9cu);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x34u) = 0x0u;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    return self;
}

void* ctor_WillBallFollowAttackWithDynAng_02976924(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02975574u, self, arg);
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10172668u);
#endif
    return self;
}

void* ctor_WindBoxPlace_0297b478(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10172e68u);
#endif
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    botw::abi::call<void>(0x0366fde4u, (reinterpret_cast<u8*>(self) + 0x30u));
    return self;
}

void* ctor_WithoutWeaponArrow_0297c4b0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0xc0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10173590u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x64u) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x68u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x6cu) = gptr<const void>::from_raw(0x10263a00u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x70u) = gptr<const void>::from_raw(0x10263910u);
#endif
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    fieldAt<be<f32>>(self, 0x88u) = 0.0f;
    fieldAt<be<f32>>(self, 0x90u) = 0.0f;
    fieldAt<be<f32>>(self, 0x8cu) = 0.0f;
    fieldAt<u8>(self, 0x96u) = 0x0u;
    fieldAt<u8>(self, 0x95u) = 0x0u;
    fieldAt<u8>(self, 0x94u) = 0x1u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x1u;
    return self;
}

void* ctor_WizzrobeBlownOff_0297e570(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10173928u);
#endif
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x29u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_WizzrobeCircleMove_0297f784(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x5cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02549c4cu, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10173b00u);
#endif
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<u8>(self, 0x4cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x50u) = 0.0f;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    fieldAt<be<f32>>(self, 0x54u) = 0.0f;
    return self;
}

void* ctor_WizzrobeCombat_029804d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x31cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10173eb8u);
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
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    botw::abi::call<void>(0x0378c550u, (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x5cu), 0x2u, 0x158u,
                          0x298389cu);
    fieldAt<be<u32>>(self, 0x314u) = 0x0u;
    fieldAt<u8>(self, 0x319u) = 0x1u;
    fieldAt<be<u32>>(self, 0x30cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x310u) = 0x0u;
    fieldAt<u8>(self, 0x318u) = 0x0u;
    return self;
}

void* ctor_WizzrobeRoam_02986c94(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1017463cu);
#endif
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x1u;
    return self;
}

void* ctor_WolfLinkBattleRoot_0298c58c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x40u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10175160u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<u8>(self, 0x3cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x30u) = -1.0f;
    fieldAt<u8>(self, 0x3du) = 0x0u;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    return self;
}

void* ctor_WolfLinkFollowWait_02992b14(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101759e8u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_WolfLinkLeadToTarget_02993e20(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x68u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02729994u, self, arg);
    fieldAt<u8>(self, 0x64u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10175e0cu);
#endif
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    return self;
}

void* ctor_WolfLinkReaction_0299a86c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101765b4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return self;
}

void* ctor_WolfLinkRushAttack_0299d28c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10176b2cu);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    return self;
}

void* ctor_WolfLinkSeqAttack_0299e450(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10176e04u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<u8>(self, 0x39u) = 0x0u;
    return self;
}

void* ctor_WolfLinkShiekSensorRoot_0299fcbc(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x28u) = -1.0f;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10176fc4u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_ZoraHeroRelicBattleNormal_029a7a94(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10177db0u);
#endif
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(self) + 0x20u), 0x5u, 0x10u,
                          0x29a9c04u);
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    fieldAt<u8>(self, 0x78u) = 0x1u;
    fieldAt<be<u32>>(self, 0x7cu) = 0xffffffffu;
    return self;
}

void* ctor_ZoraHeroRelicBattleRoot_029ab16c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x154u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10178218u);
#endif
    fieldAt<u8>(self, 0x29u) = 0x0u;
    fieldAt<u8>(self, 0x27u) = 0x0u;
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x26u) = 0x0u;
    fieldAt<u8>(self, 0x24u) = 0x0u;
    fieldAt<u8>(self, 0x25u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x2cu) = gptr<const void>::from_raw(0x1017813cu);
#endif
    botw::abi::call<void>(0x02b84ec4u, (reinterpret_cast<u8*>(self) + 0x30u));
    return self;
}

void* ctor_ZoraHeroSoulGiftRoot_029ac18c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x6cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026a7e70u, self, arg);
    fieldAt<u8>(self, 0x64u) = 0x1u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1017837cu);
#endif
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
    return self;
}

void* ctor_CameraBow_02bfaea0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02bfabc0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101bd55cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x101bd694u);
#endif
    return self;
}

void* ctor_CameraEventReturnSavePoint_02bfbfa0(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02bfbc78u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101bdb94u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x101bdcf4u);
#endif
    fieldAt<be<u32>>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    return self;
}

void* ctor_CameraEventTalkAI_02bfd128(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x4cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02bfdc24u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101bddc4u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x101bddb4u);
#endif
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_CameraEventTalkAIRet_02bfe844(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02bfdc24u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101be25cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x101be404u);
#endif
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    return self;
}

void* ctor_CameraGameRoot_02bff3e4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02bfabc0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101be468u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x101be5a0u);
#endif
    return self;
}

void* ctor_CameraRoot_02bffbec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02bfabc0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101beb8cu);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x101becc4u);
#endif
    fieldAt<u8>(self, 0x39u) = 0x25u;
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<u8>(self, 0x38u) = 0x25u;
    botw::abi::call<void>(0x02bffb2cu, (reinterpret_cast<u8*>(self) + 0x3au));
    botw::abi::call<void>(0x02bffb8cu, (reinterpret_cast<u8*>(self) + 0x3bu));
    return self;
}

void* ctor_CameraTool_02c02128(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x88u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02bfabc0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101bed28u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x101bee60u);
#endif
    botw::abi::call<void>(0x02c0324cu, (reinterpret_cast<u8*>(self) + 0x28u));
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
    return self;
}

void* ctor_PlayerGrab_02d05818(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x21u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101df568u);
#endif
    fieldAt<u8>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_PlayerSwim_02d2c388(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101e22a4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x2du) = 0x0u;
    fieldAt<u8>(self, 0x2cu) = 0x0u;
    return self;
}

void* ctor_PlayerZoraRide_02d30a4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x94u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x101e26c8u);
#endif
    botw::abi::call<void>(0x0312534cu, (reinterpret_cast<u8*>(self) + 0x20u));
    fieldAt<u8>(self, 0x91u) = 0x0u;
    fieldAt<u8>(self, 0x90u) = 0x0u;
    return self;
}

void* ctor_Fork2AI_0315942c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0315a034u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10287a2cu);
#endif
    return self;
}

void* ctor_Fork3AI_03159694(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0315a034u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10287b84u);
#endif
    return self;
}

void* ctor_Fork4AI_031598fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0315a034u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10287cdcu);
#endif
    return self;
}

void* ctor_Fork5AI_03159b64(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0315a034u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10287e34u);
#endif
    return self;
}

void* ctor_Fork6AI_03159dcc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x20u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0315a034u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x10287f8cu);
#endif
    return self;
}

void* ctor_BattleBgmRequestFinishTag_03271824(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1029c87cu);
#endif
    return self;
}

void* ctor_SoundTriggerTag_032765cc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x3cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1029d6c8u);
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
    fieldAt<u8>(self, 0x38u) = 0x0u;
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    return self;
}

void* ctor_WeaponEquipedAI_03277568(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x38u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x1029dd70u);
#endif
    fieldAt<u8>(self, 0x21u) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<u8>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return self;
}

void* ctor_HorseRiddenByNPCBase_032c1550(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x28u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<u8>(self, 0x24u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x102a73f8u);
#endif
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    return self;
}

void* ctor_DefWanderAI_032c205c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x102a75f4u);
#endif
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    return self;
}

void* ctor_HorseEscapeRouteRailAI_032d672c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x80u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x102a9de4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    botw::abi::call<void>(0x033a7030u, (reinterpret_cast<u8*>(self) + 0x2cu));
    fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    return self;
}

void* ctor_HorseGoToEatAI_032d7470(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x102a9fc0u);
#endif
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    return self;
}

void* ctor_WildHorseDefWanderAI_032dde2c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x102aaea4u);
#endif
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<u8>(self, 0x32u) = 0x0u;
    fieldAt<u8>(self, 0x31u) = 0xffu;
    fieldAt<u8>(self, 0x30u) = 0xffu;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    return self;
}

void* ctor_NPCTerrorAI_033292c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x54u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x102b16b8u);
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
    fieldAt<be<f32>>(self, 0x4cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    return self;
}

void* ctor_SpotBgmTrigger_0350f9e0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = botw::abi::call<void*>(0x0308e578u, 0x2cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0xcu) = gptr<const void>::from_raw(0x102d4410u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x28u) = gptr<const void>::from_raw(0x10263910u);
#endif
#if BOTW_GUEST_LAYOUT
    fieldAt<gptr<const void>>(self, 0x24u) = gptr<const void>::from_raw(0x10263a00u);
#endif
    return self;
}

BOTW_EXPORT(0x02854fcc, &ctor_ReflectableBulletThrown_02854fcc);
BOTW_EXPORT(0x028573d8, &ctor_ReflectableIgnitedThrown_028573d8);
BOTW_EXPORT(0x028587bc, &ctor_RegistedActorNumTwoSelect_028587bc);
BOTW_EXPORT(0x0285aba8, &ctor_RemainElectricCannonRoot_0285aba8);
BOTW_EXPORT(0x0286178c, &ctor_RemainsFireRoot_0286178c);
BOTW_EXPORT(0x02862d5c, &ctor_RemainsRoot_02862d5c);
BOTW_EXPORT(0x02868568, &ctor_RemainsWaterChaseBulletRoot_02868568);
BOTW_EXPORT(0x0286a684, &ctor_RemainsWaterNormal_0286a684);
BOTW_EXPORT(0x0286ca84, &ctor_RemainsWindBatteryAttack_0286ca84);
BOTW_EXPORT(0x028708f0, &ctor_RemainsWindRoot_028708f0);
BOTW_EXPORT(0x02872c30, &ctor_RepeatByLargeDamage_02872c30);
BOTW_EXPORT(0x02872fa0, &ctor_RestLifeSelect_02872fa0);
BOTW_EXPORT(0x0287538c, &ctor_RitoHeroSoulGiftRoot_0287538c);
BOTW_EXPORT(0x02875e30, &ctor_RodEnemyFindPlayer_02875e30);
BOTW_EXPORT(0x02876f60, &ctor_RodRoot_02876f60);
BOTW_EXPORT(0x02878c20, &ctor_RopeRoot_02878c20);
BOTW_EXPORT(0x0287916c, &ctor_RuinGuardianRoot_0287916c);
BOTW_EXPORT(0x02879608, &ctor_RupeeRabbitNormal_02879608);
BOTW_EXPORT(0x0287ec2c, &ctor_SandwormBlownOff_0287ec2c);
BOTW_EXPORT(0x0288368c, &ctor_SandwormLost_0288368c);
BOTW_EXPORT(0x0288d5bc, &ctor_SeqAnimalAttack_0288d5bc);
BOTW_EXPORT(0x0288ebf0, &ctor_SeqAtHitAction_0288ebf0);
BOTW_EXPORT(0x0288f09c, &ctor_SeqCloseDistTwoAction_0288f09c);
BOTW_EXPORT(0x0288f9fc, &ctor_SeqDynamicTimeredTwoAction_0288f9fc);
BOTW_EXPORT(0x02890220, &ctor_SeqFirstPointTwo_02890220);
BOTW_EXPORT(0x028911a8, &ctor_SeqGroundHitAssassinBoss_028911a8);
BOTW_EXPORT(0x028915ec, &ctor_SeqHiddenOctarockSearch_028915ec);
BOTW_EXPORT(0x028926b4, &ctor_SeqNextMessage_028926b4);
BOTW_EXPORT(0x02893708, &ctor_SeqPredictOctarockAttack_02893708);
BOTW_EXPORT(0x02894a50, &ctor_SeqPursuit_02894a50);
BOTW_EXPORT(0x0289523c, &ctor_SeqRandomRepeat_0289523c);
BOTW_EXPORT(0x02896b84, &ctor_SeqTimeredAction_02896b84);
BOTW_EXPORT(0x02896f2c, &ctor_SeqTimeredPlusRandomTwoAction_02896f2c);
BOTW_EXPORT(0x02897a98, &ctor_SeqTrgPartsNotice_02897a98);
BOTW_EXPORT(0x02899184, &ctor_SeqTwoLineReachableTargetAction_02899184);
BOTW_EXPORT(0x02899660, &ctor_SeqTwoWeakPointOnFirstDo_02899660);
BOTW_EXPORT(0x0289b4ac, &ctor_SetTargetPosForFlyThroughMove_0289b4ac);
BOTW_EXPORT(0x0289c57c, &ctor_SetTargetPosToPlayer_0289c57c);
BOTW_EXPORT(0x0289d338, &ctor_ShootingEnemyBattle_0289d338);
BOTW_EXPORT(0x0289e664, &ctor_ShootingEnemyFindPlayer_0289e664);
BOTW_EXPORT(0x028a19f0, &ctor_SimpleASBridge_028a19f0);
BOTW_EXPORT(0x028a2a70, &ctor_SimpleEnemyNormal_028a2a70);
BOTW_EXPORT(0x028a67e0, &ctor_SimpleShootingEnemyFindPlayer_028a67e0);
BOTW_EXPORT(0x028a99a4, &ctor_SiteBossArrowRainAttack_028a99a4);
BOTW_EXPORT(0x028aa338, &ctor_SiteBossAttackRoot_028aa338);
BOTW_EXPORT(0x028ab530, &ctor_SiteBossBigFlameBall_028ab530);
BOTW_EXPORT(0x028af910, &ctor_SiteBossBowRoot_028af910);
BOTW_EXPORT(0x028b161c, &ctor_SiteBossFlameBall_028b161c);
BOTW_EXPORT(0x028b2910, &ctor_SiteBossGaleArrowRoot_028b2910);
BOTW_EXPORT(0x028bae90, &ctor_SiteBossLswordRoot_028bae90);
BOTW_EXPORT(0x028bca70, &ctor_SiteBossLswordTornadoRoot_028bca70);
BOTW_EXPORT(0x028be900, &ctor_SiteBossPierceBulletAttack_028be900);
BOTW_EXPORT(0x028bf6a8, &ctor_SiteBossReaction_028bf6a8);
BOTW_EXPORT(0x028c1ad8, &ctor_SiteBossRecognizeRoot_028c1ad8);
BOTW_EXPORT(0x028c323c, &ctor_SiteBossReflectArrowRoot_028c323c);
BOTW_EXPORT(0x028c71a4, &ctor_SiteBossShootArrowRoot_028c71a4);
BOTW_EXPORT(0x028cf49c, &ctor_SiteBossSpearAttackRoot_028cf49c);
BOTW_EXPORT(0x028d2ca8, &ctor_SiteBossSpearLifeSelector_028d2ca8);
BOTW_EXPORT(0x028d3b34, &ctor_SiteBossSpearRoot_028d3b34);
BOTW_EXPORT(0x028d870c, &ctor_SiteBossSpearThrow_028d870c);
BOTW_EXPORT(0x028e29d8, &ctor_SiteBossSwordRailApproach_028e29d8);
BOTW_EXPORT(0x028e3218, &ctor_SiteBossSwordRoot_028e3218);
BOTW_EXPORT(0x028e3ad8, &ctor_SiteBossSwordSeqThreeAI_028e3ad8);
BOTW_EXPORT(0x028e53b4, &ctor_SiteBossSwordWeapon_028e53b4);
BOTW_EXPORT(0x028e584c, &ctor_SiteBossThrowIceRoot_028e584c);
BOTW_EXPORT(0x028f695c, &ctor_StalGiantEnemyReaction_028f695c);
BOTW_EXPORT(0x028fb02c, &ctor_StalHeadLifted_028fb02c);
BOTW_EXPORT(0x028fb9ac, &ctor_StalHeadPartRoot_028fb9ac);
BOTW_EXPORT(0x02900eec, &ctor_StoneOctarockGuardNearTarget_02900eec);
BOTW_EXPORT(0x02901524, &ctor_StoneOctarockWait_02901524);
BOTW_EXPORT(0x02902210, &ctor_StoneShootEnemyBattle_02902210);
BOTW_EXPORT(0x029028a4, &ctor_StoneStickRoot_029028a4);
BOTW_EXPORT(0x02904ed4, &ctor_StunWithDamageReaction_02904ed4);
BOTW_EXPORT(0x02907718, &ctor_SunazarashiNormal_02907718);
BOTW_EXPORT(0x029079bc, &ctor_SunazarashiReturn_029079bc);
BOTW_EXPORT(0x0290a6b4, &ctor_SwarmBattle_0290a6b4);
BOTW_EXPORT(0x0290ba30, &ctor_SwarmEscapeDie_0290ba30);
BOTW_EXPORT(0x0290c6a8, &ctor_SwarmRangeKeepCircleMove_0290c6a8);
BOTW_EXPORT(0x0290d61c, &ctor_SwarmReaction_0290d61c);
BOTW_EXPORT(0x0290e0d0, &ctor_SwarmRoot_0290e0d0);
BOTW_EXPORT(0x0290e898, &ctor_SwarmStopTimerEscape_0290e898);
BOTW_EXPORT(0x0290f224, &ctor_SwimEnemyFindPlayer_0290f224);
BOTW_EXPORT(0x02910870, &ctor_SwimEnemyNormal_02910870);
BOTW_EXPORT(0x02912d28, &ctor_SwitchDistance_02912d28);
BOTW_EXPORT(0x02913bdc, &ctor_SwitchHit_02913bdc);
BOTW_EXPORT(0x02914734, &ctor_SwitchLinkTagCheck_02914734);
BOTW_EXPORT(0x02914d08, &ctor_SwitchRightAndWrong_02914d08);
BOTW_EXPORT(0x02915520, &ctor_SwitchTimeLag_02915520);
BOTW_EXPORT(0x02915978, &ctor_SwitchTimeLimited_02915978);
BOTW_EXPORT(0x02915dd4, &ctor_SwitchTimer_02915dd4);
BOTW_EXPORT(0x02916a8c, &ctor_SwitchWheel_02916a8c);
BOTW_EXPORT(0x029174ec, &ctor_SwitchWindHit_029174ec);
BOTW_EXPORT(0x02917d80, &ctor_TargetAbsolutePos_02917d80);
BOTW_EXPORT(0x029180f4, &ctor_TargetActorDistanceSelect_029180f4);
BOTW_EXPORT(0x0291b478, &ctor_TargetAttackAttitudeTgtSelect_0291b478);
BOTW_EXPORT(0x0291bf8c, &ctor_TargetBaitTypeSelect_0291bf8c);
BOTW_EXPORT(0x0291d048, &ctor_TargetBeatGetDrop_0291d048);
BOTW_EXPORT(0x0291e560, &ctor_TargetDirLRInHideSelect_0291e560);
BOTW_EXPORT(0x0291f0f4, &ctor_TargetDistanceSelect_0291f0f4);
BOTW_EXPORT(0x0292004c, &ctor_TargetDynamicActorPos_0292004c);
BOTW_EXPORT(0x029214b4, &ctor_TargetHomeDir_029214b4);
BOTW_EXPORT(0x0292189c, &ctor_TargetHomePos_0292189c);
BOTW_EXPORT(0x02921ba0, &ctor_TargetHomeRangeSelect_02921ba0);
BOTW_EXPORT(0x02922720, &ctor_TargetInFanAreaSelect_02922720);
BOTW_EXPORT(0x0292417c, &ctor_TargetKnockBackBasePos_0292417c);
BOTW_EXPORT(0x0292458c, &ctor_TargetLastAttackedPos_0292458c);
BOTW_EXPORT(0x02925890, &ctor_TargetLastAttackerPos_02925890);
BOTW_EXPORT(0x02925f80, &ctor_TargetLastDamagedPos_02925f80);
BOTW_EXPORT(0x02926520, &ctor_TargetLostCheck_02926520);
BOTW_EXPORT(0x02928808, &ctor_TargetPartsPos_02928808);
BOTW_EXPORT(0x02929074, &ctor_TargetPickedItem_02929074);
BOTW_EXPORT(0x02929b8c, &ctor_TargetPlayerPos_02929b8c);
BOTW_EXPORT(0x02929ee0, &ctor_TargetPosAnchorOffsetSelf_02929ee0);
BOTW_EXPORT(0x0292a5b8, &ctor_TargetPosAnchorOffsetTarget_0292a5b8);
BOTW_EXPORT(0x0292b754, &ctor_TargetPosDynParamRotFromCtrPos_0292b754);
BOTW_EXPORT(0x0292d570, &ctor_TargetPosOffsetFromMyPos_0292d570);
BOTW_EXPORT(0x0292f17c, &ctor_TargetPosTracking_0292f17c);
BOTW_EXPORT(0x0292fff8, &ctor_TargetPredictRotSpdTargetPos_0292fff8);
BOTW_EXPORT(0x029306b0, &ctor_TargetRangeSelect_029306b0);
BOTW_EXPORT(0x029322c4, &ctor_TargetTargetPos_029322c4);
BOTW_EXPORT(0x029326e0, &ctor_TargetTypeSelector_029326e0);
BOTW_EXPORT(0x029337e4, &ctor_TerminalEnduranceWarpRoot_029337e4);
BOTW_EXPORT(0x029359bc, &ctor_TimeredViewWait_029359bc);
BOTW_EXPORT(0x02935edc, &ctor_TimidityEnemyDrawback_02935edc);
BOTW_EXPORT(0x0293de90, &ctor_TreasureBoxRoot_0293de90);
BOTW_EXPORT(0x0293f038, &ctor_TreasureSpot_0293f038);
BOTW_EXPORT(0x0293f8d0, &ctor_TrolleyGrabbedByMagnet_0293f8d0);
BOTW_EXPORT(0x029407a4, &ctor_TrolleyOnRail_029407a4);
BOTW_EXPORT(0x029445b8, &ctor_TurnForLookingAround_029445b8);
BOTW_EXPORT(0x02945cb4, &ctor_TwnObjDlcFlightTrainingTarget_02945cb4);
BOTW_EXPORT(0x0294aa18, &ctor_UnarmedWeaponEquipableEnemyAct_0294aa18);
BOTW_EXPORT(0x0295dab4, &ctor_ViewfrustumCheckTagRoot_0295dab4);
BOTW_EXPORT(0x0295e294, &ctor_ViewMove_0295e294);
BOTW_EXPORT(0x0295f56c, &ctor_ViewWait_0295f56c);
BOTW_EXPORT(0x02960918, &ctor_ViewWaitEndWhenAimed_02960918);
BOTW_EXPORT(0x02960f68, &ctor_ViewWaitRiskAvoid_02960f68);
BOTW_EXPORT(0x02963064, &ctor_ViewWaitWithInstDynActor_02963064);
BOTW_EXPORT(0x02964f08, &ctor_WaitForCloseOrWaterSide_02964f08);
BOTW_EXPORT(0x02965340, &ctor_WaitForTargetClose_02965340);
BOTW_EXPORT(0x029661f0, &ctor_WaitNearTarget_029661f0);
BOTW_EXPORT(0x02967178, &ctor_WaitNearTargetAwarenessRange_02967178);
BOTW_EXPORT(0x02968ff4, &ctor_WarpActivateTerminal_02968ff4);
BOTW_EXPORT(0x02969d94, &ctor_WarpSafeTagRoot_02969d94);
BOTW_EXPORT(0x0296a768, &ctor_WarpTagRoot_0296a768);
BOTW_EXPORT(0x0296b948, &ctor_WaterSurface_0296b948);
BOTW_EXPORT(0x0296c4f4, &ctor_WaterSurface4RemainsLava_0296c4f4);
BOTW_EXPORT(0x02974174, &ctor_WeatherReactionCheck_02974174);
BOTW_EXPORT(0x02976924, &ctor_WillBallFollowAttackWithDynAng_02976924);
BOTW_EXPORT(0x0297b478, &ctor_WindBoxPlace_0297b478);
BOTW_EXPORT(0x0297c4b0, &ctor_WithoutWeaponArrow_0297c4b0);
BOTW_EXPORT(0x0297e570, &ctor_WizzrobeBlownOff_0297e570);
BOTW_EXPORT(0x0297f784, &ctor_WizzrobeCircleMove_0297f784);
BOTW_EXPORT(0x029804d8, &ctor_WizzrobeCombat_029804d8);
BOTW_EXPORT(0x02986c94, &ctor_WizzrobeRoam_02986c94);
BOTW_EXPORT(0x0298c58c, &ctor_WolfLinkBattleRoot_0298c58c);
BOTW_EXPORT(0x02992b14, &ctor_WolfLinkFollowWait_02992b14);
BOTW_EXPORT(0x02993e20, &ctor_WolfLinkLeadToTarget_02993e20);
BOTW_EXPORT(0x0299a86c, &ctor_WolfLinkReaction_0299a86c);
BOTW_EXPORT(0x0299d28c, &ctor_WolfLinkRushAttack_0299d28c);
BOTW_EXPORT(0x0299e450, &ctor_WolfLinkSeqAttack_0299e450);
BOTW_EXPORT(0x0299fcbc, &ctor_WolfLinkShiekSensorRoot_0299fcbc);
BOTW_EXPORT(0x029a7a94, &ctor_ZoraHeroRelicBattleNormal_029a7a94);
BOTW_EXPORT(0x029ab16c, &ctor_ZoraHeroRelicBattleRoot_029ab16c);
BOTW_EXPORT(0x029ac18c, &ctor_ZoraHeroSoulGiftRoot_029ac18c);
BOTW_EXPORT(0x02bfaea0, &ctor_CameraBow_02bfaea0);
BOTW_EXPORT(0x02bfbfa0, &ctor_CameraEventReturnSavePoint_02bfbfa0);
BOTW_EXPORT(0x02bfd128, &ctor_CameraEventTalkAI_02bfd128);
BOTW_EXPORT(0x02bfe844, &ctor_CameraEventTalkAIRet_02bfe844);
BOTW_EXPORT(0x02bff3e4, &ctor_CameraGameRoot_02bff3e4);
BOTW_EXPORT(0x02bffbec, &ctor_CameraRoot_02bffbec);
BOTW_EXPORT(0x02c02128, &ctor_CameraTool_02c02128);
BOTW_EXPORT(0x02d05818, &ctor_PlayerGrab_02d05818);
BOTW_EXPORT(0x02d2c388, &ctor_PlayerSwim_02d2c388);
BOTW_EXPORT(0x02d30a4c, &ctor_PlayerZoraRide_02d30a4c);
BOTW_EXPORT(0x0315942c, &ctor_Fork2AI_0315942c);
BOTW_EXPORT(0x03159694, &ctor_Fork3AI_03159694);
BOTW_EXPORT(0x031598fc, &ctor_Fork4AI_031598fc);
BOTW_EXPORT(0x03159b64, &ctor_Fork5AI_03159b64);
BOTW_EXPORT(0x03159dcc, &ctor_Fork6AI_03159dcc);
BOTW_EXPORT(0x03271824, &ctor_BattleBgmRequestFinishTag_03271824);
BOTW_EXPORT(0x032765cc, &ctor_SoundTriggerTag_032765cc);
BOTW_EXPORT(0x03277568, &ctor_WeaponEquipedAI_03277568);
BOTW_EXPORT(0x032c1550, &ctor_HorseRiddenByNPCBase_032c1550);
BOTW_EXPORT(0x032c205c, &ctor_DefWanderAI_032c205c);
BOTW_EXPORT(0x032d672c, &ctor_HorseEscapeRouteRailAI_032d672c);
BOTW_EXPORT(0x032d7470, &ctor_HorseGoToEatAI_032d7470);
BOTW_EXPORT(0x032dde2c, &ctor_WildHorseDefWanderAI_032dde2c);
BOTW_EXPORT(0x033292c8, &ctor_NPCTerrorAI_033292c8);
BOTW_EXPORT(0x0350f9e0, &ctor_SpotBgmTrigger_0350f9e0);

} // namespace uking::ai
