// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void* ctor_SiteBossShootNormalArrow_023d44cc(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a39fcu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x7c), 0x10u);
    return self;
}
BOTW_EXPORT(0x023d44cc, &ctor_SiteBossShootNormalArrow_023d44cc);

void* ctor_SiteBossSpearAttackBase_023d6a20(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x90u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a3d14u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x60));
    return self;
}
BOTW_EXPORT(0x023d6a20, &ctor_SiteBossSpearAttackBase_023d6a20);

void* ctor_SiteBossSpearAttackVertical_023d80e0(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x9cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023d6a20u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a3f4cu);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x90));
    detail::writeField<u32>(self, 0x98, 0x0u);
    return self;
}
BOTW_EXPORT(0x023d80e0, &ctor_SiteBossSpearAttackVertical_023d80e0);

void* ctor_SiteBossSpearChangeWaterLevel_023d8fe0(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a4324u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    return self;
}
BOTW_EXPORT(0x023d8fe0, &ctor_SiteBossSpearChangeWaterLevel_023d8fe0);

void* ctor_SiteBossSwordAfterImageAction_023d9b88(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a4578u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x023d9b88, &ctor_SiteBossSwordAfterImageAction_023d9b88);

void* ctor_SiteBossSwordAfterImageMove_023da164(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a4750u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<u8>(self, 0x43, 0x0u);
    detail::writeField<u8>(self, 0x41, 0x0u);
    detail::writeField<u8>(self, 0x42, 0x0u);
    detail::writeField<u8>(self, 0x40, 0x0u);
    detail::writeField<u8>(self, 0x49, 0x0u);
    detail::writeField<u8>(self, 0x48, 0x0u);
    detail::writeGuestPtr(self, 0x44, 0x100a46a8u);
    return self;
}
BOTW_EXPORT(0x023da164, &ctor_SiteBossSwordAfterImageMove_023da164);

void* ctor_SiteBossSwordAttackBase_023da9d8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a49f0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x50));
    return self;
}
BOTW_EXPORT(0x023da9d8, &ctor_SiteBossSwordAttackBase_023da9d8);

void* ctor_SiteBossSwordChemicalPlus_023dc418(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeField<u8>(self, 0x1a, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a4dc4u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x19, 0x0u);
    return self;
}
BOTW_EXPORT(0x023dc418, &ctor_SiteBossSwordChemicalPlus_023dc418);

void* ctor_SiteBossSwordShieldRepair_023e265c(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a5b80u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x023e265c, &ctor_SiteBossSwordShieldRepair_023e265c);

void* ctor_SiteBossSwordSlowMove_023e2e70(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a5decu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u8>(self, 0x60, 0x0u);
    return self;
}
BOTW_EXPORT(0x023e2e70, &ctor_SiteBossSwordSlowMove_023e2e70);

void* ctor_SiteBossSwordThrowElectricBall_023e47f8(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x128u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023e5f78u, self, arg);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a6048u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0xa4), 0x3u, 0x2cu, 0x23e5568u);
    return self;
}
BOTW_EXPORT(0x023e47f8, &ctor_SiteBossSwordThrowElectricBall_023e47f8);

void* ctor_SiteBossThrowParts_023e5f78(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a65c4u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    return self;
}
BOTW_EXPORT(0x023e5f78, &ctor_SiteBossThrowParts_023e5f78);

void* ctor_SlideMoveViewTarget_023e8250(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022f88ccu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a6944u);
    detail::writeGuestPtr(self, 0x94, 0x10263910u);
    detail::writeGuestPtr(self, 0x90, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023e8250, &ctor_SlideMoveViewTarget_023e8250);

void* ctor_SlippedBackWalk_023e8974(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023e8d38u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a6ad0u);
    detail::writeGuestPtr(self, 0x84, 0x10263910u);
    detail::writeGuestPtr(self, 0x80, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023e8974, &ctor_SlippedBackWalk_023e8974);

void* ctor_SlippedCircleWalk_023ea418(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023e92acu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a6f5cu);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023ea418, &ctor_SlippedCircleWalk_023ea418);

void* ctor_SlippedWalk_023eb940(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x74u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023ea75cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a7298u);
    detail::writeGuestPtr(self, 0x70, 0x10263910u);
    detail::writeGuestPtr(self, 0x6c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023eb940, &ctor_SlippedWalk_023eb940);

void* ctor_SmallDamageBackward_023ec040(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022c40ecu, self, arg);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a75c8u);
    detail::writeGuestPtr(self, 0x94, 0x10263910u);
    detail::writeGuestPtr(self, 0x90, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023ec040, &ctor_SmallDamageBackward_023ec040);

void* ctor_SmallDamageDirectPreTargetBone_023ec8ec(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023ebc84u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a796cu);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    return self;
}
BOTW_EXPORT(0x023ec8ec, &ctor_SmallDamageDirectPreTargetBone_023ec8ec);

void* ctor_SpinFlyAttack_023ed650(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022e5d3cu, self, arg);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a7cb0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0xa0));
    return self;
}
BOTW_EXPORT(0x023ed650, &ctor_SpinFlyAttack_023ed650);

void* ctor_StalEnemyHeadShotReaction_023f3b38(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a8788u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x023f3b38, &ctor_StalEnemyHeadShotReaction_023f3b38);

void* ctor_StalEnemyHideWait_023f48cc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a890cu);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023f48cc, &ctor_StalEnemyHideWait_023f48cc);

void* ctor_StartHeartDemo_023f7e34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a8ea0u);
    return self;
}
BOTW_EXPORT(0x023f7e34, &ctor_StartHeartDemo_023f7e34);

void* ctor_StartLifeUpDemo_023f8324(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a8fe4u);
    return self;
}
BOTW_EXPORT(0x023f8324, &ctor_StartLifeUpDemo_023f8324);

void* ctor_StartShiekSensorGaugeDemo_023f8fec(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a928cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x023f8fec, &ctor_StartShiekSensorGaugeDemo_023f8fec);

void* ctor_Stick_023fb164(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xf8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a9a58u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    botw::abi::call<void>(0x02b048e4u, detail::addOffset(self, 0x24));
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x80));
    detail::writeField<u8>(self, 0xf4, 0x0u);
    detail::writeField<u32>(self, 0xf0, 0x0u);
    detail::writeField<u8>(self, 0xf5, 0x0u);
    return self;
}
BOTW_EXPORT(0x023fb164, &ctor_Stick_023fb164);

void* ctor_StopASIgnite_023fd854(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a9c88u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x023fd854, &ctor_StopASIgnite_023fd854);

void* ctor_StopASPlay_023fe510(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a9e04u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023fe510, &ctor_StopASPlay_023fe510);

void* ctor_StopCliffTongueAttack_023fecf0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023414dcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100aa0f0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    return self;
}
BOTW_EXPORT(0x023fecf0, &ctor_StopCliffTongueAttack_023fecf0);

void* ctor_StopForLimitedTime_02400028(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100aa3ccu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02400028, &ctor_StopForLimitedTime_02400028);

void* ctor_StopJump_02400c80(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100aa57cu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02400c80, &ctor_StopJump_02400c80);

void* ctor_StorePlayerPosAndRotate_024024f0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100aaa1cu);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x024024f0, &ctor_StorePlayerPosAndRotate_024024f0);

void* ctor_Stun_02403580(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100aad44u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x2c));
    botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x38));
    detail::writeField<u32>(self, 0x5c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02403580, &ctor_Stun_02403580);

void* ctor_SubAnmBlownOff_02403e8c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020cd2a4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100aaea8u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x68, 0x10263a00u);
    detail::writeGuestPtr(self, 0x6c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02403e8c, &ctor_SubAnmBlownOff_02403e8c);

void* ctor_SubAnmKnockBackShock_024042e8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022c56bcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ab08cu);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x024042e8, &ctor_SubAnmKnockBackShock_024042e8);

void* ctor_SubAnmSmallDamage_02404788(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023ebc84u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ab260u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x68, 0x10263a00u);
    detail::writeGuestPtr(self, 0x6c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02404788, &ctor_SubAnmSmallDamage_02404788);

void* ctor_SwarmChemicalDamaged_02406290(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x108u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x024070ecu, self, arg);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100ab7c4u);
    detail::writeField<u32>(self, 0xe4, 0x0u);
    detail::writeField<u32>(self, 0xf4, 0xffffffffu);
    detail::writeField<u8>(self, 0xec, 0x0u);
    detail::writeField<u32>(self, 0xf0, 0xffffffffu);
    detail::writeField<u32>(self, 0xf8, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0xfc, 0.0f);
    detail::writeField<f32>(self, 0x104, 0.0f);
    detail::writeField<f32>(self, 0x100, 0.0f);
    return self;
}
BOTW_EXPORT(0x02406290, &ctor_SwarmChemicalDamaged_02406290);

void* ctor_SwarmDamagedBase_0240794c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xe0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100abc14u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x40), 0xau, 0x10u, 0x2408c40u);
    return self;
}
BOTW_EXPORT(0x0240794c, &ctor_SwarmDamagedBase_0240794c);

void* ctor_SwarmFlyAttack_02408ce8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x104u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02409810u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100abe2cu);
    detail::writeField<u32>(self, 0xec, 0x0u);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeField<u32>(self, 0xf0, 0x0u);
    detail::writeField<f32>(self, 0xf4, 0.0f);
    detail::writeField<f32>(self, 0xfc, 0.0f);
    detail::writeField<f32>(self, 0xf8, 0.0f);
    detail::writeField<u8>(self, 0x100, 0x0u);
    return self;
}
BOTW_EXPORT(0x02408ce8, &ctor_SwarmFlyAttack_02408ce8);

void* ctor_SwarmGullMove_0240a608(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xf4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ac37cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x38), 0xau, 0x10u, 0x240c670u);
    detail::writePtr(self, 0xdc, detail::addOffset(self, 0xd8));
    detail::writeField<u32>(self, 0xe0, 0x0u);
    detail::writePtr(self, 0xd8, detail::addOffset(self, 0xd8));
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeField<u32>(self, 0xe4, 0x0u);
    detail::writeField<u32>(self, 0xec, 0x0u);
    detail::writeField<f32>(self, 0xf0, 0.0f);
    return self;
}
BOTW_EXPORT(0x0240a608, &ctor_SwarmGullMove_0240a608);

