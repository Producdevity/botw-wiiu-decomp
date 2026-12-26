// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void* ctor_ForkSetSwarmMaterialAnimByDist_0221eef4(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100594fcu);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x0221eef4, &ctor_ForkSetSwarmMaterialAnimByDist_0221eef4);

void* ctor_ForkStalEnemyGrabOwnPart_02220898(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10059aecu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u8>(self, 0x25, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x02220898, &ctor_ForkStalEnemyGrabOwnPart_02220898);

void* ctor_ForkStalEnemyHeadShot_02221528(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10059c88u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    return self;
}
BOTW_EXPORT(0x02221528, &ctor_ForkStalEnemyHeadShot_02221528);

void* ctor_ForkStalPartApplyDamageImpulse_0222215c(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10059eb8u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u8>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd8u));
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x64));
    return self;
}
BOTW_EXPORT(0x0222215c, &ctor_ForkStalPartApplyDamageImpulse_0222215c);

void* ctor_ForkStalPartBlownOff_02222da4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005a058u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x02222da4, &ctor_ForkStalPartBlownOff_02222da4);

void* ctor_ForkSwapPartsItemFromDropTable_02223ddc(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005a628u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x18), 0x5u, 0x8u, 0x2224814u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x40), 0x5u, 0x8u, 0x378c550u);
    return self;
}
BOTW_EXPORT(0x02223ddc, &ctor_ForkSwapPartsItemFromDropTable_02223ddc);

void* ctor_ForkSwarmAttack_02224c1c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1005a7e0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02224c1c, &ctor_ForkSwarmAttack_02224c1c);

void* ctor_ForkTurn_02226da4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005b334u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x40));
    return self;
}
BOTW_EXPORT(0x02226da4, &ctor_ForkTurn_02226da4);

void* ctor_ForkWeaponAttackBase_02228904(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021f5de0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005ba50u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u8>(self, 0x34, 0x0u);
    return self;
}
BOTW_EXPORT(0x02228904, &ctor_ForkWeaponAttackBase_02228904);

void* ctor_ForkWeaponAttackWithAtkBody_02228fa8(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022285c4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005bbf8u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02228fa8, &ctor_ForkWeaponAttackWithAtkBody_02228fa8);

void* ctor_ForkWeaponShockWave_022296ac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005be08u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x022296ac, &ctor_ForkWeaponShockWave_022296ac);

void* ctor_ForkWeaponShockWaveCheckValue_0222a190(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022296acu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005bf68u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0222a190, &ctor_ForkWeaponShockWaveCheckValue_0222a190);

void* ctor_FreeMoveToTarget_0222f0ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0222a674u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005ca18u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<f32>(self, 0x84, 0.0f);
    return self;
}
BOTW_EXPORT(0x0222f0ec, &ctor_FreeMoveToTarget_0222f0ec);

void* ctor_FreeMoveToTargetWithBank_022309d0(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0222f0ecu, self, arg);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1005ce84u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x94));
    detail::writeField<f32>(self, 0xa0, 0.0f);
    return self;
}
BOTW_EXPORT(0x022309d0, &ctor_FreeMoveToTargetWithBank_022309d0);

void* ctor_Freeze_02231908(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1005d23cu);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x1c));
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u8>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02231908, &ctor_Freeze_02231908);

void* ctor_GameDataConvertIntToSring_02235824(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005dd60u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02235824, &ctor_GameDataConvertIntToSring_02235824);

void* ctor_GameDataCopyFloat_02236200(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005dec4u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02236200, &ctor_GameDataCopyFloat_02236200);

void* ctor_GameDataCopyInt_02236990(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005e01cu);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02236990, &ctor_GameDataCopyInt_02236990);

void* ctor_GanonBarrierOn_0223ad54(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005ea8cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0223ad54, &ctor_GanonBarrierOn_0223ad54);

void* ctor_GanonBeamIgnite_0223b5a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005ececu);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0223b5a4, &ctor_GanonBeamIgnite_0223b5a4);

void* ctor_GanonBeamMove_0223c96c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02110818u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005ee84u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x0223c96c, &ctor_GanonBeamMove_0223c96c);

void* ctor_GanonBeastBeamMove_0223d720(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x21cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023ba270u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005f328u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x2c), 0x6u, 0x48u, 0x223e4b0u);
    detail::writeField<u32>(self, 0x1f0, 0x0u);
    detail::writeField<u32>(self, 0x1e4, 0x0u);
    detail::writeField<u32>(self, 0x1e8, 0x0u);
    detail::writeField<u32>(self, 0x1dc, 0x0u);
    detail::writeField<u32>(self, 0x1ec, 0x0u);
    detail::writeField<u32>(self, 0x1e0, 0x0u);
    detail::writeGuestPtr(self, 0x1f8, 0x10263910u);
    detail::writeGuestPtr(self, 0x1f4, 0x10263a00u);
    detail::writeField<u8>(self, 0x218, 0x0u);
    detail::writeField<u32>(self, 0x214, 0x0u);
    detail::writeField<u32>(self, 0x210, 0x0u);
    detail::writeField<f32>(self, 0x208, 0.0f);
    detail::writeField<f32>(self, 0x20c, 0.0f);
    return self;
}
BOTW_EXPORT(0x0223d720, &ctor_GanonBeastBeamMove_0223d720);

void* ctor_GanonChangeState_0223efd8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x1005f85cu);
    detail::writeField<u8>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x0223efd8, &ctor_GanonChangeState_0223efd8);

void* ctor_GanonFallAttack_02242d8c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1005fe94u);
    detail::writeField<u8>(self, 0x19, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x58));
    return self;
}
BOTW_EXPORT(0x02242d8c, &ctor_GanonFallAttack_02242d8c);

void* ctor_GanonSmallDamage_02245fec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022c5338u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100602c4u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    detail::writeGuestPtr(self, 0x64, 0x10263a00u);
    detail::writeGuestPtr(self, 0x68, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02245fec, &ctor_GanonSmallDamage_02245fec);

void* ctor_GanonStunRecover_02246788(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100604c4u);
    return self;
}
BOTW_EXPORT(0x02246788, &ctor_GanonStunRecover_02246788);

void* ctor_GanonThrowMultiTornado_02249888(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0224a1a4u, self, arg);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10060ad8u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02249888, &ctor_GanonThrowMultiTornado_02249888);

void* ctor_GanonThrowTornado_0224a1a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10060ce4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    return self;
}
BOTW_EXPORT(0x0224a1a4, &ctor_GanonThrowTornado_0224a1a4);

void* ctor_GanonTurnOnWall_0224b830(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10060ea0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x28));
    return self;
}
BOTW_EXPORT(0x0224b830, &ctor_GanonTurnOnWall_0224b830);

void* ctor_GanonWeaponNearAttack_0224c5c0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100611acu);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u8>(self, 0x51, 0x0u);
    detail::writeField<u8>(self, 0x52, 0x0u);
    detail::writeField<u8>(self, 0x50, 0x0u);
    detail::writeField<u8>(self, 0x53, 0x0u);
    return self;
}
BOTW_EXPORT(0x0224c5c0, &ctor_GanonWeaponNearAttack_0224c5c0);

void* ctor_GearStop_0224e7ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100614dcu);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x18));
    return self;
}
BOTW_EXPORT(0x0224e7ec, &ctor_GearStop_0224e7ec);

void* ctor_GelEnemyFreeze_0224f39c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02231908u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100618b8u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0224f39c, &ctor_GelEnemyFreeze_0224f39c);

void* ctor_GelJumpTackle_02251744(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022beffcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10061ed0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeGuestPtr(self, 0x68, 0x10263a00u);
    detail::writeGuestPtr(self, 0x6c, 0x10263910u);
    detail::writeGuestPtr(self, 0x70, 0x10263a00u);
    detail::writeGuestPtr(self, 0x74, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02251744, &ctor_GelJumpTackle_02251744);

void* ctor_GerudoQueenWakeBoardReady_022521fc(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1006205cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x022521fc, &ctor_GerudoQueenWakeBoardReady_022521fc);

void* ctor_GetItemAnotherActor_022529f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006235cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x022529f4, &ctor_GetItemAnotherActor_022529f4);

void* ctor_GetUp_02254404(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x100u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02254b00u, self, arg);
    detail::writeField<u32>(self, 0xf0, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10062b90u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0xf4));
    return self;
}
BOTW_EXPORT(0x02254404, &ctor_GetUp_02254404);

