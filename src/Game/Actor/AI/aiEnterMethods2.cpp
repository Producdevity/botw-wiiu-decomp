// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_AnimalRndMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    fieldAt<u8>(self, 0x58u) = static_cast<u8>(0x1u);
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, params);
    if (res != 0) {
        botw::abi::call<void>(0x03467784u, res, 0.5f);
    }
}

void enter_ArrowDelete(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u, params);
    botw::abi::call<void>(0x024e57e4u, self);
}

void enter_BreathAttackEnemyBattle(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u) == 0)) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
              0x2000000u) &
             0xfeffffffu);
    }
    virtualCall<void>(self, 0xcu, 41u, params);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x54u));
    const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
        if (res_2 == 0) {
            botw::abi::call<void>(0x0252e220u, self);
        }
    }
    botw::abi::call<void>(0x0252e16cu, self);
}

void enter_ChemicalExplode(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u, params);
    if (res == 0) {
        aiChangeChildRaw(self, rodataStr<0x100d97a0u>("\xe7\x88\x86\xe7\xa0\xb4"), nullptr);
    } else {
        if (static_cast<s32>(fieldAt<u8>(res, 0x88u)) == 4) {
            aiChangeChildRaw(self, rodataStr<0x100d97a0u>("\xe7\x88\x86\xe7\xa0\xb4"), nullptr);
        } else {
            botw::abi::call<void>(0x03197c64u, res);
            aiChangeChildRaw(
                self, rodataStr<0x100d97a8u>("\xe7\x88\x86\xe7\xa0\xb4\xe4\xba\x88\xe7\xb4\x84"),
                nullptr);
        }
    }
}

void enter_CircleMoveInFluid(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x78u) = 0.0f;
    virtualCall<void>(self, 0xcu, 33u, params);
    botw::abi::call<void>(0x02547c58u, self);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u) == 0)) {
        botw::abi::call<void>(0x02547f54u, self);
    }
}

void enter_DieSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfcffffffu);
    auto* res = botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        const u32 res_2 = virtualCall<u32>(res, 0x1cu, 7u);
        const u32 res_3 = virtualCall<u32>(res, 0x1cu, 6u);
        const u32 res_4 = virtualCall<u32>(res, 0x1cu, 8u, 0x1u);
        const u32 res_5 = virtualCall<u32>(res, 0x1cu, 8u, 0xau);
        virtualCall<void>(self, 0xcu, 33u, res_3, res_2, res_4, res_5,
                          static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)));
    } else {
        virtualCall<void>(self, 0xcu, 33u, 0xffffffffu, 0xffffffffu, 0x0u, 0x0u,
                          static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)));
    }
}

void enter_EnemyBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u) == 0)) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
              0x2000000u) &
             0xfeffffffu);
    }
    const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
    fieldAt<u8>(self, 0x48u) = static_cast<u8>(res);
    virtualCall<void>(self, 0xcu, 33u, params);
}

void enter_EnemyNoticeSoundWithUI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025cf1c8u, self, params);
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x2cu),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
    const u32 res =
        botw::abi::call<u32>(0x0339822cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x03396390u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
        if (res_2 != 0) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x2u, 0.0f);
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x03397414u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
            if (res_3 != 0) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x2u, 0.0f);
            }
        }
    }
}

void enter_EnemyRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0)) {
        botw::abi::call<void>(0x02b29260u, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
    }
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x0u);
    virtualCall<void>(self, 0xcu, 33u, params);
}

void enter_InvincibleHiddenOctarock(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u, params);
    if (res != 0) {
        virtualCall<void>(res, 0x1cu, 10u, 0x4u, (reinterpret_cast<u8*>(self) + 0x20u));
    }
    botw::abi::call<void>(0x026d56b0u, self, params);
}

void enter_LastBossDemoWarpMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    virtualCall<void>(self, 0xcu, 33u, params);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void enter_LastBossDemoWarpRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    virtualCall<void>(self, 0xcu, 33u, params);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void enter_LastBossShootNormalArrowRoot(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x54u) = 0x0u;
    virtualCall<void>(self, 0xcu, 33u, params);
    fieldAt<be<f32>>(self, 0x5cu) = 100.0f;
    fieldAt<be<f32>>(self, 0x60u) = -1.0f;
    fieldAt<be<f32>>(self, 0x58u) = 100.0f;
    aiCallWithName<void>(0x03124a4cu, (reinterpret_cast<u8*>(self) + 0x88u),
                         rodataStr<0x1011ddc0u>("Arm_1_ML"));
    aiCallWithName<void>(0x03124a4cu, (reinterpret_cast<u8*>(self) + 0xfcu),
                         rodataStr<0x1011ddccu>("Arm_2_ML"));
    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, (reinterpret_cast<u8*>(self) + 0x134u));
    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, (reinterpret_cast<u8*>(self) + 0xc0u));
    botw::abi::call<void>(0x0379888cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0xfcu), 0x0u);
    botw::abi::call<void>(0x0379888cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x88u), 0x0u);
    fieldAt<be<f32>>(self, 0x80u) = 1.0f;
    fieldAt<be<f32>>(self, 0x6cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x78u) = 0.0f;
    fieldAt<be<f32>>(self, 0x7cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x68u) = 0.0f;
    fieldAt<be<f32>>(self, 0x64u) = 0.0f;
    fieldAt<be<f32>>(self, 0x70u) = 1.0f;
    fieldAt<be<f32>>(self, 0x74u) = 0.0f;
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    fieldAt<be<f32>>(self, 0x84u) = static_cast<f32>(botw::global_at<be<f32>, 0x10463274u>());
}

