// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_AirOctaRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x024c6198u, self);
    if (res != 0) {
        botw::abi::call<void>(0x024c46a0u, res, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    botw::abi::call<void>(0x0315a3b0u, self, params);
}

void enter_AirOctaWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    botw::abi::call<void>(0x037b8284u, self,
                          static_cast<u32>(botw::global_at<be<u32>, 0x104631bcu>()), 0x0u);
}

void enter_AnimalBattleMoveLeave(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<f32>>(self, 0x2cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x28u) = -1.0f;
    fieldAt<be<f32>>(self, 0x34u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<f32>>(self, 0x38u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x4u));
    fieldAt<be<f32>>(self, 0x40u) = -1.0f;
    fieldAt<be<f32>>(self, 0x3cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x8u));
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x44u) = -1.0f;
    const u32 res = botw::abi::call<u32>(0x024cf8c4u, self);
    if (res != 0) {
        botw::abi::call<void>(0x024cfb8cu, self);
        return;
    } else {
        botw::abi::call<void>(0x024cf93cu, self);
        return;
    }
}

void enter_AssassinBattleMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x024e88a4u, self);
    if (res == 0) {
        botw::abi::call<void>(0x025d9580u, self);
        return;
    } else {
        botw::abi::call<void>(0x024e894cu, self);
        return;
    }
}

void enter_AssassinBossFirstBattleMove(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x024ef114u, self);
    if (res == 0) {
        botw::abi::call<void>(0x024ef56cu, self);
        return;
    } else {
        botw::abi::call<void>(0x024ef290u, self);
        return;
    }
}

void enter_AssassinBossFirstRangeKeepMove(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x024f0684u, self);
    if (res != 0) {
        botw::abi::call<void>(0x025d9580u, self);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x025d8f40u, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x025d940cu, self);
            return;
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x025d9080u, self);
            if (res_3 != 0) {
                botw::abi::call<void>(0x025d940cu, self);
                return;
            } else {
                botw::abi::call<void>(0x025d91a0u, self);
                return;
            }
        }
    }
}

void enter_AssassinBossFirstRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024f5ed8u, self, params);
    fieldAt<u8>(self, 0x1ccu) = static_cast<u8>(0x0u);
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100ce488u>("TgtBarrier"));
        botw::abi::call<void>(0x02c1a8b0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              key_0.ptr());
    }
}

void enter_AssassinBossRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024f5ed8u, self, params);
    botw::abi::call<void>(0x024f3840u, self);
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u,
                          (reinterpret_cast<u8*>(self) + 0x1ecu));
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100ced90u>("TgtBarrier"));
        botw::abi::call<void>(0x02c1a8b0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              key_0.ptr());
    }
    fieldAt<u8>(self, 0x294u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x200u) = static_cast<u8>(0x0u);
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f3d8u, res, 0x1u, 0xffffffffu);
    }
}

void enter_AssassinMiddleMagicAfter(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
        botw::abi::call<void>(0x02921070u, self);
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    } else {
        botw::abi::call<void>(0x025002a8u, self);
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    }
}

void enter_AttackHitCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0250727cu, self);
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
}

void enter_BigCannon(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x99u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x8cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x94u) = 0.0f;
    fieldAt<be<f32>>(self, 0x88u) =
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)) *
         0.0174532924f);
    fieldAt<u8>(self, 0x98u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x02512410u, self);
    auto* res = botw::abi::call<void*>(0x02c19620u);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 =
        botw::abi::call<u32>(0x037a7ef0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)));
    if (res_2 != 0) {
        botw::abi::call<void>(0x034a9ae0u, res_2);
        botw::abi::call<void>(0x034a9e18u, res_2, 0x0u, 0x0u);
    }
    fieldAt<u8>(self, 0x9bu) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x9au) = static_cast<u8>(0x0u);
}

void enter_CalledEnemyMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0) {
        aiSetFailed(self);
        return;
    } else {
        const u32 res =
            botw::abi::call<u32>(0x0378da88u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
        if (res != 0) {
            botw::abi::call<void>(0x025316ccu, self);
            return;
        } else {
            aiSetFailed(self);
            return;
        }
    }
}

void enter_ChemicalWeaponRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0327b808u, self);
    fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
    fieldAt<u8>(self, 0xa8u) = static_cast<u8>(0x1u);
    virtualCall<void>(self, 0xcu, 43u);
}

void enter_ChildHaveSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x0254097cu, self, params);
        return;
    } else {
        botw::abi::call<void>(0x0254096cu, self, params);
        return;
    }
}

void enter_ChmCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x025414b8u, self);
    if (res == 0) {
        botw::abi::call<void>(0x02541580u, self);
        fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    } else {
        botw::abi::call<void>(0x02541570u, self);
        fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    }
}

void enter_ChuchuJellyRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026dc578u, self);
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
}

void enter_CookPotRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) !=
              0)) {
            fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) =
                (reinterpret_cast<u8*>(self) + 0x1f0u);
        }
    }
    if (!(fieldAt<u8>(self, 0x29u) == 0)) {
        fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    }
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x100ddd4cu>("Cook"));
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x100ddd54u>("KillTime"));
    const u32 res = botw::abi::call<u32>(0x02555c64u, self);
    if (res == 0) {
        botw::abi::call<void>(0x02555f2cu, self);
        botw::abi::call<void>(0x02555e78u, self);
    } else {
        botw::abi::call<void>(0x02555cb4u, self);
        botw::abi::call<void>(0x02555e78u, self);
    }
}

void enter_CreationNestOnTree(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026dbbb8u, self, params);
    botw::abi::call<void>(0x02b3e830u, (reinterpret_cast<u8*>(self) + 0x74u));
    fieldAt<be<f32>>(self, 0x78u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
}

void enter_DangerAvoidFlagSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0255b284u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0255b374u, self, params);
        return;
    } else {
        botw::abi::call<void>(0x0255b364u, self, params);
        return;
    }
}

void enter_DgnObj_DLC_CogWheel_Physics_Ctr(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02560b30u, self);
    botw::abi::call<void>(0x02c1b4fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
}

void enter_DgnObj_DLC_SliderBlock(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03798804u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x20u));
}

void enter_DoChangeOneTime(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res =
        botw::abi::call<u32>(0x0379a9acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0256681cu, self);
        return;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02566884u, self);
            return;
        } else {
            botw::abi::call<void>(0x0256681cu, self);
            return;
        }
    }
}

void enter_DoorRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    botw::abi::call<void>(0x0256b8ecu, self);
}

void enter_DoubtItemSubTargetSelect(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        aiChangeChildRaw(self,
                         rodataStr<0x100e2330u>("\xe3\x81\xaa\xe3\x81\x8b\xe3\x81\xa3\xe3\x81\x9f"),
                         params);
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x024990a0u, res, 0x80u);
        if (res_2 != 0) {
            aiChangeChildRaw(
                self, rodataStr<0x100e2330u>("\xe3\x81\xaa\xe3\x81\x8b\xe3\x81\xa3\xe3\x81\x9f"),
                params);
        } else {
            aiChangeChildRaw(self, rodataStr<0x100e2324u>("\xe3\x81\x82\xe3\x81\xa3\xe3\x81\x9f"),
                             params);
        }
    }
}

void enter_DrawnSwordBowSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x025811b4u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x02581238u, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x025812bcu, self, params);
            return;
        } else {
            botw::abi::call<void>(0x025812acu, self, params);
            return;
        }
    } else {
        botw::abi::call<void>(0x02581228u, self, params);
        return;
    }
}

void enter_DungeonRotateTagCont(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0258a538u, self);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x0u);
}

void enter_DungeonRotateTagInOrder(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x0u);
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x0258a528u, self);
        return;
    } else {
        botw::abi::call<void>(0x0258a518u, self);
        return;
    }
}

void enter_DungeonRotateTagShuttle(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    if (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) > 0.0f) {
        botw::abi::call<void>(0x0258aa14u, self);
        fieldAt<u8>(self, 0x24u) = static_cast<u8>(0x0u);
    } else {
        botw::abi::call<void>(0x0258aa04u, self);
        fieldAt<u8>(self, 0x24u) = static_cast<u8>(0x0u);
    }
}

void enter_ElectricCable(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)
        return;
    const u32 res =
        botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    fieldAt<be<u32>>(self, 0x24u) = res;
    if (res == 0) {
        botw::abi::call<void>(0x0258dd34u, self);
        return;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
        fieldAt<be<u32>>(self, 0x28u) = res_2;
        if (res_2 == 0) {
            botw::abi::call<void>(0x0258dd34u, self);
            return;
        } else {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
                botw::abi::call<void>(0x0258dd34u, self);
                return;
            } else {
                const u32 res_3 = botw::abi::call<u32>(
                    0x0313834cu, static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
                if (res_3 == 0) {
                    botw::abi::call<void>(0x0258dd34u, self);
                    return;
                } else {
                    auto* res_4 = botw::abi::call<void*>(
                        0x0313834cu, static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
                    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(res_4, 0x0u));
                    if (static_cast<u32>(fieldAt<be<u32>>(res_4, 0x0u)) != 0) {
                        fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                        fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
                        fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                        fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
                        fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
                        botw::abi::call<void>(0x0258dd34u, self);
                        fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0x0u);
                        return;
                    } else {
                        botw::abi::call<void>(0x0258dd34u, self);
                        return;
                    }
                }
            }
        }
    }
}

void enter_EnemyAngry(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0258ea38u, self);
    if (res != 0) {
        botw::abi::call<void>(0x0258eaf8u, self);
        return;
    } else {
        botw::abi::call<void>(0x0258ea50u, self);
        return;
    }
}

void enter_EnemyAttackAndAway(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x02b72a28u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0258f74cu, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x0258f99cu, self);
            return;
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x0258f800u, self);
            if (res_3 != 0) {
                botw::abi::call<void>(0x0258f99cu, self);
                return;
            } else {
                botw::abi::call<void>(0x0258f8f4u, self);
                return;
            }
        }
    } else {
        const u32 res_4 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
        if (res_4 != 0) {
            const u32 res_5 = botw::abi::call<u32>(0x0258f74cu, self);
            if (res_5 == 0) {
                botw::abi::call<void>(0x0258f99cu, self);
                return;
            } else {
                const u32 res_6 = botw::abi::call<u32>(0x0258f800u, self);
                if (res_6 != 0) {
                    botw::abi::call<void>(0x0258f99cu, self);
                    return;
                } else {
                    botw::abi::call<void>(0x0258f8f4u, self);
                    return;
                }
            }
        } else {
            const u32 res_7 = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
            if (res_7 != 0) {
                const u32 res_8 = botw::abi::call<u32>(0x0258f74cu, self);
                if (res_8 == 0) {
                    botw::abi::call<void>(0x0258f99cu, self);
                    return;
                } else {
                    const u32 res_9 = botw::abi::call<u32>(0x0258f800u, self);
                    if (res_9 != 0) {
                        botw::abi::call<void>(0x0258f99cu, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x0258f8f4u, self);
                        return;
                    }
                }
            } else {
                const u32 res_10 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                if (res_10 == 0) {
                    botw::abi::call<void>(0x0258f99cu, self);
                    return;
                } else {
                    const u32 res_11 = botw::abi::call<u32>(0x0258f74cu, self);
                    if (res_11 == 0) {
                        botw::abi::call<void>(0x0258f99cu, self);
                        return;
                    } else {
                        const u32 res_12 = botw::abi::call<u32>(0x0258f800u, self);
                        if (res_12 != 0) {
                            botw::abi::call<void>(0x0258f99cu, self);
                            return;
                        } else {
                            botw::abi::call<void>(0x0258f8f4u, self);
                            return;
                        }
                    }
                }
            }
        }
    }
}