void* ctor_GetUpLinear_022564d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x104u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02254b00u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10062f68u);
    detail::writeField<u32>(self, 0xf0, 0x0u);
    detail::writeField<f32>(self, 0xf4, 0.0f);
    return self;
}
BOTW_EXPORT(0x022564d0, &ctor_GetUpLinear_022564d0);

void* ctor_GetUpMoveAnmDriven_02256f18(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x10cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02254404u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10063100u);
    detail::writeGuestPtr(self, 0x104, 0x10263910u);
    detail::writeGuestPtr(self, 0x100, 0x10263a00u);
    detail::writeField<u8>(self, 0x108, 0x0u);
    return self;
}
BOTW_EXPORT(0x02256f18, &ctor_GetUpMoveAnmDriven_02256f18);

void* ctor_GiantArmorElectric_02258658(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022578e0u, self, arg);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x100637fcu);
    return self;
}
BOTW_EXPORT(0x02258658, &ctor_GiantArmorElectric_02258658);

void* ctor_GiantPunchAttack_0225eecc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023679e8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10065144u);
    detail::writeGuestPtr(self, 0x70, 0x10263910u);
    detail::writeGuestPtr(self, 0x6c, 0x10263a00u);
    detail::writeField<u8>(self, 0x74, 0x0u);
    return self;
}
BOTW_EXPORT(0x0225eecc, &ctor_GiantPunchAttack_0225eecc);

void* ctor_GiantSleep_0225f93c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023e7ae4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10065468u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0225f93c, &ctor_GiantSleep_0225f93c);

void* ctor_GiveCookResultForNpc_02260088(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10065674u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02260088, &ctor_GiveCookResultForNpc_02260088);

void* ctor_GolemThrowPartsToTarget_02264fa8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x9cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02263ed8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100660dcu);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    return self;
}
BOTW_EXPORT(0x02264fa8, &ctor_GolemThrowPartsToTarget_02264fa8);

void* ctor_Grab_02266c2c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100665c8u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02266c2c, &ctor_Grab_02266c2c);

void* ctor_GrabAndShoot_02267474(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100667acu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x4c));
    detail::writeField<u32>(self, 0x58, 0xffffffffu);
    return self;
}
BOTW_EXPORT(0x02267474, &ctor_GrabAndShoot_02267474);

void* ctor_GrabAttack_02268518(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02266c2cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100669acu);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    return self;
}
BOTW_EXPORT(0x02268518, &ctor_GrabAttack_02268518);

void* ctor_GraveAttack_0226a5a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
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
    detail::writeGuestPtr(self, 0xc, 0x100674ccu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x0226a5a4, &ctor_GraveAttack_0226a5a4);

void* ctor_Guard_0226abcc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022c4680u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10067660u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0226abcc, &ctor_Guard_0226abcc);

void* ctor_GuardBreak_0226ba04(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10067a0cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    return self;
}
BOTW_EXPORT(0x0226ba04, &ctor_GuardBreak_0226ba04);

void* ctor_GuardianAimBeam_0226ce94(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xd8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10067e10u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x02b12098u, detail::addOffset(self, 0x34));
    return self;
}
BOTW_EXPORT(0x0226ce94, &ctor_GuardianAimBeam_0226ce94);

void* ctor_GuardianAimBeamWithAS_0226d738(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xe8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0226ce94u, self, arg);
    detail::writeField<u32>(self, 0xd8, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10067f88u);
    detail::writeGuestPtr(self, 0xe0, 0x10263910u);
    detail::writeGuestPtr(self, 0xdc, 0x10263a00u);
    detail::writeField<u8>(self, 0xe4, 0x0u);
    return self;
}
BOTW_EXPORT(0x0226d738, &ctor_GuardianAimBeamWithAS_0226d738);

void* ctor_GuardianChargeBeam_0226e324(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006835cu);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    return self;
}
BOTW_EXPORT(0x0226e324, &ctor_GuardianChargeBeam_0226e324);

void* ctor_GuardianMiniBeamMove_0226eac8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02110818u, self, arg);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10068550u);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x48), 0x10u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x58, 0xffffffffu);
    return self;
}
BOTW_EXPORT(0x0226eac8, &ctor_GuardianMiniBeamMove_0226eac8);

void* ctor_GuardianMiniFinalBeamMove_0226fa50(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0226dc58u, self, arg);
    detail::writeField<u8>(self, 0x4c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10068774u);
    return self;
}
BOTW_EXPORT(0x0226fa50, &ctor_GuardianMiniFinalBeamMove_0226fa50);

void* ctor_GuardianMiniGuardBattleWalk_02270560(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0210e57cu, self, arg);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1006896cu);
    detail::writeGuestPtr(self, 0x80, 0x10263910u);
    detail::writeGuestPtr(self, 0x7c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02270560, &ctor_GuardianMiniGuardBattleWalk_02270560);

void* ctor_GuardianMiniGuardBreak_02270aa4(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0226ba04u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10068b2cu);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x02270aa4, &ctor_GuardianMiniGuardBreak_02270aa4);

void* ctor_GuardianMiniGuardNavMeshWalk_0227114c(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0230924cu, self, arg);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10068cc8u);
    detail::writeGuestPtr(self, 0x7c, 0x10263910u);
    detail::writeGuestPtr(self, 0x78, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0227114c, &ctor_GuardianMiniGuardNavMeshWalk_0227114c);

void* ctor_GuardianMiniGuardSideWalk_02271620(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02420210u, self, arg);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10068e70u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02271620, &ctor_GuardianMiniGuardSideWalk_02271620);

void* ctor_GuardianMiniGuardTurn_02271ae8(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x024309b0u, self, arg);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10069010u);
    detail::writeGuestPtr(self, 0x68, 0x10263910u);
    detail::writeGuestPtr(self, 0x64, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02271ae8, &ctor_GuardianMiniGuardTurn_02271ae8);

void* ctor_GuardianMiniGuardWait_02272058(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022746ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006921cu);
    detail::writeGuestPtr(self, 0x50, 0x10263910u);
    detail::writeGuestPtr(self, 0x4c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02272058, &ctor_GuardianMiniGuardWait_02272058);

void* ctor_GuardianMiniLineBeam_02272b44(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023ba270u, self, arg);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100693f0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x30));
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, -1.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    return self;
}
BOTW_EXPORT(0x02272b44, &ctor_GuardianMiniLineBeam_02272b44);

void* ctor_GuardianMiniNeckSpinBeam_02273768(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x120u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02112390u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100695ccu);
    detail::writeField<u32>(self, 0xfc, 0x0u);
    detail::writeField<u32>(self, 0x104, 0x0u);
    detail::writeField<u32>(self, 0x100, 0x0u);
    detail::writeField<f32>(self, 0x10c, 0.0f);
    detail::writeField<f32>(self, 0x108, 0.0f);
    detail::writeField<f32>(self, 0x110, 0.0f);
    return self;
}
BOTW_EXPORT(0x02273768, &ctor_GuardianMiniNeckSpinBeam_02273768);

void* ctor_GuardianMiniWait_022746ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x024464fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10069988u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x022746ec, &ctor_GuardianMiniWait_022746ec);

void* ctor_GuardianMoveToPosition_02275e44(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0226c7b4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10069ba8u);
    detail::writeGuestPtr(self, 0x10, 0x10069b98u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    return self;
}
BOTW_EXPORT(0x02275e44, &ctor_GuardianMoveToPosition_02275e44);

void* ctor_GuardianMoveToTarget_022773ec(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0226c7b4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10069d40u);
    detail::writeGuestPtr(self, 0x10, 0x10069d30u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    return self;
}
BOTW_EXPORT(0x022773ec, &ctor_GuardianMoveToTarget_022773ec);

void* ctor_GuardianSearch_02277db4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0226c7b4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10069f2cu);
    detail::writeField<f32>(self, 0x14, 0.0f);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02277db4, &ctor_GuardianSearch_02277db4);

void* ctor_GuardianStopWait_02278530(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0226c7b4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006a0b4u);
    detail::writeGuestPtr(self, 0x10, 0x1006a0a4u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02278530, &ctor_GuardianStopWait_02278530);

void* ctor_GuardWithAS_02279b4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0226abccu, self, arg);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1006a738u);
    detail::writeGuestPtr(self, 0x74, 0x10263910u);
    detail::writeGuestPtr(self, 0x70, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02279b4c, &ctor_GuardWithAS_02279b4c);

void* ctor_HideHover_0227aca8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006acd0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u8>(self, 0x40, 0x0u);
    detail::writeField<u8>(self, 0x42, 0x1u);
    detail::writeField<u8>(self, 0x41, 0x1u);
    detail::writeField<u32>(self, 0x38, 0x1u);
    detail::writeField<u8>(self, 0x45, 0x0u);
    detail::writeField<u8>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x0227aca8, &ctor_HideHover_0227aca8);