void* ctor_SwimEnemyAnmBackBlownOff_0240dadc(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0240e8f4u, self, arg);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100ac944u);
    return self;
}
BOTW_EXPORT(0x0240dadc, &ctor_SwimEnemyAnmBackBlownOff_0240dadc);

void* ctor_SwimGetUp_0240f2c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x120u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02254404u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100acfb0u);
    detail::writeField<u32>(self, 0x104, 0x0u);
    detail::writeField<u32>(self, 0x114, 0x0u);
    detail::writeField<u32>(self, 0x10c, 0x0u);
    detail::writeField<u32>(self, 0x110, 0x0u);
    detail::writeField<u32>(self, 0x100, 0x0u);
    detail::writeField<u32>(self, 0x108, 0x0u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x118));
    return self;
}
BOTW_EXPORT(0x0240f2c0, &ctor_SwimGetUp_0240f2c0);

void* ctor_SwimMove_0240f9b0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x024103a8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ad12cu);
    detail::writeGuestPtr(self, 0xa0, 0x10263910u);
    detail::writeGuestPtr(self, 0x9c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0240f9b0, &ctor_SwimMove_0240f9b0);

void* ctor_SwimMoveASHoldEvent_0240fd6c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x024103a8u, self, arg);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100ad2c8u);
    detail::writeGuestPtr(self, 0xa4, 0x10263910u);
    detail::writeGuestPtr(self, 0xa0, 0x10263a00u);
    detail::writeField<f32>(self, 0xa8, -10.0f);
    return self;
}
BOTW_EXPORT(0x0240fd6c, &ctor_SwimMoveASHoldEvent_0240fd6c);

void* ctor_SwimMoveOneTimeAS_02411568(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x024103a8u, self, arg);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100ad610u);
    detail::writeGuestPtr(self, 0xa4, 0x10263910u);
    detail::writeGuestPtr(self, 0xa0, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02411568, &ctor_SwimMoveOneTimeAS_02411568);

void* ctor_SwimNoticeTurn_0241198c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0245c95cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ad7a8u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x4c, -1.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    return self;
}
BOTW_EXPORT(0x0241198c, &ctor_SwimNoticeTurn_0241198c);

void* ctor_SwimSmallDamage_02412ee0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023ebc84u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100adb94u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeGuestPtr(self, 0x6c, 0x10263910u);
    detail::writeGuestPtr(self, 0x68, 0x10263a00u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x70));
    return self;
}
BOTW_EXPORT(0x02412ee0, &ctor_SwimSmallDamage_02412ee0);

void* ctor_SwimTurn_024138e8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02413cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100adda0u);
    detail::writeGuestPtr(self, 0xac, 0x10263910u);
    detail::writeGuestPtr(self, 0xa8, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x024138e8, &ctor_SwimTurn_024138e8);

void* ctor_SwitchWindmill_02418dc0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xc4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100aeaccu);
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x10));
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0x30));
    detail::writeField<u32>(self, 0xb0, 0x0u);
    detail::writeField<u32>(self, 0xac, 0x0u);
    detail::writeField<u32>(self, 0xa8, 0x0u);
    detail::writeField<u32>(self, 0xa4, 0x0u);
    detail::writeGuestPtr(self, 0xb8, 0x10263910u);
    detail::writeGuestPtr(self, 0xb4, 0x10263a00u);
    detail::writeField<f32>(self, 0xc0, 0.0f);
    detail::writeField<f32>(self, 0xbc, 0.0f);
    return self;
}
BOTW_EXPORT(0x02418dc0, &ctor_SwitchWindmill_02418dc0);

void* ctor_SystemHide_02419aa0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100aeefcu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u8>(self, 0x21, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0xffffffffu);
    return self;
}
BOTW_EXPORT(0x02419aa0, &ctor_SystemHide_02419aa0);

void* ctor_TackleMove_0241bc08(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100af6a0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    return self;
}
BOTW_EXPORT(0x0241bc08, &ctor_TackleMove_0241bc08);

void* ctor_TakeoffFromCeilLook_0241d048(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100afb80u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x0241d048, &ctor_TakeoffFromCeilLook_0241d048);

void* ctor_TargetCircleMoveKeepDist_0241f814(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0241e4fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b015cu);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    detail::writeField<f32>(self, 0x64, 0.0f);
    return self;
}
BOTW_EXPORT(0x0241f814, &ctor_TargetCircleMoveKeepDist_0241f814);

void* ctor_TargetCircleSwim_0241fc40(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0241e4fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b031cu);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x70));
    return self;
}
BOTW_EXPORT(0x0241fc40, &ctor_TargetCircleSwim_0241fc40);

void* ctor_Teleport_02420b70(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0242106cu, self, arg);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100b07b0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x54, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02420b70, &ctor_Teleport_02420b70);

void* ctor_TeleportForceApperPosition_02422434(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0242106cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b0ba4u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<f32>(self, 0x68, -1.0f);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<u8>(self, 0x6c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02422434, &ctor_TeleportForceApperPosition_02422434);

void* ctor_Throw_02424aac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b148cu);
    detail::writePtr(self, 0x18, self);
    detail::writeGuestPtr(self, 0x20, 0x100b1410u);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x100b6874u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    return self;
}
BOTW_EXPORT(0x02424aac, &ctor_Throw_02424aac);

void* ctor_Thrown_024252d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b1834u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0x4c, 0x100b1740u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u8>(self, 0x57, 0x0u);
    detail::writeField<u8>(self, 0x55, 0x0u);
    detail::writeField<u32>(self, 0x50, 0xffffffffu);
    detail::writeField<u8>(self, 0x56, 0x0u);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeGuestPtr(self, 0x4c, 0x101b1cccu);
    detail::writeField<u8>(self, 0x54, 0x0u);
    detail::writeField<f32>(self, 0x58, 0.0f);
    return self;
}
BOTW_EXPORT(0x024252d4, &ctor_Thrown_024252d4);

void* ctor_ThrowWeaponByBodyCenter_02429a1c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x024284ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b22b8u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02429a1c, &ctor_ThrowWeaponByBodyCenter_02429a1c);

void* ctor_TimeredASPlay_0242a57c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0244682cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b2634u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0242a57c, &ctor_TimeredASPlay_0242a57c);

void* ctor_TimeredHorseRideViewWait_0242a960(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0229cab4u, self, arg);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x100b27b0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x0242a960, &ctor_TimeredHorseRideViewWait_0242a960);

void* ctor_TimeredNeckSpin_0242ad74(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023099fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b296cu);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x48));
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    return self;
}
BOTW_EXPORT(0x0242ad74, &ctor_TimeredNeckSpin_0242ad74);

void* ctor_TimeredPreJumpAttack_0242b2ec(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02362994u, self, arg);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x100b2af8u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    return self;
}
BOTW_EXPORT(0x0242b2ec, &ctor_TimeredPreJumpAttack_0242b2ec);

void* ctor_TreasureBoxOpenWait_0242f2d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b38fcu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0242f2d0, &ctor_TreasureBoxOpenWait_0242f2d0);

void* ctor_TurnAndChargeAndShoot_02430d14(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020e0c70u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b3facu);
    detail::writeField<u32>(self, 0x74, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x9c));
    detail::writeField<u32>(self, 0xa8, 0x0u);
    return self;
}
BOTW_EXPORT(0x02430d14, &ctor_TurnAndChargeAndShoot_02430d14);

void* ctor_TurnAndLookAtToObjectNow_02431658(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022e75e8u, self, arg);
    detail::writeField<u8>(self, 0x84, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100b41a0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    return self;
}
BOTW_EXPORT(0x02431658, &ctor_TurnAndLookAtToObjectNow_02431658);

void* ctor_TurnAndLookToObject_024356d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022e75e8u, self, arg);
    detail::writeField<u8>(self, 0x85, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100b4808u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u8>(self, 0x84, 0x0u);
    return self;
}
BOTW_EXPORT(0x024356d0, &ctor_TurnAndLookToObject_024356d0);

void* ctor_TurnAndLookToObjNotAnimDriven_02436a20(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xc8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02432724u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b4a2cu);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u8>(self, 0x94, 0x0u);
    detail::writeField<u8>(self, 0x95, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x98));
    return self;
}
BOTW_EXPORT(0x02436a20, &ctor_TurnAndLookToObjNotAnimDriven_02436a20);

void* ctor_TurnIgnite_02439cd0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fd854u, self, arg);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100b4fd4u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x48));
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x78));
    return self;
}
BOTW_EXPORT(0x02439cd0, &ctor_TurnIgnite_02439cd0);

void* ctor_TurnToEmptySpace_0243abd8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xe8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02436a20u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b528cu);
    detail::writeField<u32>(self, 0xd8, 0x0u);
    detail::writeField<u32>(self, 0xc8, 0x0u);
    detail::writeField<u32>(self, 0xd4, 0x0u);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    detail::writeField<u32>(self, 0xd0, 0x0u);
    return self;
}
BOTW_EXPORT(0x0243abd8, &ctor_TurnToEmptySpace_0243abd8);

void* ctor_TurnWithAS_0243baec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02437f54u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b544cu);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0243baec, &ctor_TurnWithAS_0243baec);

void* ctor_UKingEmitEffectLoopAction_0243bf6c(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b5a28u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeGuestPtr(self, 0x48, 0x10263a00u);
    detail::writeGuestPtr(self, 0x4c, 0x10263910u);
    detail::writeGuestPtr(self, 0x50, 0x10263a00u);
    detail::writeGuestPtr(self, 0x54, 0x10263910u);
    detail::writeGuestPtr(self, 0x58, 0x10263a00u);
    detail::writeGuestPtr(self, 0x5c, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    return self;
}
BOTW_EXPORT(0x0243bf6c, &ctor_UKingEmitEffectLoopAction_0243bf6c);

void* ctor_WaitForASTriggerEvent_02447150(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b75a8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02447150, &ctor_WaitForASTriggerEvent_02447150);

void* ctor_WaitForFrame_02448df4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b7850u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02448df4, &ctor_WaitForFrame_02448df4);