void enter_LineCheckTag(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 106u, params);
    aiChangeChildRaw(self, rodataStr<0x1011f8a8u>("\xe3\x82\xaa\xe3\x83\x95"), nullptr);
}

void enter_LynelBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x1u);
            if (res_3 == 0) {
                fieldAt<be<u32>>(self, 0x70u) = 0x0u;
            }
        }
    }
    if (!(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)) <
          1.0f)) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) |
             0x4u);
    }
    const u32 res_4 = botw::abi::call<u32>(0x0273d1d0u, self);
    if (res_4 != 0)
        return;
    const u32 res_5 = botw::abi::call<u32>(0x0273d2a4u, self);
    if (res_5 == 0) {
        virtualCall<void>(self, 0xcu, 33u, 0x0u);
        return;
    } else {
        const u32 res_6 = botw::abi::call<u32>(0x0273d394u, self);
        if (res_6 == 0) {
            virtualCall<void>(self, 0xcu, 33u, 0x0u);
            return;
        } else {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) <= 0) {
                botw::abi::call<void>(0x0273d540u, self);
                return;
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x70u))) >=
                    static_cast<s32>(static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))) {
                    virtualCall<void>(self, 0xcu, 33u, 0x0u);
                    return;
                } else {
                    botw::abi::call<void>(0x0273d540u, self);
                    return;
                }
            }
        }
    }
}

void enter_OnNavFaceSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, params);
    if (res == 0) {
        botw::abi::call<void>(0x027e4124u, self, params);
        return;
    } else {
        if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(res, 0x258u)) & 0xffffu)) == 23) {
            botw::abi::call<void>(0x027e4124u, self, params);
            return;
        } else {
            botw::abi::call<void>(0x027e4134u, self, params);
            return;
        }
    }
}

void enter_PreyReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    virtualCall<void>(self, 0xcu, 33u, params);
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
}

void enter_SimpleLiftable(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    virtualCall<void>(self, 0xcu, 33u, params);
    virtualCall<void>(self, 0xcu, 34u);
}

void enter_SiteBossShootNormalArrowRoot(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
    virtualCall<void>(self, 0xcu, 34u, params);
    aiCallWithName<void>(0x03124a4cu, (reinterpret_cast<u8*>(self) + 0xecu),
                         rodataStr<0x10158bc4u>("Arm_1_R"));
    aiCallWithName<void>(0x03124a4cu, (reinterpret_cast<u8*>(self) + 0x160u),
                         rodataStr<0x10158bccu>("Arm_2_R"));
    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, (reinterpret_cast<u8*>(self) + 0x198u));
    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, (reinterpret_cast<u8*>(self) + 0x124u));
    botw::abi::call<void>(0x0379888cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x160u), 0x0u);
    botw::abi::call<void>(0x0379888cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0xecu), 0x0u);
    fieldAt<be<f32>>(self, 0xe0u) = 1.0f;
    fieldAt<be<f32>>(self, 0xc8u) = 0.0f;
    fieldAt<be<f32>>(self, 0xd8u) = 0.0f;
    fieldAt<be<f32>>(self, 0xdcu) = 0.0f;
    fieldAt<be<f32>>(self, 0xd4u) = 0.0f;
    fieldAt<be<f32>>(self, 0xc4u) = 0.0f;
    fieldAt<be<f32>>(self, 0xccu) = 0.0f;
    fieldAt<be<f32>>(self, 0xd0u) = 1.0f;
    fieldAt<u8>(self, 0xbdu) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0xe4u) = static_cast<f32>(botw::global_at<be<f32>, 0x104633d4u>());
    fieldAt<u8>(self, 0xbcu) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0xe8u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(self, 0xc0u) = 0x2u;
    fieldAt<be<f32>>(self, 0xa0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u));
    fieldAt<be<f32>>(self, 0xa8u) = -1.0f;
    fieldAt<be<f32>>(self, 0xacu) = 0.0f;
    fieldAt<be<f32>>(self, 0xb4u) = -1.0f;
    fieldAt<be<f32>>(self, 0xa4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u));
    fieldAt<be<f32>>(self, 0xb0u) = 0.0f;
}