void* ctor_HideShootArrow_0227b2a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023af7a0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006ae80u);
    detail::writeGuestPtr(self, 0x74, 0x10263a00u);
    detail::writeGuestPtr(self, 0x78, 0x10263910u);
    detail::writeGuestPtr(self, 0x7c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x80, 0x10263910u);
    detail::writeGuestPtr(self, 0x84, 0x10263a00u);
    detail::writeGuestPtr(self, 0x88, 0x10263910u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u8>(self, 0x90, 0xffu);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<f32>(self, 0x9c, -1.0f);
    detail::writeField<f32>(self, 0x98, 0.0f);
    return self;
}
BOTW_EXPORT(0x0227b2a8, &ctor_HideShootArrow_0227b2a8);

void* ctor_HopFlyByTriggers_0227d414(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006b724u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x20));
    return self;
}
BOTW_EXPORT(0x0227d414, &ctor_HopFlyByTriggers_0227d414);

void* ctor_HorseDie_0227ec74(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006bbb4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0xffffffffu);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<u8>(self, 0x2c, 0x1u);
    return self;
}
BOTW_EXPORT(0x0227ec74, &ctor_HorseDie_0227ec74);

void* ctor_HorseEatCarriedItem_0227f75c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006bd70u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0227f75c, &ctor_HorseEatCarriedItem_0227f75c);

void* ctor_HorseElectricParalysis_022806ac(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006bf88u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    return self;
}
BOTW_EXPORT(0x022806ac, &ctor_HorseElectricParalysis_022806ac);

void* ctor_HorseFollowBase_02281d44(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006c448u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x58, 0xffffffffu);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<u8>(self, 0x64, 0x0u);
    return self;
}
BOTW_EXPORT(0x02281d44, &ctor_HorseFollowBase_02281d44);

void* ctor_HorseFreeze_02283a0c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006c678u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    return self;
}
BOTW_EXPORT(0x02283a0c, &ctor_HorseFreeze_02283a0c);

void* ctor_HorseMoveToSafePos_022847bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032ca7ccu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006c8d0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u8>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    return self;
}
BOTW_EXPORT(0x022847bc, &ctor_HorseMoveToSafePos_022847bc);

void* ctor_HorseReturnToSafePos_022856e8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006cad8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u8>(self, 0x24, 0x1u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    return self;
}
BOTW_EXPORT(0x022856e8, &ctor_HorseReturnToSafePos_022856e8);

void* ctor_HorseRideArrowReload_022957c4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02296790u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006d714u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x022957c4, &ctor_HorseRideArrowReload_022957c4);

void* ctor_HorseRideAttack_022960f4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022988bcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006d8b4u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    return self;
}
BOTW_EXPORT(0x022960f4, &ctor_HorseRideAttack_022960f4);

void* ctor_HorseRideLookWait_022988bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02296790u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006e428u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x022988bc, &ctor_HorseRideLookWait_022988bc);

void* ctor_HorseRideLoopAttack_02299010(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02296790u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006e5e0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x02299010, &ctor_HorseRideLoopAttack_02299010);

void* ctor_HorseRideOneTimeASPlay_02299e3c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02296790u, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1006e910u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02299e3c, &ctor_HorseRideOneTimeASPlay_02299e3c);

void* ctor_HorseRideShoot_0229b194(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02296790u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006f15cu);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u8>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0229b194, &ctor_HorseRideShoot_0229b194);

void* ctor_HorseRideViewWait_0229cab4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02296790u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006f648u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x0229cab4, &ctor_HorseRideViewWait_0229cab4);

void* ctor_HorseRideWait_0229d21c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02296790u, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1006f7c0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    return self;
}
BOTW_EXPORT(0x0229d21c, &ctor_HorseRideWait_0229d21c);

void* ctor_HorseRodeo_0229d650(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1006f934u);
    detail::writeField<u8>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x0229d650, &ctor_HorseRodeo_0229d650);

void* ctor_HorseWaitEx_0229ef84(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032d3558u, self, arg);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x1006fedcu);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x44, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x48, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x0229ef84, &ctor_HorseWaitEx_0229ef84);

void* ctor_Hover_0229fbf8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022a0150u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10070068u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    return self;
}
BOTW_EXPORT(0x0229fbf8, &ctor_Hover_0229fbf8);

void* ctor_HoverNoticeTurn_022a05c0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0230b9f8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10070394u);
    botw::abi::call<void>(0x02b619b8u, detail::addOffset(self, 0x50));
    return self;
}
BOTW_EXPORT(0x022a05c0, &ctor_HoverNoticeTurn_022a05c0);

void* ctor_HoverPredictVacuumShoot_022a0950(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02361b1cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100704f4u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0xb0));
    return self;
}
BOTW_EXPORT(0x022a0950, &ctor_HoverPredictVacuumShoot_022a0950);

void* ctor_HoverTurn_022a0ce4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x74u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02437f54u, self, arg);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10070688u);
    detail::writeGuestPtr(self, 0x68, 0x10263910u);
    detail::writeGuestPtr(self, 0x64, 0x10263a00u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x6c));
    return self;
}
BOTW_EXPORT(0x022a0ce4, &ctor_HoverTurn_022a0ce4);

void* ctor_HuntingDead_022a1290(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007088cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a1290, &ctor_HuntingDead_022a1290);

void* ctor_IgnitedThrown_022a23e8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10070d80u);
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
    detail::writeField<u8>(self, 0x3a, 0x0u);
    detail::writeField<u8>(self, 0x39, 0x0u);
    detail::writeField<u8>(self, 0x38, 0x1u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x54, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0x5e, 0x0u);
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0x5c, 0x0u);
    detail::writeField<u8>(self, 0x5d, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a23e8, &ctor_IgnitedThrown_022a23e8);

void* ctor_IgniteGrabAndShoot_022a3314(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10070f58u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writePtr(self, 0x14, self);
    detail::writeGuestPtr(self, 0x1c, 0x10070eb0u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x100b6874u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x024439c0u, detail::addOffset(self, 0x30), self);
    detail::writeField<u32>(self, 0x50, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a3314, &ctor_IgniteGrabAndShoot_022a3314);

void* ctor_IgniteThreeActorAttack_022a3c84(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007115cu);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u8>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a3c84, &ctor_IgniteThreeActorAttack_022a3c84);

void* ctor_IgniteToTarget_022a4eb0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007145cu);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a4eb0, &ctor_IgniteToTarget_022a4eb0);

void* ctor_IgniteToTargetSimple_022a6794(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100718c0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a6794, &ctor_IgniteToTargetSimple_022a6794);

void* ctor_InCarryBox_022a7ea0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10071c30u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a7ea0, &ctor_InCarryBox_022a7ea0);

void* ctor_IncreaseNumDungeonClearSeal_022a86d8(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10071d88u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a86d8, &ctor_IncreaseNumDungeonClearSeal_022a86d8);

void* ctor_IncreaseNumKorokNuts_022a8f84(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10071ee0u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a8f84, &ctor_IncreaseNumKorokNuts_022a8f84);

void* ctor_IncreasePlayerMaxHeart_022a9830(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1007203cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x022a9830, &ctor_IncreasePlayerMaxHeart_022a9830);

void* ctor_InsectLevelFlyMove_022ab56c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xf0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022e129cu, self, arg);
    detail::writeField<u32>(self, 0xdc, 0x0u);
    detail::writeField<u32>(self, 0xe0, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10072488u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0xe4));
    return self;
}
BOTW_EXPORT(0x022ab56c, &ctor_InsectLevelFlyMove_022ab56c);

void* ctor_InvisibleKorokWait_022ac7e8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x1007279cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x022ac7e8, &ctor_InvisibleKorokWait_022ac7e8);

void* ctor_ItemConductorDemoBind_022b8460(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10073b34u);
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
    detail::writeField<u8>(self, 0x40, 0xffu);
    return self;
}
BOTW_EXPORT(0x022b8460, &ctor_ItemConductorDemoBind_022b8460);

void* ctor_JumpAttack_022ba980(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10073db4u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeGuestPtr(self, 0x40, 0x10073c9cu);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u8>(self, 0x44, 0x0u);
    detail::writeGuestPtr(self, 0x40, 0x101b21bcu);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x48));
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x022ba980, &ctor_JumpAttack_022ba980);