void enter_EnemyCalledAppear(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f94cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            1.5f);
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    virtualCall<void>(self, 0xcu, 33u);
}

void enter_EnemyChaseTargetAndAction(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0277e918u, self);
    virtualCall<void>(self, 0xcu, 36u);
}

void enter_EnemyCutRope(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x38u) = 0x3u;
    const u32 res = botw::abi::call<u32>(0x0259e768u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0259eb78u, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x0259ee5cu, self);
            return;
        } else {
            botw::abi::call<void>(0x0259ec08u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x0259e924u, self);
        return;
    }
}

void enter_EnemyDefaultReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = aiCallWithName<u32>(0x03397df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        rodataStr<0x100e9a04u>("Grab"));
    if (res == 0) {
        fieldAt<u8>(self, 0x3au) = static_cast<u8>(0x0u);
        virtualCall<void>(self, 0xcu, 43u);
        botw::abi::call<void>(0x025a0a78u, self, params);
        fieldAt<be<u32>>(self, 0x34u) =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    } else {
        fieldAt<u8>(self, 0x3au) = static_cast<u8>(0x1u);
        aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x100e9a04u>("Grab"));
        virtualCall<void>(self, 0xcu, 43u);
        botw::abi::call<void>(0x025a0a78u, self, params);
        fieldAt<be<u32>>(self, 0x34u) =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    }
}

void enter_EnemyEscape(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    const u32 res =
        botw::abi::call<u32>(0x02b72a28u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x025a3f6cu, self);
        if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u)) > 1.1920929e-07f)) {
            aiSetFinished(self);
            return;
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x025a4030u, self);
            if (res_2 != 0)
                return;
            if (fieldAt<u8>(self, 0x44u) == 0)
                return;
            aiSetFinished(self);
            return;
        }
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
        if (res_3 != 0) {
            botw::abi::call<void>(0x025a3f6cu, self);
            if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u)) > 1.1920929e-07f)) {
                aiSetFinished(self);
                return;
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x025a4030u, self);
                if (res_4 != 0)
                    return;
                if (fieldAt<u8>(self, 0x44u) == 0)
                    return;
                aiSetFinished(self);
                return;
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
            if (res_5 == 0) {
                botw::abi::call<void>(0x025a4100u, self);
                botw::abi::call<void>(0x025a3f6cu, self);
                return;
            } else {
                botw::abi::call<void>(0x025a3f6cu, self);
                if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u)) > 1.1920929e-07f)) {
                    aiSetFinished(self);
                    return;
                } else {
                    const u32 res_6 = botw::abi::call<u32>(0x025a4030u, self);
                    if (res_6 != 0)
                        return;
                    if (fieldAt<u8>(self, 0x44u) == 0)
                        return;
                    aiSetFinished(self);
                    return;
                }
            }
        }
    }
}

void enter_EnemyEscapeRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x02b72a28u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x025a78dcu, self);
        if (res_2 != 0) {
            botw::abi::call<void>(0x025a7a10u, self);
            return;
        } else {
            botw::abi::call<void>(0x025a7bb0u, self);
            return;
        }
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
        if (res_3 != 0) {
            const u32 res_4 = botw::abi::call<u32>(0x025a78dcu, self);
            if (res_4 != 0) {
                botw::abi::call<void>(0x025a7a10u, self);
                return;
            } else {
                botw::abi::call<void>(0x025a7bb0u, self);
                return;
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
            if (res_5 == 0) {
                botw::abi::call<void>(0x025a7a10u, self);
                return;
            } else {
                const u32 res_6 = botw::abi::call<u32>(0x025a78dcu, self);
                if (res_6 != 0) {
                    botw::abi::call<void>(0x025a7a10u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025a7bb0u, self);
                    return;
                }
            }
        }
    }
}

void enter_EnemyLifeSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100ec33cu>("\xe3\x83\x8f\xe3\x83\xb3\xe3\x82\xbf\xe3\x83\xbc"), params);
        return;
    } else {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x100ec328u>("\xe4\xb8\x80\xe8\x88\xac"), params);
            return;
        } else {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x100ec330u>("\xe8\xa6\x8b\xe5\xbc\xb5\xe3\x82\x8a"),
                                  params);
            return;
        }
    }
}

void enter_EnemyMoveBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
    virtualCall<void>(self, 0xcu, 36u);
}

void enter_EnemyNotice(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x025cbac0u, self);
    if (res == 0) {
        botw::abi::call<void>(0x025cbb80u, self);
        return;
    } else {
        botw::abi::call<void>(0x025cbad8u, self);
        return;
    }
}

void enter_EnemyPursuingAttackCheck(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    fieldAt<be<f32>>(self, 0x38u) = -1.0f;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
    if (res != 0) {
        botw::abi::call<void>(0x025d4d04u, self);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x025d4d04u, self);
            return;
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
            if (res_3 != 0) {
                botw::abi::call<void>(0x025d4d04u, self);
                return;
            } else {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                    (static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                     0x2000000u);
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                    (static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                     0xfeffffffu);
                const u32 res_4 = botw::abi::call<u32>(0x025d4884u, self);
                if (res_4 == 0) {
                    botw::abi::call<void>(0x025d4d04u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025d4b90u, self);
                    return;
                }
            }
        }
    }
}

void enter_EnemyRestraintCheckBattle(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
            if (res_3 == 0) {
                fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
                fieldAt<be<f32>>(self, 0x44u) = -1.0f;
                fieldAt<be<f32>>(self, 0x4cu) = 0.0f;
                fieldAt<be<f32>>(self, 0x50u) = -1.0f;
                fieldAt<be<f32>>(self, 0x40u) = 0.0f;
                fieldAt<be<f32>>(self, 0x48u) = 0.0f;
            }
        }
    }
    const u32 res_4 = botw::abi::call<u32>(0x025e1788u, self);
    if (res_4 == 0) {
        botw::abi::call<void>(0x025e1afcu, self);
        return;
    } else {
        botw::abi::call<void>(0x025e1a4cu, self);
        return;
    }
}

void enter_EnemyRoam(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfdffffffu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    fieldAt<u8>(self, 0x34u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x025e3100u, self);
}

void enter_EnemyTargetGearSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x025f8d44u, self);
    if (static_cast<s32>(res) < static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))) {
        botw::abi::call<void>(0x025f8e9cu, self, params);
        return;
    } else {
        botw::abi::call<void>(0x025f8e8cu, self, params);
        return;
    }
}

void enter_EnemyTargetInSightSelect(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x025f9a70u, self);
    if (res == 0) {
        botw::abi::call<void>(0x025f9a8cu, self, params);
        return;
    } else {
        botw::abi::call<void>(0x025f9a7cu, self, params);
        return;
    }
}

void enter_EnemyTimelineAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03276d64u, self);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfcffffffu);
}

void enter_FishSafeReturn(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x34u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(self, 0x38u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<u32>>(self, 0x3cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    botw::abi::call<void>(0x02613460u, self);
}

void enter_ForestGiantRecognizeTarget(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x2000000u) == 0) {
        botw::abi::call<void>(0x02623830u, self);
    } else {
        botw::abi::call<void>(0x02623778u, self);
    }
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
}

void enter_ForSaleOrNot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0339aaa8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x02628d80u, self);
        return;
    } else {
        botw::abi::call<void>(0x02628d70u, self);
        return;
    }
}

void enter_GanonBeastMoveSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x02636fd8u, self);
    if (res == 0) {
        botw::abi::call<void>(0x026371fcu, self);
        return;
    } else {
        botw::abi::call<void>(0x026371ecu, self);
        return;
    }
}

void enter_GanonBeastReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x80000000u);
    const u32 res =
        botw::abi::call<u32>(0x02b29d70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b2b3f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02637890u, self);
            return;
        } else {
            botw::abi::call<void>(0x02637880u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x026376f0u, self);
        return;
    }
}

void enter_GanonBeastSufferChanger(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0) {
        botw::abi::call<void>(0x0263a314u, self);
        return;
    } else {
        botw::abi::call<void>(0x0263a2d0u, self);
        return;
    }
}

void enter_GanonBeastWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0263afa8u, self);
    fieldAt<u8>(self, 0x24u) =
        static_cast<u8>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    botw::abi::call<void>(0x0263b020u, self);
}

void enter_GanonNormalRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02643db0u, self, 0x0u);
    botw::abi::call<void>(0x02643db0u, self, 0x1u);
    botw::abi::call<void>(0x02643db0u, self, 0x2u);
    botw::abi::call<void>(0x02643db0u, self, 0x3u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    const u32 res = botw::abi::call<u32>(0x02644118u, self);
    if (res == 0) {
        botw::abi::call<void>(0x026442fcu, self);
        return;
    } else {
        botw::abi::call<void>(0x02644254u, self);
        return;
    }
}

void enter_GiantRoamSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) !=
            0x1u) {
            aiChangeChildRaw(self, rodataStr<0x10101380u>("\xe5\xbe\x85\xe6\xa9\x9f"), params);
        } else {
            aiChangeChildRaw(self, rodataStr<0x10101388u>("\xe5\xbe\x98\xe5\xbe\x8a"), params);
        }
    } else {
        const u32 res = botw::abi::call<u32>(
            0x0313834cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
        if (res == 0) {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) != 0x1u) {
                aiChangeChildRaw(self, rodataStr<0x10101380u>("\xe5\xbe\x85\xe6\xa9\x9f"), params);
            } else {
                aiChangeChildRaw(self, rodataStr<0x10101388u>("\xe5\xbe\x98\xe5\xbe\x8a"), params);
            }
        } else {
            auto* res_2 = botw::abi::call<void*>(
                0x0313834cu, static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
            if (static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u)) == 0) {
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) != 0x1u) {
                    aiChangeChildRaw(self, rodataStr<0x10101380u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                                     params);
                } else {
                    aiChangeChildRaw(self, rodataStr<0x10101388u>("\xe5\xbe\x98\xe5\xbe\x8a"),
                                     params);
                }
            } else {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x10101390u>(
                        "\xe3\x83\xac\xe3\x83\xbc\xe3\x83\xab\xe7\xa7\xbb\xe5\x8b\x95"),
                    params);
            }
        }
    }
}

