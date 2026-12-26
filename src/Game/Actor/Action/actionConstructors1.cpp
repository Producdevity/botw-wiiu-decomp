// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void* ctor_ActivateAttackSensor_02065e6c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000a5e8u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<u8>(self, 0x58, 0x0u);
    return self;
}
BOTW_EXPORT(0x02065e6c, &ctor_ActivateAttackSensor_02065e6c);

void* ctor_AnimeDrivenTurn_02066600(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000a7e8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, -1.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<u8>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x02066600, &ctor_AnimeDrivenTurn_02066600);

void* ctor_AppearFollowChallenge_020678f4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7d4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1000adb8u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x24), 10u, 0x1cu, 0x0206a8b4u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x13c), 9u, 0x1cu, 0x0206a8b4u);
    detail::writeField<u32>(self, 0x23c, 0x0u);
    detail::writeField<u32>(self, 0x240, 0x0u);
    detail::writeField<u32>(self, 0x238, 0x0u);
    detail::writeField<u32>(self, 0x244, 0x0u);
    detail::writeField<u32>(self, 0x24c, 0x0u);
    detail::writeField<u32>(self, 0x250, 0x0u);
    detail::writeField<u32>(self, 0x248, 0x0u);
    detail::writeField<u32>(self, 0x254, 0x0u);
    detail::writeField<u32>(self, 0x25c, 0x0u);
    detail::writeField<u32>(self, 0x260, 0x0u);
    detail::writeField<u32>(self, 0x258, 0x0u);
    detail::writeField<u32>(self, 0x264, 0x0u);
    detail::writeField<u32>(self, 0x26c, 0x0u);
    detail::writeField<u32>(self, 0x270, 0x0u);
    detail::writeField<u32>(self, 0x268, 0x0u);
    detail::writeField<u32>(self, 0x274, 0x0u);
    detail::writeField<u32>(self, 0x27c, 0x0u);
    detail::writeField<u32>(self, 0x280, 0x0u);
    detail::writeField<u32>(self, 0x278, 0x0u);
    detail::writeField<u32>(self, 0x284, 0x0u);
    detail::writeField<u32>(self, 0x28c, 0x0u);
    detail::writeField<u32>(self, 0x290, 0x0u);
    detail::writeField<u32>(self, 0x288, 0x0u);
    detail::writeField<u32>(self, 0x294, 0x0u);
    detail::writeField<u32>(self, 0x29c, 0x0u);
    detail::writeField<u32>(self, 0x2a0, 0x0u);
    detail::writeField<u32>(self, 0x298, 0x0u);
    detail::writeField<u32>(self, 0x2a4, 0x0u);
    detail::writeField<u8>(self, 0x2aa, 0x0u);
    detail::writeField<u8>(self, 0x2ab, 0x0u);
    detail::writeField<f32>(self, 0x2b0, 0.0f);
    detail::writeField<f32>(self, 0x2ac, 5.0f);
    detail::writeField<u8>(self, 0x2a8, 0x0u);
    detail::writeField<f32>(self, 0x2b8, 0.0f);
    detail::writeField<f32>(self, 0x2b4, 0.0f);
    detail::writeField<u8>(self, 0x2a9, 0x0u);
    detail::writeField<u32>(self, 0x2bc, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c0, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x2c4, detail::readGlobal<u32>(0x10549dd8u));
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x2c8), 17u, 0x4cu, 0x0206a540u);
    return self;
}
BOTW_EXPORT(0x020678f4, &ctor_AppearFollowChallenge_020678f4);

void* ctor_AtAndBodyOnWait_0206b738(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020f1fc4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000b1ccu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0206b738, &ctor_AtAndBodyOnWait_0206b738);

void* ctor_BikeWarpEffectValueSetter_0206bc7c(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1000b35cu);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x24, 1.0f);
    return self;
}
BOTW_EXPORT(0x0206bc7c, &ctor_BikeWarpEffectValueSetter_0206bc7c);

void* ctor_CameraVibrate_0206c764(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000b510u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0xffffffffu);
    return self;
}
BOTW_EXPORT(0x0206c764, &ctor_CameraVibrate_0206c764);

void* ctor_CollaboShootingStarAreaTag_02070650(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000bce8u);
    detail::writeGuestPtr(self, 0x18, 0x1000bdf0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02070650, &ctor_CollaboShootingStarAreaTag_02070650);

void* ctor_CurseRRematchCount_02071440(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000c108u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02071440, &ctor_CurseRRematchCount_02071440);

void* ctor_DemoMotorcyclePutMaterials_02071f68(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000c460u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u16>(self, 0x2a, 0xffffu);
    detail::writeField<u16>(self, 0x26, 0xffffu);
    detail::writeField<u16>(self, 0x20, 0xffffu);
    detail::writeField<u16>(self, 0x24, 0xffffu);
    detail::writeField<u16>(self, 0x28, 0xffffu);
    detail::writeField<u16>(self, 0x22, 0xffffu);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x2c), 5u, 0x4u, 0x020736b4u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<f32>(self, 0x40, 0.0f);
    return self;
}
BOTW_EXPORT(0x02071f68, &ctor_DemoMotorcyclePutMaterials_02071f68);

void* ctor_DgnObjDLCSpurGearB01_02075db0(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0224dc30u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000cb1cu);
    detail::writeField<u32>(self, 0x4c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x54, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02075db0, &ctor_DgnObjDLCSpurGearB01_02075db0);

void* ctor_DgnObj_DLC_CogWheel_ASPlay_02076118(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1000cc68u);
    return self;
}
BOTW_EXPORT(0x02076118, &ctor_DgnObj_DLC_CogWheel_ASPlay_02076118);

void* ctor_DungeonMoveReset_02077348(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000d3e0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<u32>(self, 0x48, 0xffffffffu);
    detail::writeField<u8>(self, 0x4c, 0x0u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02077348, &ctor_DungeonMoveReset_02077348);

void* ctor_ExpandSensorSlowly_020790f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000d8e4u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x0362a3d4u, detail::addOffset(self, 0x24));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x80, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x84, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x88, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x8c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x90, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x94, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0xa9, 0x0u);
    detail::writeField<u32>(self, 0x98, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0xa8, 0x0u);
    detail::writeField<f32>(self, 0xa0, 1.0f);
    detail::writeField<f32>(self, 0x9c, 1.0f);
    detail::writeField<f32>(self, 0xa4, 1.0f);
    return self;
}
BOTW_EXPORT(0x020790f4, &ctor_ExpandSensorSlowly_020790f4);

void* ctor_FollowIgniteToBonePos_0207afc0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x9cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020eb910u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000dd98u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    detail::writeGuestPtr(self, 0x64, 0x10263a00u);
    detail::writeGuestPtr(self, 0x68, 0x10263910u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    botw::abi::call<void>(0x02092e4cu, detail::addOffset(self, 0x70), self);
    return self;
}
BOTW_EXPORT(0x0207afc0, &ctor_FollowIgniteToBonePos_0207afc0);

void* ctor_ForceSystemFadeOut_0207bb5c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1000e050u);
    return self;
}
BOTW_EXPORT(0x0207bb5c, &ctor_ForceSystemFadeOut_0207bb5c);

void* ctor_IchigekiHeartDecrease_0207eb98(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1000ea10u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    return self;
}
BOTW_EXPORT(0x0207eb98, &ctor_IchigekiHeartDecrease_0207eb98);

void* ctor_KillSelectActor_02080fe4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000f220u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02080fe4, &ctor_KillSelectActor_02080fe4);

void* ctor_LandTeleportConsiderCameraDir_0208216c(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022cc034u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000f394u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x80, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x84, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x88, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x0208216c, &ctor_LandTeleportConsiderCameraDir_0208216c);

void* ctor_MotorcycleAppear_02082b28(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1000f624u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02082b28, &ctor_MotorcycleAppear_02082b28);

void* ctor_MotorcycleDisappear_02083228(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1000f7c0u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02083228, &ctor_MotorcycleDisappear_02083228);

void* ctor_MotorcycleWaitForEvent_02086758(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1000feb0u);
    return self;
}
BOTW_EXPORT(0x02086758, &ctor_MotorcycleWaitForEvent_02086758);

void* ctor_MoveToTargetDir_02086e8c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022ff980u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100101bcu);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02086e8c, &ctor_MoveToTargetDir_02086e8c);

void* ctor_PriestBossAimBeam_02088c20(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xf8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10010a4cu);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    botw::abi::call<void>(0x02b12098u, detail::addOffset(self, 0x40));
    detail::writeField<u8>(self, 0xe4, 0x0u);
    detail::writeField<u32>(self, 0xe8, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0xec, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0xf4, 0x0u);
    detail::writeField<u32>(self, 0xf0, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02088c20, &ctor_PriestBossAimBeam_02088c20);