void* ctor_JumpMainRigidBody_022bc464(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007407cu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u8>(self, 0x40, 0x0u);
    detail::writeField<u8>(self, 0x3f, 0x0u);
    detail::writeField<u8>(self, 0x3c, 0x1u);
    detail::writeField<u8>(self, 0x3d, 0x0u);
    detail::writeField<u8>(self, 0x3e, 0x1u);
    return self;
}
BOTW_EXPORT(0x022bc464, &ctor_JumpMainRigidBody_022bc464);

void* ctor_JumpToTargetFromWater_022c1a04(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x9cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022c0478u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100749ecu);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeGuestPtr(self, 0x7c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x80, 0x10263910u);
    detail::writeGuestPtr(self, 0x84, 0x10263a00u);
    detail::writeGuestPtr(self, 0x88, 0x10263910u);
    detail::writeGuestPtr(self, 0x8c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x90, 0x10263910u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x94));
    return self;
}
BOTW_EXPORT(0x022c1a04, &ctor_JumpToTargetFromWater_022c1a04);

void* ctor_KeepPosInWater_022c23cc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0244682cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10074c20u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x022c23cc, &ctor_KeepPosInWater_022c23cc);

void* ctor_Kick_022c300c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10074f9cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u8>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x54));
    botw::abi::call<void>(0x03127270u, detail::addOffset(self, 0x60));
    return self;
}
BOTW_EXPORT(0x022c300c, &ctor_Kick_022c300c);

void* ctor_KnockBackHitImpactForce_022c4680(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007535cu);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x34));
    detail::writeField<u32>(self, 0x58, 0x0u);
    return self;
}
BOTW_EXPORT(0x022c4680, &ctor_KnockBackHitImpactForce_022c4680);

void* ctor_KokkoMoveWithJump_022c7684(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022c5d70u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10075bacu);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    return self;
}
BOTW_EXPORT(0x022c7684, &ctor_KokkoMoveWithJump_022c7684);

void* ctor_KokkoThrown_022c7df0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x024252d4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10075d64u);
    detail::writeField<f32>(self, 0x68, 1.0f);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u8>(self, 0x6c, 0x0u);
    return self;
}
BOTW_EXPORT(0x022c7df0, &ctor_KokkoThrown_022c7df0);

void* ctor_KorokTargetWait_022ca1d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x10076484u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x022ca1d8, &ctor_KorokTargetWait_022ca1d8);

void* ctor_LandOnCeil_022caa30(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1007662cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<f32>(self, 0x74, 1.0f);
    return self;
}
BOTW_EXPORT(0x022caa30, &ctor_LandOnCeil_022caa30);

void* ctor_LargeAttack_022ccd54(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10076c0cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeGuestPtr(self, 0x3c, 0x10076b30u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u8>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0x3c, 0x101b21bcu);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x44));
    detail::writeField<u32>(self, 0x74, 0x2u);
    return self;
}
BOTW_EXPORT(0x022ccd54, &ctor_LargeAttack_022ccd54);

void* ctor_LargeDamage_022cdcc0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10076da0u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x18, 0.0f);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x20));
    detail::writeField<u8>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    return self;
}
BOTW_EXPORT(0x022cdcc0, &ctor_LargeDamage_022cdcc0);

void* ctor_LastBossFlyWaitTurnToTarget_022d1ae0(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022d0d38u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10077824u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeGuestPtr(self, 0x6c, 0x10263910u);
    detail::writeGuestPtr(self, 0x68, 0x10263a00u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x98));
    detail::writeField<u8>(self, 0xa4, 0x0u);
    return self;
}
BOTW_EXPORT(0x022d1ae0, &ctor_LastBossFlyWaitTurnToTarget_022d1ae0);

void* ctor_LastBossRandomHighWarp_022dd7cc(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022d2e00u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10078554u);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeField<u32>(self, 0xa0, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0xa4, 0x0u);
    detail::writeField<u32>(self, 0xac, 0x0u);
    detail::writeField<u8>(self, 0xa8, 0x0u);
    return self;
}
BOTW_EXPORT(0x022dd7cc, &ctor_LastBossRandomHighWarp_022dd7cc);

void* ctor_LastBossStun_022de094(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10078854u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x1f, 0x0u);
    detail::writeField<u8>(self, 0x1d, 0x0u);
    detail::writeField<u8>(self, 0x1e, 0x0u);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    return self;
}
BOTW_EXPORT(0x022de094, &ctor_LastBossStun_022de094);

void* ctor_LastBossThunderAppear_022e0114(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10078be4u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    return self;
}
BOTW_EXPORT(0x022e0114, &ctor_LastBossThunderAppear_022e0114);

void* ctor_LastBossThunderSign_022e08e8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10078d34u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x18, 0.0f);
    return self;
}
BOTW_EXPORT(0x022e08e8, &ctor_LastBossThunderSign_022e08e8);

void* ctor_LevelFlyMove_022e129c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xdcu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022e15e8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10079138u);
    detail::writeGuestPtr(self, 0xd8, 0x10263910u);
    detail::writeGuestPtr(self, 0xd4, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x022e129c, &ctor_LevelFlyMove_022e129c);

void* ctor_LookAtTarget_022e8e6c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02437f54u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007a628u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x022e8e6c, &ctor_LookAtTarget_022e8e6c);

void* ctor_LynelBreathMove_022ebec0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xc8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007abd0u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x1c), 0xau, 0xcu, 0x22ec7b4u);
    detail::writeField<u8>(self, 0xa8, 0x0u);
    detail::writeField<f32>(self, 0x94, 10.0f);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0xa4, 10.0f);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<f32>(self, 0xa0, 1.0f);
    detail::writeField<f32>(self, 0xb0, 3.40282347e+38f);
    detail::writeField<f32>(self, 0xb8, -3.40282347e+38f);
    detail::writeField<f32>(self, 0xac, 3.40282347e+38f);
    detail::writeField<f32>(self, 0xbc, -3.40282347e+38f);
    detail::writeField<f32>(self, 0xb4, 3.40282347e+38f);
    detail::writeField<f32>(self, 0xc0, -3.40282347e+38f);
    detail::writeField<u8>(self, 0xc4, 0x1u);
    return self;
}
BOTW_EXPORT(0x022ebec0, &ctor_LynelBreathMove_022ebec0);

void* ctor_LynelHighJumpAttack_022ecc9c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022ba980u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007aef0u);
    detail::writeField<f32>(self, 0x68, 0.0f);
    return self;
}
BOTW_EXPORT(0x022ecc9c, &ctor_LynelHighJumpAttack_022ecc9c);

void* ctor_LynelMove_022ed4c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020c5a34u, self, arg);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1007b080u);
    botw::abi::call<void>(0x02b3b99cu, detail::addOffset(self, 0x44));
    return self;
}
BOTW_EXPORT(0x022ed4c8, &ctor_LynelMove_022ed4c8);

void* ctor_LynelNavMeshMove_022edcf0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032ca7ccu, self, arg);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1007b200u);
    botw::abi::call<void>(0x02b3b99cu, detail::addOffset(self, 0x44));
    return self;
}
BOTW_EXPORT(0x022edcf0, &ctor_LynelNavMeshMove_022edcf0);

void* ctor_MagneGearEmbeded_022f1e9c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1007ba10u);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x14), 0x10u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x022f1e9c, &ctor_MagneGearEmbeded_022f1e9c);

void* ctor_MagneGearGrabbed_022f2e30(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1007bb98u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<u8>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x022f2e30, &ctor_MagneGearGrabbed_022f2e30);

void* ctor_MamonoShopStand_022f3ba4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007bd18u);
    detail::writeField<u32>(self, 0x10, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x14, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<u32>(self, 0x18, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x022f3ba4, &ctor_MamonoShopStand_022f3ba4);

void* ctor_MarkPositionFromGameData_022f4fd0(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1007bfe0u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x022f4fd0, &ctor_MarkPositionFromGameData_022f4fd0);

void* ctor_MoonMove_022f777c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007ca08u);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x14), 0x10u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u8>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x022f777c, &ctor_MoonMove_022f777c);

void* ctor_Move2HomePos_022f8258(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022fc6e8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007cb90u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0xffffffffu);
    return self;
}
BOTW_EXPORT(0x022f8258, &ctor_Move2HomePos_022f8258);

void* ctor_MoveByAnimeDriven_022fa35c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007cfd4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeField<u8>(self, 0x28, 0x0u);
    return self;
}
BOTW_EXPORT(0x022fa35c, &ctor_MoveByAnimeDriven_022fa35c);

void* ctor_MoveByAnimeDrivenDynAS_022fb470(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022fa35cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007d2a8u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x022fb470, &ctor_MoveByAnimeDrivenDynAS_022fb470);