void* ctor_WaitForKeyInput_02449528(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100b798cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02449528, &ctor_WaitForKeyInput_02449528);

void* ctor_WaitOnObj_0244a71c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0240135cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b8018u);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeField<u32>(self, 0xa0, 0x0u);
    detail::writeGuestPtr(self, 0xa8, 0x10263910u);
    detail::writeGuestPtr(self, 0xa4, 0x10263a00u);
    detail::writeField<f32>(self, 0xac, 0.0f);
    detail::writeField<f32>(self, 0xb4, 0.0f);
    detail::writeField<f32>(self, 0xb0, 0.0f);
    return self;
}
BOTW_EXPORT(0x0244a71c, &ctor_WaitOnObj_0244a71c);

void* ctor_WaitTimer_0244ac24(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x100b8168u);
    return self;
}
BOTW_EXPORT(0x0244ac24, &ctor_WaitTimer_0244ac24);

void* ctor_WarpMyHorse_0244c320(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b8990u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x0244c320, &ctor_WarpMyHorse_0244c320);

void* ctor_WarpPLAndResetGimmick_0244d2a0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b8cc8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0244d2a0, &ctor_WarpPLAndResetGimmick_0244d2a0);

void* ctor_WarpPlayer_0244e008(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0215c2bcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b8e40u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0244e008, &ctor_WarpPlayer_0244e008);

void* ctor_WarpPlayerToActor_0244ec5c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0215c2bcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b90d8u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeGuestPtr(self, 0x74, 0x10263a00u);
    detail::writeGuestPtr(self, 0x78, 0x10263910u);
    detail::writeGuestPtr(self, 0x7c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x80, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0244ec5c, &ctor_WarpPlayerToActor_0244ec5c);

void* ctor_WarpPlayerToAnchor_024508c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0215c2bcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b92f4u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x024508c8, &ctor_WarpPlayerToAnchor_024508c8);

void* ctor_WarpPlayerToAnchorGimmickReset_024514fc(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b94d0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x34, 0.0f);
    return self;
}
BOTW_EXPORT(0x024514fc, &ctor_WarpPlayerToAnchorGimmickReset_024514fc);

void* ctor_WarpPlayerToDestination_024520b8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0215c2bcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b965cu);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    return self;
}
BOTW_EXPORT(0x024520b8, &ctor_WarpPlayerToDestination_024520b8);

void* ctor_WarpPlayerToReferenceAnchor_024531e0(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b9a08u);
    detail::writeField<u32>(self, 0x10, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x14, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x18, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x024531e0, &ctor_WarpPlayerToReferenceAnchor_024531e0);

void* ctor_WarpPLToPosAndResetGimmick_024538ec(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b9bf8u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x024538ec, &ctor_WarpPLToPosAndResetGimmick_024538ec);

void* ctor_WarpToScheduleAnchor_02459490(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ba628u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02459490, &ctor_WarpToScheduleAnchor_02459490);

void* ctor_WarpToStaticAnchor_02459ccc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ba7b8u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02459ccc, &ctor_WarpToStaticAnchor_02459ccc);

void* ctor_WaterEmitter_0245bbc8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bab9cu);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x3c));
    return self;
}
BOTW_EXPORT(0x0245bbc8, &ctor_WaterEmitter_0245bbc8);

void* ctor_WaterFloatBase_0245c95c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100baf40u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x2c));
    return self;
}
BOTW_EXPORT(0x0245c95c, &ctor_WaterFloatBase_0245c95c);

void* ctor_WaterFloatIgniteToTarget_0245def4(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02345928u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bb524u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    return self;
}
BOTW_EXPORT(0x0245def4, &ctor_WaterFloatIgniteToTarget_0245def4);

void* ctor_WaterFloatWait_0245f4f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0245ef94u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bba4cu);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeGuestPtr(self, 0x50, 0x10263910u);
    detail::writeGuestPtr(self, 0x4c, 0x10263a00u);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    return self;
}
BOTW_EXPORT(0x0245f4f8, &ctor_WaterFloatWait_0245f4f8);

void* ctor_WaterFloatWaitEx_0245fb28(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0245f4f8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bbc3cu);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    return self;
}
BOTW_EXPORT(0x0245fb28, &ctor_WaterFloatWaitEx_0245fb28);

void* ctor_WaterSurfaceMove_024605f0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100bbd90u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x18));
    return self;
}
BOTW_EXPORT(0x024605f0, &ctor_WaterSurfaceMove_024605f0);

void* ctor_WaterUpDownAnmDrivenMove_0246108c(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bbf3cu);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<f32>(self, 0x28, 1.0f);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x2c));
    botw::abi::call<void>(0x02b257acu, detail::addOffset(self, 0x34));
    return self;
}
BOTW_EXPORT(0x0246108c, &ctor_WaterUpDownAnmDrivenMove_0246108c);

void* ctor_WaterUpDownDrivenPreAttack_02461bcc(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0246108cu, self, arg);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100bc0b4u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02461bcc, &ctor_WaterUpDownDrivenPreAttack_02461bcc);

void* ctor_WeaponTrueFormEftCtrl_02463478(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bc850u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x02463478, &ctor_WeaponTrueFormEftCtrl_02463478);

void* ctor_WildHorseCreate_02463ce4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100bca84u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x4u);
    detail::writeField<f32>(self, 0x2c, 40000.0f);
    return self;
}
BOTW_EXPORT(0x02463ce4, &ctor_WildHorseCreate_02463ce4);

void* ctor_WillBallAvoidCenterDist_02465844(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0246634cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bcd80u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    return self;
}
BOTW_EXPORT(0x02465844, &ctor_WillBallAvoidCenterDist_02465844);

void* ctor_WillBallBase_0246634c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bcf78u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x44));
    detail::writeField<u8>(self, 0x58, 0x1u);
    detail::writeField<f32>(self, 0x50, 1.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<u8>(self, 0x59, 0x0u);
    return self;
}
BOTW_EXPORT(0x0246634c, &ctor_WillBallBase_0246634c);

void* ctor_WillBallParabolaAttack_024675ec(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bd118u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u8>(self, 0x28, 0x0u);
    detail::writeField<f32>(self, 0x24, 1.0f);
    return self;
}
BOTW_EXPORT(0x024675ec, &ctor_WillBallParabolaAttack_024675ec);

void* ctor_WindControl_0246812c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x118u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bd2fcu);
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0x10));
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeGuestPtr(self, 0xa4, 0x10263910u);
    detail::writeGuestPtr(self, 0xa0, 0x10263a00u);
    detail::writeField<f32>(self, 0xa8, 0.0f);
    botw::abi::call<void>(0x0362ad9cu, detail::addOffset(self, 0xac));
    detail::writeField<f32>(self, 0x110, 0.100000001f);
    detail::writeField<f32>(self, 0x114, 1.0f);
    return self;
}
BOTW_EXPORT(0x0246812c, &ctor_WindControl_0246812c);

void* ctor_WindCutter_02468c84(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x74u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021819e8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bd528u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u8>(self, 0x70, 0x0u);
    return self;
}
BOTW_EXPORT(0x02468c84, &ctor_WindCutter_02468c84);

void* ctor_Windmill_Wing_0246982c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bd79cu);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    return self;
}
BOTW_EXPORT(0x0246982c, &ctor_Windmill_Wing_0246982c);

void* ctor_WizzrobeChanceTime_0246a91c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022a0150u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100bdaa8u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x38, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    return self;
}
BOTW_EXPORT(0x0246a91c, &ctor_WizzrobeChanceTime_0246a91c);

void* ctor_WizzrobeVisibleWalk_0246c5f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xfcu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022e129cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100be0c8u);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeField<u32>(self, 0xdc, 0x0u);
    detail::writeField<u32>(self, 0xe4, 0x0u);
    detail::writeField<u32>(self, 0xe0, 0x0u);
    detail::writeField<f32>(self, 0xec, 0.0f);
    detail::writeField<f32>(self, 0xf4, 0.0f);
    detail::writeField<f32>(self, 0xf0, 0.0f);
    detail::writeField<f32>(self, 0xf8, -1.0f);
    return self;
}
BOTW_EXPORT(0x0246c5f4, &ctor_WizzrobeVisibleWalk_0246c5f4);

void* ctor_ZoraHeroWaterFallJump_0246f878(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100be84cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0246f878, &ctor_ZoraHeroWaterFallJump_0246f878);

void* ctor_AssassinBossIronBallAttack_024f192c(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100ce7d0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x024f192c, &ctor_AssassinBossIronBallAttack_024f192c);

void* ctor_JumpAttack_026dcb10(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1011584cu);
    return self;
}
BOTW_EXPORT(0x026dcb10, &ctor_JumpAttack_026dcb10);

void* ctor_StalEnemyBlownOff_028eb514(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1015c9a8u);
    return self;
}
BOTW_EXPORT(0x028eb514, &ctor_StalEnemyBlownOff_028eb514);

void* ctor_StalPartCatch_028fbf4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1015ea9cu);
    return self;
}
BOTW_EXPORT(0x028fbf4c, &ctor_StalPartCatch_028fbf4c);

void* ctor_CameraAbyss_02b8e7c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b2648u);
    detail::writeGuestPtr(self, 0x14, 0x101b2638u);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02b8e7c8, &ctor_CameraAbyss_02b8e7c8);