void* ctor_PriestBossAimBeamWithAS_02089b20(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x104u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02088c20u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10010bccu);
    detail::writeGuestPtr(self, 0xfc, 0x10263910u);
    detail::writeGuestPtr(self, 0xf8, 0x10263a00u);
    detail::writeField<u8>(self, 0x100, 0x0u);
    return self;
}
BOTW_EXPORT(0x02089b20, &ctor_PriestBossAimBeamWithAS_02089b20);

void* ctor_PriestBossBeamMove_02089f54(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10010e5cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549df4u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549df8u));
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dfcu));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x80, 0.5f);
    detail::writeField<u8>(self, 0x9a, 0x0u);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<u8>(self, 0x9c, 0x0u);
    detail::writeField<u8>(self, 0x99, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0x98, 0x0u);
    detail::writeField<u8>(self, 0x9b, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    return self;
}
BOTW_EXPORT(0x02089f54, &ctor_PriestBossBeamMove_02089f54);

void* ctor_PriestBossBlownOff_0208baf8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xd8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0211ba28u, self, arg);
    detail::writeField<u8>(self, 0xd4, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10010fc0u);
    return self;
}
BOTW_EXPORT(0x0208baf8, &ctor_PriestBossBlownOff_0208baf8);

void* ctor_PriestBossClonesSpawnForDemo_0208bfd8(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100111ccu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0xffffffffu);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u8>(self, 0x58, 0x0u);
    detail::writeField<u8>(self, 0x5a, 0x1u);
    detail::writeField<u8>(self, 0x59, 0x1u);
    detail::writeField<u32>(self, 0x50, 0x1u);
    detail::writeField<u8>(self, 0x5c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0208bfd8, &ctor_PriestBossClonesSpawnForDemo_0208bfd8);

void* ctor_PriestBossShadowCloneVanish_0208fcec(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02362f4cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10011644u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<f32>(self, 0x20, -1.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x0208fcec, &ctor_PriestBossShadowCloneVanish_0208fcec);

void* ctor_PriestBossSideMove_020902cc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022f88ccu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100117e0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeGuestPtr(self, 0x9c, 0x10263910u);
    detail::writeGuestPtr(self, 0x98, 0x10263a00u);
    detail::writeField<u32>(self, 0xa0, 0x1u);
    return self;
}
BOTW_EXPORT(0x020902cc, &ctor_PriestBossSideMove_020902cc);

void* ctor_PriestBossSlowWarpMove_02090884(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022f88ccu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10011968u);
    detail::writeGuestPtr(self, 0x94, 0x10263910u);
    detail::writeGuestPtr(self, 0x90, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02090884, &ctor_PriestBossSlowWarpMove_02090884);

void* ctor_SandwichDetectionAreaTagSimple_020915c4(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10011d28u);
    detail::writeGuestPtr(self, 0x18, 0x10011e48u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x25, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x020915c4, &ctor_SandwichDetectionAreaTagSimple_020915c4);

void* ctor_SetChemicalWeaponPower_02091988(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0xffffffffu);
    detail::writeGuestPtr(self, 0xc, 0x10011f74u);
    return self;
}
BOTW_EXPORT(0x02091988, &ctor_SetChemicalWeaponPower_02091988);

void* ctor_WarpEffectValueSetter_02093070(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1001271cu);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x24, 1.0f);
    return self;
}
BOTW_EXPORT(0x02093070, &ctor_WarpEffectValueSetter_02093070);

void* ctor_AddAutoPlacementCreator_020b3ecc(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10014f64u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x020b3ecc, &ctor_AddAutoPlacementCreator_020b3ecc);

void* ctor_AddNoUseTerritoryCounter_020b4630(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100150e4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, detail::readField<u32>(self, 0x0));
    detail::writeField<u32>(self, 0x20, 0xffffffffu);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<f32>(self, 0x2c, -1.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<u32>(self, 0x34, 0x0u);
    return self;
}
BOTW_EXPORT(0x020b4630, &ctor_AddNoUseTerritoryCounter_020b4630);

void* ctor_AdvanceTime_020b5024(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10015488u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x020b5024, &ctor_AdvanceTime_020b5024);

void* ctor_AirOctaFloat_020b5f9c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x170u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020ba764u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100156d8u);
    botw::abi::call<void>(0x03127270u, detail::addOffset(self, 0x144));
    detail::writeField<f32>(self, 0x164, 0.0f);
    detail::writeField<f32>(self, 0x16c, 0.0f);
    detail::writeField<f32>(self, 0x168, 0.0f);
    return self;
}
BOTW_EXPORT(0x020b5f9c, &ctor_AirOctaFloat_020b5f9c);

void* ctor_AirOctaMoveBase_020ba764(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x138u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10015b54u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x44, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x48, detail::readGlobal<u32>(0x10549dd8u));
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0x4c));
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0xc0));
    detail::writeField<u32>(self, 0x134, 0x0u);
    return self;
}
BOTW_EXPORT(0x020ba764, &ctor_AirOctaMoveBase_020ba764);

void* ctor_AirOctaReactionKorog_020bc168(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10015e40u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x020bc168, &ctor_AirOctaReactionKorog_020bc168);

void* ctor_AnimalEatAction_020c2a28(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10017228u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x24, -1.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    return self;
}
BOTW_EXPORT(0x020c2a28, &ctor_AnimalEatAction_020c2a28);

void* ctor_AnimalMoveBase_020c5dec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10017c28u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x1u);
    return self;
}
BOTW_EXPORT(0x020c5dec, &ctor_AnimalMoveBase_020c5dec);

void* ctor_AnimalMoveStraightTimed_020c7224(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10017e50u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, -1.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    return self;
}
BOTW_EXPORT(0x020c7224, &ctor_AnimalMoveStraightTimed_020c7224);

void* ctor_AnimalPlayASAndKeepOnGround_020c82f0(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0235722cu, self, arg);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10018320u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    return self;
}
BOTW_EXPORT(0x020c82f0, &ctor_AnimalPlayASAndKeepOnGround_020c82f0);

void* ctor_AnimalTurn_020c91a0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0235722cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10018644u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    return self;
}
BOTW_EXPORT(0x020c91a0, &ctor_AnimalTurn_020c91a0);

void* ctor_AnimMatrixDriven_020ca1a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001884cu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u8>(self, 0x2d, 0x0u);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x020ca1a4, &ctor_AnimMatrixDriven_020ca1a4);

void* ctor_AnimTimingAttackMove_020cbadc(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10018a5cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x30));
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u8>(self, 0x40, 0x0u);
    detail::writeField<u8>(self, 0x42, 0x1u);
    detail::writeField<u8>(self, 0x41, 0x1u);
    return self;
}
BOTW_EXPORT(0x020cbadc, &ctor_AnimTimingAttackMove_020cbadc);

void* ctor_AnmDamage_020ce320(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022c5338u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100190f0u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x020ce320, &ctor_AnmDamage_020ce320);

void* ctor_AnmDrivenHoverTurn_020cff78(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020cf4c0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10019730u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x64, 0.0f);
    return self;
}
BOTW_EXPORT(0x020cff78, &ctor_AnmDrivenHoverTurn_020cff78);

void* ctor_AnmDrivenMoveAttack_020d0a48(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022fa35cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100198b0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    return self;
}
BOTW_EXPORT(0x020d0a48, &ctor_AnmDrivenMoveAttack_020d0a48);

void* ctor_AnmToRagdollDie_020d29a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10019e7cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 1.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<u8>(self, 0x39, 0x1u);
    return self;
}
BOTW_EXPORT(0x020d29a8, &ctor_AnmToRagdollDie_020d29a8);

void* ctor_AnmUpDownMove_020d3718(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10019ffcu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x30));
    return self;
}
BOTW_EXPORT(0x020d3718, &ctor_AnmUpDownMove_020d3718);

void* ctor_AppearFullPouchInfo_020d4e7c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001a628u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x020d4e7c, &ctor_AppearFullPouchInfo_020d4e7c);

void* ctor_AppearGameOver_020d5628(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x1001a784u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x020d5628, &ctor_AppearGameOver_020d5628);

void* ctor_AppearNumTargets_020da370(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001b0d4u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x020da370, &ctor_AppearNumTargets_020da370);

void* ctor_ApplyHorizontalImpulse_020dab1c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1001b24cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x020dab1c, &ctor_ApplyHorizontalImpulse_020dab1c);

void* ctor_ApplyMoveImpulse_020db3fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1001b3c0u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x19, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x020db3fc, &ctor_ApplyMoveImpulse_020db3fc);

void* ctor_ApplyMoveTrigger_020dc000(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1001b534u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    botw::abi::call<void>(0x03127270u, detail::addOffset(self, 0x20));
    detail::writeField<u8>(self, 0x40, 0x0u);
    return self;
}
BOTW_EXPORT(0x020dc000, &ctor_ApplyMoveTrigger_020dc000);