void* ctor_MoveByAnimeDrivenToTarget_022fbaa8(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022fa35cu, self, arg);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1007d43cu);
    botw::abi::call<void>(0x02000c9cu, detail::addOffset(self, 0x34));
    return self;
}
BOTW_EXPORT(0x022fbaa8, &ctor_MoveByAnimeDrivenToTarget_022fbaa8);

void* ctor_MoveMainRidigBody_022fdb24(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007d9a0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u8>(self, 0x30, 0x1u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    return self;
}
BOTW_EXPORT(0x022fdb24, &ctor_MoveMainRidigBody_022fdb24);

void* ctor_MoveWithAS_023006f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022f88ccu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007e1d0u);
    detail::writeGuestPtr(self, 0x94, 0x10263910u);
    detail::writeGuestPtr(self, 0x90, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023006f8, &ctor_MoveWithAS_023006f8);

void* ctor_MoveWithDynAS_02300aa8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022f88ccu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007e358u);
    detail::writeGuestPtr(self, 0x94, 0x10263910u);
    detail::writeGuestPtr(self, 0x90, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02300aa8, &ctor_MoveWithDynAS_02300aa8);

void* ctor_NavMeshFly_02305160(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023066e4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007f404u);
    detail::writeGuestPtr(self, 0x78, 0x10263910u);
    detail::writeGuestPtr(self, 0x74, 0x10263a00u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x7c));
    return self;
}
BOTW_EXPORT(0x02305160, &ctor_NavMeshFly_02305160);

void* ctor_NavMeshMoveWithAS_02307db8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023066e4u, self, arg);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10080164u);
    detail::writeGuestPtr(self, 0x7c, 0x10263910u);
    detail::writeGuestPtr(self, 0x78, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02307db8, &ctor_NavMeshMoveWithAS_02307db8);

void* ctor_NavMeshSlippedWalk_02308500(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023066e4u, self, arg);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100805acu);
    detail::writeGuestPtr(self, 0x7c, 0x10263910u);
    detail::writeGuestPtr(self, 0x78, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02308500, &ctor_NavMeshSlippedWalk_02308500);

void* ctor_NavMeshSwim_02308bac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023066e4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10080768u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeGuestPtr(self, 0x80, 0x10263910u);
    detail::writeGuestPtr(self, 0x7c, 0x10263a00u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x84));
    return self;
}
BOTW_EXPORT(0x02308bac, &ctor_NavMeshSwim_02308bac);

void* ctor_NeckSpin_023099fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe510u, self, arg);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10080c7cu);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x2c));
    detail::writeField<f32>(self, 0x38, 0.0f);
    return self;
}
BOTW_EXPORT(0x023099fc, &ctor_NeckSpin_023099fc);

void* ctor_NoAtTackleMove_02309f48(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x64u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0241bc08u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10080dd8u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02309f48, &ctor_NoAtTackleMove_02309f48);

void* ctor_NPCAnchorWait_0230bf9c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008195cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0x28));
    return self;
}
BOTW_EXPORT(0x0230bf9c, &ctor_NPCAnchorWait_0230bf9c);

void* ctor_NPCArmorProcessing_0230d088(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x15, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10081abcu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u8>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x0230d088, &ctor_NPCArmorProcessing_0230d088);

void* ctor_NPCBuyHorse_0230ddfc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10081dd0u);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x0230ddfc, &ctor_NPCBuyHorse_0230ddfc);

void* ctor_NPCDyeShopReception_023112bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10082a08u);
    detail::writeField<u8>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x023112bc, &ctor_NPCDyeShopReception_023112bc);

void* ctor_NPCDyeShopSelectMaterial_02311978(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10082b4cu);
    return self;
}
BOTW_EXPORT(0x02311978, &ctor_NPCDyeShopSelectMaterial_02311978);

void* ctor_NPCEscape_023123fc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x031162f8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10082f08u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x54, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x74, 0.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<u32>(self, 0x78, 0x0u);
    return self;
}
BOTW_EXPORT(0x023123fc, &ctor_NPCEscape_023123fc);

void* ctor_NPCGiveReward_02315100(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100834e8u);
    return self;
}
BOTW_EXPORT(0x02315100, &ctor_NPCGiveReward_02315100);

void* ctor_NPCHorseCustomReception_023159b0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10083674u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u8>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x023159b0, &ctor_NPCHorseCustomReception_023159b0);

void* ctor_NPCHorseReception_02316450(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100837ccu);
    return self;
}
BOTW_EXPORT(0x02316450, &ctor_NPCHorseReception_02316450);

void* ctor_NPCHorseReceptionRelease_02316a00(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10083924u);
    return self;
}
BOTW_EXPORT(0x02316a00, &ctor_NPCHorseReceptionRelease_02316a00);

void* ctor_NPCHorseReceptionResurrect_02316fb0(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10083a7cu);
    return self;
}
BOTW_EXPORT(0x02316fb0, &ctor_NPCHorseReceptionResurrect_02316fb0);

void* ctor_NPCKnockBackMove_02318684(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100840f4u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02318684, &ctor_NPCKnockBackMove_02318684);

void* ctor_NPCLerpDynAS_023190bc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x03324e1cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10084248u);
    detail::writeGuestPtr(self, 0x7c, 0x10263910u);
    detail::writeGuestPtr(self, 0x78, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023190bc, &ctor_NPCLerpDynAS_023190bc);

void* ctor_NPCMakeArtifact_02319700(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100843acu);
    detail::writeGuestPtr(self, 0x1c, 0x10084370u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x21, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x02319700, &ctor_NPCMakeArtifact_02319700);

void* ctor_NPCMakeItem_02319e58(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10084560u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x19, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02319e58, &ctor_NPCMakeItem_02319e58);

void* ctor_NPCNameHorse_0231af50(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x11, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008483cu);
    detail::writeField<u32>(self, 0x14, 0xffffffffu);
    detail::writeField<u8>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x0231af50, &ctor_NPCNameHorse_0231af50);

void* ctor_NPCPurchase_0231b8d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10084990u);
    detail::writeGuestPtr(self, 0x1c, 0x1008495cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x21, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x0231b8d0, &ctor_NPCPurchase_0231b8d0);

void* ctor_NPCPurchaseEnemyMaterial_0231be30(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10084ad4u);
    return self;
}
BOTW_EXPORT(0x0231be30, &ctor_NPCPurchaseEnemyMaterial_0231be30);

void* ctor_NpcRideWaitAction_0231d904(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x03328e18u, self, arg);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x100852ccu);
    return self;
}
BOTW_EXPORT(0x0231d904, &ctor_NpcRideWaitAction_0231d904);

void* ctor_NPCSale_0231e274(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10085428u);
    detail::writeGuestPtr(self, 0x1c, 0x100853f4u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x21, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x0231e274, &ctor_NPCSale_0231e274);

void* ctor_NPCSaleAppReception_0231e7d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10085600u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x0231e7d4, &ctor_NPCSaleAppReception_0231e7d4);

void* ctor_NPCSaleCollectedItem_0231eefc(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10085780u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x0231eefc, &ctor_NPCSaleCollectedItem_0231eefc);

void* ctor_NPCSalePictureReception_0231f9bc(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10085900u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x0231f9bc, &ctor_NPCSalePictureReception_0231f9bc);

void* ctor_NPCSaleReception_02320484(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10085a80u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x02320484, &ctor_NPCSaleReception_02320484);

void* ctor_NPCStartTurnToPlayer_02321cd0(void* self,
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
    detail::writeGuestPtr(self, 0xc, 0x10085fc4u);
    return self;
}
BOTW_EXPORT(0x02321cd0, &ctor_NPCStartTurnToPlayer_02321cd0);

void* ctor_NPCTargetMoveDynAs_0232ff54(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x108u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0232bfe8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10086eccu);
    detail::writeGuestPtr(self, 0x104, 0x10263910u);
    detail::writeGuestPtr(self, 0x100, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0232ff54, &ctor_NPCTargetMoveDynAs_0232ff54);

void* ctor_NPCTravelerRest_02333c3c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x14, 0x0u);
    detail::writeField<u8>(self, 0x15, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100877ecu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x02333c3c, &ctor_NPCTravelerRest_02333c3c);

void* ctor_NPCTurnToObject_02334b30(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10087c6cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x30));
    detail::writeField<u8>(self, 0x3d, 0x0u);
    detail::writeField<u8>(self, 0x3c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02334b30, &ctor_NPCTurnToObject_02334b30);