void enter_GolemNoticeWorry(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0265c07cu, self);
    if (res == 0) {
        botw::abi::call<void>(0x0265c438u, self);
        return;
    } else {
        botw::abi::call<void>(0x0265c390u, self);
        return;
    }
}

void enter_GroundHitSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0) {
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
        botw::abi::call<void>(0x02670640u, self, params);
        return;
    } else {
        const u32 res = botw::abi::call<u32>(0x026705c4u, self);
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(res);
        if (res == 0) {
            botw::abi::call<void>(0x02670640u, self, params);
            return;
        } else {
            botw::abi::call<void>(0x02670630u, self, params);
            return;
        }
    }
}

void enter_GrudgeEyeball(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) != 0) {
        botw::abi::call<void>(0x02670dc8u, self);
        botw::abi::call<void>(0x02670e18u, self);
    } else {
        botw::abi::call<void>(0x02670cc8u, self);
        botw::abi::call<void>(0x02670e18u, self);
    }
}

void enter_GuardFlagSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x02672268u, self);
    if (res == 0) {
        botw::abi::call<void>(0x02672358u, self, params);
        return;
    } else {
        botw::abi::call<void>(0x02672348u, self, params);
        return;
    }
}

void enter_GuardFrequencySelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x026728d8u, self);
    if (res == 0) {
        botw::abi::call<void>(0x02672a54u, self, params);
        return;
    } else {
        botw::abi::call<void>(0x02672a44u, self, params);
        return;
    }
}

void enter_GuardianCloseBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02674a80u);
    const u32 res = botw::abi::call<u32>(0x02674b2cu, self);
    if (res != 0) {
        botw::abi::call<void>(0x02674fb8u, self, 0x2u);
        aiChangeChildRaw(self, rodataStr<0x10107088u>("\xe5\xbe\x85\xe6\xa9\x9f"), nullptr);
        return;
    } else {
        aiSetFailed(self);
        return;
    }
}

void enter_GuardianMiniBattleStateSelect(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026823a8u, self, params, 0x1u);
}

void enter_GuardianMiniBeamToExplosives(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x02686f94u, self);
    if (res == 0) {
        botw::abi::call<void>(0x02683048u, self, params);
        return;
    } else {
        botw::abi::call<void>(0x0268722cu, self);
        return;
    }
}

void enter_GuardianMiniNoWeaponSelect(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0268d458u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x0268d818u, self, params);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0268d628u, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x0268d808u, self, params);
            return;
        } else {
            botw::abi::call<void>(0x0268d7f8u, self, params);
            return;
        }
    }
}

void enter_GuardianMiniRecognizeTarget(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x2000000u) == 0) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
             0x2000000u);
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0xfeffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x1010b1a8u>("\xe6\x9c\xaa\xe7\x99\xba\xe8\xa6\x8b"), 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1010b1a0u>("\xe7\x99\xba\xe8\xa6\x8b"),
                              0x0u);
        return;
    }
}

void enter_HangedLamp(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) == 0)) {
        botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2u,
                              (reinterpret_cast<u8*>(self) + 0x20u));
    }
    botw::abi::call<void>(0x026a64dcu, self);
}

void enter_HeroSoulGiftRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x60u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x03c6fe5cu, (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u),
                          (reinterpret_cast<u8*>(self) + 0x30u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)) ==
          0)) {
        fieldAt<be<u16>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x26u) =
            static_cast<u16>(
                (static_cast<u16>(fieldAt<be<u16>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x26u)) |
                 0x1u));
    }
    botw::abi::call<void>(0x026a7f98u, self);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 36u);
    if (res_2 == 0) {
        botw::abi::call<void>(0x026a800cu, self);
        return;
    } else {
        botw::abi::call<void>(0x026a7ffcu, self);
        return;
    }
}

void enter_IbutsuWaterFallRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x026cb2b8u, self);
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)) ==
              0)) {
            fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                0x90u) =
                (static_cast<u32>(fieldAt<be<u32>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                     0x90u)) |
                 0x200u);
        }
    } else {
        botw::abi::call<void>(0x026cb278u, self);
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)) ==
              0)) {
            fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                0x90u) =
                (static_cast<u32>(fieldAt<be<u32>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                     0x90u)) |
                 0x200u);
        }
    }
    botw::abi::call<void>(0x026cb2f8u, self);
}

void enter_InvisibleKorokRailMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026ee3ecu, self);
    botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x10114880u,
                          0x2u, (reinterpret_cast<u8*>(self) + 0x7cu));
}

void enter_ItemConductor(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x026da458u, self);
    if (res == 0) {
        botw::abi::call<void>(0x026dab10u, self);
        fieldAt<u8>(self, 0x40u) = static_cast<u8>(0x0u);
    } else {
        botw::abi::call<void>(0x026da940u, self);
        fieldAt<u8>(self, 0x40u) = static_cast<u8>(0x0u);
    }
}

void enter_KakarikoKokkoTimeline(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026ddcdcu, self);
    if (!((fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x42du) & 0x1u) != 0)) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1047c318u>()) == 0)) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(
                      rawPtr(botw::global_at<gptr<void>, 0x1047c318u>()), 0x130u)) == 0)) {
                botw::abi::call<void>(
                    0x03153660u,
                    static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(botw::global_at<gptr<void>, 0x1047c318u>()), 0x130u)),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
            }
        }
    }
    botw::abi::call<void>(0x024dea14u, self, params);
}

void enter_KorokPinWheelRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x28u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<f32>>(self, 0x2cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    botw::abi::call<void>(0x02b7f998u, (reinterpret_cast<u8*>(self) + 0x34u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void enter_KorokPotRootAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x037985e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x30u));
    fieldAt<u8>(self, 0x61u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x60u) = static_cast<u8>(0x1u);
    fieldAt<be<f32>>(self, 0x64u) = 0.0f;
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0)) {
        botw::abi::call<void>(
            0x0348d05cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            100.0f);
        botw::abi::call<void>(
            0x0348cfa4u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            0.300000012f);
    }
}

void enter_LandingChemicalBall(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x031983c8u, res, 0x1u);
    }
    aiChangeChildRaw(self, rodataStr<0x1011b88cu>("\xe7\x9d\x80\xe5\xbc\xbe\xe5\x89\x8d"), nullptr);
}

void enter_LargeCannonAttackRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02714b5cu, self);
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
}

void enter_LastBossWeaponAttackRoot(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0272739cu, self);
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0x2000000u) == 0) {
            const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x2u);
            if (res_2 != 0) {
                botw::abi::call<void>(0x0272770cu, self);
                return;
            } else {
                const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
                if (res_3 != 0) {
                    botw::abi::call<void>(0x0272770cu, self);
                    return;
                } else {
                    const u32 res_4 = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
                    if (res_4 != 0) {
                        botw::abi::call<void>(0x0272770cu, self);
                        return;
                    } else {
                        const u32 res_5 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                        if (res_5 != 0) {
                            botw::abi::call<void>(0x0272770cu, self);
                            return;
                        } else {
                            auto* res_6 = botw::abi::call<void*>(
                                0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                            if (res_6 == 0) {
                                botw::abi::call<void>(0x0272794cu, self);
                                return;
                            } else {
                                const u32 res_7 = virtualCall<u32>(res_6, 0x1cu, 3u);
                                if (static_cast<s32>(res_7) <= 0) {
                                    botw::abi::call<void>(0x0272794cu, self);
                                    return;
                                } else {
                                    botw::abi::call<void>(0x0272770cu, self);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            botw::abi::call<void>(0x027273b8u, self);
            return;
        }
    } else {
        const u32 res_8 = botw::abi::call<u32>(0x0378da88u, res);
        if (res_8 == 0) {
            if ((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                 0x2000000u) == 0) {
                const u32 res_9 = botw::abi::call<u32>(0x030e9a80u, self, 0x2u);
                if (res_9 != 0) {
                    botw::abi::call<void>(0x0272770cu, self);
                    return;
                } else {
                    const u32 res_10 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
                    if (res_10 != 0) {
                        botw::abi::call<void>(0x0272770cu, self);
                        return;
                    } else {
                        const u32 res_11 = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
                        if (res_11 != 0) {
                            botw::abi::call<void>(0x0272770cu, self);
                            return;
                        } else {
                            const u32 res_12 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                            if (res_12 != 0) {
                                botw::abi::call<void>(0x0272770cu, self);
                                return;
                            } else {
                                auto* res_13 = botw::abi::call<void*>(
                                    0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                                if (res_13 == 0) {
                                    botw::abi::call<void>(0x0272794cu, self);
                                    return;
                                } else {
                                    const u32 res_14 = virtualCall<u32>(res_13, 0x1cu, 3u);
                                    if (static_cast<s32>(res_14) <= 0) {
                                        botw::abi::call<void>(0x0272794cu, self);
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x0272770cu, self);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x027273b8u, self);
                return;
            }
        } else {
            const u32 res_15 = botw::abi::call<u32>(0x03396390u, res);
            if (res_15 != 0) {
                botw::abi::call<void>(0x027273b8u, self);
                return;
            } else {
                if ((static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                     0x2000000u) == 0) {
                    const u32 res_16 = botw::abi::call<u32>(0x030e9a80u, self, 0x2u);
                    if (res_16 != 0) {
                        botw::abi::call<void>(0x0272770cu, self);
                        return;
                    } else {
                        const u32 res_17 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
                        if (res_17 != 0) {
                            botw::abi::call<void>(0x0272770cu, self);
                            return;
                        } else {
                            const u32 res_18 = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
                            if (res_18 != 0) {
                                botw::abi::call<void>(0x0272770cu, self);
                                return;
                            } else {
                                const u32 res_19 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                                if (res_19 != 0) {
                                    botw::abi::call<void>(0x0272770cu, self);
                                    return;
                                } else {
                                    auto* res_20 = botw::abi::call<void*>(
                                        0x02b62bc8u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                                    if (res_20 == 0) {
                                        botw::abi::call<void>(0x0272794cu, self);
                                        return;
                                    } else {
                                        const u32 res_21 = virtualCall<u32>(res_20, 0x1cu, 3u);
                                        if (static_cast<s32>(res_21) <= 0) {
                                            botw::abi::call<void>(0x0272794cu, self);
                                            return;
                                        } else {
                                            botw::abi::call<void>(0x0272770cu, self);
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x027273b8u, self);
                    return;
                }
            }
        }
    }
}

void enter_LeaveFromTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0272b640u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0272b908u, self);
        return;
    } else {
        botw::abi::call<void>(0x0272b860u, self);
        return;
    }
}

void enter_LynelArrowBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x60u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u));
    botw::abi::call<void>(0x02596638u, self, params);
}

void enter_LynelCloseBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u)) |
         0x800u);
}

void enter_LynelLineMoveAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0) {
        botw::abi::call<void>(0x027438d0u, self);
        return;
    } else {
        const u32 res = botw::abi::call<u32>(0x0274379cu, self);
        if (res == 0) {
            botw::abi::call<void>(0x027438d0u, self);
            return;
        } else {
            botw::abi::call<void>(0x027437fcu, self);
            return;
        }
    }
}

void enter_LynelNavMoveNoStop(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0)) {
        botw::abi::call<void>(
            0x03713060u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x9u, 0.0f);
    }
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res != 0) {
        botw::abi::call<void>(0x03467784u, res,
                              (static_cast<f32>(fieldAt<be<f32>>(res, 0x25cu)) *
                               static_cast<f32>(fieldAt<be<f32>>(res, 0x260u))));
    }
    virtualCall<void>(self, 0xcu, 33u);
}