void enter_TargetDistanceSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const f32 val = virtualCall<f32>(self, 0xcu, 33u, params);
    if (val >
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) *
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))) {
        botw::abi::call<void>(0x0291f2b4u, self);
        return;
    } else {
        botw::abi::call<void>(0x0291f1e0u, self);
        return;
    }
}

void enter_ViewMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = virtualCall<u32>(self, 0xcu, 36u, params);
    if (res != 0) {
        virtualCall<void>(self, 0xcu, 34u);
        return;
    } else {
        virtualCall<void>(self, 0xcu, 35u);
        return;
    }
}

void enter_ViewWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = virtualCall<u32>(self, 0xcu, 37u, params);
    if (res != 0) {
        virtualCall<void>(self, 0xcu, 35u);
        return;
    } else {
        virtualCall<void>(self, 0xcu, 36u);
        return;
    }
}

void enter_WolfLinkFollowPlayerRoot(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026b37d4u, self);
    virtualCall<void>(self, 0xcu, 38u, 0x1u);
    virtualCall<void>(self, 0xcu, 39u);
    virtualCall<void>(self, 0xcu, 34u);
    fieldAt<u8>(self, 0x104u) = static_cast<u8>(0x0u);
}

void enter_WolfLinkReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    virtualCall<void>(self, 0xcu, 33u, params);
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
}

void enter_HorseRiddenByNPCBase(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        aiSetFailed(self);
        return;
    } else {
        fieldAt<u8>(self, 0x24u) = static_cast<u8>(0x1u);
        const u32 res = botw::abi::call<u32>(
            0x0317f544u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
        if (res != 0) {
            virtualCall<void>(self, 0xcu, 33u, 0x0u, 0x10549dd0u, 0x0u);
            return;
        } else {
            const u32 res_2 = botw::abi::call<u32>(
                0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
            if (res_2 != 0) {
                fieldAt<u8>(self, 0x24u) = static_cast<u8>(0x0u);
                virtualCall<void>(self, 0xcu, 33u, 0x0u, 0x10549dd0u, 0x0u);
                return;
            } else {
                aiSetFailed(self);
                return;
            }
        }
    }
}

BOTW_EXPORT(0x024da3f4, &enter_AnimalRndMove);
BOTW_EXPORT(0x024e57f4, &enter_ArrowDelete);
BOTW_EXPORT(0x0252e298, &enter_BreathAttackEnemyBattle);
BOTW_EXPORT(0x0253ceb8, &enter_ChemicalExplode);
BOTW_EXPORT(0x02548018, &enter_CircleMoveInFluid);
BOTW_EXPORT(0x0256349c, &enter_DieSelect);
BOTW_EXPORT(0x02596638, &enter_EnemyBattle);
BOTW_EXPORT(0x025d0bb4, &enter_EnemyNoticeSoundWithUI);
BOTW_EXPORT(0x025e754c, &enter_EnemyRoot);
BOTW_EXPORT(0x026d56c0, &enter_InvincibleHiddenOctarock);
BOTW_EXPORT(0x0271a034, &enter_LastBossDemoWarpMove);
BOTW_EXPORT(0x0271a784, &enter_LastBossDemoWarpRoot);
BOTW_EXPORT(0x027233b4, &enter_LastBossShootNormalArrowRoot);
BOTW_EXPORT(0x0272fa10, &enter_LineCheckTag);
BOTW_EXPORT(0x0273d5fc, &enter_LynelBattle);
BOTW_EXPORT(0x027e4144, &enter_OnNavFaceSelect);
BOTW_EXPORT(0x027f9a30, &enter_PreyReaction);
BOTW_EXPORT(0x028a4cb0, &enter_SimpleLiftable);
BOTW_EXPORT(0x028caf1c, &enter_SiteBossShootNormalArrowRoot);
BOTW_EXPORT(0x0291f388, &enter_TargetDistanceSelect);
BOTW_EXPORT(0x0295e3ac, &enter_ViewMove);
BOTW_EXPORT(0x0295f628, &enter_ViewWait);
BOTW_EXPORT(0x02991008, &enter_WolfLinkFollowPlayerRoot);
BOTW_EXPORT(0x0299a9c4, &enter_WolfLinkReaction);
BOTW_EXPORT(0x032c15c8, &enter_HorseRiddenByNPCBase);

} // namespace uking::ai