void* ctor_AreaActorObserveByActorTag_020dc894(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ff84u, self, arg);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1001b69cu);
    detail::writeGuestPtr(self, 0x18, 0x1001b7ccu);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x020dc894, &ctor_AreaActorObserveByActorTag_020dc894);

void* ctor_AreaActorObserveByGroup_020dce4c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ff84u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001b904u);
    detail::writeGuestPtr(self, 0x18, 0x1001ba3cu);
    botw::abi::call<void>(0x02022554u, detail::addOffset(self, 0x34), 0x50u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x34), 5u, 0x10u, 0x020dd314u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    return self;
}
BOTW_EXPORT(0x020dce4c, &ctor_AreaActorObserveByGroup_020dce4c);

void* ctor_AreaBottomTag_020dda68(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001bc78u);
    detail::writeGuestPtr(self, 0x18, 0x1001bd90u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x020dda68, &ctor_AreaBottomTag_020dda68);

void* ctor_AreaFireObserve_020ddf34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x03280f5cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001be98u);
    detail::writeGuestPtr(self, 0x18, 0x1001bfb0u);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x020ddf34, &ctor_AreaFireObserve_020ddf34);

void* ctor_AreaInOutSendMessage_020dea04(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001c094u);
    detail::writeGuestPtr(self, 0x18, 0x1001c1c4u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x20), 2u, 0x8u, 0x020defbcu);
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    return self;
}
BOTW_EXPORT(0x020dea04, &ctor_AreaInOutSendMessage_020dea04);

void* ctor_ArrowShootMoveForLargeObject_020e834c(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x108u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020e26fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001cec0u);
    detail::writeField<u32>(self, 0xf4, 0x0u);
    detail::writeGuestPtr(self, 0xfc, 0x10263910u);
    detail::writeGuestPtr(self, 0xf8, 0x10263a00u);
    detail::writeField<u32>(self, 0x100, 0x0u);
    detail::writeField<u8>(self, 0x104, 0x0u);
    return self;
}
BOTW_EXPORT(0x020e834c, &ctor_ArrowShootMoveForLargeObject_020e834c);

void* ctor_AscendingCurrent_020ea474(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1001d4dcu);
    botw::abi::call<void>(0x0366fde4u, detail::addOffset(self, 0x14));
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x020ea474, &ctor_AscendingCurrent_020ea474);

void* ctor_ASPlaySimpleAnmDriven_020ed070(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001dab0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x020ed070, &ctor_ASPlaySimpleAnmDriven_020ed070);

void* ctor_AssassinBossIronBallAppear_020edab8(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001ddb4u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    return self;
}
BOTW_EXPORT(0x020edab8, &ctor_AssassinBossIronBallAppear_020edab8);

void* ctor_AssassinBossIronBallAtkWithRot_020ef198(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020ef940u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001df38u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    botw::abi::call<void>(0x02442680u, detail::addOffset(self, 0x48), self);
    detail::writeField<u8>(self, 0x94, 0x1u);
    return self;
}
BOTW_EXPORT(0x020ef198, &ctor_AssassinBossIronBallAtkWithRot_020ef198);

void* ctor_AssassinBossIronMagicChargeShot_020f0bd4(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001e448u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    return self;
}
BOTW_EXPORT(0x020f0bd4, &ctor_AssassinBossIronMagicChargeShot_020f0bd4);

void* ctor_AtOnWaitNoHitRope_020f25b8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020f1fc4u, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x1001e6fcu);
    return self;
}
BOTW_EXPORT(0x020f25b8, &ctor_AtOnWaitNoHitRope_020f25b8);

void* ctor_Attack_020f2964(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02402068u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001e890u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    botw::abi::call<void>(0x02441ec8u, detail::addOffset(self, 0x20), self);
    return self;
}
BOTW_EXPORT(0x020f2964, &ctor_Attack_020f2964);

void* ctor_AttackJumpToTarget_020f2e58(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xc8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022bff5cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001eabcu);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeField<u32>(self, 0xa0, 0x0u);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeField<u32>(self, 0xb0, 0x0u);
    detail::writeField<u32>(self, 0xa8, 0x0u);
    detail::writeGuestPtr(self, 0xb4, 0x1001e9f0u);
    detail::writeField<u32>(self, 0xac, 0x0u);
    detail::writeField<u32>(self, 0xa4, 0x0u);
    detail::writeField<u8>(self, 0xb8, 0x0u);
    detail::writeGuestPtr(self, 0xb4, 0x101b21bcu);
    detail::writeField<f32>(self, 0xbc, 0.0f);
    detail::writeField<f32>(self, 0xc4, 0.0f);
    detail::writeField<f32>(self, 0xc0, 0.0f);
    return self;
}
BOTW_EXPORT(0x020f2e58, &ctor_AttackJumpToTarget_020f2e58);

void* ctor_AttackPartBind_020f3828(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xc8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020f2964u, self, arg);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1001ecfcu);
    botw::abi::call<void>(0x02441848u, detail::addOffset(self, 0x70), self);
    detail::writeGuestPtr(self, 0xc4, 0x10263910u);
    detail::writeGuestPtr(self, 0xc0, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x020f3828, &ctor_AttackPartBind_020f3828);

void* ctor_BackFlip_020f7694(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020eb910u, self, arg);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1001f95cu);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u8>(self, 0x89, 0x0u);
    detail::writeField<u8>(self, 0x88, 0x0u);
    return self;
}
BOTW_EXPORT(0x020f7694, &ctor_BackFlip_020f7694);

void* ctor_BackWalkWithAS_02100970(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x90u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0230afecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100210f0u);
    detail::writeGuestPtr(self, 0x8c, 0x10263910u);
    detail::writeGuestPtr(self, 0x88, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02100970, &ctor_BackWalkWithAS_02100970);

void* ctor_Balloon_02100e10(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021016f8u, self, arg);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100212b4u);
    detail::writeGuestPtr(self, 0x9c, 0x10263910u);
    detail::writeGuestPtr(self, 0x98, 0x10263a00u);
    detail::writeField<u32>(self, 0xa0, 0x0u);
    detail::writeField<u32>(self, 0xa4, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0xa8));
    return self;
}
BOTW_EXPORT(0x02100e10, &ctor_Balloon_02100e10);

void* ctor_BattleCloseExplosivesAvoidRun_02108060(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0210da34u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10022688u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeGuestPtr(self, 0x8c, 0x100225b8u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writePtr(self, 0x90, self);
    detail::writeGuestPtr(self, 0x8c, 0x10022660u);
    return self;
}
BOTW_EXPORT(0x02108060, &ctor_BattleCloseExplosivesAvoidRun_02108060);

void* ctor_BattleCloseExplosivesGuardRun_02109378(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02108060u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10022848u);
    return self;
}
BOTW_EXPORT(0x02109378, &ctor_BattleCloseExplosivesGuardRun_02109378);

void* ctor_BattleCloseLevelFlyMove_02109d68(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0210a0acu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10022d34u);
    detail::writeGuestPtr(self, 0xac, 0x10263910u);
    detail::writeGuestPtr(self, 0xa8, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02109d68, &ctor_BattleCloseLevelFlyMove_02109d68);

void* ctor_BattleCloseSlippedWalk_0210e1a8(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0210de0cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100239f0u);
    detail::writeGuestPtr(self, 0x74, 0x10263910u);
    detail::writeGuestPtr(self, 0x70, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0210e1a8, &ctor_BattleCloseSlippedWalk_0210e1a8);

void* ctor_BattleHover_0210e8c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0229fbf8u, self, arg);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10023d6cu);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x0210e8c0, &ctor_BattleHover_0210e8c0);

void* ctor_BattleLevelFlyMove_0210f0c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0210f404u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10023eb8u);
    detail::writeGuestPtr(self, 0xa8, 0x10263910u);
    detail::writeGuestPtr(self, 0xa4, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0210f0c0, &ctor_BattleLevelFlyMove_0210f0c0);

void* ctor_BeamMove_02110818(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100243c8u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549df4u));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549df8u));
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dfcu));
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<u8>(self, 0x3f, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u8>(self, 0x3c, 0x0u);
    detail::writeField<u8>(self, 0x3e, 0x0u);
    detail::writeField<u8>(self, 0x3d, 0x0u);
    return self;
}
BOTW_EXPORT(0x02110818, &ctor_BeamMove_02110818);

void* ctor_BeeAttack_02113bfc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x9cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021da4f4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10024e4cu);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02113bfc, &ctor_BeeAttack_02113bfc);

void* ctor_BeeDamaged_02114224(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10025064u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    return self;
}
BOTW_EXPORT(0x02114224, &ctor_BeeDamaged_02114224);

void* ctor_BeginObservation_02114fa8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10025440u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02114fa8, &ctor_BeginObservation_02114fa8);