void enter_MasterSwordBase100EnemyRoot(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x02e14d98u, 0x0u);
    if (res == 0) {
        botw::abi::call<void>(0x0275ec50u, self);
        return;
    } else {
        botw::abi::call<void>(0x0275ec00u, self);
        return;
    }
}

void enter_MessageReceiveCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x037b84ecu, self);
    if (res == 0) {
        botw::abi::call<void>(0x027617d0u, self);
        botw::abi::call<void>(0x02761de0u, self);
    }
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
}

void enter_MessageReceiveCheckBasic(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02761de0u, self);
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
}

void enter_MimicCliffStopEnemyNormal(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0254bff4u, self);
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x144u));
}

void enter_MimicEnemyFindPlayer(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02591abcu, self);
    botw::abi::call<void>(0x02591cf0u, self);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
}

void enter_MoriblinSpearBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0276a7b4u, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x0276ac54u, self);
            return;
        } else {
            botw::abi::call<void>(0x0276a8b0u, self);
            return;
        }
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
        if (res_3 == 0) {
            botw::abi::call<void>(0x0276ac54u, self);
            return;
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x0276a7b4u, self);
            if (res_4 == 0) {
                botw::abi::call<void>(0x0276ac54u, self);
                return;
            } else {
                botw::abi::call<void>(0x0276a8b0u, self);
                return;
            }
        }
    }
}

void enter_MoriblinUnarmedBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    botw::abi::call<void>(0x0276ddf4u, self);
    fieldAt<be<f32>>(self, 0x70u) = -1.0f;
    fieldAt<be<f32>>(self, 0x68u) = 0.0f;
    fieldAt<be<f32>>(self, 0x6cu) = 0.0f;
}

void enter_MoveAndFreeFallGondola(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0xa0u)) != 0) {
        botw::abi::call<void>(0x025109d8u, self);
        return;
    } else {
        botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        return;
    }
}

void enter_NavViewMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x027859fcu, self);
    if (res == 0) {
        botw::abi::call<void>(0x02785fbcu, self);
        return;
    } else {
        botw::abi::call<void>(0x02785d50u, self);
        return;
    }
}

void enter_NewMannequinRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02b34e60u, (reinterpret_cast<u8*>(self) + 0x28u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res =
        botw::abi::call<u32>(0x0379a9acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x0278773cu, self);
        return;
    } else {
        botw::abi::call<void>(0x027876ccu, self);
        return;
    }
}

void enter_NPCClerkRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027b8bccu, self);
    botw::abi::call<void>(0x02795c88u, self);
    botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    fieldAt<u8>(self, 0x1a1u) = static_cast<u8>(0x0u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x310u)) != 0)) {
        const u32 res = botw::abi::call<u32>(0x02795cf8u, self);
        if (res != 0) {
            botw::abi::call<void>(0x02b27414u, (reinterpret_cast<u8*>(self) + 0x1a4u));
        }
    }
}

void enter_NPCHeartsRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027b8bccu, self);
    botw::abi::call<void>(0x037b8798u, self,
                          rodataStr<0x1012edf4u>("Npc_Rito_Hearts_BandVisibilityOff"), 0x1u, 0x3u,
                          0x0u);
}

void enter_NpcTebaTrainingRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027b8bccu, self);
    botw::abi::call<void>(0x02b565d0u, (reinterpret_cast<u8*>(self) + 0x1a0u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    fieldAt<u8>(self, 0x24cu) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8798u, self, rodataStr<0x10132884u>("Teba_DamageVisibility_On"),
                          0x1u, 0x3u, 0x0u);
}

void enter_OctarockRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    auto* res = botw::abi::call<void*>(0x02c1961cu);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 =
        botw::abi::call<u32>(0x037a7ef0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)));
    if (res_2 != 0) {
        botw::abi::call<void>(0x034a9ae0u, res_2);
    }
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x224u));
    fieldAt<u8>(self, 0x1dcu) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x02b442fcu, (reinterpret_cast<u8*>(self) + 0x1ecu));
    botw::abi::call<void>(0x0295bbbcu, self, params);
}

void enter_OctarockServiceHideWait(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    const u32 res = aiCallWithName<u32>(0x03397df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        rodataStr<0x10134c08u>("AutoAim"));
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(res);
    const u32 res_2 =
        aiCallWithName<u32>(0x03397df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            rodataStr<0x10134c10u>("AutoAimHidden"));
    fieldAt<u8>(self, 0x39u) = static_cast<u8>(res_2);
    botw::abi::call<void>(0x027dda40u, self);
}

void enter_OutOfScreen(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027e4c64u, self);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x10u) =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x10u)) |
         0x40u);
}

void enter_PillarCrack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x38u) = 0x3u;
    fieldAt<be<u32>>(self, 0x34u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x3cu) = 0xcu;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(self, rodataStr<0x10136bf4u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
}

void enter_PreyDeadCauseSelector(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    auto* res = botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        const u32 res_2 = virtualCall<u32>(res, 0x1cu, 7u);
        const u32 res_3 = virtualCall<u32>(res, 0x1cu, 6u);
        const u32 res_4 = botw::abi::call<u32>(0x02b7270cu, res_2);
        if (res_4 != 0) {
            aiChangeChildRaw(self, rodataStr<0x101384a4u>("\xe8\x90\xbd\xe4\xb8\x8b"), nullptr);
            return;
        } else {
            if (static_cast<s32>(res_3) != 15) {
                aiChangeChildRaw(self, rodataStr<0x101384acu>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
                return;
            } else {
                aiChangeChildRaw(self, rodataStr<0x101384a4u>("\xe8\x90\xbd\xe4\xb8\x8b"), nullptr);
                return;
            }
        }
    } else {
        aiSetFailed(self);
        return;
    }
}

void enter_PreyDropItemRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fb254u, self);
    if (!(fieldAt<u8>(self, 0x164u) == 0)) {
        botw::abi::call<void>(0x027eed00u, self);
    }
    if (!(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x150u)), 0x0u)) <
          0.0f)) {
        fieldAt<be<f32>>(self, 0x158u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x150u)), 0x0u));
        fieldAt<be<f32>>(self, 0x15cu) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x150u)), 0x0u));
        fieldAt<be<f32>>(self, 0x160u) = -1.0f;
        fieldAt<be<u32>>(self, 0x168u) = 0x0u;
    } else {
        fieldAt<be<f32>>(self, 0x160u) = 0.0f;
        fieldAt<be<u32>>(self, 0x168u) = 0x0u;
        fieldAt<be<f32>>(self, 0x158u) = 1.0f;
        fieldAt<be<f32>>(self, 0x15cu) = 1.0f;
    }
}

void enter_PriestBossCircleFormationShoot(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0281b80cu, self);
    virtualCall<void>(self, 0xcu, 42u);
}

void enter_PriestBossGiantReaction(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, self, params);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u) = static_cast<u8>(0x0u);
}

void enter_PriestBossIronBallStageRotate(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02825d18u, self, params);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x558u)), 0x0u) = static_cast<u8>(0x1u);
}

void enter_PriestBossLineFormationFall(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0281b80cu, self);
    virtualCall<void>(self, 0xcu, 42u);
    fieldAt<u8>(self, 0x60u) = static_cast<u8>(0x0u);
}

void enter_PriestBossPhaseFinish(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02834c48u, self, params);
    fieldAt<be<f32>>(self, 0x58u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u));
    fieldAt<be<f32>>(self, 0x5cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u));
    botw::abi::call<void>(0x02836670u);
}

void enter_PriestBossShadowCloneThrow(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(
        self,
        rodataStr<0x1014307cu>(
            "\xe6\xba\x96\xe5\x82\x99\xe5\xae\x8c\xe4\xba\x86\xe5\xbe\x85\xe3\x81\xa1"),
        params);
    fieldAt<u8>(self, 0x2c9u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x48u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<be<f32>>(self, 0x44u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<be<u32>>(self, 0x50u) = 0x0u;
    fieldAt<be<u32>>(self, 0x54u) = 0x2u;
    fieldAt<u8>(self, 0x2c8u) = static_cast<u8>(0x1u);
    fieldAt<u8>(self, 0x2cau) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
}

void enter_RangeObstacleCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0284f6d4u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0284f8a4u, self);
        return;
    } else {
        botw::abi::call<void>(0x0284f7ecu, self);
        return;
    }
}

void enter_ReflectableEscape(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x3cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<f32>>(self, 0x40u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<f32>>(self, 0x44u) = -1.0f;
    botw::abi::call<void>(
        0x02855fd8u, self, (reinterpret_cast<u8*>(self) + 0x30u),
        static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    botw::abi::call<void>(0x028561d8u, self, (reinterpret_cast<u8*>(self) + 0x30u));
}

void enter_RemainElectricCannonBeamAttack(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02858d04u, self);
    botw::abi::call<void>(0x02858e80u, self);
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
}

void enter_RemainsFireBattleMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x50u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0285cb80u, self);
    botw::abi::call<void>(0x0285cc1cu, self);
    const u32 res = botw::abi::call<u32>(0x037b84ecu, self);
    if (res == 0) {
        botw::abi::call<void>(0x0285cca4u, self);
    }
}

void enter_RemainsLithograph(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0379a9acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x0339a0e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            botw::abi::call<void>(0x028628b0u, self);
            return;
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_3 != 0) {
                botw::abi::call<void>(0x028628b0u, self);
                return;
            } else {
                botw::abi::call<void>(0x028628c0u, self);
                return;
            }
        }
    } else {
        botw::abi::call<void>(0x028628a0u, self);
        return;
    }
}