void* ctor_NPCTurnToObjectGreeting_02337aa4(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02334b30u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100880bcu);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02337aa4, &ctor_NPCTurnToObjectGreeting_02337aa4);

void* ctor_NPCTurnToPosition_0233967c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100882e4u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x28, 0x0u);
    detail::writeField<u8>(self, 0x29, 0x0u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x54));
    return self;
}
BOTW_EXPORT(0x0233967c, &ctor_NPCTurnToPosition_0233967c);

void* ctor_NPCWait_0233aabc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008846cu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0233aabc, &ctor_NPCWait_0233aabc);

void* ctor_NPCWaitDynAS_0233b0f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0233aabcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100885c8u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0233b0f8, &ctor_NPCWaitDynAS_0233b0f8);

void* ctor_NPCWaitDynFrame_0233b6ec(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0233c094u, self, arg);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10088750u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0233b6ec, &ctor_NPCWaitDynFrame_0233b6ec);

void* ctor_NPCWaitFrame_0233c094(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0233aabcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100888c4u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0233c094, &ctor_NPCWaitFrame_0233c094);

void* ctor_NullASPlay_0233c77c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10088b80u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0233c77c, &ctor_NullASPlay_0233c77c);

void* ctor_OctarockReloadWig_0233fab0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022a1e18u, self, arg);
    detail::writeField<u8>(self, 0x48, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008935cu);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x0233fab0, &ctor_OctarockReloadWig_0233fab0);

void* ctor_Off_02340144(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008954cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02340144, &ctor_Off_02340144);

void* ctor_On_023409f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008983cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023409f8, &ctor_On_023409f8);

void* ctor_OnCliffTurn_02340f5c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02437f54u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100899acu);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    return self;
}
BOTW_EXPORT(0x02340f5c, &ctor_OnCliffTurn_02340f5c);

void* ctor_OnCliffWait_023414dc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10089b38u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x023414dc, &ctor_OnCliffWait_023414dc);

void* ctor_OnEnterSwapActorBase_0234245c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0221d928u, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008a0b8u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x1c));
    return self;
}
BOTW_EXPORT(0x0234245c, &ctor_OnEnterSwapActorBase_0234245c);

void* ctor_OnetimeHoverASPlay_02343dbc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022a0150u, self, arg);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008a680u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02343dbc, &ctor_OnetimeHoverASPlay_02343dbc);

void* ctor_OnetimeStopASPlay_02344874(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023455c0u, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008a990u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02344874, &ctor_OnetimeStopASPlay_02344874);

void* ctor_OnetimeStopASSyncPlay_02345088(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02344874u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008aca0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02345088, &ctor_OnetimeStopASSyncPlay_02345088);

void* ctor_OneTimeWaterFloatStopASPlay_02345928(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0245ef94u, self, arg);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008af5cu);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02345928, &ctor_OneTimeWaterFloatStopASPlay_02345928);

void* ctor_OpenDungeonMessage_02346968(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008b4ecu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02346968, &ctor_OpenDungeonMessage_02346968);

void* ctor_OpenDungeonSmallTitle_0234766c(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008b6acu);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0234766c, &ctor_OpenDungeonSmallTitle_0234766c);

void* ctor_OpenDungeonTitle_0234908c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008ba38u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0234908c, &ctor_OpenDungeonTitle_0234908c);

void* ctor_OpenGetDemoDialog_0234ba78(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008bff0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u8>(self, 0x25, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x0234ba78, &ctor_OpenGetDemoDialog_0234ba78);

void* ctor_OpenGetDemoDialogDressFairy_0234cbd0(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x14u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008c134u);
    return self;
}
BOTW_EXPORT(0x0234cbd0, &ctor_OpenGetDemoDialogDressFairy_0234cbd0);

void* ctor_OpenItemDownloadDemo_0234d76c(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008c3ecu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    return self;
}
BOTW_EXPORT(0x0234d76c, &ctor_OpenItemDownloadDemo_0234d76c);

void* ctor_OpenMessageDialog_0234f7c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0234fe1cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008c7ecu);
    detail::writeGuestPtr(self, 0x4c, 0x10263910u);
    detail::writeGuestPtr(self, 0x48, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0234f7c8, &ctor_OpenMessageDialog_0234f7c8);

void* ctor_OpenMessageDialogTrig_023521b0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x24u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008cc6cu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023521b0, &ctor_OpenMessageDialogTrig_023521b0);

void* ctor_OpenMessageDialogWithSkelAnm_02353894(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0234fe1cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008cdc4u);
    detail::writeGuestPtr(self, 0x4c, 0x10263910u);
    detail::writeGuestPtr(self, 0x48, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02353894, &ctor_OpenMessageDialogWithSkelAnm_02353894);

void* ctor_OpenPickup_02353f4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008cf34u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02353f4c, &ctor_OpenPickup_02353f4c);

void* ctor_OpenPorch_02354a34(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x15, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008d088u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u8>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02354a34, &ctor_OpenPorch_02354a34);

void* ctor_OpenPouchAddStockNum_023552b8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u8>(self, 0x15, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1008d1d4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u8>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x023552b8, &ctor_OpenPouchAddStockNum_023552b8);

void* ctor_PhysBodyPartLod_023563dc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008d6b8u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x023563dc, &ctor_PhysBodyPartLod_023563dc);

void* ctor_PlayASForDemo_02357934(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008dbc4u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x34));
    detail::writeField<u8>(self, 0x3c, 0x0u);
    detail::writeField<u8>(self, 0x3d, 0x0u);
    detail::writeField<u8>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    return self;
}
BOTW_EXPORT(0x02357934, &ctor_PlayASForDemo_02357934);

void* ctor_PlayerInAreaAutoEnemyForbidTag_0235d9f8(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02107274u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008eab4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0235d9f8, &ctor_PlayerInAreaAutoEnemyForbidTag_0235d9f8);

void* ctor_PlayerWarpEffectValueSetter_0235fdc4(void* self,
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
    detail::writeGuestPtr(self, 0xc, 0x1008f1f8u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x24, 1.0f);
    return self;
}
BOTW_EXPORT(0x0235fdc4, &ctor_PlayerWarpEffectValueSetter_0235fdc4);

void* ctor_PreAttack_0236101c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008f53cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x1008f4b4u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x101b21bcu);
    return self;
}
BOTW_EXPORT(0x0236101c, &ctor_PreAttack_0236101c);

void* ctor_PreductVacuumBurstShoot_0236233c(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xd4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022a0950u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008f8a8u);
    detail::writeField<u32>(self, 0xb8, 0x0u);
    detail::writeGuestPtr(self, 0xbc, 0x10263a00u);
    detail::writeGuestPtr(self, 0xc0, 0x10263910u);
    detail::writeGuestPtr(self, 0xc4, 0x10263a00u);
    detail::writeGuestPtr(self, 0xc8, 0x10263910u);
    detail::writeField<u32>(self, 0xd0, 0x0u);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    return self;
}
BOTW_EXPORT(0x0236233c, &ctor_PreductVacuumBurstShoot_0236233c);

void* ctor_PunchAttack_023679e8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023455c0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10090810u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x3c), 0x3u, 0x8u, 0x2368260u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeGuestPtr(self, 0x64, 0x100906d8u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u8>(self, 0x68, 0x0u);
    detail::writeGuestPtr(self, 0x64, 0x101b21bcu);
    return self;
}
BOTW_EXPORT(0x023679e8, &ctor_PunchAttack_023679e8);

void* ctor_RailMove_0236d7c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0215d03cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10091458u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    botw::abi::call<void>(0x033a5e34u, detail::addOffset(self, 0x3c));
    return self;
}
BOTW_EXPORT(0x0236d7c8, &ctor_RailMove_0236d7c8);

void* ctor_RandomJump_0236e070(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10091624u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x30));
    detail::writeField<u8>(self, 0x48, 0x0u);
    detail::writeField<u8>(self, 0x7c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0236e070, &ctor_RandomJump_0236e070);

void* ctor_ReflectThrown_0236ff5c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10091d7cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    detail::writeField<u8>(self, 0x25, 0x1u);
    return self;
}
BOTW_EXPORT(0x0236ff5c, &ctor_ReflectThrown_0236ff5c);

void* ctor_RemainElectricCannonBeamFire_02372b1c(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009268cu);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x02372b1c, &ctor_RemainElectricCannonBeamFire_02372b1c);

void* ctor_RemainElectricCannonBeamHerald_02374324(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1e8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100928c0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writePtr(self, 0x2c, detail::addOffset(self, 0x24));
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x100929c0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u8>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<f32>(self, 0x68, 1.0f);
    detail::writeField<u8>(self, 0x70, 0x0u);
    botw::abi::call<void>(0x02b270bcu, detail::addOffset(self, 0x74));
    return self;
}
BOTW_EXPORT(0x02374324, &ctor_RemainElectricCannonBeamHerald_02374324);