void* ctor_CameraChase_02b96438(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1e8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b34f4u);
    detail::writeGuestPtr(self, 0x14, 0x101b34e4u);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x40));
    detail::writeField<f32>(self, 0x58, 1.0f);
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x68, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x80, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x84, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0xf0, 0.0f);
    detail::writeField<f32>(self, 0x10c, 10.0f);
    detail::writeField<f32>(self, 0xe8, 1.0f);
    detail::writeField<f32>(self, 0x104, 0.0f);
    detail::writeField<f32>(self, 0xd4, 0.0f);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    detail::writeField<f32>(self, 0x108, 1.0f);
    detail::writeField<f32>(self, 0xb4, 0.0f);
    detail::writeField<f32>(self, 0xe4, 1.0f);
    detail::writeField<f32>(self, 0x110, 0.0f);
    detail::writeField<f32>(self, 0xa4, 0.0f);
    detail::writeField<f32>(self, 0xd8, 0.0f);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0xc8, 0.0f);
    detail::writeField<f32>(self, 0xec, 1.0f);
    detail::writeField<f32>(self, 0xb8, 0.0f);
    detail::writeField<f32>(self, 0x114, 0.0f);
    detail::writeField<f32>(self, 0xa8, 0.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<u32>(self, 0x88, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0xcc, 0.0f);
    detail::writeField<f32>(self, 0xc4, 0.0f);
    detail::writeField<f32>(self, 0xf4, 0.0f);
    detail::writeField<f32>(self, 0xdc, 0.0f);
    detail::writeField<f32>(self, 0x118, 0.0f);
    detail::writeField<f32>(self, 0xac, 0.0f);
    detail::writeField<f32>(self, 0x98, 0.0f);
    detail::writeField<f32>(self, 0xf8, 0.0f);
    detail::writeField<f32>(self, 0x90, 0.0f);
    detail::writeField<f32>(self, 0xc0, 0.0f);
    detail::writeField<f32>(self, 0xfc, 1.0f);
    detail::writeField<f32>(self, 0xbc, 0.0f);
    detail::writeField<f32>(self, 0x100, 0.0f);
    detail::writeField<f32>(self, 0xb0, 0.0f);
    detail::writeField<f32>(self, 0xe0, 0.0f);
    detail::writeField<f32>(self, 0xd0, 0.0f);
    detail::writeField<f32>(self, 0x11c, 0.0f);
    detail::writeField<f32>(self, 0x120, 1.0f);
    detail::writeField<f32>(self, 0x124, 1.0f);
    detail::writeField<f32>(self, 0x128, 0.0f);
    detail::writeField<u32>(self, 0x12c, 0x0u);
    detail::writeField<u32>(self, 0x130, 0x0u);
    detail::writeField<u32>(self, 0x134, 0x0u);
    detail::writeField<u32>(self, 0x138, 0x0u);
    detail::writeField<u32>(self, 0x13c, 0x0u);
    detail::writeField<u32>(self, 0x140, 0x0u);
    detail::writeField<u32>(self, 0x144, 0x0u);
    detail::writeField<u32>(self, 0x148, 0x0u);
    detail::writeField<u32>(self, 0x14c, 0x0u);
    detail::writeField<u32>(self, 0x16c, 0x0u);
    detail::writeField<u32>(self, 0x15c, 0x0u);
    detail::writeField<u32>(self, 0x19c, 0x0u);
    detail::writeField<u32>(self, 0x1ac, 0x0u);
    detail::writeField<u32>(self, 0x17c, 0x0u);
    detail::writeField<u32>(self, 0x18c, 0x0u);
    detail::writeField<f32>(self, 0x1c8, 0.0f);
    detail::writeField<u32>(self, 0x1b8, 0x0u);
    detail::writeField<u32>(self, 0x1bc, 0x0u);
    detail::writeField<f32>(self, 0x1cc, 0.0f);
    detail::writeField<u32>(self, 0x188, 0x0u);
    detail::writeField<u32>(self, 0x178, 0x0u);
    detail::writeField<u32>(self, 0x1a8, 0x0u);
    detail::writeField<u32>(self, 0x198, 0x0u);
    detail::writeField<u32>(self, 0x160, 0x0u);
    detail::writeField<u32>(self, 0x170, 0x0u);
    detail::writeField<u32>(self, 0x168, 0x0u);
    detail::writeField<u32>(self, 0x158, 0x0u);
    detail::writeField<u32>(self, 0x1a0, 0x0u);
    detail::writeField<u32>(self, 0x1b0, 0x0u);
    detail::writeField<u32>(self, 0x180, 0x0u);
    detail::writeField<u32>(self, 0x190, 0x0u);
    detail::writeField<u32>(self, 0x1c4, 0x0u);
    detail::writeField<u32>(self, 0x1b4, 0x0u);
    detail::writeField<u32>(self, 0x1c0, 0x0u);
    detail::writeField<f32>(self, 0x1d0, 0.0f);
    detail::writeField<u32>(self, 0x184, 0x0u);
    detail::writeField<u32>(self, 0x174, 0x0u);
    detail::writeField<u32>(self, 0x1a4, 0x0u);
    detail::writeField<u32>(self, 0x194, 0x0u);
    detail::writeField<u32>(self, 0x164, 0x0u);
    detail::writeField<u32>(self, 0x150, 0x0u);
    detail::writeField<u32>(self, 0x154, 0x0u);
    detail::writeField<f32>(self, 0x1d4, 0.0f);
    detail::writeField<f32>(self, 0x1d8, 0.0f);
    detail::writeField<f32>(self, 0x1dc, 0.0f);
    botw::abi::call<void>(0x02b963d8u, detail::addOffset(self, 0x1e0));
    botw::abi::call<void>(0x02b963d8u, detail::addOffset(self, 0x1e1));
    detail::writeField<u8>(self, 0x1e2, 0x2u);
    detail::writeField<u8>(self, 0x1e3, 0x5u);
    detail::writeField<u8>(self, 0x1e4, 0x5u);
    detail::writeField<u8>(self, 0x1e5, 0x3u);
    detail::writeField<u8>(self, 0x1e6, 0x0u);
    return self;
}
BOTW_EXPORT(0x02b96438, &ctor_CameraChase_02b96438);

void* ctor_CameraEdit_02b9f9bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b39b4u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02b9f9bc, &ctor_CameraEdit_02b9f9bc);

void* ctor_CameraEventAnim_02ba007c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x120u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02ba1d74u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b3decu);
    detail::writeGuestPtr(self, 0x14, 0x101b3fd4u);
    detail::writeField<u32>(self, 0xfc, 0x0u);
    detail::writeField<u32>(self, 0xf8, 0x0u);
    detail::writeField<u32>(self, 0x100, 0x0u);
    detail::writeField<u32>(self, 0x108, 0x0u);
    detail::writeField<u32>(self, 0x104, 0x0u);
    detail::writeGuestPtr(self, 0x10c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x110, 0x10263910u);
    detail::writeGuestPtr(self, 0x114, 0x10263a00u);
    detail::writeGuestPtr(self, 0x118, 0x10263910u);
    detail::writeField<u8>(self, 0x11c, 0x4u);
    detail::writeField<u8>(self, 0x11e, 0x4u);
    detail::writeField<u8>(self, 0x11d, 0x4u);
    return self;
}
BOTW_EXPORT(0x02ba007c, &ctor_CameraEventAnim_02ba007c);

void* ctor_CameraEventAnimFlow_02ba6314(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x120u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02ba7bd8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b4724u);
    detail::writeGuestPtr(self, 0x14, 0x101b490cu);
    detail::writeField<u32>(self, 0x104, 0x0u);
    detail::writeField<u32>(self, 0xfc, 0x0u);
    detail::writeField<u32>(self, 0x100, 0x0u);
    detail::writeField<u32>(self, 0x108, 0x0u);
    detail::writeGuestPtr(self, 0x10c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x110, 0x10263910u);
    detail::writeGuestPtr(self, 0x114, 0x10263a00u);
    detail::writeGuestPtr(self, 0x118, 0x10263910u);
    detail::writeField<u8>(self, 0x11c, 0x4u);
    detail::writeField<u8>(self, 0x11e, 0x4u);
    detail::writeField<u8>(self, 0x11d, 0x4u);
    return self;
}
BOTW_EXPORT(0x02ba6314, &ctor_CameraEventAnimFlow_02ba6314);

void* ctor_CameraEventAnimFlowAbs_02ba77b4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xfcu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02ba7bd8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b499cu);
    detail::writeGuestPtr(self, 0x14, 0x101b497cu);
    return self;
}
BOTW_EXPORT(0x02ba77b4, &ctor_CameraEventAnimFlowAbs_02ba77b4);

void* ctor_CameraEventAnimFlowForMapTower_02ba7fdc(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x120u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02ba6314u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b4f00u);
    detail::writeGuestPtr(self, 0x14, 0x101b50e8u);
    return self;
}
BOTW_EXPORT(0x02ba7fdc, &ctor_CameraEventAnimFlowForMapTower_02ba7fdc);

void* ctor_CameraEventFocusDistSetting_02ba8fa8(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    botw::abi::call<void>(0x02c03694u, detail::addOffset(self, 0x10), self);
    detail::writeGuestPtr(self, 0xc, 0x101b5678u);
    detail::writeGuestPtr(self, 0x14, 0x101b5778u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ba8fa8, &ctor_CameraEventFocusDistSetting_02ba8fa8);

void* ctor_CameraEventGameOver_02baa198(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02ba8bf0u, self, arg);
    detail::writeGuestPtr(self, 0x14, 0x101b5990u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x101b5818u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x38));
    detail::writeField<u32>(self, 0x50, 0x1u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    return self;
}
BOTW_EXPORT(0x02baa198, &ctor_CameraEventGameOver_02baa198);

void* ctor_CameraEventIdling_02baab3c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02ba8bf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b59f8u);
    detail::writeGuestPtr(self, 0x14, 0x101b5b70u);
    return self;
}
BOTW_EXPORT(0x02baab3c, &ctor_CameraEventIdling_02baab3c);

void* ctor_CameraEventLook_02baaef8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xd8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02bac440u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b5f18u);
    detail::writeGuestPtr(self, 0x14, 0x101b60a0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0xc0));
    detail::writeGuestPtr(self, 0xd0, 0x10263910u);
    detail::writeGuestPtr(self, 0xcc, 0x10263a00u);
    detail::writeField<u32>(self, 0xd4, 0x0u);
    return self;
}
BOTW_EXPORT(0x02baaef8, &ctor_CameraEventLook_02baaef8);