void enter_RemainsWaterWeakPointRoot(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c1b560u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    const u32 res = botw::abi::call<u32>(0x0286be2cu);
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x0339a0d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x0286be54u);
            if (res_3 == 0) {
                botw::abi::call<void>(0x0286bea0u, self);
                return;
            } else {
                botw::abi::call<void>(0x0286be5cu, self);
                return;
            }
        } else {
            botw::abi::call<void>(0x0286be44u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x0286be34u, self);
        return;
    }
}

void enter_RemainsWindBatteryRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a4u)) !=
              0)) {
            botw::abi::call<void>(
                0x03489294u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                0x1u);
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014a204u;
    botw::abi::call<void>(
        0x0370dcf8u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
        local_buf.ptr(), 0u, 1u, 1u, -1.0f, -1.0f);
    botw::abi::call<void>(0x0286e3c4u, self);
}

void enter_ReturnFromReactionSelect(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0) {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
                aiChangeChildRaw(self, rodataStr<0x1014af6cu>("\xe9\x80\x9a\xe5\xb8\xb8"), params);
            } else {
                const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                if (res == 0) {
                    aiChangeChildRaw(self, rodataStr<0x1014af6cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                                     params);
                } else {
                    aiChangeChildRaw(
                        self,
                        rodataStr<0x1014af84u>(
                            "\xe5\xbc\xbe\xe3\x81\x8b\xe3\x82\x8c\xe5\xbe\xa9\xe5\xb8\xb0"),
                        params);
                }
            }
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
            if (res_2 == 0) {
                if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
                    aiChangeChildRaw(self, rodataStr<0x1014af6cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                                     params);
                } else {
                    const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                    if (res_3 == 0) {
                        aiChangeChildRaw(self, rodataStr<0x1014af6cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                                         params);
                    } else {
                        aiChangeChildRaw(
                            self,
                            rodataStr<0x1014af84u>(
                                "\xe5\xbc\xbe\xe3\x81\x8b\xe3\x82\x8c\xe5\xbe\xa9\xe5\xb8\xb0"),
                            params);
                    }
                }
            } else {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x1014af74u>(
                        "\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89\xe5\xbe\xa9\xe5\xb8\xb0"),
                    params);
            }
        }
    } else {
        const u32 res_4 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
        if (res_4 == 0) {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0) {
                if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
                    aiChangeChildRaw(self, rodataStr<0x1014af6cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                                     params);
                } else {
                    const u32 res_5 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                    if (res_5 == 0) {
                        aiChangeChildRaw(self, rodataStr<0x1014af6cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                                         params);
                    } else {
                        aiChangeChildRaw(
                            self,
                            rodataStr<0x1014af84u>(
                                "\xe5\xbc\xbe\xe3\x81\x8b\xe3\x82\x8c\xe5\xbe\xa9\xe5\xb8\xb0"),
                            params);
                    }
                }
            } else {
                const u32 res_6 = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
                if (res_6 == 0) {
                    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
                        aiChangeChildRaw(self, rodataStr<0x1014af6cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                                         params);
                    } else {
                        const u32 res_7 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                        if (res_7 == 0) {
                            aiChangeChildRaw(
                                self, rodataStr<0x1014af6cu>("\xe9\x80\x9a\xe5\xb8\xb8"), params);
                        } else {
                            aiChangeChildRaw(
                                self,
                                rodataStr<0x1014af84u>(
                                    "\xe5\xbc\xbe\xe3\x81\x8b\xe3\x82\x8c\xe5\xbe\xa9\xe5\xb8\xb0"),
                                params);
                        }
                    }
                } else {
                    aiChangeChildRaw(
                        self,
                        rodataStr<0x1014af74u>(
                            "\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89\xe5\xbe\xa9\xe5\xb8\xb0"),
                        params);
                }
            }
        } else {
            aiChangeChildRaw(
                self,
                rodataStr<0x1014af94u>(
                    "\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8\xe5\xbe\xa9\xe5\xb8\xb0"),
                params);
        }
    }
}

void enter_SafeMoveAroundTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x6cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
    fieldAt<be<f32>>(self, 0x8cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x74u) = -1.0f;
    fieldAt<be<f32>>(self, 0x78u) = -1.0f;
    fieldAt<be<f32>>(self, 0x80u) = -1.0f;
    fieldAt<be<f32>>(self, 0x70u) = -1.0f;
    fieldAt<be<f32>>(self, 0x7cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x68u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<f32>>(self, 0x90u) = -1.0f;
    fieldAt<be<f32>>(self, 0x64u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<f32>>(self, 0x88u) = -1.0f;
    fieldAt<be<f32>>(self, 0x84u) = -1.0f;
    botw::abi::call<void>(0x0287a194u, self);
    botw::abi::call<void>(0x0287aca0u, self);
}

void enter_SandwormAttackMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0398863cu, (reinterpret_cast<u8*>(self) + 0x58u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x50u)),
                          (reinterpret_cast<u8*>(self) + 0x30u));
    fieldAt<be<f32>>(self, 0x74u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    botw::abi::call<void>(0x0287c558u, self);
}

void enter_SandwormCircleMoveTarget(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x50u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    const u32 res =
        botw::abi::call<u32>(0x02b67270u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x55u) = static_cast<u8>(res);
    fieldAt<u8>(self, 0x54u) = static_cast<u8>(res);
    fieldAt<be<f32>>(self, 0x4cu) = 1.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = -1.0f;
    const u32 res_2 = botw::abi::call<u32>(0x0287f72cu, self);
    if (res_2 == 0) {
        botw::abi::call<void>(0x02880188u, self);
        return;
    } else {
        if (res_2 != 0x2u) {
            botw::abi::call<void>(0x02880f38u, self);
            return;
        } else {
            botw::abi::call<void>(0x0287f98cu, self);
            return;
        }
    }
}

void enter_SandwormReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, self, params);
    botw::abi::call<void>(0x02c1a75cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void enter_SandwormRoam(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfcffffffu);
    botw::abi::call<void>(0x0288815cu, self);
    botw::abi::call<void>(0x02888280u, self);
}

void enter_SeqHiddenOctarockSearch(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    const u32 res = aiCallWithName<u32>(0x03397df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        rodataStr<0x1014fa50u>("AutoAim"));
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(res);
    const u32 res_2 =
        aiCallWithName<u32>(0x03397df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            rodataStr<0x1014fa58u>("AutoAimHidden"));
    fieldAt<u8>(self, 0x21u) = static_cast<u8>(res_2);
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x1014fa58u>("AutoAimHidden"));
    aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x1014fa50u>("AutoAim"));
    botw::abi::call<void>(0x028916b8u, self, params);
}

void enter_SeqOctarockWigReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028964bcu, self, params);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x80000000u);
}

void enter_SeqThreeAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x037b84ecu, self);
    if (res == 0) {
        aiChangeChildRaw(self, rodataStr<0x10150b4cu>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"),
                         params);
    }
}

void enter_SimpleEscapeFromTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x34u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(self, 0x38u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    botw::abi::call<void>(0x028a2f98u, self);
}

void enter_SimpleLiftableDLC(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x10153dd4u>("Grab"));
    fieldAt<u8>(self, 0x84u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x028a586cu, self);
    botw::abi::call<void>(0x028a595cu, self);
}

void enter_SiteBossNormalRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    aiChangeChildRaw(self, rodataStr<0x101570dcu>("\xe6\x94\xbb\xe6\x92\x83"), nullptr);
}

void enter_SiteBossSwordRailApproach(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028da554u, self);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x88u)), 0x0u) == 0)) {
        fieldAt<be<u32>>(self, 0x8cu) = 0xffffffffu;
    }
    fieldAt<u8>(self, 0x90u) = static_cast<u8>(0x0u);
}

void enter_StalEnemyChasePart(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x028ebb6cu, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
    if (res != 0) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
            botw::abi::call<void>(0x028ebd00u, self);
            return;
        } else {
            botw::abi::call<void>(0x028ebc58u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x028ebbb0u, self);
        return;
    }
}

void enter_StalEnemyGrabShootOwnPart(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x02b5eabcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res < 0x1u) {
        aiSetFailed(self);
        return;
    } else {
        if (res == 0x1u) {
            botw::abi::call<void>(0x028ed5d4u, self, res);
            return;
        } else {
            if (res == 0x2u) {
                botw::abi::call<void>(0x028ed688u, self, res);
                return;
            } else {
                if (res <= 0x6u) {
                    botw::abi::call<void>(0x028ed73cu, self, res);
                    return;
                } else {
                    aiSetFailed(self);
                    return;
                }
            }
        }
    }
}

void enter_StalEnemyNoHeadWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x40u) = -1.0f;
    fieldAt<be<f32>>(self, 0x38u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<f32>>(self, 0x3cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0) {
            botw::abi::call<void>(0x028ee668u, self);
            return;
        } else {
            botw::abi::call<void>(0x028ee558u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x028ee4b0u, self);
        return;
    }
}

void enter_StalEnemyRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) == 0)) {
        botw::abi::call<void>(0x02b29260u, static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)));
    }
    fieldAt<u8>(self, 0x20cu) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x34u) = static_cast<u8>((fieldAt<u8>(self, 0x214u) >> 1) & 0x1u);
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x20u));
    auto* res = botw::abi::call<void*>(0x02b5bb34u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x02b5dd40u, res, 0x1u, 0x1u);
        fieldAt<be<u32>>(res, 0xa18u) = 0x1u;
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        fieldAt<be<f32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)), 0x22cu) =
            (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u)) *
             1.5f);
        botw::abi::call<void>(0x0317c440u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    botw::abi::call<void>(0x028f12b8u, self);
    fieldAt<be<f32>>(self, 0x154u) = -1.0f;
    fieldAt<be<f32>>(self, 0x14cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
    fieldAt<be<f32>>(self, 0x150u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x028f1b94u, self);
    if (res_2 == 0) {
        botw::abi::call<void>(0x028f236cu, self);
        return;
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x168u));
        if (res_3 == 0) {
            botw::abi::call<void>(0x028f1f58u, self);
            return;
        } else {
            botw::abi::call<void>(0x028f1c08u, self);
            return;
        }
    }
}

void enter_StalHeadPartRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x03399fdcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
              0)) {
            botw::abi::call<void>(
                0x0348e0e0u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                0x0u);
        }
        botw::abi::call<void>(0x025e754cu, self, params);
        return;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 34u);
        if (res_2 != 0) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)) {
                botw::abi::call<void>(0x0348e0e0u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                      0x0u);
            }
            botw::abi::call<void>(0x025e754cu, self, params);
            return;
        } else {
            aiChangeChildRaw(
                self, rodataStr<0x1015e86cu>("\xe6\x9c\x9d\xe3\x81\x8c\xe6\x9d\xa5\xe3\x81\x9f"),
                nullptr);
            return;
        }
    }
}