void* ctor_BindActionForManyActor_02117438(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x03261350u, self, arg);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10025a00u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x94));
    detail::writeField<u8>(self, 0xa0, 0x0u);
    return self;
}
BOTW_EXPORT(0x02117438, &ctor_BindActionForManyActor_02117438);

void* ctor_BindParentAction_021188ac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x03261350u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10025e9cu);
    detail::writeGuestPtr(self, 0x90, 0x10263910u);
    detail::writeGuestPtr(self, 0x8c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021188ac, &ctor_BindParentAction_021188ac);

void* ctor_BlownOff_0211ba28(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xd4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0236aa4cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10026678u);
    detail::writeField<u32>(self, 0xb0, 0x0u);
    detail::writeField<u32>(self, 0xac, 0x0u);
    detail::writeField<u32>(self, 0xb4, 0x0u);
    detail::writeField<u32>(self, 0xc4, 0x0u);
    detail::writeField<u32>(self, 0xbc, 0x0u);
    detail::writeGuestPtr(self, 0xc8, 0x100265f0u);
    detail::writeField<u32>(self, 0xc0, 0x0u);
    detail::writeField<u32>(self, 0xb8, 0x0u);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    detail::writeField<u8>(self, 0xd0, 0x1u);
    detail::writeGuestPtr(self, 0xc8, 0x101b1cccu);
    return self;
}
BOTW_EXPORT(0x0211ba28, &ctor_BlownOff_0211ba28);

void* ctor_BowChildCreate_02126940(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10027a88u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x18));
    return self;
}
BOTW_EXPORT(0x02126940, &ctor_BowChildCreate_02126940);

void* ctor_BowChildDeviceAppear_021273c0(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10027bf4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    return self;
}
BOTW_EXPORT(0x021273c0, &ctor_BowChildDeviceAppear_021273c0);

void* ctor_BrightBowSlowFall_0212e474(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002863cu);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x68, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0x70, 0x0u);
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x78, 0.0f);
    detail::writeField<u8>(self, 0x71, 0x0u);
    detail::writeField<f32>(self, 0x74, 0.0f);
    return self;
}
BOTW_EXPORT(0x0212e474, &ctor_BrightBowSlowFall_0212e474);

void* ctor_BulletVertivalRotateOwner_0212f494(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100287ecu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x28));
    detail::writeField<u8>(self, 0x3c, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    return self;
}
BOTW_EXPORT(0x0212f494, &ctor_BulletVertivalRotateOwner_0212f494);

void* ctor_CalcVecLengthToGameData_0213062c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10028b50u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0213062c, &ctor_CalcVecLengthToGameData_0213062c);

void* ctor_CapturedActElectricParalyisis_02131850(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0218136cu, self, arg);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10028f78u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    return self;
}
BOTW_EXPORT(0x02131850, &ctor_CapturedActElectricParalyisis_02131850);

void* ctor_CapturedActFreeze_02131e2c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02231908u, self, arg);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10029118u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    return self;
}
BOTW_EXPORT(0x02131e2c, &ctor_CapturedActFreeze_02131e2c);

void* ctor_Catch_0213410c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10029820u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x48));
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x54));
    detail::writeField<u8>(self, 0x61, 0x0u);
    detail::writeField<u8>(self, 0x60, 0x0u);
    return self;
}
BOTW_EXPORT(0x0213410c, &ctor_Catch_0213410c);

void* ctor_ChangeEmotion_021359fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10029c28u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021359fc, &ctor_ChangeEmotion_021359fc);

void* ctor_ChangeEnvForEnduranceDungeon_02136314(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x1u);
    detail::writeGuestPtr(self, 0xc, 0x10029e20u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02136314, &ctor_ChangeEnvForEnduranceDungeon_02136314);

void* ctor_ChangePosture_0213713c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002a0a4u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0213713c, &ctor_ChangePosture_0213713c);

void* ctor_ChangePostureWithAS_02137724(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002a270u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02137724, &ctor_ChangePostureWithAS_02137724);

void* ctor_ChangeScene_02138574(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02139884u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002a5d0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeField<u8>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02138574, &ctor_ChangeScene_02138574);

void* ctor_ChangeScheduleAnchor_0213c094(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002ac00u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0213c094, &ctor_ChangeScheduleAnchor_0213c094);

void* ctor_ChangeWeaponEquipState_0213cba4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002adb0u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0213cba4, &ctor_ChangeWeaponEquipState_0213cba4);

void* ctor_CheckExistenceOfParticipant_0213d7dc(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002b158u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0213d7dc, &ctor_CheckExistenceOfParticipant_0213d7dc);

void* ctor_ChemicalElectricWaterBall_0213f388(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xe8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0213edc4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002b688u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<f32>(self, 0x70, -1.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<u8>(self, 0x74, 0x0u);
    botw::abi::call<void>(0x02b048e4u, detail::addOffset(self, 0x78));
    detail::writeGuestPtr(self, 0xd4, 0x1002b598u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0xd8));
    detail::writeField<u8>(self, 0xe5, 0x0u);
    detail::writeField<u8>(self, 0xe4, 0x0u);
    detail::writeGuestPtr(self, 0xd4, 0x1002b5b8u);
    return self;
}
BOTW_EXPORT(0x0213f388, &ctor_ChemicalElectricWaterBall_0213f388);

void* ctor_Chemicalward_0214281c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x104u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002bf38u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0x48));
    detail::writeField<u16>(self, 0xbe, 0xffffu);
    detail::writeField<u16>(self, 0xbc, 0xffffu);
    detail::writeField<u32>(self, 0xf0, 0xffffffffu);
    detail::writeField<f32>(self, 0x100, 0.0f);
    detail::writeField<f32>(self, 0xf4, 0.0f);
    detail::writeField<f32>(self, 0xfc, 0.0f);
    detail::writeField<f32>(self, 0xf8, 0.0f);
    return self;
}
BOTW_EXPORT(0x0214281c, &ctor_Chemicalward_0214281c);

void* ctor_ChuchuCommonDownTimer_02143f24(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x1002c0c4u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02143f24, &ctor_ChuchuCommonDownTimer_02143f24);

void* ctor_ClosePouchAddStockNum_021468f4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1002cb54u);
    return self;
}
BOTW_EXPORT(0x021468f4, &ctor_ClosePouchAddStockNum_021468f4);

void* ctor_CollaboShootingStarBrightTower_0214717c(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1002ce34u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0214717c, &ctor_CollaboShootingStarBrightTower_0214717c);

void* ctor_CollaboShootingStartFlying_021477a8(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002d04cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    return self;
}
BOTW_EXPORT(0x021477a8, &ctor_CollaboShootingStartFlying_021477a8);

void* ctor_ControlBombEffect_021489e8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002d194u);
    detail::writeGuestPtr(self, 0x18, 0x1002d2a4u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021489e8, &ctor_ControlBombEffect_021489e8);

void* ctor_ControllerRumble_02148d30(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1002d374u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x1u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02148d30, &ctor_ControllerRumble_02148d30);

void* ctor_CopyMapPinPosition_021493cc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1002d50cu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021493cc, &ctor_CopyMapPinPosition_021493cc);

void* ctor_CreateAndReplaceAssassin_0214ad94(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1002d994u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x0214ad94, &ctor_CreateAndReplaceAssassin_0214ad94);

void* ctor_CreateGanonChemicalPillar_0214ce98(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002e0d8u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2c));
    return self;
}
BOTW_EXPORT(0x0214ce98, &ctor_CreateGanonChemicalPillar_0214ce98);

void* ctor_DamageTurnByWeakPoint_0214fb34(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002e944u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x0214fb34, &ctor_DamageTurnByWeakPoint_0214fb34);

void* ctor_DefeatedHugeEnemyCount_02151180(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1002ef64u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x02151180, &ctor_DefeatedHugeEnemyCount_02151180);

void* ctor_DeleteInGround_02151ea8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002f32cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02151ea8, &ctor_DeleteInGround_02151ea8);

void* ctor_DeletePorchItemIncludeEquip_021524bc(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1002f48cu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u8>(self, 0x1d, 0x0u);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021524bc, &ctor_DeletePorchItemIncludeEquip_021524bc);

void* ctor_DemoBeastGanonGrudgeDrop_02153ca8(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002f8b8u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x28));
    detail::writeField<u8>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    return self;
}
BOTW_EXPORT(0x02153ca8, &ctor_DemoBeastGanonGrudgeDrop_02153ca8);

void* ctor_DemoCookPotCook_021550a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x130u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002fd60u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x24));
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x44));
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x64));
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x84), 5u, 0x20u, 0x039886b4u);
    detail::writeField<u8>(self, 0x12c, 0x0u);
    detail::writeField<u32>(self, 0x124, 0x0u);
    detail::writeField<u32>(self, 0x128, 0x0u);
    return self;
}
BOTW_EXPORT(0x021550a8, &ctor_DemoCookPotCook_021550a8);