void* ctor_RemainElectricCannonCharge_02375904(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x198u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10092a60u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    botw::abi::call<void>(0x02b270bcu, detail::addOffset(self, 0x24));
    return self;
}
BOTW_EXPORT(0x02375904, &ctor_RemainElectricCannonCharge_02375904);

void* ctor_RemainsFireDroneRailMove_02377808(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10092fc8u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549df0u));
    return self;
}
BOTW_EXPORT(0x02377808, &ctor_RemainsFireDroneRailMove_02377808);

void* ctor_RemainsFireDroneRailStop_02378bb8(void* self,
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
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x10093148u);
    detail::writeField<u32>(self, 0x1c, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549df0u));
    return self;
}
BOTW_EXPORT(0x02378bb8, &ctor_RemainsFireDroneRailStop_02378bb8);

void* ctor_RemainsFireTailAttack_0237a040(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100932a4u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0237a040, &ctor_RemainsFireTailAttack_0237a040);

void* ctor_RemainsWaterBulletRevive_0237be90(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0237dd44u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10093944u);
    detail::writeGuestPtr(self, 0x64, 0x10263910u);
    detail::writeGuestPtr(self, 0x60, 0x10263a00u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    return self;
}
BOTW_EXPORT(0x0237be90, &ctor_RemainsWaterBulletRevive_0237be90);

void* ctor_RemainsWaterBulletShooter_0237c8d4(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x78u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10093bb0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<u8>(self, 0x74, 0x1u);
    return self;
}
BOTW_EXPORT(0x0237c8d4, &ctor_RemainsWaterBulletShooter_0237c8d4);

void* ctor_RemainsWaterBulletWait_0237dd44(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0237adb0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10093da4u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    return self;
}
BOTW_EXPORT(0x0237dd44, &ctor_RemainsWaterBulletWait_0237dd44);

void* ctor_RemainsWaterChaseBulletFall_0237ecdc(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10093f4cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0237ecdc, &ctor_RemainsWaterChaseBulletFall_0237ecdc);

void* ctor_RemainsWaterExplodeBulletMove_02380ccc(void* self,
                                                  const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0237adb0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10094450u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u8>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<f32>(self, 0x84, 1.0f);
    detail::writeField<f32>(self, 0x80, 1.0f);
    return self;
}
BOTW_EXPORT(0x02380ccc, &ctor_RemainsWaterExplodeBulletMove_02380ccc);

void* ctor_RemainsWindBarrier_02383400(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100945a4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    return self;
}
BOTW_EXPORT(0x02383400, &ctor_RemainsWindBarrier_02383400);

void* ctor_RequestEvent_02384590(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10094ef8u);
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
BOTW_EXPORT(0x02384590, &ctor_RequestEvent_02384590);

void* ctor_RequestEventFromMapUnit_023855d0(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10095260u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x023855d0, &ctor_RequestEventFromMapUnit_023855d0);

void* ctor_ResetGimmick_02387140(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100957e4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x02387140, &ctor_ResetGimmick_02387140);

void* ctor_RisingAirOneTime_0238d50c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020ea474u, self, arg);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10096764u);
    detail::writeField<u32>(self, 0x50, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    return self;
}
BOTW_EXPORT(0x0238d50c, &ctor_RisingAirOneTime_0238d50c);

void* ctor_RodMagicPhysBallDivision_0238fbe8(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x16cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0238dbd4u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10096c90u);
    detail::writeField<u32>(self, 0x130, 0x0u);
    detail::writeField<u32>(self, 0x128, 0x0u);
    detail::writeField<u32>(self, 0x12c, 0x0u);
    detail::writeGuestPtr(self, 0x138, 0x10263910u);
    detail::writeGuestPtr(self, 0x134, 0x10263a00u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x13c), 0x3u, 0xcu, 0x2390a3cu);
    return self;
}
BOTW_EXPORT(0x0238fbe8, &ctor_RodMagicPhysBallDivision_0238fbe8);

void* ctor_Rotate_02390f90(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10096f7cu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549df0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x02390f90, &ctor_Rotate_02390f90);

void* ctor_RotatedWait_0239169c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100970d0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549df0u));
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x0239169c, &ctor_RotatedWait_0239169c);

void* ctor_SandwormASPlay_02391f08(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10097534u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02391f08, &ctor_SandwormASPlay_02391f08);

void* ctor_SandwormDamageJumpReaction_02393e3c(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x38u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10097990u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeField<u8>(self, 0x34, 0x1u);
    return self;
}
BOTW_EXPORT(0x02393e3c, &ctor_SandwormDamageJumpReaction_02393e3c);

void* ctor_SandwormMove_02395b08(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023006f8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10097e90u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0xa8, 0x0u);
    detail::writeField<u32>(self, 0xac, 0x0u);
    detail::writeField<u32>(self, 0xa4, 0x0u);
    detail::writeField<u32>(self, 0xa0, 0x0u);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeField<u32>(self, 0xb0, 0x0u);
    detail::writeField<u32>(self, 0xb4, 0x0u);
    return self;
}
BOTW_EXPORT(0x02395b08, &ctor_SandwormMove_02395b08);

void* ctor_SandwormNavMove_02396a78(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x9cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02307db8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10098154u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    return self;
}
BOTW_EXPORT(0x02396a78, &ctor_SandwormNavMove_02396a78);

void* ctor_SandwormTackleMove_02397990(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xd4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0241b50cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100983c8u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeGuestPtr(self, 0x8c, 0x10263910u);
    detail::writeGuestPtr(self, 0x88, 0x10263a00u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u8>(self, 0x98, 0x0u);
    detail::writeField<u8>(self, 0x99, 0x0u);
    detail::writeField<f32>(self, 0x94, 1.0f);
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x9c));
    detail::writeField<u32>(self, 0xbc, detail::readField<u32>(self, 0x0));
    detail::writeField<u32>(self, 0xc4, 0x0u);
    detail::writeField<u32>(self, 0xc0, 0x0u);
    detail::writeField<u32>(self, 0xc8, 0x0u);
    botw::abi::call<void>(0x0308ea24u, detail::addOffset(self, 0xc0), 0x2u,
                          detail::addOffset(self, 0xcc));
    return self;
}
BOTW_EXPORT(0x02397990, &ctor_SandwormTackleMove_02397990);

void* ctor_Search_02399320(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023455c0u, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x10098850u);
    return self;
}
BOTW_EXPORT(0x02399320, &ctor_Search_02399320);

void* ctor_SellPictureBookUIDemo_023997e0(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100989a4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x023997e0, &ctor_SellPictureBookUIDemo_023997e0);

void* ctor_SetActorNameToGameDataString_0239d988(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100998f8u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    return self;
}
BOTW_EXPORT(0x0239d988, &ctor_SetActorNameToGameDataString_0239d988);

void* ctor_SetChallengeIcon_0239eb94(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10099da8u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x0239eb94, &ctor_SetChallengeIcon_0239eb94);

void* ctor_SetComebackPosition_0239f5ac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10099f04u);
    detail::writeGuestPtr(self, 0x18, 0x1009a00cu);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0239f5ac, &ctor_SetComebackPosition_0239f5ac);

void* ctor_SetFrameASPlay_023a42d0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x28u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009ae78u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    return self;
}
BOTW_EXPORT(0x023a42d0, &ctor_SetFrameASPlay_023a42d0);

void* ctor_SetMaterialVisible_023a748c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1009bc7cu);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023a748c, &ctor_SetMaterialVisible_023a748c);

void* ctor_SetOwnedHorseAS_023a8070(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009bf24u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023a8070, &ctor_SetOwnedHorseAS_023a8070);

void* ctor_SetRequestAttention_023a8ed8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x20u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009c294u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023a8ed8, &ctor_SetRequestAttention_023a8ed8);

void* ctor_SetTargetFrameMtx_023a9b18(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009c6e0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023a9b18, &ctor_SetTargetFrameMtx_023a9b18);

void* ctor_SetTreasure_023aa4a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009c96cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    return self;
}
BOTW_EXPORT(0x023aa4a8, &ctor_SetTreasure_023aa4a8);

void* ctor_ShelterFromRain_023ac674(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1009d138u);
    detail::writeGuestPtr(self, 0x18, 0x1009d248u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u8>(self, 0x28, 0x0u);
    detail::writeField<u8>(self, 0x29, 0x0u);
    return self;
}
BOTW_EXPORT(0x023ac674, &ctor_ShelterFromRain_023ac674);