void enter_Stole(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0xfffffffeu);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015f2f8u>("\xe9\x96\x8b\xe3\x81\x8f"),
                          0x0u);
}

void enter_StoneShootEnemyBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
    botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x02902310u, self);
}

void enter_SubsAngleSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x02905924u, self);
    if (res == 0) {
        botw::abi::call<void>(0x02905bd0u, self);
        return;
    } else {
        botw::abi::call<void>(0x02905b28u, self);
        return;
    }
}

void enter_SunAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(
        0x033ee718u, static_cast<u32>(botw::global_at<be<u32>, 0x1046f37cu>()),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)));
    botw::abi::call<void>(
        0x033ee8d0u, static_cast<u32>(botw::global_at<be<u32>, 0x1046f37cu>()),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)), 0x0u);
    botw::abi::call<void>(0x029067f0u, self);
}

void enter_SunazarashiTowing(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344a2c8u, res, 0.0f);
        botw::abi::call<void>(0x0344a2b8u, res, 1.0f);
    }
    botw::abi::call<void>(0x0290a040u, self);
}

void enter_SwarmBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    botw::abi::call<void>(0x0290a7a0u, self);
    botw::abi::call<void>(0x0290a874u, self);
}

void enter_SwarmRangeKeepCircleMove(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    const f32 val = botw::abi::call<f32>(0x0290c7b8u, self);
    fieldAt<be<f32>>(self, 0x30u) = val;
    const u32 res_2 = botw::abi::call<u32>(0x0290c890u, self);
    fieldAt<be<u32>>(self, 0x34u) = res_2;
    botw::abi::call<void>(0x0290ca04u, self);
    botw::abi::call<void>(0x0290cb30u, self);
}

void enter_SwarmRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02b5f6a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x130u), 0x1u, 0x0u, 0x0u, 0x0u);
    botw::abi::call<void>(0x025e754cu, self, params);
}

void enter_SwarmStopTimerEscape(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0290bee0u, self);
    botw::abi::call<void>(0x02b60d20u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x50u), 0x0u);
}

void enter_SwimEnemyRoam(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfdffffffu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    const u32 res =
        botw::abi::call<u32>(0x02b72a28u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x02911c44u, self);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x02911c44u, self);
            return;
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
            if (res_3 == 0) {
                botw::abi::call<void>(0x02911d14u, self);
                return;
            } else {
                botw::abi::call<void>(0x02911c44u, self);
                return;
            }
        }
    }
}

void enter_SwitchHit(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02912974u, self);
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x24u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
}

void enter_SwitchRightAndWrong(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02912974u, self);
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2bu) = static_cast<u8>(0x1u);
    fieldAt<u8>(self, 0x2au) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x24u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    botw::abi::call<void>(0x0339a080u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void enter_SwitchWindHit(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02912974u, self);
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2au) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x24u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
}

void enter_TargetBeatCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0291c61cu, self);
    if (res == 0) {
        botw::abi::call<void>(0x0291c888u, self);
        return;
    } else {
        botw::abi::call<void>(0x0291c7d8u, self);
        return;
    }
}

void enter_TargetClimbSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0291de44u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0291dfacu, self, params);
        return;
    } else {
        botw::abi::call<void>(0x0291df9cu, self, params);
        return;
    }
}

void enter_TargetExistSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            aiChangeChildRaw(self, rodataStr<0x10165f18u>("\xe3\x81\x84\xe3\x81\xaa\xe3\x81\x84"),
                             params);
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x024990a0u, res_2, 0x10u);
            if (res_3 != 0) {
                aiChangeChildRaw(
                    self, rodataStr<0x10165f18u>("\xe3\x81\x84\xe3\x81\xaa\xe3\x81\x84"), params);
            } else {
                aiChangeChildRaw(self, rodataStr<0x10165f10u>("\xe3\x81\x84\xe3\x82\x8b"), params);
            }
        }
    } else {
        const u32 res_4 = botw::abi::call<u32>(0x0378da88u, res);
        if (res_4 != 0) {
            aiChangeChildRaw(self, rodataStr<0x10165f10u>("\xe3\x81\x84\xe3\x82\x8b"), params);
        } else {
            const u32 res_5 =
                botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_5 == 0) {
                aiChangeChildRaw(
                    self, rodataStr<0x10165f18u>("\xe3\x81\x84\xe3\x81\xaa\xe3\x81\x84"), params);
            } else {
                const u32 res_6 = botw::abi::call<u32>(0x024990a0u, res_5, 0x10u);
                if (res_6 != 0) {
                    aiChangeChildRaw(self,
                                     rodataStr<0x10165f18u>("\xe3\x81\x84\xe3\x81\xaa\xe3\x81\x84"),
                                     params);
                } else {
                    aiChangeChildRaw(self, rodataStr<0x10165f10u>("\xe3\x81\x84\xe3\x82\x8b"),
                                     params);
                }
            }
        }
    }
}

void enter_TargetStateSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0294e62cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1.5f);
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294e49cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02931978u, self);
            return;
        } else {
            botw::abi::call<void>(0x029318c8u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x02931818u, self);
        return;
    }
}

void enter_TerminalEnduranceWarpRoot(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x029339f0u, self);
        return;
    } else {
        botw::abi::call<void>(0x02933988u, self);
        return;
    }
}

void enter_TimidityEnemyDrawback(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x3cu) = 0x6u;
    fieldAt<be<u32>>(self, 0x40u) = 0xfu;
    const u32 res = botw::abi::call<u32>(0x02936000u, self);
    if (res == 0) {
        botw::abi::call<void>(0x029362d4u, self);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x029360b0u, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x0293622cu, self);
            return;
        } else {
            botw::abi::call<void>(0x02936184u, self);
            return;
        }
    }
}

void enter_TrolleyGrabbedByMagnet(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        botw::abi::call<void>(
            0x0348e490u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            0.0f);
    }
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
}

void enter_TrolleyRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1016c37cu>("\xe8\xbb\xa2\xe3\x81\x8c\xe3\x82\x8a"), nullptr);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)) == 0)) {
        botw::abi::call<void>(0x034583fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)));
    }
}

void enter_TurnPreAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0294501cu, self);
    if (res == 0) {
        botw::abi::call<void>(0x02945100u, self);
        return;
    } else {
        botw::abi::call<void>(0x02945058u, self);
        return;
    }
}

void enter_ViewChaseSound(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0295c5c4u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0295c754u, self);
        if (res_2 != 0) {
            botw::abi::call<void>(0x0295cc1cu, self, 0x1u);
            return;
        } else {
            botw::abi::call<void>(0x0295c8bcu, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x0295c744u, self);
        return;
    }
}

void enter_WaitNearTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const f32 result = botw::abi::call<f32>(0x029662e4u, self);
    const u32 res = botw::abi::call<u32>(0x02966430u, self, result);
    if (res == 0) {
        botw::abi::call<void>(0x02966540u, self);
        return;
    } else {
        botw::abi::call<void>(0x02966498u, self);
        return;
    }
}

void enter_WarpActivateTerminal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0379a9acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        botw::abi::call<void>(0x029691bcu, self);
        fieldAt<u8>(self, 0x64u) = static_cast<u8>(0x0u);
    } else {
        botw::abi::call<void>(0x0296914cu, self);
        fieldAt<u8>(self, 0x64u) = static_cast<u8>(0x0u);
    }
}

void enter_WaterSurface(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0296cfd4u, self);
    virtualCall<void>(self, 0xcu, 33u);
}

void enter_WeaponRangeKindSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0294df04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(
            0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
        if (res_2 == 0xffffffffu) {
            aiChangeChildRaw(self,
                             rodataStr<0x101714e4u>(
                                 "\xe9\x9d\x9e\xe6\xad\xa6\xe5\x99\xa8\xe8\xa3\x85\xe5\x82\x99"),
                             params);
        } else {
            if (res_2 != 0x3u) {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x10171504u>("\xe8\xbf\x91\xe6\x8e\xa5\xe6\xad\xa6\xe5\x99\xa8"),
                    params);
            } else {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x101714f4u>("\xe9\x81\xa0\xe9\x9a\x94\xe6\xad\xa6\xe5\x99\xa8"),
                    params);
            }
        }
    } else {
        aiChangeChildRaw(self, rodataStr<0x101714dcu>("\xe7\xb4\xa0\xe6\x89\x8b"), params);
    }
}

void enter_WeaponSelector(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (static_cast<s32>(res) != -1) {
        botw::abi::call<void>(0x0297233cu, self, params);
        return;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const u32 res_3 = botw::abi::call<u32>(
            0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_2);
        if (res_3 != 0) {
            botw::abi::call<void>(0x0297233cu, self, params);
            return;
        } else {
            aiChangeChildRaw(self, rodataStr<0x10171708u>("\xe7\xb4\xa0\xe6\x89\x8b"), params);
            return;
        }
    }
}

void enter_WeaponUsageSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0294df04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(
            0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
        if (res_2 == 0x1u) {
            aiChangeChildRaw(
                self,
                rodataStr<0x10171d8cu>(
                    "\xe8\xbf\x91\xe6\x8e\xa5\xe9\x87\x8d\xe9\x87\x8f\xe6\xad\xa6\xe5\x99\xa8"),
                params);
        } else {
            if (res_2 != 0x3u) {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x10171da0u>(
                        "\xe8\xbf\x91\xe6\x8e\xa5\xe8\xbb\xbd\xe9\x87\x8f\xe6\xad\xa6\xe5\x99\xa8"),
                    params);
            } else {
                aiChangeChildRaw(
                    self,
                    rodataStr<0x10171d7cu>("\xe9\x81\xa0\xe9\x9a\x94\xe6\xad\xa6\xe5\x99\xa8"),
                    params);
            }
        }
    } else {
        aiChangeChildRaw(self, rodataStr<0x10171d74u>("\xe7\xb4\xa0\xe6\x89\x8b"), params);
    }
}

void enter_WeatherReactionCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0297428cu, self);
    if (res != 0) {
        botw::abi::call<void>(0x02974318u, self);
    }
    aiChangeChildRaw(self, rodataStr<0x10171f28u>("\xe9\x80\x9a\xe5\xb8\xb8"), params);
}

void enter_WindBoxPlace(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03670228u, (reinterpret_cast<u8*>(self) + 0x30u));
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 106u);
}

void enter_WindGenerator(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        virtualCall<void>(self, 0xcu, 34u);
        return;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            virtualCall<void>(self, 0xcu, 33u);
            return;
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            return;
        }
    }
}

void enter_WolfLinkAmiibo(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    const u32 res = botw::abi::call<u32>(0x02b83f20u);
    if (res == 0) {
        botw::abi::call<void>(0x0298ab54u, self);
        return;
    } else {
        botw::abi::call<void>(0x030731ecu, 0x1au);
        aiSetFailed(self);
        return;
    }
}