void* ctor_CameraEventLookDirect_02baea94(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xd8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02bac440u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b63d4u);
    detail::writeGuestPtr(self, 0x14, 0x101b655cu);
    detail::writeField<u32>(self, 0xc4, 0x0u);
    detail::writeField<u32>(self, 0xd4, 0x0u);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    detail::writeField<u32>(self, 0xd0, 0x0u);
    detail::writeField<u32>(self, 0xc0, 0x0u);
    detail::writeField<u32>(self, 0xc8, 0x0u);
    return self;
}
BOTW_EXPORT(0x02baea94, &ctor_CameraEventLookDirect_02baea94);

void* ctor_CameraEventMovePos_02bb3eac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2a0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02bb5ffcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b6b00u);
    detail::writeGuestPtr(self, 0x14, 0x101b6c88u);
    detail::writeField<u32>(self, 0x29c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bb3eac, &ctor_CameraEventMovePos_02bb3eac);

void* ctor_CameraEventMovePosFlow_02bbb0d4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2a0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02bb5ffcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b7304u);
    detail::writeGuestPtr(self, 0x14, 0x101b748cu);
    detail::writeField<u32>(self, 0x29c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bbb0d4, &ctor_CameraEventMovePosFlow_02bbb0d4);

void* ctor_CameraEventOverwriteFar_02bc0244(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    botw::abi::call<void>(0x02c03694u, detail::addOffset(self, 0x10), self);
    detail::writeGuestPtr(self, 0xc, 0x101b7840u);
    detail::writeGuestPtr(self, 0x14, 0x101b7940u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bc0244, &ctor_CameraEventOverwriteFar_02bc0244);

void* ctor_CameraEventOverwriteNear_02bc0888(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    botw::abi::call<void>(0x02c03694u, detail::addOffset(self, 0x10), self);
    detail::writeGuestPtr(self, 0xc, 0x101b7990u);
    detail::writeGuestPtr(self, 0x14, 0x101b7a90u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bc0888, &ctor_CameraEventOverwriteNear_02bc0888);

void* ctor_CameraEventPolarCoordPlayerRel_02bc3824(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1e4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02bc2570u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b8528u);
    detail::writeGuestPtr(self, 0x14, 0x101b8730u);
    detail::writeField<u32>(self, 0x17c, 0xffffffffu);
    detail::writeField<u32>(self, 0x180, 0x3u);
    detail::writeField<u32>(self, 0x188, 0x1u);
    detail::writeField<u32>(self, 0x184, 0x1u);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x18c));
    detail::writeField<u32>(self, 0x1ac, 0x0u);
    detail::writeField<u32>(self, 0x1bc, 0x0u);
    detail::writeField<u32>(self, 0x1c8, 0x0u);
    detail::writeField<u32>(self, 0x1c0, 0x0u);
    detail::writeField<u32>(self, 0x1b8, 0x0u);
    detail::writeField<u32>(self, 0x1b0, 0x0u);
    detail::writeField<u32>(self, 0x1a8, 0x0u);
    detail::writeField<u32>(self, 0x1b4, 0x0u);
    detail::writeField<u32>(self, 0x1c4, 0x0u);
    detail::writeField<u32>(self, 0x1a4, 0x0u);
    detail::writeField<u32>(self, 0x1cc, 0x0u);
    detail::writeGuestPtr(self, 0x1d0, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1d4, 0x10263910u);
    detail::writeGuestPtr(self, 0x1d8, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1dc, 0x10263910u);
    detail::writeField<u32>(self, 0x1e0, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bc3824, &ctor_CameraEventPolarCoordPlayerRel_02bc3824);

void* ctor_CameraEventReserveConnectTime_02bc5ca0(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    botw::abi::call<void>(0x02c03694u, detail::addOffset(self, 0x10), self);
    detail::writeGuestPtr(self, 0xc, 0x101b8788u);
    detail::writeGuestPtr(self, 0x14, 0x101b8888u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bc5ca0, &ctor_CameraEventReserveConnectTime_02bc5ca0);

void* ctor_CameraEventSavePoint_02bc62cc(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b88ecu);
    detail::writeGuestPtr(self, 0x14, 0x101b8a3cu);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bc62cc, &ctor_CameraEventSavePoint_02bc62cc);

void* ctor_CameraEventTalkManualCtrl_02bc9f24(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xf0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02bca8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b90ccu);
    detail::writeGuestPtr(self, 0x14, 0x101b92ccu);
    detail::writeField<u32>(self, 0xc0, 0x0u);
    detail::writeField<u32>(self, 0xe4, 0x0u);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    detail::writeField<u32>(self, 0xd8, 0x0u);
    detail::writeField<u32>(self, 0xd0, 0x0u);
    detail::writeField<u32>(self, 0xe0, 0x0u);
    detail::writeField<u32>(self, 0xc4, 0x0u);
    detail::writeField<u32>(self, 0xec, 0x0u);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeField<u32>(self, 0xc8, 0x0u);
    detail::writeField<u32>(self, 0xdc, 0x0u);
    detail::writeField<u32>(self, 0xd4, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bc9f24, &ctor_CameraEventTalkManualCtrl_02bc9f24);

void* ctor_CameraEventTalkManualCtrlRet_02bcc2c4(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x100u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02bca8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b96acu);
    detail::writeGuestPtr(self, 0x14, 0x101b98acu);
    detail::writeField<u32>(self, 0xd8, 0x0u);
    detail::writeField<u32>(self, 0xd0, 0x0u);
    detail::writeField<u32>(self, 0xc8, 0x0u);
    detail::writeField<u32>(self, 0xc0, 0x0u);
    detail::writeField<u32>(self, 0xf8, 0x0u);
    detail::writeField<u32>(self, 0xf0, 0x0u);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeField<u32>(self, 0xe0, 0x0u);
    detail::writeField<u32>(self, 0xe4, 0x0u);
    detail::writeField<u32>(self, 0xec, 0x0u);
    detail::writeField<u32>(self, 0xf4, 0x0u);
    detail::writeField<u32>(self, 0xfc, 0x0u);
    detail::writeField<u32>(self, 0xc4, 0x0u);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    detail::writeField<u32>(self, 0xd4, 0x0u);
    detail::writeField<u32>(self, 0xdc, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bcc2c4, &ctor_CameraEventTalkManualCtrlRet_02bcc2c4);

void* ctor_CameraEventTurn_02bcd2ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02ba8bf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b9958u);
    detail::writeGuestPtr(self, 0x14, 0x101b9ad0u);
    botw::abi::call<void>(0x02e53680u, detail::addOffset(self, 0x28));
    detail::writeField<f32>(self, 0x60, 0.0f);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x64));
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u8>(self, 0x94, 0x1u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bcd2ec, &ctor_CameraEventTurn_02bcd2ec);

void* ctor_CameraHorseLockOnEmpty_02bd3b18(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x101ba280u);
    detail::writeGuestPtr(self, 0x14, 0x101ba3d0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x34), 0x10u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bd3b18, &ctor_CameraHorseLockOnEmpty_02bd3b18);

void* ctor_CameraKeep_02bd5530(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ba430u);
    detail::writeGuestPtr(self, 0x14, 0x101ba580u);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x34, 0xf60ffu);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02bd5530, &ctor_CameraKeep_02bd5530);

void* ctor_CameraLockOn_02bd5ac0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x144u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02bef7f8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ba5f8u);
    detail::writeGuestPtr(self, 0x14, 0x101ba7e0u);
    detail::writeField<u8>(self, 0x140, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bd5ac0, &ctor_CameraLockOn_02bd5ac0);

void* ctor_CameraLockOnAimingAt_02bd61dc(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1e4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ba92cu);
    detail::writeGuestPtr(self, 0x14, 0x101ba91cu);
    botw::abi::call<void>(0x02dbc3c0u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x104));
    detail::writeField<u32>(self, 0x110, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x114, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x118, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x11c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x120, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x124, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x128, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x12c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x134, 0.0f);
    detail::writeField<u32>(self, 0x130, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x138, 0.0f);
    detail::writeField<f32>(self, 0x13c, 0.0f);
    detail::writeField<f32>(self, 0x140, 0.0f);
    detail::writeField<u32>(self, 0x144, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x148, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x160, 0.0f);
    detail::writeField<u32>(self, 0x14c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x164, 0.0f);
    detail::writeField<f32>(self, 0x16c, 0.0f);
    detail::writeField<f32>(self, 0x168, 0.0f);
    detail::writeField<f32>(self, 0x174, 0.0f);
    detail::writeField<f32>(self, 0x15c, 0.0f);
    detail::writeField<f32>(self, 0x150, 0.0f);
    detail::writeField<f32>(self, 0x170, 0.0f);
    detail::writeField<f32>(self, 0x158, 0.0f);
    detail::writeField<f32>(self, 0x154, 0.0f);
    detail::writeField<u32>(self, 0x178, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x17c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x180, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x184, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x188, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x190, 0.0f);
    detail::writeField<u32>(self, 0x18c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x194, 0.0f);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x198));
    detail::writeField<u32>(self, 0x1c0, 0x0u);
    detail::writeField<u32>(self, 0x1d4, 0x0u);
    detail::writeField<u32>(self, 0x1d8, 0x0u);
    detail::writeField<u32>(self, 0x1cc, 0x0u);
    detail::writeField<u32>(self, 0x1c4, 0x0u);
    detail::writeField<u32>(self, 0x1b4, 0x0u);
    detail::writeField<u32>(self, 0x1d0, 0x0u);
    detail::writeField<u32>(self, 0x1dc, 0x0u);
    detail::writeField<u32>(self, 0x1e0, 0x0u);
    detail::writeField<u32>(self, 0x1b8, 0x0u);
    detail::writeField<u32>(self, 0x1b0, 0x0u);
    detail::writeField<u32>(self, 0x1bc, 0x0u);
    detail::writeField<u32>(self, 0x1c8, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bd61dc, &ctor_CameraLockOnAimingAt_02bd61dc);