void* ctor_ShiekSensorPlusDownloadDemo_023acb88(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1009d324u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    return self;
}
BOTW_EXPORT(0x023acb88, &ctor_ShiekSensorPlusDownloadDemo_023acb88);

void* ctor_Shock_023ad380(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009d534u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    return self;
}
BOTW_EXPORT(0x023ad380, &ctor_Shock_023ad380);

void* ctor_ShockDynamicWeapon_023ae0a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023ad380u, self, arg);
    detail::writeField<u8>(self, 0x48, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1009d6f4u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    return self;
}
BOTW_EXPORT(0x023ae0a8, &ctor_ShockDynamicWeapon_023ae0a8);

void* ctor_ShockWave_023aee6c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009d8c4u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x28, 1.0f);
    return self;
}
BOTW_EXPORT(0x023aee6c, &ctor_ShockWave_023aee6c);

void* ctor_ShootingStartFlying_023b1d24(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009df30u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    return self;
}
BOTW_EXPORT(0x023b1d24, &ctor_ShootingStartFlying_023b1d24);

void* ctor_ShowPhoto_023b3e9c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009e31cu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023b3e9c, &ctor_ShowPhoto_023b3e9c);

void* ctor_ShutterClose_023b4660(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009e494u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(self, 0x44, detail::readGlobal<u32>(0x10549df0u));
    return self;
}
BOTW_EXPORT(0x023b4660, &ctor_ShutterClose_023b4660);

void* ctor_ShutterCloseWait_023b4e80(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009e5ecu);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023b4e80, &ctor_ShutterCloseWait_023b4e80);

void* ctor_ShutterOpen_023b5260(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009e778u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x34, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x38, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x44, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x48, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(self, 0x4c, detail::readGlobal<u32>(0x10549df0u));
    return self;
}
BOTW_EXPORT(0x023b5260, &ctor_ShutterOpen_023b5260);

void* ctor_ShutterOpenWait_023b5c04(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009e8e4u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x24, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549df0u));
    return self;
}
BOTW_EXPORT(0x023b5c04, &ctor_ShutterOpenWait_023b5c04);

void* ctor_SideWalk_023b88a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023b6480u, self, arg);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1009f17cu);
    detail::writeGuestPtr(self, 0x9c, 0x10263910u);
    detail::writeGuestPtr(self, 0x98, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023b88a4, &ctor_SideWalk_023b88a4);

void* ctor_SimpleGrabWithAS_023b9624(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023b918cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009f74cu);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023b9624, &ctor_SimpleGrabWithAS_023b9624);

void* ctor_SimpleLineBeam_023ba270(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009fad8u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    return self;
}
BOTW_EXPORT(0x023ba270, &ctor_SimpleLineBeam_023ba270);

void* ctor_SimpleUniqueTalk_023baa84(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x18u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1009ff60u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023baa84, &ctor_SimpleUniqueTalk_023baa84);

void* ctor_SiteBossBowBlowOff_023bd970(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xf0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022ce2dcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a036cu);
    detail::writeField<u32>(self, 0xec, 0x0u);
    detail::writeField<u32>(self, 0xe0, 0x0u);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeField<u32>(self, 0xe4, 0x0u);
    return self;
}
BOTW_EXPORT(0x023bd970, &ctor_SiteBossBowBlowOff_023bd970);

void* ctor_SiteBossBowChildDeviceBreak_023be4f8(void* self,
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
    detail::writeGuestPtr(self, 0xc, 0x100a0538u);
    detail::writeField<f32>(self, 0x18, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    return self;
}
BOTW_EXPORT(0x023be4f8, &ctor_SiteBossBowChildDeviceBreak_023be4f8);

void* ctor_SiteBossBowHoldTurn_023bea7c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02437f54u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a06e0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeGuestPtr(self, 0x6c, 0x10263910u);
    detail::writeGuestPtr(self, 0x68, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023bea7c, &ctor_SiteBossBowHoldTurn_023bea7c);

void* ctor_SiteBossChemicalPlus_023bf918(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a0aecu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeField<u8>(self, 0x30, 0x0u);
    return self;
}
BOTW_EXPORT(0x023bf918, &ctor_SiteBossChemicalPlus_023bf918);

void* ctor_SiteBossCreateChildDevice_023c01e4(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a0d98u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u8>(self, 0x21, 0x0u);
    detail::writeField<u8>(self, 0x22, 0x0u);
    detail::writeField<u8>(self, 0x20, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    return self;
}
BOTW_EXPORT(0x023c01e4, &ctor_SiteBossCreateChildDevice_023c01e4);

void* ctor_SiteBossCreateIceSplinter_023c1980(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a0f54u);
    detail::writeGuestPtr(self, 0x14, 0x10263910u);
    detail::writeGuestPtr(self, 0x10, 0x10263a00u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u8>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    return self;
}
BOTW_EXPORT(0x023c1980, &ctor_SiteBossCreateIceSplinter_023c1980);

void* ctor_SiteBossDie_023c27c4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x2cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a1148u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    return self;
}
BOTW_EXPORT(0x023c27c4, &ctor_SiteBossDie_023c27c4);

void* ctor_SiteBossGetUpLinear_023c3964(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x110u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022564d0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a1558u);
    detail::writeField<u32>(self, 0x104, 0x0u);
    detail::writeField<u32>(self, 0x10c, 0x0u);
    detail::writeField<u32>(self, 0x108, 0x0u);
    return self;
}
BOTW_EXPORT(0x023c3964, &ctor_SiteBossGetUpLinear_023c3964);

void* ctor_SiteBossLswordFireBall_023c8588(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a1ed4u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    return self;
}
BOTW_EXPORT(0x023c8588, &ctor_SiteBossLswordFireBall_023c8588);

void* ctor_SiteBossLswordFirstCreateFBall_023c9490(void* self,
                                                   const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a20ecu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    return self;
}
BOTW_EXPORT(0x023c9490, &ctor_SiteBossLswordFirstCreateFBall_023c9490);

void* ctor_SiteBossLswordPostWarp_023c9f48(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022d87d0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a22a8u);
    detail::writeGuestPtr(self, 0x80, 0x10263910u);
    detail::writeGuestPtr(self, 0x7c, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023c9f48, &ctor_SiteBossLswordPostWarp_023c9f48);

void* ctor_SiteBossLswordPreWarp_023ca6d8(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x022da178u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a245cu);
    detail::writeGuestPtr(self, 0x4c, 0x10263910u);
    detail::writeGuestPtr(self, 0x48, 0x10263a00u);
    return self;
}
BOTW_EXPORT(0x023ca6d8, &ctor_SiteBossLswordPreWarp_023ca6d8);

void* ctor_SiteBossLswordThrowFireBall_023cadc8(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x728u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a2710u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u8>(self, 0x40, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x44), 0x15u, 0x54u, 0x23ccec0u);
    return self;
}
BOTW_EXPORT(0x023cadc8, &ctor_SiteBossLswordThrowFireBall_023cadc8);

void* ctor_SiteBossLswordTornadoAttack_023cd2f4(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a291cu);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    botw::abi::call<void>(0x02b7d5b8u, detail::addOffset(self, 0x34));
    return self;
}
BOTW_EXPORT(0x023cd2f4, &ctor_SiteBossLswordTornadoAttack_023cd2f4);

void* ctor_SiteBossLswordWhirlSlash_023ceac8(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x120u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023c4520u, self, arg);
    detail::writeField<u8>(self, 0x11c, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100a2c60u);
    detail::writeField<u32>(self, 0x114, 0x0u);
    detail::writeField<u32>(self, 0x118, 0x0u);
    return self;
}
BOTW_EXPORT(0x023ceac8, &ctor_SiteBossLswordWhirlSlash_023ceac8);

void* ctor_SiteBossShieldBashAttack_023d10fc(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a3320u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x28));
    detail::writeField<u8>(self, 0x59, 0x0u);
    detail::writeField<u8>(self, 0x58, 0x0u);
    return self;
}
BOTW_EXPORT(0x023d10fc, &ctor_SiteBossShieldBashAttack_023d10fc);

void* ctor_SiteBossShootIceSplinter_023d2eb8(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x32cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a375cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u8>(self, 0x32, 0x0u);
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u8>(self, 0x31, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x38), 0x9u, 0x54u, 0x23d4098u);
    return self;
}
BOTW_EXPORT(0x023d2eb8, &ctor_SiteBossShootIceSplinter_023d2eb8);
} // namespace uking::action