void* ctor_DemoEnemyReset_02156e18(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x1u);
    detail::writeGuestPtr(self, 0xc, 0x10030014u);
    return self;
}
BOTW_EXPORT(0x02156e18, &ctor_DemoEnemyReset_02156e18);

void* ctor_DemoForceSetPlayerSavePosAngle_02157830(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10030374u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02157830, &ctor_DemoForceSetPlayerSavePosAngle_02157830);

void* ctor_DemoGetItemAnimStop_021583b4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x031123d0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100304e4u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021583b4, &ctor_DemoGetItemAnimStop_021583b4);

void* ctor_DemoKokkoAngry_02158d70(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003081cu);
    detail::writeField<f32>(self, 0x14, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02158d70, &ctor_DemoKokkoAngry_02158d70);

void* ctor_DemoNoAnimDrivenTurn_02159424(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x90u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02226da4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10030994u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeGuestPtr(self, 0x80, 0x10263a00u);
    detail::writeGuestPtr(self, 0x84, 0x10263910u);
    detail::writeGuestPtr(self, 0x88, 0x10263a00u);
    detail::writeGuestPtr(self, 0x8c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02159424, &ctor_DemoNoAnimDrivenTurn_02159424);

void* ctor_DemoTurnToActor_0215a9d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x03117e40u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10030cf0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x44));
    return self;
}
BOTW_EXPORT(0x0215a9d0, &ctor_DemoTurnToActor_0215a9d0);

void* ctor_DieAnm_0215fd0c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10031b7cu);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0215fd0c, &ctor_DieAnm_0215fd0c);

void* ctor_DieAnmKnockBack_0216058c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022c5338u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10031e90u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeGuestPtr(self, 0x68, 0x10263910u);
    detail::writeGuestPtr(self, 0x64, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0216058c, &ctor_DieAnmKnockBack_0216058c);

void* ctor_DieHomeRun_02160b10(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xecu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0215f9a0u, self, arg);
    detail::writeField<u32>(self, 0xd4, 0x0u);
    detail::writeField<u32>(self, 0xd8, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10032050u);
    detail::writeField<u32>(self, 0xdc, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0xe0, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0xe8, 0.0f);
    detail::writeField<u32>(self, 0xe4, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02160b10, &ctor_DieHomeRun_02160b10);

void* ctor_DirectToWindDirection_02161050(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10032284u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02161050, &ctor_DirectToWindDirection_02161050);

void* ctor_DoorOpenAndClose_02163a88(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10032dd0u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02163a88, &ctor_DoorOpenAndClose_02163a88);

void* ctor_DownloadAlbum_021649f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003310cu);
    return self;
}
BOTW_EXPORT(0x021649f8, &ctor_DownloadAlbum_021649f8);

void* ctor_DownloadPictureBook_02164eb0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10033250u);
    return self;
}
BOTW_EXPORT(0x02164eb0, &ctor_DownloadPictureBook_02164eb0);

void* ctor_DownloadShiekSensor_02165b34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100334e8u);
    return self;
}
BOTW_EXPORT(0x02165b34, &ctor_DownloadShiekSensor_02165b34);

void* ctor_DownloadShiekSensorMoveIcon_02165fe8(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003362cu);
    return self;
}
BOTW_EXPORT(0x02165fe8, &ctor_DownloadShiekSensorMoveIcon_02165fe8);

void* ctor_DragonChemicalBall_021681c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10033cccu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    return self;
}
BOTW_EXPORT(0x021681c0, &ctor_DragonChemicalBall_021681c0);

void* ctor_DragonFixPlacement_02169134(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0233c77cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10033f38u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u8>(self, 0x58, 0x0u);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<u8>(self, 0x59, 0x0u);
    return self;
}
BOTW_EXPORT(0x02169134, &ctor_DragonFixPlacement_02169134);

void* ctor_DragonItemShootUp_0216b4f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100343dcu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<u8>(self, 0x31, 0x0u);
    return self;
}
BOTW_EXPORT(0x0216b4f8, &ctor_DragonItemShootUp_0216b4f8);

void* ctor_DragonReleaseGrudgeForDemo_0216f0ac(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0216e6e4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10034b88u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<f32>(self, 0x94, 0.0f);
    return self;
}
BOTW_EXPORT(0x0216f0ac, &ctor_DragonReleaseGrudgeForDemo_0216f0ac);

void* ctor_DropBreakWeaponUnEquiped_02170264(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10034f5cu);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02170264, &ctor_DropBreakWeaponUnEquiped_02170264);

void* ctor_DropWeapon_02170a78(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003529cu);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02170a78, &ctor_DropWeapon_02170a78);

void* ctor_DrowningDeath_02171394(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10035454u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x18));
    detail::writeField<u8>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02171394, &ctor_DrowningDeath_02171394);

void* ctor_DungeonEntranceASPlay_02171fb8(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0233c77cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10035720u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02171fb8, &ctor_DungeonEntranceASPlay_02171fb8);

void* ctor_DungeonMove_0217257c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100358f8u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u8>(self, 0x58, 0x0u);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<u32>(self, 0x54, 0xffffffffu);
    detail::writeField<f32>(self, 0x44, 0.0f);
    return self;
}
BOTW_EXPORT(0x0217257c, &ctor_DungeonMove_0217257c);

void* ctor_DungeonRotateBase_02175ddc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10036318u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549df0u));
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u8>(self, 0x6d, 0x0u);
    detail::writeField<u8>(self, 0x6c, 0x0u);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<f32>(self, 0x78, 100.0f);
    detail::writeField<f32>(self, 0x74, 100.0f);
    detail::writeField<f32>(self, 0x70, 1.0f);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0xffffffffu);
    detail::writeField<u8>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    return self;
}
BOTW_EXPORT(0x02175ddc, &ctor_DungeonRotateBase_02175ddc);

void* ctor_DungeonRotateSymmetry_0217a728(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10036bf0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0x51, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0xffffffffu);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u8>(self, 0x52, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u8>(self, 0x50, 0x0u);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    return self;
}
BOTW_EXPORT(0x0217a728, &ctor_DungeonRotateSymmetry_0217a728);

void* ctor_DynamicAttackPowerExplode_0217b624(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0217df34u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10036d74u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    return self;
}
BOTW_EXPORT(0x0217b624, &ctor_DynamicAttackPowerExplode_0217b624);

void* ctor_DynamicFireWood_0217baf8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021d0a38u, self, arg);
    detail::writeField<u8>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10036efcu);
    return self;
}
BOTW_EXPORT(0x0217baf8, &ctor_DynamicFireWood_0217baf8);

void* ctor_EatWithAS_0217db34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0217bf64u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10037798u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0217db34, &ctor_EatWithAS_0217db34);

void* ctor_ElectricCableEnergized_02180c00(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10037ff0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x02180c00, &ctor_ElectricCableEnergized_02180c00);

void* ctor_ElectricParalysis_0218136c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10038348u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0218136c, &ctor_ElectricParalysis_0218136c);

void* ctor_EmitElectricWaterBall_02182598(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10038734u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x18));
    return self;
}
BOTW_EXPORT(0x02182598, &ctor_EmitElectricWaterBall_02182598);

void* ctor_EndChangeableASPlay_02182e2c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100388a8u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02182e2c, &ctor_EndChangeableASPlay_02182e2c);

void* ctor_EnemyAreaInOutSendMessage_02183398(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020dea04u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10038a0cu);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeGuestPtr(self, 0x18, 0x10038b44u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02183398, &ctor_EnemyAreaInOutSendMessage_02183398);

void* ctor_EnemyChangeWeapon_02183848(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10038ca4u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x18), 2u, 0x20u, 0x03127270u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0xffffffffu);
    detail::writeField<u32>(self, 0x58, 0xffffffffu);
    return self;
}
BOTW_EXPORT(0x02183848, &ctor_EnemyChangeWeapon_02183848);

void* ctor_EnemyRigidBodyDie_02188828(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02188fa4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100398d8u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02188828, &ctor_EnemyRigidBodyDie_02188828);

void* ctor_EnemyRigidBodyFreeFallDie_021898f8(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02188fa4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10039becu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021898f8, &ctor_EnemyRigidBodyFreeFallDie_021898f8);

void* ctor_EnemyRigidBodySpinDie_02189cdc(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02188fa4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10039dacu);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u8>(self, 0x2c, 0x1u);
    return self;
}
BOTW_EXPORT(0x02189cdc, &ctor_EnemyRigidBodySpinDie_02189cdc);

void* ctor_EquipedASPlay_0218e27c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032676b0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003a850u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0218e27c, &ctor_EquipedASPlay_0218e27c);