void* ctor_CameraRevolve_02be4370(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeGuestPtr(self, 0x14, 0x101bbaacu);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x101bb95cu);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<f32>(self, 0x44, 0.0f);
    return self;
}
BOTW_EXPORT(0x02be4370, &ctor_CameraRevolve_02be4370);

void* ctor_DemoPlayerZoraRide_02c5e848(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u8>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101c8030u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x18));
    return self;
}
BOTW_EXPORT(0x02c5e848, &ctor_DemoPlayerZoraRide_02c5e848);

void* ctor_PlayerAnchorMove_02c5fb88(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c7f3acu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101c839cu);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x48, 0x10263a00u);
    detail::writeGuestPtr(self, 0x4c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02c5fb88, &ctor_PlayerAnchorMove_02c5fb88);

void* ctor_PlayerBackJump_02c621bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101c8968u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c621bc, &ctor_PlayerBackJump_02c621bc);

void* ctor_PlayerCalmHorseDown_02c66780(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101c9438u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02c66780, &ctor_PlayerCalmHorseDown_02c66780);

void* ctor_PlayerCaught_02c677d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101c95d0u);
    botw::abi::call<void>(0x02b04cfcu, detail::addOffset(self, 0x14));
    return self;
}
BOTW_EXPORT(0x02c677d4, &ctor_PlayerCaught_02c677d4);

void* ctor_PlayerClimbRest_02c688b4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101c9978u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x18));
    return self;
}
BOTW_EXPORT(0x02c688b4, &ctor_PlayerClimbRest_02c688b4);

void* ctor_PlayerCutAfterJust_02c6ae44(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101c9f2cu);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c6ae44, &ctor_PlayerCutAfterJust_02c6ae44);

void* ctor_PlayerCutFall_02c6d4e4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ca3b8u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c6d4e4, &ctor_PlayerCutFall_02c6d4e4);

void* ctor_PlayerCutHorseJump_02c6e6fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ca6acu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c6e6fc, &ctor_PlayerCutHorseJump_02c6e6fc);

void* ctor_PlayerCutJump_02c6fde8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cac2cu);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c6fde8, &ctor_PlayerCutJump_02c6fde8);

void* ctor_PlayerCutNormal_02c7204c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101caf60u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c7204c, &ctor_PlayerCutNormal_02c7204c);

void* ctor_PlayerCutTurn_02c74128(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cb3c0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c74128, &ctor_PlayerCutTurn_02c74128);

void* ctor_PlayerCutTurnLSword_02c75aac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cb670u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c75aac, &ctor_PlayerCutTurnLSword_02c75aac);

void* ctor_PlayerDamage_02c76fd0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cbaecu);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c76fd0, &ctor_PlayerDamage_02c76fd0);

void* ctor_PlayerDead_02c78290(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101cbf74u);
    detail::writeField<u8>(self, 0x18, 0x1u);
    return self;
}
BOTW_EXPORT(0x02c78290, &ctor_PlayerDead_02c78290);

void* ctor_PlayerDemoAccelerateHorse_02c7c3a8(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101cc6a4u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02c7c3a8, &ctor_PlayerDemoAccelerateHorse_02c7c3a8);

void* ctor_PlayerDestinationMove_02c7e864(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c7f3acu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ccc1cu);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c7e864, &ctor_PlayerDestinationMove_02c7e864);

void* ctor_PlayerGuidedMove_02c7f3ac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cce50u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<f32>(self, 0x28, 99999.0f);
    detail::writeField<f32>(self, 0x24, 1.0f);
    detail::writeField<u8>(self, 0x30, 0x1u);
    detail::writeField<f32>(self, 0x20, 1.0f);
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02c7f3ac, &ctor_PlayerGuidedMove_02c7f3ac);

void* ctor_PlayerDestinationTurn_02c8185c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cd010u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c8185c, &ctor_PlayerDestinationTurn_02c8185c);

void* ctor_PlayerDestinationTurnRefActor_02c82868(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cd1dcu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x20));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2c));
    detail::writeField<u32>(self, 0x38, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x20));
    return self;
}
BOTW_EXPORT(0x02c82868, &ctor_PlayerDestinationTurnRefActor_02c82868);

void* ctor_PlayerDestinationTurnStarter_02c838f4(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cd380u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x18));
    return self;
}
BOTW_EXPORT(0x02c838f4, &ctor_PlayerDestinationTurnStarter_02c838f4);

void* ctor_PlayerDestinationTurnWithAnim_02c843e0(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c8185cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cd54cu);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02c843e0, &ctor_PlayerDestinationTurnWithAnim_02c843e0);

void* ctor_PlayerDiveMove_02c85cb4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cd8c0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c85cb4, &ctor_PlayerDiveMove_02c85cb4);

void* ctor_PlayerEventStartWait_02c8b7c0(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ce950u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    return self;
}
BOTW_EXPORT(0x02c8b7c0, &ctor_PlayerEventStartWait_02c8b7c0);

void* ctor_PlayerFall_02c8cc68(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ceb4cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c8cc68, &ctor_PlayerFall_02c8cc68);

void* ctor_PlayerGrabPut_02c8fe04(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101cf118u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c8fe04, &ctor_PlayerGrabPut_02c8fe04);

void* ctor_PlayerGrabThrow_02c91650(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101cf61cu);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c91650, &ctor_PlayerGrabThrow_02c91650);

void* ctor_PlayerGuardSlip_02c94b4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d01e0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c94b4c, &ctor_PlayerGuardSlip_02c94b4c);

void* ctor_PlayerHellStartWait_02c9857c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d0b14u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    return self;
}
BOTW_EXPORT(0x02c9857c, &ctor_PlayerHellStartWait_02c9857c);

void* ctor_PlayerHoldUpDRC_02c998dc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101d0e30u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02c998dc, &ctor_PlayerHoldUpDRC_02c998dc);

void* ctor_PlayerHorseGetOff_02c9b308(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101d1024u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c9b308, &ctor_PlayerHorseGetOff_02c9b308);

void* ctor_PlayerHorseJump_02c9cef8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d13acu);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x02c9cef8, &ctor_PlayerHorseJump_02c9cef8);

void* ctor_PlayerIce_02c9e464(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d17a4u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<f32>(self, 0x30, -1.0f);
    return self;
}
BOTW_EXPORT(0x02c9e464, &ctor_PlayerIce_02c9e464);

void* ctor_PlayerIceBlockRemove_02c9ffe8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d192cu);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x14));
    return self;
}
BOTW_EXPORT(0x02c9ffe8, &ctor_PlayerIceBlockRemove_02c9ffe8);

void* ctor_PlayerIceGrabReady_02ca0e7c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d1c58u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x14));
    return self;
}
BOTW_EXPORT(0x02ca0e7c, &ctor_PlayerIceGrabReady_02ca0e7c);

void* ctor_PlayerJump_02ca1774(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d1ee0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ca1774, &ctor_PlayerJump_02ca1774);

void* ctor_PlayerKokkoGlide_02ca29f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02cb79ecu, self, arg);
    detail::writeField<u8>(self, 0x54, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101d2090u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ca29f4, &ctor_PlayerKokkoGlide_02ca29f4);

void* ctor_PlayerLadderMove_02ca5df4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101d28f8u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ca5df4, &ctor_PlayerLadderMove_02ca5df4);

void* ctor_PlayerLandDamage_02ca9168(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d3130u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ca9168, &ctor_PlayerLandDamage_02ca9168);

void* ctor_PlayerLargeDamage_02ca99c4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d37dcu);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0xa0, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0xa8, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0xac, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0xa4, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ca99c4, &ctor_PlayerLargeDamage_02ca99c4);

void* ctor_PlayerLaunch_02cad868(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d3d48u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cad868, &ctor_PlayerLaunch_02cad868);

void* ctor_PlayerMiddleDamage_02cb1e20(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d487cu);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cb1e20, &ctor_PlayerMiddleDamage_02cb1e20);

void* ctor_PlayerMove_02cb30dc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d4b44u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02cb30dc, &ctor_PlayerMove_02cb30dc);

void* ctor_PlayerParashawlGlide_02cb6c04(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02cb79ecu, self, arg);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101d4eecu);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u8>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cb6c04, &ctor_PlayerParashawlGlide_02cb6c04);

void* ctor_PlayerParashawlGlideBase_02cb79ec(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d5150u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cb79ec, &ctor_PlayerParashawlGlideBase_02cb79ec);

void* ctor_PlayerPickUp_02cb9050(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d5358u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x14));
    return self;
}
BOTW_EXPORT(0x02cb9050, &ctor_PlayerPickUp_02cb9050);

void* ctor_PlayerPullSword_02cbe370(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d5d44u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cbe370, &ctor_PlayerPullSword_02cbe370);

void* ctor_PlayerRailMove_02cc05a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x90u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c7f3acu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d6070u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    botw::abi::call<void>(0x033a5e34u, detail::addOffset(self, 0x48));
    return self;
}
BOTW_EXPORT(0x02cc05a8, &ctor_PlayerRailMove_02cc05a8);

void* ctor_PlayerRideJump_02cc89f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d6e20u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cc89f8, &ctor_PlayerRideJump_02cc89f8);

void* ctor_PlayerShieldRideMove_02ccc724(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d782cu);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ccc724, &ctor_PlayerShieldRideMove_02ccc724);

void* ctor_PlayerSideStep_02cd0298(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d7c24u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cd0298, &ctor_PlayerSideStep_02cd0298);

void* ctor_PlayerSlide_02cd4ac0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d87b0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cd4ac0, &ctor_PlayerSlide_02cd4ac0);

void* ctor_PlayerStainCarryWait_02cdac3c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u8>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101d92acu);
    return self;
}
BOTW_EXPORT(0x02cdac3c, &ctor_PlayerStainCarryWait_02cdac3c);

void* ctor_PlayerSuperBlow_02cdf69c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d9e18u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cdf69c, &ctor_PlayerSuperBlow_02cdf69c);

void* ctor_PlayerSwimJump_02ce2428(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101da67cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ce2428, &ctor_PlayerSwimJump_02ce2428);