void enter_WolfLinkRushAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0299d444u, self, 0x1u);
        if (res_2 == 0) {
            aiSetFailed(self);
        }
        fieldAt<be<f32>>(self, 0x3cu) = -1.0f;
        fieldAt<be<f32>>(self, 0x34u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
        fieldAt<be<f32>>(self, 0x38u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
        botw::abi::call<void>(0x0299d630u, self);
        return;
    } else {
        aiSetFailed(self);
        return;
    }
}

void enter_WolfLinkShiekSensorRoot(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x030734d8u, 0xeu);
    aiChangeChildRaw(self, rodataStr<0x10176f58u>("\xe8\xaa\x98\xe5\xb0\x8e"), params);
}

void enter_YunBoCannonBallRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02532858u, self);
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) < 0x1u) {
        botw::abi::call<void>(0x0359bd50u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              rodataStr<0x101777a8u>("CustomFireBridge"), 0x0u, 0x1u);
        return;
    } else {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
              0x1u))
            return;
        botw::abi::call<void>(0x0359bd50u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              rodataStr<0x101777bcu>("CustomFireBattle"), 0x0u, 0x1u);
        return;
    }
}

void enter_ZoraHeroRelicBattleNormal(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x029a7de0u, self);
    const u32 res = botw::abi::call<u32>(0x02e1af1cu, 0x0u);
    if (res == 0) {
        fieldAt<u8>(self, 0x78u) = static_cast<u8>(0x1u);
        botw::abi::call<void>(0x029a93d8u, self);
        return;
    } else {
        fieldAt<u8>(self, 0x78u) = static_cast<u8>(0x0u);
        botw::abi::call<void>(0x029a8a30u, self);
        return;
    }
}

void enter_ZoraHeroSoulGiftRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0307cf5cu);
    fieldAt<u8>(self, 0x64u) = static_cast<u8>(res);
    fieldAt<be<u32>>(self, 0x68u) = 0x1eu;
    botw::abi::call<void>(0x026a801cu, self);
}

void enter_PlayerBarrierBlow(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x037b7cacu, self);
    if (res == 0) {
        botw::abi::call<void>(0x02cffeb8u, self, 0x101de4e0u, 0x0u);
        return;
    } else {
        aiChangeChildIdx(self, static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)), nullptr);
        return;
    }
}

void enter_PlayerBeetle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x037b7cacu, self);
    if (res == 0) {
        aiChangeChildRaw(self, rodataStr<0x101de6bcu>("\xe6\xa7\x8b\xe3\x81\x88"), nullptr);
        return;
    } else {
        aiChangeChildIdx(self, static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)), nullptr);
        return;
    }
}

void enter_PlayerCamera(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x037b7cacu, self);
    if (res == 0) {
        aiChangeChildRaw(self, rodataStr<0x101de834u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
        return;
    } else {
        aiChangeChildIdx(self, static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)), nullptr);
        return;
    }
}

void enter_PlayerClimb(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x83cu) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x83cu)) &
         0xfffffffdu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x83cu) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x83cu)) &
         0xffbfffffu);
    botw::abi::call<void>(0x02d97c40u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1ae4u) = 0.0f;
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1ae8u) = 0.0f;
    const u32 res = botw::abi::call<u32>(0x037b7cacu, self);
    if (res == 0) {
        botw::abi::call<void>(0x02d01e78u, self);
        return;
    } else {
        aiChangeChildIdx(self, static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)), nullptr);
        return;
    }
}

void enter_PlayerRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x037b7cacu, self);
    if (res == 0) {
        aiChangeChildRaw(self, rodataStr<0x101e1b6cu>("Normal"), nullptr);
        return;
    } else {
        aiChangeChildIdx(self, static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)), nullptr);
        return;
    }
}

void enter_BattleBgmRequestFinishTag(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(res);
    aiChangeChildRaw(self, rodataStr<0x1029c86cu>("\xe5\xbe\x85\xe6\xa9\x9f"), nullptr);
}

void enter_EventTagRootAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x030ea2f4u, self);
    if (res != 0) {
        fieldAt<be<u32>>(self, 0x28u) = 0x0u;
        fieldAt<be<u32>>(self, 0x20u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
        fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        botw::abi::call<void>(0x03271c88u, self);
    }
    botw::abi::call<void>(0x03271cbcu, self);
}

void enter_OptionalWeaponAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x03272e34u, self);
    if (res == 0) {
        botw::abi::call<void>(0x03273094u, self);
        return;
    } else {
        botw::abi::call<void>(0x03272ef0u, self);
        return;
    }
}

void enter_SoundTriggerTag(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1029d688u>("Always"));
        botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x34u),
                              key_0.ptr());
    }
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) == 0) {
        aiChangeChildRaw(self, rodataStr<0x1029d690u>("\xe5\xbe\x85\xe6\xa9\x9f"), nullptr);
        return;
    } else {
        botw::abi::call<void>(0x032766a8u, self);
        return;
    }
}

void enter_DefWanderAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x34u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(self, 0x38u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(self, 0x3cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    botw::abi::call<void>(0x032c2130u, self);
    fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
}

void enter_HorseRiddenByEnemyAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x38u));
    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<be<f32>>(self, 0x48u) = -1.0f;
    aiChangeChildRaw(self, rodataStr<0x102aa6e8u>("\xe9\x80\x9a\xe5\xb8\xb8"), nullptr);
}

void enter_EnvSeEmitPointRootAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const f32 val = botw::abi::call<f32>(0x0350ed7cu, self);
    if (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) > val) {
        botw::abi::call<void>(0x0350f024u, self);
        return;
    } else {
        if (val >
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) {
            botw::abi::call<void>(0x0350f024u, self);
            return;
        } else {
            botw::abi::call<void>(0x0350ef50u, self);
            return;
        }
    }
}