void* ctor_EquipedDefaultWindWeapon_0218efc0(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032676b0u, self, arg);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003ad1cu);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    return self;
}
BOTW_EXPORT(0x0218efc0, &ctor_EquipedDefaultWindWeapon_0218efc0);

void* ctor_EquipHornUseBase_02195564(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0242a57cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003b640u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u8>(self, 0x40, 0x0u);
    return self;
}
BOTW_EXPORT(0x02195564, &ctor_EquipHornUseBase_02195564);

void* ctor_EventAddGameDataToRupeeAction_02197230(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003bb24u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02197230, &ctor_EventAddGameDataToRupeeAction_02197230);

void* ctor_EventAppearCheckPointNum_02197b80(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003bc90u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02197b80, &ctor_EventAppearCheckPointNum_02197b80);

void* ctor_EventAppearFlyDistance_02198634(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003bdecu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02198634, &ctor_EventAppearFlyDistance_02198634);

void* ctor_EventAppearGolfCount_02198de0(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003bf4cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02198de0, &ctor_EventAppearGolfCount_02198de0);

void* ctor_EventAutoSaveAtGameClear_02199d30(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003c214u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02199d30, &ctor_EventAutoSaveAtGameClear_02199d30);

void* ctor_EventCancelSleepTargetActor_0219ca24(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003ca94u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0219ca24, &ctor_EventCancelSleepTargetActor_0219ca24);

void* ctor_EventCheckAndCreateEquip_0219e184(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003ce48u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0219e184, &ctor_EventCheckAndCreateEquip_0219e184);

void* ctor_EventCreateParaShawlSetToPlayer_021a03c8(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003d2d8u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x14));
    return self;
}
BOTW_EXPORT(0x021a03c8, &ctor_EventCreateParaShawlSetToPlayer_021a03c8);

void* ctor_EventDisableContactIdle_021a1368(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003d41cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    botw::abi::call<void>(0x021a12f4u, detail::addOffset(self, 0x1c));
    return self;
}
BOTW_EXPORT(0x021a1368, &ctor_EventDisableContactIdle_021a1368);

void* ctor_EventFadeIn_021a50f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021a4568u, self, arg);
    detail::writeField<u8>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003e380u);
    return self;
}
BOTW_EXPORT(0x021a50f4, &ctor_EventFadeIn_021a50f4);

void* ctor_EventHoverNullASPlay_021a72f8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021aab18u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003e83cu);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x28));
    return self;
}
BOTW_EXPORT(0x021a72f8, &ctor_EventHoverNullASPlay_021a72f8);

void* ctor_EventOpenGetDemo_021ab9dc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x15, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003f34cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u8>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x021ab9dc, &ctor_EventOpenGetDemo_021ab9dc);

void* ctor_EventOpenMessageTips_021ac9bc(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003f6a8u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u8>(self, 0x1d, 0x0u);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021ac9bc, &ctor_EventOpenMessageTips_021ac9bc);

void* ctor_EventPickOutFromPorch_021adcb4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1003f874u);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x18));
    return self;
}
BOTW_EXPORT(0x021adcb4, &ctor_EventPickOutFromPorch_021adcb4);

void* ctor_EventPlayUiActorName_021ae950(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003fc24u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<f32>(self, 0x24, -1.0f);
    return self;
}
BOTW_EXPORT(0x021ae950, &ctor_EventPlayUiActorName_021ae950);

void* ctor_EventPlayUiBossHpAction_021b0038(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004007cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0xffffffffu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x021b0038, &ctor_EventPlayUiBossHpAction_021b0038);

void* ctor_EventPlayUiOneTimeAnimAction_021b1f24(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100405bcu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x63u);
    return self;
}
BOTW_EXPORT(0x021b1f24, &ctor_EventPlayUiOneTimeAnimAction_021b1f24);

void* ctor_EventPlayUiOPTextAction_021b37e8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004093cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x021b37e8, &ctor_EventPlayUiOPTextAction_021b37e8);

void* ctor_EventRegisterToDeathConter_021b7ea0(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10041678u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x021b7ea0, &ctor_EventRegisterToDeathConter_021b7ea0);

void* ctor_EventRegisterToGetCounter_021b88c8(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100417d8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x021b88c8, &ctor_EventRegisterToGetCounter_021b88c8);

void* ctor_EventSetGameDataFloatAction_021bf924(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10042ea0u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021bf924, &ctor_EventSetGameDataFloatAction_021bf924);

void* ctor_EventSetItemDataToPouch_021c01fc(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004301cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021c01fc, &ctor_EventSetItemDataToPouch_021c01fc);

void* ctor_EventSleepTargetActor_021c38d4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10043b98u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x021c38d4, &ctor_EventSleepTargetActor_021c38d4);

void* ctor_EventTrigNullASPlay_021c4cac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10043e48u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021c4cac, &ctor_EventTrigNullASPlay_021c4cac);

void* ctor_EventUnregisterFromDeathCounter_021c59e4(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10043f84u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021c59e4, &ctor_EventUnregisterFromDeathCounter_021c59e4);

void* ctor_EventUnregisterFromGetCounter_021c5f84(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100440c0u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021c5f84, &ctor_EventUnregisterFromGetCounter_021c5f84);

void* ctor_EventVariableFadeIn_021c8060(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021c6b5cu, self, arg);
    detail::writeField<u8>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100448e8u);
    return self;
}
BOTW_EXPORT(0x021c8060, &ctor_EventVariableFadeIn_021c8060);

void* ctor_EventWatchCannonHit_021c9ae0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10044d74u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x021c9ae0, &ctor_EventWatchCannonHit_021c9ae0);

void* ctor_ExpandChemicalField_021cadec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004516cu);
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
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x40, 1.0f);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    return self;
}
BOTW_EXPORT(0x021cadec, &ctor_ExpandChemicalField_021cadec);

void* ctor_ExpandSensor_021cbb94(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10045330u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    botw::abi::call<void>(0x0362a3d4u, detail::addOffset(self, 0x20));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x80, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x84, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x88, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x8c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x90, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0x9d, 0x0u);
    detail::writeField<u32>(self, 0x94, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x98, 1.0f);
    detail::writeField<u8>(self, 0x9c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021cbb94, &ctor_ExpandSensor_021cbb94);

void* ctor_FadeInOutWithOptions_021cdd20(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100459b0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x30, -1.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<u32>(self, 0x44, 0x1u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    return self;
}
BOTW_EXPORT(0x021cdd20, &ctor_FadeInOutWithOptions_021cdd20);

void* ctor_FadeoutDelete_021ce94c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10045b18u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x021ce94c, &ctor_FadeoutDelete_021ce94c);

void* ctor_Fall_021ced48(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10045cd8u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x28));
    return self;
}
BOTW_EXPORT(0x021ced48, &ctor_Fall_021ced48);

void* ctor_FireBurnBase_021d0464(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004602cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x021d0464, &ctor_FireBurnBase_021d0464);

void* ctor_FireWood_021d0a38(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021d0464u, self, arg);
    detail::writeField<u8>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100463acu);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021d0a38, &ctor_FireWood_021d0a38);

void* ctor_FishOnGround_021d1ee4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100466fcu);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x021d1ee4, &ctor_FishOnGround_021d1ee4);

void* ctor_Flint_021d3aa4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10046c00u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x2c, 0x10046b7cu);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writePtr(self, 0x30, self);
    detail::writeGuestPtr(self, 0x2c, 0x10046d00u);
    return self;
}
BOTW_EXPORT(0x021d3aa4, &ctor_Flint_021d3aa4);

void* ctor_FloatDrownDeath_021d41b8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10046d98u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x20));
    return self;
}
BOTW_EXPORT(0x021d41b8, &ctor_FloatDrownDeath_021d41b8);

void* ctor_FloatWait_021d47f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0245c95cu, self, arg);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10046f18u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021d47f8, &ctor_FloatWait_021d47f8);

void* ctor_FlyingBirdDie_021d65d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021d53acu, self, arg);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10047750u);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0xa4, 0.0f);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    detail::writeField<u8>(self, 0xa8, 0x0u);
    return self;
}
BOTW_EXPORT(0x021d65d4, &ctor_FlyingBirdDie_021d65d4);

void* ctor_FlyingCharacterBlownOff_021d6acc(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x74u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021d80fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10047944u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x68, 0x10263a00u);
    detail::writeGuestPtr(self, 0x6c, 0x10263910u);
    detail::writeField<u8>(self, 0x70, 0x0u);
    return self;
}
BOTW_EXPORT(0x021d6acc, &ctor_FlyingCharacterBlownOff_021d6acc);

void* ctor_FlyingCharacterFreeFallBase_021d80fc(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10048164u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x44, 0x0u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x48));
    return self;
}
BOTW_EXPORT(0x021d80fc, &ctor_FlyingCharacterFreeFallBase_021d80fc);