void* ctor_PlayerSwimMove_02ce346c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101daa3cu);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02ce346c, &ctor_PlayerSwimMove_02ce346c);

void* ctor_PlayerTalk_02ce7c88(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101db1ecu);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x14));
    detail::writeGuestPtr(self, 0x88, 0x10263910u);
    detail::writeGuestPtr(self, 0x84, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02ce7c88, &ctor_PlayerTalk_02ce7c88);

void* ctor_PlayerTurnInner_02cec2c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101db9e0u);
    detail::writeField<u32>(self, 0x14, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x18, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x1c, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02cec2c8, &ctor_PlayerTurnInner_02cec2c8);

void* ctor_PlayerUnequip_02cee244(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101dc0b4u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x14));
    return self;
}
BOTW_EXPORT(0x02cee244, &ctor_PlayerUnequip_02cee244);

void* ctor_PlayerUpdateEquip_02cef5e0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101dc220u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x14));
    return self;
}
BOTW_EXPORT(0x02cef5e0, &ctor_PlayerUpdateEquip_02cef5e0);

void* ctor_PlayerWakeBoard_02cf0c94(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u8>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101dc834u);
    return self;
}
BOTW_EXPORT(0x02cf0c94, &ctor_PlayerWakeBoard_02cf0c94);

void* ctor_PlayerWakeBoardGoal_02cf3ff4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101dcb28u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02cf3ff4, &ctor_PlayerWakeBoardGoal_02cf3ff4);

void* ctor_PlayerWakeBoardReady_02cf4ba8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101dcd1cu);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x20));
    return self;
}
BOTW_EXPORT(0x02cf4ba8, &ctor_PlayerWakeBoardReady_02cf4ba8);

void* ctor_PlayerWallDashUp_02cf62a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101dceccu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cf62a8, &ctor_PlayerWallDashUp_02cf62a8);

void* ctor_PlayerWaterDivingJump_02cf83c0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101dd52cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cf83c0, &ctor_PlayerWaterDivingJump_02cf83c0);

void* ctor_PlayerWaterFall_02cf8cf0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101dd6d8u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    botw::abi::call<void>(0x033a5e34u, detail::addOffset(self, 0x20));
    return self;
}
BOTW_EXPORT(0x02cf8cf0, &ctor_PlayerWaterFall_02cf8cf0);

void* ctor_PlayerWaterFallJump_02cf9dc4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101dd8a4u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cf9dc4, &ctor_PlayerWaterFallJump_02cf9dc4);

void* ctor_PlayerWeaponThrow_02cfa4c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ddae4u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cfa4c0, &ctor_PlayerWeaponThrow_02cfa4c0);

void* ctor_PlayerZoraJump_02cfb828(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ddc8cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cfb828, &ctor_PlayerZoraJump_02cfb828);

void* ctor_PlayerCaught_02d01504(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101de9e8u);
    return self;
}
BOTW_EXPORT(0x02d01504, &ctor_PlayerCaught_02d01504);

void* ctor_PlayerCutJump_02d0312c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ded68u);
    return self;
}
BOTW_EXPORT(0x02d0312c, &ctor_PlayerCutJump_02d0312c);

void* ctor_PlayerDead_02d036b4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x101df210u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02d036b4, &ctor_PlayerDead_02d036b4);

void* ctor_DemoResetActor_031126a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102812d0u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x031126a4, &ctor_DemoResetActor_031126a4);

void* ctor_DummyAction_03114278(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x10u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102818f0u);
    return self;
}
BOTW_EXPORT(0x03114278, &ctor_DummyAction_03114278);

void* ctor_DummyDropTable_031144b0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x03114278u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10281a44u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x031144b0, &ctor_DummyDropTable_031144b0);

void* ctor_ForceChangeAction_03114a08(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10281d20u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03114a08, &ctor_ForceChangeAction_03114a08);

void* ctor_IdleAction_03115124(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10282098u);
    detail::writeField<u8>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x03115124, &ctor_IdleAction_03115124);

void* ctor_RandomMoveAction_031162f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10282220u);
    detail::writeField<u32>(self, 0x14, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x18, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<u32>(self, 0x1c, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x031162f8, &ctor_RandomMoveAction_031162f8);

void* ctor_SendSignalAction_03116ee8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10282408u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x03116ee8, &ctor_SendSignalAction_03116ee8);

void* ctor_SimpleOpenMessageDialogAction_03119cc4(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102828c4u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x03119cc4, &ctor_SimpleOpenMessageDialogAction_03119cc4);

void* ctor_TestAction_0311a4d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10282a0cu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0311a4d8, &ctor_TestAction_0311a4d8);

void* ctor_XLinkEventCreateAction_0311b130(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10282ed8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0311b130, &ctor_XLinkEventCreateAction_0311b130);

void* ctor_XLinkEventFadeAction_0311c5f0(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10283244u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0311c5f0, &ctor_XLinkEventFadeAction_0311c5f0);

void* ctor_XLinkEventKillAction_0311d6b4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102835b0u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0311d6b4, &ctor_XLinkEventKillAction_0311d6b4);

void* ctor_FootStepCalcOn_031aefe4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1028e464u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x031aefe4, &ctor_FootStepCalcOn_031aefe4);

void* ctor_ArmorBindAction_0325f3b0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10299704u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x0325f3b0, &ctor_ArmorBindAction_0325f3b0);

void* ctor_ArmorBindNodeAction_03260000(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10299884u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x03260000, &ctor_ArmorBindNodeAction_03260000);

void* ctor_ArmorBindWithAS_03260c80(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0325f3b0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102999e0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeField<u32>(self, 0x18, detail::readGlobal<u32>(0x10549fecu));
    return self;
}
BOTW_EXPORT(0x03260c80, &ctor_ArmorBindWithAS_03260c80);

void* ctor_CameraRotRumble_03261eb4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10299cacu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u8>(self, 0x1c, 0x1u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x03261eb4, &ctor_CameraRotRumble_03261eb4);

void* ctor_CameraRumble_032628c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x1u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10299e04u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x032628c8, &ctor_CameraRumble_032628c8);

void* ctor_EquipedWeaponChild_03268a54(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x9cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x03261350u, self, arg);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1029abd0u);
    detail::writeField<f32>(self, 0x90, 0.0f);
    detail::writeField<f32>(self, 0x98, 0.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    return self;
}
BOTW_EXPORT(0x03268a54, &ctor_EquipedWeaponChild_03268a54);

void* ctor_EventAddGameDataIntAction_032690f8(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029ad58u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x032690f8, &ctor_EventAddGameDataIntAction_032690f8);

void* ctor_KillUIScreenAction_0326a0c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029afe8u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0326a0c8, &ctor_KillUIScreenAction_0326a0c8);

void* ctor_ObservationPointAction_0326abec(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029b28cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0326abec, &ctor_ObservationPointAction_0326abec);

void* ctor_SoundTrigger_0326ae84(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029b618u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x24, 0xffffffffu);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0326ae84, &ctor_SoundTrigger_0326ae84);

void* ctor_SoundTriggerFadeAction_0326c360(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029b95cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0326c360, &ctor_SoundTriggerFadeAction_0326c360);

void* ctor_TerrainCalcCenter_0326d1e0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029bca0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x0326d1e0, &ctor_TerrainCalcCenter_0326d1e0);

void* ctor_AreaHorseSpeedLimitAction_0327f218(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029e9e4u);
    detail::writeGuestPtr(self, 0x18, 0x1029eaf4u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0327f218, &ctor_AreaHorseSpeedLimitAction_0327f218);

void* ctor_AreaObserveActorAction_0327f60c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ff84u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029ec2cu);
    detail::writeGuestPtr(self, 0x18, 0x1029ed5cu);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x0327f60c, &ctor_AreaObserveActorAction_0327f60c);

void* ctor_AreaOutRecreateActorAction_03280758(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029f078u);
    detail::writeGuestPtr(self, 0x18, 0x1029f198u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x24), 0x10u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    return self;
}
BOTW_EXPORT(0x03280758, &ctor_AreaOutRecreateActorAction_03280758);

void* ctor_AreaRecreateActorAction_03280be8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029f268u);
    detail::writeGuestPtr(self, 0x18, 0x1029f378u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x03280be8, &ctor_AreaRecreateActorAction_03280be8);

void* ctor_OwnedHorseObserveAction_03281328(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1029f61cu);
    detail::writeGuestPtr(self, 0x18, 0x1029f72cu);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    detail::writeField<u8>(self, 0x2d, 0xffu);
    return self;
}
BOTW_EXPORT(0x03281328, &ctor_OwnedHorseObserveAction_03281328);

void* ctor_EventFlagOFFAction_032b19d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a4d84u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x032b19d4, &ctor_EventFlagOFFAction_032b19d4);

void* ctor_EventFlagONAction_032b2418(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a4fa8u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x032b2418, &ctor_EventFlagONAction_032b2418);

void* ctor_EventIncreaseGameDataIntAction_032b34c0(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102a5238u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x032b34c0, &ctor_EventIncreaseGameDataIntAction_032b34c0);

void* ctor_EventIncreasePorchItemAction_032b3d68(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102a5420u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x032b3d68, &ctor_EventIncreasePorchItemAction_032b3d68);

void* ctor_EventOffWaitRevivalAction_032b574c(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102a5924u);
    detail::writeField<u8>(self, 0x11, 0x0u);
    detail::writeField<u16>(self, 0x12, 0x0u);
    return self;
}
BOTW_EXPORT(0x032b574c, &ctor_EventOffWaitRevivalAction_032b574c);

void* ctor_EventPlayUiScreenAction_032b6c28(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102a6044u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x63u);
    return self;
}
BOTW_EXPORT(0x032b6c28, &ctor_EventPlayUiScreenAction_032b6c28);

void* ctor_EventResetQuestAction_032b8914(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a6188u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x032b8914, &ctor_EventResetQuestAction_032b8914);

void* ctor_EventRollbackQuestAction_032b8f14(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a62d8u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x032b8f14, &ctor_EventRollbackQuestAction_032b8f14);