BOTW_EXPORT(0x024c621c, &enter_AirOctaRoot);
BOTW_EXPORT(0x024ca278, &enter_AirOctaWait);
BOTW_EXPORT(0x024cfc34, &enter_AnimalBattleMoveLeave);
BOTW_EXPORT(0x024e89fc, &enter_AssassinBattleMove);
BOTW_EXPORT(0x024ef6cc, &enter_AssassinBossFirstBattleMove);
BOTW_EXPORT(0x024f0750, &enter_AssassinBossFirstRangeKeepMove);
BOTW_EXPORT(0x024f1004, &enter_AssassinBossFirstRoot);
BOTW_EXPORT(0x024f39a0, &enter_AssassinBossRoot);
BOTW_EXPORT(0x025002b8, &enter_AssassinMiddleMagicAfter);
BOTW_EXPORT(0x0250728c, &enter_AttackHitCheck);
BOTW_EXPORT(0x025124b4, &enter_BigCannon);
BOTW_EXPORT(0x0253177c, &enter_CalledEnemyMove);
BOTW_EXPORT(0x0253de28, &enter_ChemicalWeaponRoot);
BOTW_EXPORT(0x0254098c, &enter_ChildHaveSelect);
BOTW_EXPORT(0x02541590, &enter_ChmCheck);
BOTW_EXPORT(0x025435a0, &enter_ChuchuJellyRoot);
BOTW_EXPORT(0x02555fc4, &enter_CookPotRoot);
BOTW_EXPORT(0x0255a588, &enter_CreationNestOnTree);
BOTW_EXPORT(0x0255b384, &enter_DangerAvoidFlagSelect);
BOTW_EXPORT(0x02560ba0, &enter_DgnObj_DLC_CogWheel_Physics_Ctr);
BOTW_EXPORT(0x025630d8, &enter_DgnObj_DLC_SliderBlock);
BOTW_EXPORT(0x025668ec, &enter_DoChangeOneTime);
BOTW_EXPORT(0x0256b9b0, &enter_DoorRoot);
BOTW_EXPORT(0x0256cd88, &enter_DoubtItemSubTargetSelect);
BOTW_EXPORT(0x025812cc, &enter_DrawnSwordBowSelect);
BOTW_EXPORT(0x0258a1b4, &enter_DungeonRotateTagCont);
BOTW_EXPORT(0x0258a538, &enter_DungeonRotateTagInOrder);
BOTW_EXPORT(0x0258aa24, &enter_DungeonRotateTagShuttle);
BOTW_EXPORT(0x0258dd44, &enter_ElectricCable);
BOTW_EXPORT(0x0258eba0, &enter_EnemyAngry);
BOTW_EXPORT(0x0258fa44, &enter_EnemyAttackAndAway);
BOTW_EXPORT(0x025987b4, &enter_EnemyCalledAppear);
BOTW_EXPORT(0x0259b5ec, &enter_EnemyChaseTargetAndAction);
BOTW_EXPORT(0x0259f024, &enter_EnemyCutRope);
BOTW_EXPORT(0x025a1ce8, &enter_EnemyDefaultReaction);
BOTW_EXPORT(0x025a42f8, &enter_EnemyEscape);
BOTW_EXPORT(0x025a7c74, &enter_EnemyEscapeRoot);
BOTW_EXPORT(0x025b7778, &enter_EnemyLifeSelect);
BOTW_EXPORT(0x025bc440, &enter_EnemyMoveBattle);
BOTW_EXPORT(0x025cbc28, &enter_EnemyNotice);
BOTW_EXPORT(0x025d4db4, &enter_EnemyPursuingAttackCheck);
BOTW_EXPORT(0x025e1bac, &enter_EnemyRestraintCheckBattle);
BOTW_EXPORT(0x025e3110, &enter_EnemyRoam);
BOTW_EXPORT(0x025f8eac, &enter_EnemyTargetGearSelect);
BOTW_EXPORT(0x025f9a9c, &enter_EnemyTargetInSightSelect);
BOTW_EXPORT(0x025f9ee0, &enter_EnemyTimelineAI);
BOTW_EXPORT(0x02613534, &enter_FishSafeReturn);
BOTW_EXPORT(0x026238e0, &enter_ForestGiantRecognizeTarget);
BOTW_EXPORT(0x02628d90, &enter_ForSaleOrNot);
BOTW_EXPORT(0x0263720c, &enter_GanonBeastMoveSelect);
BOTW_EXPORT(0x026378a0, &enter_GanonBeastReaction);
BOTW_EXPORT(0x0263a49c, &enter_GanonBeastSufferChanger);
BOTW_EXPORT(0x0263b030, &enter_GanonBeastWait);
BOTW_EXPORT(0x026443a4, &enter_GanonNormalRoot);
BOTW_EXPORT(0x02656e70, &enter_GiantRoamSelect);
BOTW_EXPORT(0x0265c4e0, &enter_GolemNoticeWorry);
BOTW_EXPORT(0x02670650, &enter_GroundHitSelect);
BOTW_EXPORT(0x02670e3c, &enter_GrudgeEyeball);
BOTW_EXPORT(0x02672368, &enter_GuardFlagSelect);
BOTW_EXPORT(0x02672a64, &enter_GuardFrequencySelect);
BOTW_EXPORT(0x0267a5d4, &enter_GuardianCloseBattle);
BOTW_EXPORT(0x0268261c, &enter_GuardianMiniBattleStateSelect);
BOTW_EXPORT(0x026872e8, &enter_GuardianMiniBeamToExplosives);
BOTW_EXPORT(0x0268d828, &enter_GuardianMiniNoWeaponSelect);
BOTW_EXPORT(0x02692ddc, &enter_GuardianMiniRecognizeTarget);
BOTW_EXPORT(0x026a64ec, &enter_HangedLamp);
BOTW_EXPORT(0x026a801c, &enter_HeroSoulGiftRoot);
BOTW_EXPORT(0x026cb544, &enter_IbutsuWaterFallRoot);
BOTW_EXPORT(0x026d7b0c, &enter_InvisibleKorokRailMove);
BOTW_EXPORT(0x026dacc0, &enter_ItemConductor);
BOTW_EXPORT(0x026dded4, &enter_KakarikoKokkoTimeline);
BOTW_EXPORT(0x026ed26c, &enter_KorokPinWheelRoot);
BOTW_EXPORT(0x026ed7c4, &enter_KorokPotRootAI);
BOTW_EXPORT(0x02714574, &enter_LandingChemicalBall);
BOTW_EXPORT(0x02714b78, &enter_LargeCannonAttackRoot);
BOTW_EXPORT(0x027279f8, &enter_LastBossWeaponAttackRoot);
BOTW_EXPORT(0x0272b9b0, &enter_LeaveFromTarget);
BOTW_EXPORT(0x02739a48, &enter_LynelArrowBattle);
BOTW_EXPORT(0x027404a0, &enter_LynelCloseBattle);
BOTW_EXPORT(0x027439a4, &enter_LynelLineMoveAttack);
BOTW_EXPORT(0x02744ac0, &enter_LynelNavMoveNoStop);
BOTW_EXPORT(0x0275eccc, &enter_MasterSwordBase100EnemyRoot);
BOTW_EXPORT(0x02761878, &enter_MessageReceiveCheck);
BOTW_EXPORT(0x02761e2c, &enter_MessageReceiveCheckBasic);
BOTW_EXPORT(0x027640f8, &enter_MimicCliffStopEnemyNormal);
BOTW_EXPORT(0x02764d40, &enter_MimicEnemyFindPlayer);
BOTW_EXPORT(0x0276ac98, &enter_MoriblinSpearBattle);
BOTW_EXPORT(0x0276df18, &enter_MoriblinUnarmedBattle);
BOTW_EXPORT(0x02772f04, &enter_MoveAndFreeFallGondola);
BOTW_EXPORT(0x0278607c, &enter_NavViewMove);
BOTW_EXPORT(0x027877b8, &enter_NewMannequinRoot);
BOTW_EXPORT(0x02795d80, &enter_NPCClerkRoot);
BOTW_EXPORT(0x027a0ac8, &enter_NPCHeartsRoot);
BOTW_EXPORT(0x027cbc60, &enter_NpcTebaTrainingRoot);
BOTW_EXPORT(0x027dbdfc, &enter_OctarockRoot);
BOTW_EXPORT(0x027ddae8, &enter_OctarockServiceHideWait);
BOTW_EXPORT(0x027e4d14, &enter_OutOfScreen);
BOTW_EXPORT(0x027e7f64, &enter_PillarCrack);
BOTW_EXPORT(0x027ee328, &enter_PreyDeadCauseSelector);
BOTW_EXPORT(0x027eedec, &enter_PreyDropItemRoot);
BOTW_EXPORT(0x028115dc, &enter_PriestBossCircleFormationShoot);
BOTW_EXPORT(0x02820e20, &enter_PriestBossGiantReaction);
BOTW_EXPORT(0x0282afb8, &enter_PriestBossIronBallStageRotate);
BOTW_EXPORT(0x0282be94, &enter_PriestBossLineFormationFall);
BOTW_EXPORT(0x0283669c, &enter_PriestBossPhaseFinish);
BOTW_EXPORT(0x0283d1cc, &enter_PriestBossShadowCloneThrow);
BOTW_EXPORT(0x0284f95c, &enter_RangeObstacleCheck);
BOTW_EXPORT(0x0285628c, &enter_ReflectableEscape);
BOTW_EXPORT(0x02859004, &enter_RemainElectricCannonBeamAttack);
BOTW_EXPORT(0x0285ccb4, &enter_RemainsFireBattleMove);
BOTW_EXPORT(0x028628d0, &enter_RemainsLithograph);
BOTW_EXPORT(0x0286bee4, &enter_RemainsWaterWeakPointRoot);
BOTW_EXPORT(0x0286e418, &enter_RemainsWindBatteryRoot);
BOTW_EXPORT(0x02874500, &enter_ReturnFromReactionSelect);
BOTW_EXPORT(0x0287ad54, &enter_SafeMoveAroundTarget);
BOTW_EXPORT(0x0287c600, &enter_SandwormAttackMove);
BOTW_EXPORT(0x02881014, &enter_SandwormCircleMoveTarget);
BOTW_EXPORT(0x02887a14, &enter_SandwormReaction);
BOTW_EXPORT(0x028882d4, &enter_SandwormRoam);
BOTW_EXPORT(0x028916c8, &enter_SeqHiddenOctarockSearch);
BOTW_EXPORT(0x02893430, &enter_SeqOctarockWigReaction);
BOTW_EXPORT(0x028964bc, &enter_SeqThreeAction);
BOTW_EXPORT(0x028a30d8, &enter_SimpleEscapeFromTarget);
BOTW_EXPORT(0x028a5ad0, &enter_SimpleLiftableDLC);
BOTW_EXPORT(0x028be654, &enter_SiteBossNormalRoot);
BOTW_EXPORT(0x028e2b04, &enter_SiteBossSwordRailApproach);
BOTW_EXPORT(0x028ebda8, &enter_StalEnemyChasePart);
BOTW_EXPORT(0x028ed7f0, &enter_StalEnemyGrabShootOwnPart);
BOTW_EXPORT(0x028ee678, &enter_StalEnemyNoHeadWait);
BOTW_EXPORT(0x028f23e8, &enter_StalEnemyRoot);
BOTW_EXPORT(0x028fba68, &enter_StalHeadPartRoot);
BOTW_EXPORT(0x028ffc00, &enter_Stole);
BOTW_EXPORT(0x02902418, &enter_StoneShootEnemyBattle);
BOTW_EXPORT(0x02905c78, &enter_SubsAngleSelect);
BOTW_EXPORT(0x02906800, &enter_SunAI);
BOTW_EXPORT(0x0290a050, &enter_SunazarashiTowing);
BOTW_EXPORT(0x0290a924, &enter_SwarmBattle);
BOTW_EXPORT(0x0290cbd8, &enter_SwarmRangeKeepCircleMove);
BOTW_EXPORT(0x0290e1bc, &enter_SwarmRoot);
BOTW_EXPORT(0x0290e994, &enter_SwarmStopTimerEscape);
BOTW_EXPORT(0x02912048, &enter_SwimEnemyRoam);
BOTW_EXPORT(0x02913d50, &enter_SwitchHit);
BOTW_EXPORT(0x02914dec, &enter_SwitchRightAndWrong);
BOTW_EXPORT(0x029175c8, &enter_SwitchWindHit);
BOTW_EXPORT(0x0291c938, &enter_TargetBeatCheck);
BOTW_EXPORT(0x0291dfbc, &enter_TargetClimbSelect);
BOTW_EXPORT(0x02920cc4, &enter_TargetExistSelect);
BOTW_EXPORT(0x02931a28, &enter_TargetStateSelect);
BOTW_EXPORT(0x02933a58, &enter_TerminalEnduranceWarpRoot);
BOTW_EXPORT(0x0293637c, &enter_TimidityEnemyDrawback);
BOTW_EXPORT(0x0293f9b8, &enter_TrolleyGrabbedByMagnet);
BOTW_EXPORT(0x0294212c, &enter_TrolleyRoot);
BOTW_EXPORT(0x029451a8, &enter_TurnPreAction);
BOTW_EXPORT(0x0295cdb0, &enter_ViewChaseSound);
BOTW_EXPORT(0x029665e8, &enter_WaitNearTarget);
BOTW_EXPORT(0x02969224, &enter_WarpActivateTerminal);
BOTW_EXPORT(0x0296ba40, &enter_WaterSurface);
BOTW_EXPORT(0x02971d8c, &enter_WeaponRangeKindSelect);
BOTW_EXPORT(0x0297240c, &enter_WeaponSelector);
BOTW_EXPORT(0x02973dd8, &enter_WeaponUsageSelect);
BOTW_EXPORT(0x0297439c, &enter_WeatherReactionCheck);
BOTW_EXPORT(0x0297b740, &enter_WindBoxPlace);
BOTW_EXPORT(0x0297bb00, &enter_WindGenerator);
BOTW_EXPORT(0x0298ae60, &enter_WolfLinkAmiibo);
BOTW_EXPORT(0x0299d6d8, &enter_WolfLinkRushAttack);
BOTW_EXPORT(0x0299fd94, &enter_WolfLinkShiekSensorRoot);
BOTW_EXPORT(0x029a4640, &enter_YunBoCannonBallRoot);
BOTW_EXPORT(0x029a948c, &enter_ZoraHeroRelicBattleNormal);
BOTW_EXPORT(0x029ac258, &enter_ZoraHeroSoulGiftRoot);
BOTW_EXPORT(0x02cffebc, &enter_PlayerBarrierBlow);
BOTW_EXPORT(0x02d00750, &enter_PlayerBeetle);
BOTW_EXPORT(0x02d00fdc, &enter_PlayerCamera);
BOTW_EXPORT(0x02d020a4, &enter_PlayerClimb);
BOTW_EXPORT(0x02d2ba58, &enter_PlayerRoot);
BOTW_EXPORT(0x032718ec, &enter_BattleBgmRequestFinishTag);
BOTW_EXPORT(0x03271d38, &enter_EventTagRootAI);
BOTW_EXPORT(0x032730a4, &enter_OptionalWeaponAI);
BOTW_EXPORT(0x032767d4, &enter_SoundTriggerTag);
BOTW_EXPORT(0x032c2238, &enter_DefWanderAI);
BOTW_EXPORT(0x032da70c, &enter_HorseRiddenByEnemyAI);
BOTW_EXPORT(0x0350f064, &enter_EnvSeEmitPointRootAI);

} // namespace uking::ai