void* ctor_FlyingCharacterFreeFallDie_021d89ac(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021d80fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10048338u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeGuestPtr(self, 0x58, 0x10263a00u);
    detail::writeGuestPtr(self, 0x5c, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x021d89ac, &ctor_FlyingCharacterFreeFallDie_021d89ac);

void* ctor_FlyingCharacterFreeFallEx_021d9078(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021d7d38u, self, arg);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<f32>(self, 0x54, 1.0f);
    detail::writeGuestPtr(self, 0xc, 0x100484e0u);
    return self;
}
BOTW_EXPORT(0x021d9078, &ctor_FlyingCharacterFreeFallEx_021d9078);

void* ctor_FlyingCharacterFreeze_021d9458(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021d80fcu, self, arg);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100486b8u);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    return self;
}
BOTW_EXPORT(0x021d9458, &ctor_FlyingCharacterFreeze_021d9458);

void* ctor_FlyMove_021da19c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021da4f4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10048a04u);
    detail::writeGuestPtr(self, 0x90, 0x10263910u);
    detail::writeGuestPtr(self, 0x8c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021da19c, &ctor_FlyMove_021da19c);

void* ctor_FollowAttack_021db928(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020eb910u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10048e10u);
    botw::abi::call<void>(0x02441ec8u, detail::addOffset(self, 0x4c), self);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021db928, &ctor_FollowAttack_021db928);

void* ctor_FollowDungeonRotateASPlay_021dc264(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021dbe44u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10049190u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021dc264, &ctor_FollowDungeonRotateASPlay_021dc264);

void* ctor_FollowIgniteToSelfPos_021dc7a8(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020eb910u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100492e0u);
    botw::abi::call<void>(0x0244404cu, detail::addOffset(self, 0x4c), self);
    return self;
}
BOTW_EXPORT(0x021dc7a8, &ctor_FollowIgniteToSelfPos_021dc7a8);

void* ctor_ForbidComeback_021dcd18(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004944cu);
    detail::writeGuestPtr(self, 0x18, 0x10049554u);
    return self;
}
BOTW_EXPORT(0x021dcd18, &ctor_ForbidComeback_021dcd18);

void* ctor_ForceGetUpFreeze_021dd884(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02231908u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10049954u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x021dd884, &ctor_ForceGetUpFreeze_021dd884);

void* ctor_ForceGetUpWaterFloatFreeze_021ddea0(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0245d664u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10049ae8u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x021ddea0, &ctor_ForceGetUpWaterFloatFreeze_021ddea0);

void* ctor_ForceRagdollOffFreeze_021df1e8(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02231908u, self, arg);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004a0b0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x021df1e8, &ctor_ForceRagdollOffFreeze_021df1e8);

void* ctor_ForceRagdollOffWaterFloatFreeze_021dfb70(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0245d664u, self, arg);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004a2b8u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x021dfb70, &ctor_ForceRagdollOffWaterFloatFreeze_021dfb70);

void* ctor_ForceSetPlayerRestartPosAngle_021e0d88(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004a738u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x021e0d88, &ctor_ForceSetPlayerRestartPosAngle_021e0d88);

void* ctor_ForkAddCalcScaleMapUnit_021e1fac(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004aa38u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x30, 1.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x2c, 1.0f);
    return self;
}
BOTW_EXPORT(0x021e1fac, &ctor_ForkAddCalcScaleMapUnit_021e1fac);

void* ctor_ForkAerialAcrobatics_021e2b94(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004ad24u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x28));
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    return self;
}
BOTW_EXPORT(0x021e2b94, &ctor_ForkAerialAcrobatics_021e2b94);

void* ctor_ForkAllowReactionLift_021e36f0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004b018u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x021e36f0, &ctor_ForkAllowReactionLift_021e36f0);

void* ctor_ForkAlwaysForceGetUp_021e4194(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004b4b0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u8>(self, 0x58, 0x0u);
    return self;
}
BOTW_EXPORT(0x021e4194, &ctor_ForkAlwaysForceGetUp_021e4194);

void* ctor_ForkAlwaysHoverTurn_021e527c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021e6fd0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004b770u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x80));
    return self;
}
BOTW_EXPORT(0x021e527c, &ctor_ForkAlwaysHoverTurn_021e527c);

void* ctor_ForkAlwaysOneColTgOff_021e5668(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004b8e0u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021e5668, &ctor_ForkAlwaysOneColTgOff_021e5668);

void* ctor_ForkAlwaysRotate_021e5988(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004ba44u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x1c));
    return self;
}
BOTW_EXPORT(0x021e5988, &ctor_ForkAlwaysRotate_021e5988);

void* ctor_ForkAlwaysRotDownGr_021e5dc0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004bba0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x14));
    detail::writeField<u8>(self, 0x2c, 0x1u);
    return self;
}
BOTW_EXPORT(0x021e5dc0, &ctor_ForkAlwaysRotDownGr_021e5dc0);

void* ctor_ForkAlwaysSetModelEffect_021e629c(void* self,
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
    detail::writeGuestPtr(self, 0xc, 0x1004bcf8u);
    return self;
}
BOTW_EXPORT(0x021e629c, &ctor_ForkAlwaysSetModelEffect_021e629c);

void* ctor_ForkAlwaysTargetVerticalRotate_021e670c(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004be94u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x28));
    return self;
}
BOTW_EXPORT(0x021e670c, &ctor_ForkAlwaysTargetVerticalRotate_021e670c);

void* ctor_ForkAnimalASPlay_021e7b34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004c3a4u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    return self;
}
BOTW_EXPORT(0x021e7b34, &ctor_ForkAnimalASPlay_021e7b34);

void* ctor_ForkAnimDriveFreeMoving_021e83d0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004c4f4u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x021e83d0, &ctor_ForkAnimDriveFreeMoving_021e83d0);

void* ctor_ForkAnimDriveMove_021e8910(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004c648u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x021e8910, &ctor_ForkAnimDriveMove_021e8910);

void* ctor_ForkASHoldLegTurn_021e9a6c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x11cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004cb34u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0x34, 0.0f);
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0x9c));
    return self;
}
BOTW_EXPORT(0x021e9a6c, &ctor_ForkASHoldLegTurn_021e9a6c);

void* ctor_ForkASPlay_021ea9f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021ead54u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004ce10u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021ea9f4, &ctor_ForkASPlay_021ea9f4);

void* ctor_ForkASTrgAerialTurn_021eb45c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004d188u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x021eb45c, &ctor_ForkASTrgAerialTurn_021eb45c);

void* ctor_ForkASTrgChargeArrow_021ec228(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004d380u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x021ec228, &ctor_ForkASTrgChargeArrow_021ec228);

void* ctor_ForkASTrgRemainsHowl_021eee10(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004e220u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x021eee10, &ctor_ForkASTrgRemainsHowl_021eee10);

void* ctor_ForkASTrgShootArrow_021f094c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004e514u);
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
    detail::writeField<u8>(self, 0x38, 0x0u);
    return self;
}
BOTW_EXPORT(0x021f094c, &ctor_ForkASTrgShootArrow_021f094c);

void* ctor_ForkASTrgShootArrowWithBaseBone_021f1b24(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021f094cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004e6d0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021f1b24, &ctor_ForkASTrgShootArrowWithBaseBone_021f1b24);

void* ctor_ForkASTrgShootSkyArrow_021f2440(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004e8bcu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021f2440, &ctor_ForkASTrgShootSkyArrow_021f2440);

void* ctor_ForkASTrgTurnGround_021f4098(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004ec94u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u8>(self, 0x64, 0x0u);
    detail::writeField<f32>(self, 0x68, 1.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x021f4098, &ctor_ForkASTrgTurnGround_021f4098);

void* ctor_ForkASTrgWeaponDrop_021f5348(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004eeb8u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x10), 4u, 0x4u, 0x021f5d2cu);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x021f5348, &ctor_ForkASTrgWeaponDrop_021f5348);

void* ctor_ForkBombIgniteCarriedByPlayer_021f74c8(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004f6a0u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x021f74c8, &ctor_ForkBombIgniteCarriedByPlayer_021f74c8);

void* ctor_ForkCapsuleWindFollow_021f8444(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004f96cu);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x0362ad9cu, detail::addOffset(self, 0x20));
    return self;
}
BOTW_EXPORT(0x021f8444, &ctor_ForkCapsuleWindFollow_021f8444);

void* ctor_ForkChemicalChuchuAttack_021f9600(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02216e94u, self, arg);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1004fce0u);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<f32>(self, 0x70, 1.0f);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    return self;
}
BOTW_EXPORT(0x021f9600, &ctor_ForkChemicalChuchuAttack_021f9600);

void* ctor_ForkClothOnOffASPlay_021f9e40(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004fea4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x021f9e40, &ctor_ForkClothOnOffASPlay_021f9e40);