void* ctor_EventSetGameDataIntAction_032b9698(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102a6420u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x032b9698, &ctor_EventSetGameDataIntAction_032b9698);

void* ctor_EventSetGameDataStringAction_032b9f30(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a6574u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x032b9f30, &ctor_EventSetGameDataStringAction_032b9f30);

void* ctor_EventTalkEndAction_032ba6ac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102a66acu);
    return self;
}
BOTW_EXPORT(0x032ba6ac, &ctor_EventTalkEndAction_032ba6ac);

void* ctor_EventWaitFrameAction_032baa20(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x102a67fcu);
    return self;
}
BOTW_EXPORT(0x032baa20, &ctor_EventWaitFrameAction_032baa20);

void* ctor_SetQuestStepAction_032bb060(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a695cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x032bb060, &ctor_SetQuestStepAction_032bb060);

void* ctor_DefEscapeFreeMoveAction_032bda80(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a6ec0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    return self;
}
BOTW_EXPORT(0x032bda80, &ctor_DefEscapeFreeMoveAction_032bda80);

void* ctor_DefRandomMoveAction_032bf3a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x031162f8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a70bcu);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x44, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x48, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<u32>(self, 0x4c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x68, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x032bf3a8, &ctor_DefRandomMoveAction_032bf3a8);

void* ctor_HorseEatAction_032c71d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a7ad8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x032c71d4, &ctor_HorseEatAction_032c71d4);

void* ctor_HorseKickBackAction_032c8470(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102a7d84u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x032c8470, &ctor_HorseKickBackAction_032c8470);

void* ctor_HorseManeCollarSyncAction_032c8a68(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0xffffffffu);
    detail::writeGuestPtr(self, 0xc, 0x102a7ef0u);
    return self;
}
BOTW_EXPORT(0x032c8a68, &ctor_HorseManeCollarSyncAction_032c8a68);

void* ctor_HorseManeGrabbedAction_032c93e0(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x634u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a80dcu);
    botw::abi::call<void>(0x0385acb8u, detail::addOffset(self, 0x10), 0xcu,
                          detail::addOffset(self, 0x30));
    detail::writeGuestPtr(self, 0x24, 0x102a8054u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x30), 0xcu, 0x80u, 0x3859db8u);
    detail::writeField<u8>(self, 0x630, 0x0u);
    return self;
}
BOTW_EXPORT(0x032c93e0, &ctor_HorseManeGrabbedAction_032c93e0);

void* ctor_AnimalMoveGuidedBase_032ca7cc(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a8480u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x1u);
    detail::writeField<u8>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x032ca7cc, &ctor_AnimalMoveGuidedBase_032ca7cc);

void* ctor_HorseRandomMoveAction_032cc008(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032ca7ccu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a8664u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x032cc008, &ctor_HorseRandomMoveAction_032cc008);

void* ctor_HorseReinsBindAction_032cc59c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032cd648u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a885cu);
    detail::writeField<u32>(self, 0xa80, 0x0u);
    detail::writeField<u32>(self, 0xa74, 0x0u);
    detail::writeField<u32>(self, 0xa7c, 0x0u);
    detail::writeField<u32>(self, 0xa78, 0x0u);
    return self;
}
BOTW_EXPORT(0x032cc59c, &ctor_HorseReinsBindAction_032cc59c);

void* ctor_HorseReinsDefaultAction_032cd648(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa74u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a8a94u);
    botw::abi::call<void>(0x0385acb8u, detail::addOffset(self, 0x10), 0x14u,
                          detail::addOffset(self, 0x30));
    detail::writeGuestPtr(self, 0x24, 0x102a89c0u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x30), 0x14u, 0x80u, 0x3859db8u);
    detail::writeGuestPtr(self, 0x24, 0x102a8b94u);
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0xa30));
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0xa50));
    detail::writeField<u8>(self, 0xa70, 0x0u);
    return self;
}
BOTW_EXPORT(0x032cd648, &ctor_HorseReinsDefaultAction_032cd648);

void* ctor_HorseSaddleBindAction_032ce998(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1248u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032cfa6cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a8c94u);
    detail::writeField<u32>(self, 0x1244, 0x0u);
    detail::writeField<u32>(self, 0x1234, 0x0u);
    detail::writeField<u32>(self, 0x1240, 0x0u);
    detail::writeField<u32>(self, 0x1238, 0x0u);
    detail::writeField<u32>(self, 0x123c, 0x0u);
    return self;
}
BOTW_EXPORT(0x032ce998, &ctor_HorseSaddleBindAction_032ce998);

void* ctor_HorseSaddleDefaultAction_032cfa6c(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1234u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a8ec0u);
    botw::abi::call<void>(0x0385acb8u, detail::addOffset(self, 0x10), 0x24u,
                          detail::addOffset(self, 0x30));
    detail::writeGuestPtr(self, 0x24, 0x102a8e08u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x30), 0x24u, 0x80u, 0x3859db8u);
    detail::writeField<u8>(self, 0x1230, 0x0u);
    return self;
}
BOTW_EXPORT(0x032cfa6c, &ctor_HorseSaddleDefaultAction_032cfa6c);

void* ctor_HorseSwimAction_032d072c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032d173cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a91b8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<u8>(self, 0x30, 0x0u);
    return self;
}
BOTW_EXPORT(0x032d072c, &ctor_HorseSwimAction_032d072c);

void* ctor_HorseWaitAction_032d3558(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a96a8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    return self;
}
BOTW_EXPORT(0x032d3558, &ctor_HorseWaitAction_032d3558);

void* ctor_NPCLerpAction_03324e1c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102b0bc0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0x39, 0x0u);
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x54));
    return self;
}
BOTW_EXPORT(0x03324e1c, &ctor_NPCLerpAction_03324e1c);

void* ctor_NPCTalkASyncAction_03325cdc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102b0d98u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03325cdc, &ctor_NPCTalkASyncAction_03325cdc);

void* ctor_NPCTalkNoMessageStepperAction_03326e08(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102b0f4cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03326e08, &ctor_NPCTalkNoMessageStepperAction_03326e08);

void* ctor_NPCTalkToPlayerAction_033278c4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102b10bcu);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x033278c4, &ctor_NPCTalkToPlayerAction_033278c4);

void* ctor_NPCWaitAction_03328e18(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102b13acu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03328e18, &ctor_NPCWaitAction_03328e18);

void* ctor_SystemApplyEnvSetAction_0338e228(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102b8224u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0338e228, &ctor_SystemApplyEnvSetAction_0338e228);

void* ctor_BattleDungeonBGMAction_034fd3d4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x10u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d0e60u);
    return self;
}
BOTW_EXPORT(0x034fd3d4, &ctor_BattleDungeonBGMAction_034fd3d4);

void* ctor_CustomDuckingEndAction_034fd69c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x10u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d0f98u);
    return self;
}
BOTW_EXPORT(0x034fd69c, &ctor_CustomDuckingEndAction_034fd69c);

void* ctor_CustomDuckingStartAction_034fd970(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d1120u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x034fd970, &ctor_CustomDuckingStartAction_034fd970);

void* ctor_EventBgmCtrlAction_03500294(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d16e8u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03500294, &ctor_EventBgmCtrlAction_03500294);

void* ctor_EventBgmStartAction_03500a9c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d1828u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03500a9c, &ctor_EventBgmStartAction_03500a9c);

void* ctor_EventBgmStopAction_03501818(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x102d1ac0u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03501818, &ctor_EventBgmStopAction_03501818);

void* ctor_GroupAllowEmitAction_03502958(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d1d7cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03502958, &ctor_GroupAllowEmitAction_03502958);

void* ctor_GroupDisallowEmitAction_03502f88(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d1ec0u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03502f88, &ctor_GroupDisallowEmitAction_03502f88);

void* ctor_KillAllDemoSoundAction_035035b8(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x10u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d2018u);
    return self;
}
BOTW_EXPORT(0x035035b8, &ctor_KillAllDemoSoundAction_035035b8);

void* ctor_ListenerFixPositionAction_035038f0(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d215cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x035038f0, &ctor_ListenerFixPositionAction_035038f0);

void* ctor_ListenerSetModeAction_03503fec(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d22b4u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03503fec, &ctor_ListenerSetModeAction_03503fec);

void* ctor_PlayerEmitEquipmentNoise_03504b08(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d2584u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x03504b08, &ctor_PlayerEmitEquipmentNoise_03504b08);

void* ctor_SceneBgmCtrlAction_035055d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d2988u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x035055d8, &ctor_SceneBgmCtrlAction_035055d8);

void* ctor_SceneSoundCtrlAction_03506da4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d2b70u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x03506da4, &ctor_SceneSoundCtrlAction_03506da4);

void* ctor_SceneSoundKillDuckingAction_03507d4c(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d2cb4u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03507d4c, &ctor_SceneSoundKillDuckingAction_03507d4c);

void* ctor_SceneSoundNotifyTalkAction_03508374(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d2e18u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03508374, &ctor_SceneSoundNotifyTalkAction_03508374);

void* ctor_SceneSoundSetEndProcAction_03508b4c(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d2f64u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03508b4c, &ctor_SceneSoundSetEndProcAction_03508b4c);

void* ctor_SceneSoundSetStartProcAction_03509244(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d30fcu);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x03509244, &ctor_SceneSoundSetStartProcAction_03509244);

void* ctor_SceneSoundStartDuckingAction_03509e6c(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d3240u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x03509e6c, &ctor_SceneSoundStartDuckingAction_03509e6c);

void* ctor_SceneSoundStopDuckingAction_0350a494(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d3384u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0350a494, &ctor_SceneSoundStopDuckingAction_0350a494);

void* ctor_SpotBgmTriggerAction_0350defc(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d3dd0u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x0350defc, &ctor_SpotBgmTriggerAction_0350defc);

void* ctor_StopAllDemoSoundAction_0350e8c4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102d3f30u);
    detail::writeField<f32>(self, 0x10, 0.0f);
    return self;
}
BOTW_EXPORT(0x0350e8c4, &ctor_StopAllDemoSoundAction_0350e8c4);
} // namespace uking::action