void* ctor_ForkDisableContact_021fa590(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100500f4u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x10), 5u, 0x8u, 0x021fb268u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x3c), 5u, 0x8u, 0x021fb2d8u);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x68, 0.0f);
    return self;
}
BOTW_EXPORT(0x021fa590, &ctor_ForkDisableContact_021fa590);

void* ctor_ForkDisableContactByPreAS_021fb330(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021fa590u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100502ecu);
    detail::writeField<u32>(self, 0x70, 0x0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x74), 5u, 0x8u, 0x021fb958u);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0xa4, 0.0f);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    detail::writeField<u8>(self, 0xa8, 0x0u);
    return self;
}
BOTW_EXPORT(0x021fb330, &ctor_ForkDisableContactByPreAS_021fb330);

void* ctor_ForkDrownTimer_021fd9fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10050e2cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, detail::readField<u32>(self, 0x0));
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x021fd9fc, &ctor_ForkDrownTimer_021fd9fc);

void* ctor_ForkDynASPlay_021fe910(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021ead54u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10051108u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021fe910, &ctor_ForkDynASPlay_021fe910);

void* ctor_ForkEmitChmFieldByContact_021fef3c(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0222645cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10051278u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x021fef3c, &ctor_ForkEmitChmFieldByContact_021fef3c);

void* ctor_ForkEmitChmFieldFromWeapon_021ff41c(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0222645cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005141cu);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    return self;
}
BOTW_EXPORT(0x021ff41c, &ctor_ForkEmitChmFieldFromWeapon_021ff41c);

void* ctor_ForkEmitExpandFieldWithCreate_022008ec(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021ffeb0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10051958u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x54));
    return self;
}
BOTW_EXPORT(0x022008ec, &ctor_ForkEmitExpandFieldWithCreate_022008ec);

void* ctor_ForkEmitShockWaveByContact_02202558(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02201184u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10051dacu);
    detail::writeGuestPtr(self, 0x68, 0x10263910u);
    detail::writeGuestPtr(self, 0x64, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02202558, &ctor_ForkEmitShockWaveByContact_02202558);

void* ctor_ForkEndByDistance_02202d40(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10052124u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02202d40, &ctor_ForkEndByDistance_02202d40);

void* ctor_ForkEndByPartsActorEnd_02203574(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100522e0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02203574, &ctor_ForkEndByPartsActorEnd_02203574);

void* ctor_ForkFixedAngleVacuumShootTarget_02203964(void* self,
                                                    const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100524d4u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x02203964, &ctor_ForkFixedAngleVacuumShootTarget_02203964);

void* ctor_ForkFlyToTargetDirect_0220475c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02231678u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10052678u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x34));
    return self;
}
BOTW_EXPORT(0x0220475c, &ctor_ForkFlyToTargetDirect_0220475c);

void* ctor_ForkForceIgniteCarriedActor_02205f9c(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10052b00u);
    botw::abi::call<void>(0x024439c0u, detail::addOffset(self, 0x1c), self);
    return self;
}
BOTW_EXPORT(0x02205f9c, &ctor_ForkForceIgniteCarriedActor_02205f9c);

void* ctor_ForkFourFootActorLustGrass_022064d8(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xf4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10052ce4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x20), 4u, 0x8u, 0x02206b38u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0x44, 0x10052c38u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x60), 4u, 0x20u, 0x039886b4u);
    detail::writeField<u8>(self, 0xf0, 0x0u);
    return self;
}
BOTW_EXPORT(0x022064d8, &ctor_ForkFourFootActorLustGrass_022064d8);

void* ctor_ForkGanonBeastAppearHolyWall_022076d0(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10053128u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    return self;
}
BOTW_EXPORT(0x022076d0, &ctor_ForkGanonBeastAppearHolyWall_022076d0);

void* ctor_ForkGanonBeastWeakPoint_022091d8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1005375cu);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x022091d8, &ctor_ForkGanonBeastWeakPoint_022091d8);

void* ctor_ForkGanonBeastWeakPointOff_0220be00(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022091d8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10053d88u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0220be00, &ctor_ForkGanonBeastWeakPointOff_0220be00);

void* ctor_ForkGolemMaterialASPlay_0220cb34(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1005421cu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0220cb34, &ctor_ForkGolemMaterialASPlay_0220cb34);

void* ctor_ForkGravityScaleChange_0220d54c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<f32>(self, 0x14, 1.0f);
    detail::writeGuestPtr(self, 0xc, 0x10054528u);
    return self;
}
BOTW_EXPORT(0x0220d54c, &ctor_ForkGravityScaleChange_0220d54c);

void* ctor_ForkHoverKeepRotateTurn_0220e44c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221008cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10054a74u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x4c));
    return self;
}
BOTW_EXPORT(0x0220e44c, &ctor_ForkHoverKeepRotateTurn_0220e44c);

void* ctor_ForkIgniteCarriedActor_0220e7e8(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10054c24u);
    botw::abi::call<void>(0x024439c0u, detail::addOffset(self, 0x18), self);
    return self;
}
BOTW_EXPORT(0x0220e7e8, &ctor_ForkIgniteCarriedActor_0220e7e8);

void* ctor_ForkInWaterDropWeaponWithSpeed_0220ef10(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021fd248u, self, arg);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10054e54u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x0220ef10, &ctor_ForkInWaterDropWeaponWithSpeed_0220ef10);

void* ctor_ForkJumpToTargetOnDownEnd_0220f318(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10055028u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x40));
    detail::writeField<u8>(self, 0x4d, 0x0u);
    detail::writeField<u8>(self, 0x4c, 0x1u);
    return self;
}
BOTW_EXPORT(0x0220f318, &ctor_ForkJumpToTargetOnDownEnd_0220f318);

void* ctor_ForkKeepRotateTurn_0221008c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100551a4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x40));
    return self;
}
BOTW_EXPORT(0x0221008c, &ctor_ForkKeepRotateTurn_0221008c);

void* ctor_ForkLodNoCountTimer_02210e78(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100554c8u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, detail::readField<u32>(self, 0x0));
    detail::writeField<u32>(self, 0x28, 0xffffffffu);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x34, -1.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02210e78, &ctor_ForkLodNoCountTimer_02210e78);

void* ctor_ForkLodTimer_02211444(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10055630u);
    detail::writeField<u32>(self, 0x1c, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    return self;
}
BOTW_EXPORT(0x02211444, &ctor_ForkLodTimer_02211444);

void* ctor_ForkLynelBreathShoot_02211888(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02227b18u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100557d8u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    return self;
}
BOTW_EXPORT(0x02211888, &ctor_ForkLynelBreathShoot_02211888);

void* ctor_ForkLynelDrawWeapon_0221202c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10055968u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0221202c, &ctor_ForkLynelDrawWeapon_0221202c);

void* ctor_ForkMultiSleep_02213a7c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100562a0u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02213a7c, &ctor_ForkMultiSleep_02213a7c);

void* ctor_ForkNoHitGroundCrawl_02215908(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10056988u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x1c));
    return self;
}
BOTW_EXPORT(0x02215908, &ctor_ForkNoHitGroundCrawl_02215908);

void* ctor_ForkNoWeaponAttackAllTime_02216e94(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02217618u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10056eb0u);
    detail::writeGuestPtr(self, 0x5c, 0x10263910u);
    detail::writeGuestPtr(self, 0x58, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02216e94, &ctor_ForkNoWeaponAttackAllTime_02216e94);

void* ctor_ForkNoWeaponAttackDirectParam_022180dc(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221681cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100573e0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    return self;
}
BOTW_EXPORT(0x022180dc, &ctor_ForkNoWeaponAttackDirectParam_022180dc);

void* ctor_ForkNoWeaponAttackParamWeapon_02218588(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10057584u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02218588, &ctor_ForkNoWeaponAttackParamWeapon_02218588);

void* ctor_ForkOctarockEnterReloadWig_02218e28(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100577ccu);
    botw::abi::call<void>(0x024439c0u, detail::addOffset(self, 0x20), self);
    return self;
}
BOTW_EXPORT(0x02218e28, &ctor_ForkOctarockEnterReloadWig_02218e28);

void* ctor_ForkRagdollOff_0221ad68(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100583e8u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x0221ad68, &ctor_ForkRagdollOff_0221ad68);

void* ctor_ForkSeparateThreeASPart_0221be0c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100587e4u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x48), 0x2u, 0x20u, 0x39886b4u);
    return self;
}
BOTW_EXPORT(0x0221be0c, &ctor_ForkSeparateThreeASPart_0221be0c);

void* ctor_ForkSetJustAvoidFromBone_0221e714(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221dc64u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005932cu);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x0221e714, &ctor_ForkSetJustAvoidFromBone_0221e714);
} // namespace uking::action
