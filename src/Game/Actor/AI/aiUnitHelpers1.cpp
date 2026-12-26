// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_AddBasicLinkOn_024bdc74(void* self) {
    auto* res = botw::abi::call<void*>(0x02951ce0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    virtualCall<void>(res, 0x4u, 2u);
    fieldAt<be<u16>>(self, 0xa2u) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u32>>(self, 0x9cu) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u16>>(self, 0xa0u) = static_cast<u16>(0xffffffffu);
    const u32 result =
        botw::abi::call<u32>(0x02951ca0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x03c6fe5cu, result, (reinterpret_cast<u8*>(self) + 0xc0u));
    fieldAt<be<u32>>(self, 0xf0u) = 0x0u;
}

void helper_AddCarriedBase_024bdeec(u32 self, u32 param_b) {
    botw::abi::call<void>(0x03c6fe5cu, param_b, (self + 0xc0u));
}

void helper_AddCarriedBase_024bff98(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_AddSwarmMove_024c2db4(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_AddSwarmMove_024c2e10(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100c7978u>("\xe8\xa1\x8c\xe5\x8b\x95"),
                          param_b);
}

void helper_AddViewTargetPos_024c3000(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    virtualCall<void>(res, 0xcu, 4u);
}

void helper_AddViewTargetPos_024c303c(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    virtualCall<void>(res, 0xcu, 3u);
}

void helper_AirOctaBurnReaction_024c4084(void* self) {
    fieldAt<be<f32>>(self, 0x38u) = 0.0f;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) < 0x1u) {
        botw::abi::call<void>(0x037b8284u, self,
                              static_cast<u32>(botw::global_at<be<u32>, 0x10463184u>()), 0x0u);
        return;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) == 0x1u) {
            botw::abi::call<void>(0x037b8284u, self,
                                  static_cast<u32>(botw::global_at<be<u32>, 0x10463180u>()), 0x0u);
            return;
        } else {
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) == 0x2u))
                return;
            botw::abi::call<void>(0x037b8284u, self,
                                  static_cast<u32>(botw::global_at<be<u32>, 0x10463184u>()), 0x0u);
            return;
        }
    }
}

void helper_AirOctaState_024c65cc(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_AirOctaState_024c6b10(void* self) {
    botw::abi::call<void>(
        0x03713120u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0x42u,
        0x28u, ((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) >> 3u) & 0x1u));
}

void helper_AirOctaState_024c8c24(void* self) {
    if (!((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) & 0x2u) != 0)) {
        auto* res = botw::abi::call<void*>(0x024c69b8u, self);
        fieldAt<be<u32>>(res, 0xe4u) = (static_cast<u32>(fieldAt<be<u32>>(res, 0xe4u)) | 0x2u);
        fieldAt<be<u32>>(self, 0x1acu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) | 0x2u);
    }
}

void helper_AirOctaState_024c8c78(void* self, void* param_b) {
    if (!((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) & 0x2u) != 0)) {
        auto* res = botw::abi::call<void*>(0x024c69b8u, self);
        if (res != 0) {
            auto* res_2 = botw::abi::call<void*>(0x024c49e4u, res);
            if (res_2 != 0) {
                if (!(fieldAt<u8>(res_2, 0x85u) != 0)) {
                    if (!(fieldAt<u8>(res_2, 0x86u) != 0)) {
                        fieldAt<be<f32>>(res, 0xdcu) =
                            (static_cast<f32>(fieldAt<be<f32>>(res, 0xdcu)) +
                             static_cast<f32>(fieldAt<be<f32>>(param_b, 0xcu)));
                        botw::abi::call<void>(0x024c4674u, res);
                    }
                }
            }
        }
    }
}

void helper_AirOctaState_024c9360(void* self) {
    if (!((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) & 0x2u) != 0)) {
        if (!((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) & 0x200u) != 0)) {
            const u32 res = botw::abi::call<u32>(
                0x024c8d00u, self, static_cast<f32>(botw::global_at<be<f32>, 0x104cb88cu>()),
                static_cast<f32>(botw::global_at<be<f32>, 0x104cb890u>()));
            if (res != 0) {
                botw::abi::call<void>(0x024c922cu, self);
            }
        }
    }
}

void helper_AirOctaState_024c9e3c(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x4u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_AnimalAttackOtherTarget_024cdde8(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_AnimalBattleAggressive_024cf648(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_AnimalEscapeAfterDamage_024d14e4(u32 self) {
    const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
    if (res == 0) {
        botw::abi::call<void>(0x024d40acu, self);
        return;
    } else {
        botw::abi::call<void>(0x024d12dcu, self);
        return;
    }
}

u32 helper_AnimalRangeKeepMoveWithLOS_024d8720(void* self) {
    if (fieldAt<u8>(self, 0x6cu) == 0) {
        return 0x1u;
    } else {
        const u32 res =
            botw::abi::call<u32>(0x024ba540u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)));
        if (res < 0x2u) {
            return 0x1u;
        } else {
            if (res <= 0x3u) {
                return 0x0u;
            } else {
                if (res < 0x5u) {
                    return 0x1u;
                } else {
                    if (res > 0x7u) {
                        return 0x1u;
                    } else {
                        return 0x0u;
                    }
                }
            }
        }
    }
}

void helper_AnimalRangeKeepMoveWithLOS_024d90c4(u32 self) {
    const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x024d8f3cu, self);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x024d8f1cu, self);
        if (res_2 != 0) {
            const u32 res_3 = botw::abi::call<u32>(0x024d8720u, self);
            if (res_3 == 0) {
                botw::abi::call<void>(0x024d9010u, self);
                return;
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x024d8ff0u, self);
                if (res_4 == 0) {
                    botw::abi::call<void>(0x024d9010u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x024d8934u, self);
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x024d8f3cu, self);
            return;
        }
    }
}

void helper_AnimalRangeKeepMoveWithLOS_024d9468(void* self) {
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ca970u>("\xe5\xb4\x96\xe3\x81\xa7\xe3\x81\x82\xe3\x82\x8b"), 0x0u);
}

u32 helper_AppearFromTargetFrontGround_024e2ed4(u32 self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x03191c58u, param_b);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_AroundEnemyCheckSelect_024e4d44(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_AssassinBattle_024e6fc0(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 = botw::abi::call<u32>(
        0x02b67ffcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res, 0x0u, 3.0f);
    if (res_2 == 0) {
        botw::abi::call<void>(0x024e6f10u, self);
        return;
    } else {
        botw::abi::call<void>(0x024e6e60u, self);
        return;
    }
}

u32 helper_AssassinBattleRange_024ea108(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_AssassinBossBattle_024eac20(void* self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x024eab10u, self);
    if (res == 0) {
        botw::abi::call<void>(
            0x02955efcu, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            (reinterpret_cast<u8*>(self) + 0x3cu),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)));
    } else {
        botw::abi::call<void>(
            0x02955efcu, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            (reinterpret_cast<u8*>(self) + 0x3cu),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
    }
}

void helper_AssassinBossFirstBattle_024eeb2c(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1cu));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_AssassinBossFirstBattle_024eebcc(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_AssassinBossFirstRoot_024f13d0(void* self) {
    botw::abi::call<void>(0x024f7034u, self);
    fieldAt<u8>(self, 0x1c8u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x1c9u) = static_cast<u8>(0x0u);
}

void helper_AssassinBossFirstRoot_024f16a8(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100ce3c0u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ce3c8u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_AssassinBossRoot_024f46ac(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f3d8u, res, 0x0u, 0xffffffffu);
    }
    botw::abi::call<void>(0x025e8d70u, self);
}

void helper_AssassinBossRoot_024f5820(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1cu));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_AssassinBossRoot_024f58c0(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100ceb70u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ceb78u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_AssassinBossRootBase_024f68c4(void* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x184u));
}

void helper_AssassinBossRootBase_024f7124(void* self, void* param_b) {
    fieldAt<gptr<void>>(self, 0x198u) = param_b;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x184u));
}

void helper_AssassinBossRootBase_024f7cb8(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100cf060u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100cf068u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_AssassinCallSelect_024f8130(u32 self) {
    const u32 res = botw::abi::call<u32>(0x024f80a4u, self);
    if (res == 0) {
        botw::abi::call<void>(0x025989a8u, self);
        return;
    } else {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100cf770u>("\xe5\xa4\x89\xe8\xba\xab\xe3\x83\x87\xe3\x83\xa2"), 0x0u);
        return;
    }
}

void helper_AssassinFieldShooterBattle_024f8ab0(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_AssassinMiddleAzitoRoot_024fc2dc(u32 self, void* param_b) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d0570u>("\xe5\xa5\xbd\xe7\x89\xa9\xe7\x99\xba\xe8\xa6\x8b"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x02673d80u, self, param_b);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0x3u;
        return;
    }
}

void helper_AssassinMiddleAzitoRoot_024fc364(void* self, void* param_b) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d0580u>("\xe5\xa5\xbd\xe7\x89\xa9\xe7\x99\xba\xe8\xa6\x8b"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x02673e08u, self, param_b);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(self) + 0x2c0u));
        if (res_2 != 0)
            return;
        fieldAt<be<u32>>(param_b, 0x0u) = 0x3u;
        return;
    }
}

void helper_AssassinMiddleAzitoRoot_024fd968(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_AssassinMiddleAzitoRoot_024fdce8(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_AssassinMiddleAzitoRootAccept_024fdf48(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_AssassinMiddleAzitoRootAccept_024fef00(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_AssassinMiddleAzitoRootAccept_024fef80(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d0840u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d0848u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

u32 helper_AssassinMiddleRoot_02500d60(void* self) {
    const u32 res = botw::abi::call<u32>(0x031f6a5cu);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x025e8af0u, self);
        return res_2;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xfcu)) !=
            0) {
            return 0x0u;
        } else {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
                const u32 res_3 = botw::abi::call<u32>(0x025e8af0u, self);
                return res_3;
            } else {
                if ((static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)),
                                          0x0u)) &
                     0x20000u) == 0) {
                    const u32 res_4 = botw::abi::call<u32>(0x025e8af0u, self);
                    return res_4;
                } else {
                    return 0x0u;
                }
            }
        }
    }
}

void helper_AssassinMiddleRoot_025013d4(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d111cu>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d1124u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

u32 helper_AssassinRoot_025015fc(void* self) {
    if (static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(self, 0x10u))) == -1) {
        return 0x0u;
    } else {
        if (static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(self, 0x12u))) != -1) {
            return 0x1u;
        } else {
            return 0x0u;
        }
    }
}

u32 helper_AssassinRoot_02501f10(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0) {
        return 0x0u;
    } else {
        const u32 res = botw::abi::call<u32>(
            0x02001e54u, (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0xa84u),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u)));
        return res;
    }
}

void helper_AssassinShooterJuniorAzitoRoot_02503ce0(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_AssassinShooterJuniorAzitoRoot_02503d74(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d1854u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d185cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

u32 helper_AttackGrave_02505504(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x02b349b4u, (reinterpret_cast<u8*>(self) + 0x20u), param_b);
    if (res != 0) {
        return 0x1u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b33e4cu, (reinterpret_cast<u8*>(self) + 0x44u), param_b);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                (static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                 0xfdffffffu);
            return 0x1u;
        }
    }
}

void helper_AwnSeal_02507d14(void* self) {
    botw::abi::call<void>(0x025c6a20u, self);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 25u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2b4u)) == res_2)) {
        botw::abi::call<void>(0x02507b78u, self);
        fieldAt<be<u32>>(self, 0x2b4u) = res_2;
    }
}

u32 helper_BackAttackEnemyBattle_02509260(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_BalloonPlantNormal_0250ad18(void* self, u32 param_b) {
    if (self != 0) {
        if (self != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_BalloonPlantNormal_0250b0cc(void* self) {
    fieldAt<u8>(self, 0x8cu) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(self, 0x80u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<be<u32>>(self, 0x84u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(self, 0x88u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) =
        static_cast<u8>(botw::global_at<u8, 0x10263a00u>());
    fieldAt<be<u32>>(self, 0x90u) = 0x0u;
}

void helper_BalloonPlantNormal_0250ba74(void* self) {
    botw::abi::call<void>(0x0250b0ccu, self);
    botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d2efcu>("\xe5\xa4\xb1\xe6\x95\x97"),
                          0x0u);
}

void helper_BarrelBomb_0250c8bc(void* self) {
    botw::abi::call<void>(0x028a2514u, self);
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res != 0) {
        botw::abi::call<void>(0x03197c64u, res);
    }
    virtualCall<void>(self, 0xcu, 34u);
}

void helper_BeamosCarried_0250d5bc(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_BeamosCarried_0250d62c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x03c6fe5cu, param_b, (self + 0xc0u));
}

u32 helper_BeeBattle_0250dac0(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_BeeSwarmNormal_0250e984(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    botw::abi::call<void>(0x025c7b60u, self);
}

void helper_BeeSwarmNormal_0250e9c8(void* self) {
    botw::abi::call<void>(0x025c7c54u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
}

void helper_BeeSwarmNormal_0250eb7c(u32 self, void* param_b, u32 param_c) {
    const u32 res = botw::abi::call<u32>(0x0250eabcu, self);
    if (res == 0) {
        botw::abi::call<void>(0x025c923cu, self, param_b, param_c);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    }
}

void helper_BeeSwarmReaction_0250f23c(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 29u);
    fieldAt<be<u32>>(res, 0x0u) = res_2;
}

void helper_BeeSwarmReaction_0250f500(void* self) {
    botw::abi::call<void>(0x02b610fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02b62e04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d3ff4u>("\xe6\xad\xbb\xe4\xba\xa1"),
                          0x0u);
}

void helper_BeeSwarmRoot_0251062c(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d4178u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d4180u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_BirdEscape_02514fcc(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d4e54u>("\xe3\x81\xb5\xe3\x81\xa3\xe3\x81\xa8\xe3\x81\xb3"), param_b);
}

void helper_BirdEscape_02514fe0(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d4e64u>(
            "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a\xe5\x87\x8d\xe7\xb5\x90"),
        param_b);
}

void helper_BirdEscape_0251529c(void* self, u32 param_b) {
    botw::abi::call<void>(0x02b62e04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d4e8cu>("\xe6\xb0\xb4\xe6\xad\xbb"),
                          param_b);
}

void helper_BirdEscape_025152ec(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d4e94u>("\xe5\x87\x8d\xe7\xb5\x90"),
                          param_b);
}

void helper_BirdEscape_02515c1c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d4f0cu>("\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a"),
        param_b);
}

u32 helper_BokoblinHoldArrow_0251cc2c(void* self) {
    if (fieldAt<u8>(self, 0x4cu) == 0) {
        return 0x0u;
    } else {
        const u32 res = botw::abi::call<u32>(0x0378c788u, (reinterpret_cast<u8*>(self) + 0x38u));
        if (res == 0) {
            const u32 res_2 =
                botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_2 == 0) {
                const u32 res_3 =
                    botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x38u));
                if (res_3 != 0) {
                    botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x38u));
                    botw::abi::call<void>(0x0251c898u, self);
                }
            }
            return 0x0u;
        } else {
            botw::abi::call<void>(0x0251cb6cu, self);
            return 0x1u;
        }
    }
}

void helper_BossBattleRoomRoot_025212d8(void* self, void* param_b) {
    botw::abi::call<void>(0x02520d40u, self, 0x2u);
    botw::abi::call<void>(0x03488a30u, static_cast<u32>(fieldAt<be<u32>>(self, 0x17cu)),
                          (reinterpret_cast<u8*>(self) + 0x44u));
    fieldAt<be<u32>>(self, 0x15cu) =
        ((static_cast<u32>(fieldAt<be<u32>>(self, 0x15cu)) | 0x11u) & (~0x20u));
    botw::abi::call<void>(0x02e18d14u, 0x1u, 0x0u);
    fieldAt<be<u32>>(self, 0x130u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(self, 0x134u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
    botw::abi::call<void>(0x02520dacu, self);
    fieldAt<u8>(self, 0x190u) = static_cast<u8>(0x1u);
    fieldAt<be<f32>>(self, 0x170u) = 0.0f;
    botw::abi::call<void>(0x0252127cu, self);
}

void helper_BossBattleRoomRoot_02521758(void* self) {
    botw::abi::call<void>(0x02520d40u, self, 0x2u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x174u)) != 0)) {
        botw::abi::call<void>(0x03488a30u, static_cast<u32>(fieldAt<be<u32>>(self, 0x17cu)),
                              (reinterpret_cast<u8*>(self) + 0xa4u));
        const u32 res = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(self, 0x178u) = ((res & 0x2u) + 0xffffffffu);
    }
    botw::abi::call<void>(0x03488a30u, static_cast<u32>(fieldAt<be<u32>>(self, 0x17cu)),
                          (reinterpret_cast<u8*>(self) + 0x44u));
    botw::abi::call<void>(0x02521398u, self);
    fieldAt<u8>(self, 0x190u) = static_cast<u8>(0x1u);
    fieldAt<be<f32>>(self, 0x170u) = 0.0f;
    fieldAt<be<u32>>(self, 0x15cu) =
        (((static_cast<u32>(fieldAt<be<u32>>(self, 0x15cu)) | 0x14u) & (~0x8u)) & (~0x20u));
    botw::abi::call<void>(0x0252127cu, self);
}

void helper_BossBattleRoomRoot_025235a8(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_BowEquiped_02524160(void* self) {
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d66c4u>("\xe8\xa3\x85\xe5\x82\x99"),
                          0x0u);
}

void helper_BowShoot_0252b7d0(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_BreathAttackEnemyBattle_0252e9cc(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0)
        return;
    botw::abi::call<void>(0x037b4dd0u);
}

void helper_BreathAttackEnemyBattle_0252f1f4(void* self) {
    const u32 res = botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x4cu));
    if (res != 0) {
        botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x4cu));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) != 0)) {
        if (!(fieldAt<u8>(self, 0x50u) != 0)) {
            virtualCall<void>(self, 0xcu, 41u);
        }
    }
}

void helper_BreathEnemyRangeKeepMove_025300a4(void* self) {
    fieldAt<be<f32>>(self, 0xd0u) = 0.0f;
    fieldAt<u8>(self, 0xd8u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0xccu) = 0.0f;
    fieldAt<be<f32>>(self, 0xd4u) = -1.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d75ecu>("\xe3\x83\x96\xe3\x83\xac\xe3\x82\xb9\xe9\x96\x8b\xe5\xa7\x8b"),
        0x0u);
}

void helper_BreathEnemyRangeKeepMove_0253084c(void* self) {
    botw::abi::call<void>(0x025306a0u, self);
    fieldAt<u8>(self, 0xd8u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d7608u>("\xe3\x83\x96\xe3\x83\xac\xe3\x82\xb9\xe7\xb5\x82\xe4\xba\x86"),
        0x0u);
}

void helper_CapturedActorReaction_02532fb4(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d7d48u>("\xe6\xb6\x88\xe6\xbb\x85"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
             0x4000000u);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d7d48u>("\xe6\xb6\x88\xe6\xbb\x85"),
                              0x0u);
    }
}

void helper_CapturedActorReaction_0253302c(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d7d50u>("\xe6\x80\xa8\xe5\xbf\xb5"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
             0x4000000u);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d7d50u>("\xe6\x80\xa8\xe5\xbf\xb5"),
                              0x0u);
    }
}

void helper_CapturedActorReactionChemical_0253388c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d7ef4u>("\xe5\x87\x8d\xe7\xb5\x90"),
                          param_b);
}

void helper_CapturedActorReactionChemical_0253394c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d7efcu>("\xe6\x84\x9f\xe9\x9b\xbb"),
                          param_b);
}

void helper_CapturedActorReactionChemical_0253395c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d7f04u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          param_b);
}

u32 helper_CapturedActorRoot_02535038(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d82ecu>("\xe6\xad\xbb\xe4\xba\xa1"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if ((res ^ 0x1u) == 0) {
        return 0x0u;
    } else {
        auto* res_2 =
            botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            return 0x0u;
        } else {
            const u32 res_3 = virtualCall<u32>(res_2, 0x1cu, 7u);
            auto* res_4 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
            if (res_4 == 0) {
                if (res_3 < 0x1eu) {
                    return 0x0u;
                } else {
                    if (res_3 <= 0x1fu) {
                        return 0x1u;
                    } else {
                        if (res_3 < 0x21u) {
                            return 0x0u;
                        } else {
                            if (res_3 > 0x22u) {
                                return 0x0u;
                            } else {
                                return 0x1u;
                            }
                        }
                    }
                }
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res_4, 0x0u))) <= 0) {
                    return 0x1u;
                } else {
                    if (res_3 < 0x1eu) {
                        return 0x0u;
                    } else {
                        if (res_3 <= 0x1fu) {
                            return 0x1u;
                        } else {
                            if (res_3 < 0x21u) {
                                return 0x0u;
                            } else {
                                if (res_3 > 0x22u) {
                                    return 0x0u;
                                } else {
                                    return 0x1u;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void helper_CapturedActorRoot_02535768(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d834cu>("\xe6\xad\xbb\xe4\xba\xa1"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u) == 0) {
            aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 rodataStr<0x100d8354u>("NoticeDo"));
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x100d834cu>("\xe6\xad\xbb\xe4\xba\xa1"), 0x0u);
        } else {
            botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x100d834cu>("\xe6\xad\xbb\xe4\xba\xa1"), 0x0u);
        }
    }
}

void helper_CastleLynelBattle_02537b98(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const f32 result =
        botw::abi::call<f32>(0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    const u32 res_2 =
        botw::abi::call<u32>(0x02b64e60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res, 0x0u,
                             0xffffffffu, result);
    if (res_2 != 0) {
        const u32 res_3 = botw::abi::call<u32>(0x0273d934u, self);
        if (res_3 == 0) {
            if ((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) &
                 0x100u) != 0) {
                const u32 res_4 = botw::abi::call<u32>(0x0273e720u, self);
                if (res_4 == 0) {
                    botw::abi::call<void>(0x0273e8f0u, self, 0x1u);
                }
            } else {
                if ((static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) &
                     0x80u) == 0) {
                    botw::abi::call<void>(0x0273e8f0u, self, 0x1u);
                } else {
                    const u32 res_5 = botw::abi::call<u32>(0x0273e720u, self);
                    if (res_5 == 0) {
                        botw::abi::call<void>(0x0273e8f0u, self, 0x1u);
                    }
                }
            }
            return;
        } else {
            botw::abi::call<void>(0x0273d540u, self);
            return;
        }
    } else {
        const u32 res_6 = virtualCall<u32>(self, 0xcu, 25u);
        if (res_6 == 0) {
            botw::abi::call<void>(0x0273d540u, self);
            return;
        } else {
            botw::abi::call<void>(0x030ea2e0u, self);
            return;
        }
    }
}

void helper_ChangeWeatherTagRoot_02538088(void* self) {
    if (!(fieldAt<u8>(self, 0x50u) != 0)) {
        auto* res = botw::abi::call<void*>(0x03519ef4u);
        if (res != 0) {
            fieldAt<u8>(res, 0x170u) = static_cast<u8>(0x1u);
            fieldAt<u8>(self, 0x50u) = static_cast<u8>(0x1u);
        }
    }
}

void helper_ChangeWeatherTagRoot_025380d4(void* self) {
    if (!(fieldAt<u8>(self, 0x50u) == 0)) {
        auto* res = botw::abi::call<void*>(0x03519ef4u);
        if (res != 0) {
            fieldAt<u8>(res, 0x170u) = static_cast<u8>(0x0u);
            fieldAt<u8>(self, 0x50u) = static_cast<u8>(0x0u);
        }
    }
}

void helper_ChangeWeatherTagRoot_02539134(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

u32 helper_ChaseSound_025397b4(void* self) {
    return botw::abi::call<u32>(0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), 0x0u, 0xffffffffu);
}

void helper_CheckLineOfSightSelector_0253b674(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 == 0) {
        auto* res_3 = virtualCall<void*>(self, 0xcu, 25u);
        const u32 res_4 = virtualCall<u32>(res_3, 0xcu, 3u);
        if (res_4 != 0) {
            botw::abi::call<void>(0x030ea2e0u, self);
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2ccu, self);
        return;
    }
}

void helper_ChemicalEnemyRoot_0253cbd0(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100d9550u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d9558u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_ChemicalWeaponRoot_0253e374(void* self, u32 param_b) {
    auto* res =
        botw::abi::call<void*>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res == 0)
        return;
    if (((param_b ^ 0x1u) & 0xffu) == 0) {
        fieldAt<u8>(res, 0x87u) = static_cast<u8>((fieldAt<u8>(res, 0x87u) & 0xfffffffdu));
        return;
    } else {
        fieldAt<u8>(res, 0x87u) = static_cast<u8>((fieldAt<u8>(res, 0x87u) | 0x2u));
        return;
    }
}

void helper_ChemicalWeaponRoot_0253e8d4(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x03199310u, res, param_b);
    }
}

void helper_ChemicalWeaponRoot_0253e9b0(void* self) {
    fieldAt<u8>(self, 0xa8u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x0253e8d4u, self, 0x1u);
    botw::abi::call<void>(0x0253e374u, self, 0x1u);
    botw::abi::call<void>(0x0253e918u, self);
    const u32 res =
        botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x031983c8u, res, 0x1u);
    }
}

void helper_ChemicalWeaponRoot_0253ea1c(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x03195b04u, res);
    }
}

void helper_ChemicalWeaponRoot_0253ea50(void* self) {
    fieldAt<u8>(self, 0xa8u) = static_cast<u8>(0x0u);
    auto* res =
        botw::abi::call<void*>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x031983c8u, res, 0x0u);
        botw::abi::call<void>(0x0253e8d4u, self, 0x0u);
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)) ==
          0)) {
        auto* res_2 = botw::abi::call<void*>(
            0x032a0f48u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)),
            0x0u);
        if (res_2 != 0) {
            fieldAt<be<u32>>(res_2, 0x18u) =
                (static_cast<u32>(fieldAt<be<u32>>(res_2, 0x18u)) | 0x200u);
            if (res != 0) {
                if (!((static_cast<u32>(
                           fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(res, 0x14u)), 0x19cu)) &
                       0x1u) == 0)) {
                    if (!((((fieldAt<u8>(res, 0x86u) >> 0x0u) & 0x1u) ^ 0x1u) == 0)) {
                        botw::abi::call<void>(0x0253ea1cu, self);
                    }
                }
            }
        }
    }
}

f32 helper_ChildDeviceReflectArrow_0253fce8(void* self) {
    if (fieldAt<u8>(self, 0xceu) == 0) {
        return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x0u));
    } else {
        return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    }
}

f32 helper_ChildDeviceReflectArrow_0253fd0c(void* self) {
    if (fieldAt<u8>(self, 0xceu) == 0) {
        return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc4u)), 0x0u));
    } else {
        return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    }
}

void helper_ChildHaveSelect_0254096c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100da2a0u>("\xe5\xad\x90\xe6\x89\x80\xe6\x8c\x81"), param_b);
}

void helper_ChildHaveSelect_0254097c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100da2acu>("\xe9\x9d\x9e\xe5\xad\x90\xe6\x89\x80\xe6\x8c\x81"), param_b);
}

void helper_ChmVolRateCheck_025422f0(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_ChmVolRateCheckBlankOk_02542f04(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_ChuchuNavMoveTarget_025447d4(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_ChuchuRoot_02545838(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100dafd8u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100dafe0u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_ChuchuTypeSelect_02546094(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_ChuchuTypeSelect_02546d70(void* self) {
    fieldAt<be<f32>>(self, 0x34u) = 1.0f;
    const u32 res = botw::abi::call<u32>(0x025460f0u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0254674cu, self);
        return;
    } else {
        if (res != 0x2u) {
            botw::abi::call<void>(0x02546c10u, self, 0x0u);
            return;
        } else {
            botw::abi::call<void>(0x025462ccu, self);
            return;
        }
    }
}

void helper_ChuchuTypeSelect_02547210(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100db5d8u>("Direction"));
        botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100db5d0u>("Radius"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100db5e4u>("RadiusMargin"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x28u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100db5c8u>("Speed"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x2cu),
                              key_0.ptr());
    }
}

void helper_CircleMoveInFluid_025484b0(void* self) {
    fieldAt<be<f32>>(self, 0x58u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(self, 0x5cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(self, 0x60u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
}

void helper_CircleMoveInFluid_025484d0(void* self, f32 fval_a, f32 fval_b, f32 fval_c) {
    fieldAt<be<f32>>(self, 0x64u) = (fval_a * fval_c);
    fieldAt<be<f32>>(self, 0x68u) = (fval_b * fval_c);
}

void helper_CircleMoveInFluid_025484e4(void* self, void* param_b) {
    fieldAt<be<u32>>(param_b, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x58u));
    fieldAt<be<u32>>(param_b, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu));
    fieldAt<be<u32>>(param_b, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x60u));
}

void helper_CircleMovePos_0254a42c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100dc098u>("\xe5\xb4\x96\xe3\x81\xa7\xe3\x81\x82\xe3\x82\x8b"), param_b);
}

void helper_CircleMovePos_0254a43c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100dc0a8u>("\xe5\xb4\x96\xe3\x81\xa7\xe3\x81\xaa\xe3\x81\x84"), param_b);
}

void helper_CircleMovePos_0254a44c(u32 self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x0254a300u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0254a43cu, self, param_b);
        return;
    } else {
        botw::abi::call<void>(0x0254a42cu, self, param_b);
        return;
    }
}

void helper_CliffDistanceSelectThreeAction_0254bfb4(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f5c4u, res);
    }
}

void helper_CliffDistanceSelectThreeAction_0254d1cc(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f5ccu, res);
    }
}

u32 helper_CloseSmallAttack_0254f11c(void* self, void* param_b) {
    if (fieldAt<u8>(param_b, 0x6cu) == 0) {
        fieldAt<u8>(self, 0x30u) = static_cast<u8>(0x1u);
        return 0x0u;
    } else {
        return (fieldAt<u8>(self, 0x30u) ^ 0x1u);
    }
}

void helper_CloseSmallAttack_0254f37c(void* self, void* param_b, void* param_c) {
    if (self != 0) {
        if (self != 0) {
            fieldAt<gptr<void>>(self, 0x4u) = param_b;
            fieldAt<be<u32>>(self, 0x0u) = 0x100dcd28u;
            fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
            fieldAt<be<u32>>(self, 0xcu) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
        } else {
            auto* res = botw::abi::call<void*>(0x0308e578u, 0x10u);
            if (res != 0) {
                fieldAt<gptr<void>>(res, 0x4u) = param_b;
                fieldAt<be<u32>>(res, 0x0u) = 0x100dcd28u;
                fieldAt<be<u32>>(res, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
                fieldAt<be<u32>>(res, 0xcu) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
            }
        }
        fieldAt<be<u32>>(self, 0x0u) = 0x100dcd40u;
    } else {
        auto* res_2 = botw::abi::call<void*>(0x0308e578u, 0x10u);
        if (res_2 != 0) {
            if (res_2 != 0) {
                fieldAt<gptr<void>>(res_2, 0x4u) = param_b;
                fieldAt<be<u32>>(res_2, 0x0u) = 0x100dcd28u;
                fieldAt<be<u32>>(res_2, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
                fieldAt<be<u32>>(res_2, 0xcu) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
            } else {
                auto* res_3 = botw::abi::call<void*>(0x0308e578u, 0x10u);
                if (res_3 != 0) {
                    fieldAt<gptr<void>>(res_3, 0x4u) = param_b;
                    fieldAt<be<u32>>(res_3, 0x0u) = 0x100dcd28u;
                    fieldAt<be<u32>>(res_3, 0x8u) =
                        static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
                    fieldAt<be<u32>>(res_3, 0xcu) =
                        static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
                }
            }
            fieldAt<be<u32>>(res_2, 0x0u) = 0x100dcd40u;
        }
    }
}

void helper_ColGroundHitSelect_0254fa04(void* self) {
    botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x030ea2ccu, self);
}

void helper_CommonPickedItem_02551534(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) != 0) {
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x100dd390u>("NoticeDo"));
        return;
    } else {
        auto* res = botw::abi::call<void*>(0x03799d7cu,
                                           static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        if (res == 0)
            return;
        if (static_cast<s32>(fieldAt<u8>(res, 0x88u)) != 2) {
            virtualCall<void>(self, 0xcu, 33u);
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0)
                return;
            aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 rodataStr<0x100dd390u>("NoticeDo"));
            return;
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 rodataStr<0x100dd390u>("NoticeDo"));
            return;
        }
    }
}

void helper_CommonPickedItem_02551c4c(void* self) {
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2du) = static_cast<u8>(0x0u);
}

void helper_CookPotRoot_02555cb4(void* self) {
    aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x100ddcfcu>("Cook"));
    aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x100ddd0cu>("KillTime"));
    botw::abi::call<void>(0x0339a080u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ddd04u>("\xe7\x9d\x80\xe7\x81\xab"),
                          0x0u);
}

void helper_CookPotRoot_02555f2c(void* self) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x100ddd30u>("Cook"));
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x100ddd40u>("KillTime"));
    botw::abi::call<void>(0x0339a0c4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ddd38u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_CookPotRoot_025560a8(void* self) {
    if (!(fieldAt<u8>(self, 0x1c5u) == 0)) {
        const u32 res =
            botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(res == fieldAt<u8>(self, 0x1c4u))) {
            botw::abi::call<void>(0x02555988u, self, res);
            fieldAt<u8>(self, 0x1c4u) = static_cast<u8>(res);
        }
    }
}

void helper_CookPotRoot_025571a8(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x0u) = 0xffffffffu;
        fieldAt<be<f32>>(self, 0x4u) = 0.0f;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x0u) = 0xffffffffu;
            fieldAt<be<f32>>(res, 0x4u) = 0.0f;
        }
    }
}

void helper_CountSelect_0255777c(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_CountSelect_02557e94(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100de088u>("\xe7\x94\x9f\xe6\x88\x90\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        u32 res_2;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x100de080u>("\xe7\x94\x9f\xe6\x88\x90"));
            res_2 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res_2 != 0) {
            auto* res_3 = virtualCall<void*>(self, 0xcu, 25u);
            const u32 res_4 = virtualCall<u32>(res_3, 0xcu, 4u);
            if (res_4 != 0) {
                botw::abi::call<void>(0x030ea2ccu, self);
            } else {
                const u32 res_5 = virtualCall<u32>(res_3, 0xcu, 3u);
                if (res_5 != 0) {
                    botw::abi::call<void>(0x030ea2ccu, self);
                }
            }
        }
        return;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) != 0) {
            const u32 res_6 =
                botw::abi::call<u32>(0x0378c788u, (reinterpret_cast<u8*>(self) + 0x30u));
            if (res_6 == 0) {
                const u32 res_7 =
                    botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x30u));
                if (res_7 == 0)
                    return;
                botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x30u));
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                auto* res_8 = virtualCall<void*>(self, 0xcu, 25u);
                const u32 res_9 = virtualCall<u32>(res_8, 0xcu, 5u);
                if (res_9 != 0) {
                    botw::abi::call<void>(0x02557de8u, self);
                    return;
                } else {
                    const u32 res_10 = virtualCall<u32>(res_8, 0xcu, 4u);
                    if (res_10 != 0) {
                        botw::abi::call<void>(0x02557de8u, self);
                        return;
                    } else {
                        const u32 res_11 = virtualCall<u32>(res_8, 0xcu, 3u);
                        if (res_11 == 0)
                            return;
                        botw::abi::call<void>(0x02557de8u, self);
                        return;
                    }
                }
            }
        } else {
            if (fieldAt<u8>(self, 0x34u) == 0)
                return;
            const u32 res_12 =
                botw::abi::call<u32>(0x0378c788u, (reinterpret_cast<u8*>(self) + 0x30u));
            if (res_12 == 0) {
                const u32 res_13 =
                    botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x30u));
                if (res_13 == 0)
                    return;
                botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x30u));
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                auto* res_14 = virtualCall<void*>(self, 0xcu, 25u);
                const u32 res_15 = virtualCall<u32>(res_14, 0xcu, 5u);
                if (res_15 != 0) {
                    botw::abi::call<void>(0x02557de8u, self);
                    return;
                } else {
                    const u32 res_16 = virtualCall<u32>(res_14, 0xcu, 4u);
                    if (res_16 != 0) {
                        botw::abi::call<void>(0x02557de8u, self);
                        return;
                    } else {
                        const u32 res_17 = virtualCall<u32>(res_14, 0xcu, 3u);
                        if (res_17 == 0)
                            return;
                        botw::abi::call<void>(0x02557de8u, self);
                        return;
                    }
                }
            }
        }
    }
}

void helper_CreateActorWithTarget_02559684(void* self, void* param_b) {
    fieldAt<be<u32>>(self, 0x0u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0x4cu)), 0x0u));
    fieldAt<be<u32>>(self, 0x4u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0x4cu)), 0x4u));
    fieldAt<be<u32>>(self, 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0x4cu)), 0x8u));
}

void helper_CreateActorWithTarget_02559774(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void* helper_CreateCarryActor_0255a088(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u) !=
        botw::global_at<u8, 0x10263a00u>()) {
        return (reinterpret_cast<u8*>(self) + 0x38u);
    } else {
        return (reinterpret_cast<u8*>(self) + 0x28u);
    }
}

void helper_CreateOnFaceSelect_0255a5e4(void* self) {
    botw::abi::call<void>(0x026dbd6cu, self);
    botw::abi::call<void>(0x02b3f464u, (reinterpret_cast<u8*>(self) + 0x74u));
}

void helper_CreateOnFaceSelect_0255a6ec(void* self) {
    botw::abi::call<void>(0x02b3f858u, (reinterpret_cast<u8*>(self) + 0x74u));
    botw::abi::call<void>(0x02b3f3b8u, (reinterpret_cast<u8*>(self) + 0x74u), 0x0u);
    fieldAt<u8>(self, 0x7du) = static_cast<u8>(0x1u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    botw::abi::call<void>(0x026dc1ecu, self);
}

void helper_DamageTypeSelect_0255b364(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100deca8u>("\xe9\x81\xbf\xe3\x81\x91\xe3\x82\x8b"), param_b);
}

void helper_DamageTypeSelect_0255b374(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100decb4u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          param_b);
}

f32 helper_DangerAvoidFlagSelect_0255bafc(void* self) {
    const f32 val = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) +
            val);
}

void helper_DeadOrOtherState_0255e908(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_DgnObj_DLC_CogWheel2_02560b30(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100dfce0u>("atk\xe6\x9c\x89\xe5\x8a\xb9"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x0339a080u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x100dfce0u>("atk\xe6\x9c\x89\xe5\x8a\xb9"), 0x0u);
    }
}

void helper_DgnObj_DLC_Faucet_02562240(void* self, f32 fval_a) {
    if (!(fval_a > 1.0f)) {
        if (fval_a > 0.0199999996f) {
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu))) == 3)) {
                fieldAt<be<u32>>(self, 0x3cu) = 0x2u;
            }
        } else {
            fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
        }
    } else {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu))) == 1)) {
            if (!(fieldAt<u8>(self, 0x58u) != 0)) {
                botw::abi::call<void>(0x0359baa8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x100e04d4u, 0x0u);
                fieldAt<u8>(self, 0x58u) = static_cast<u8>(0x1u);
            }
        }
        fieldAt<be<u32>>(self, 0x3cu) = 0x1u;
    }
}

void helper_DogNormal_02567440(void* self) {
    botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x100e16d0u,
                          0x2u, 0x0u);
}

void helper_DomesticNormal_025693ec(u32 self) {
    botw::abi::call<void>(0x027f0e6cu, self, 0x0u, 0x0u, 0x1u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e1b3cu>("\xe6\x9c\x80\xe5\xbe\x8c\xe3\x81\xae\xe6\x89\x8b\xe6\xae\xb5"),
        0x0u);
}

void helper_DomesticNormal_02569aac(u32 self) {
    botw::abi::call<void>(0x027f0e6cu, self, 0x0u, 0x0u, 0x1u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100e1b74u>("\xe3\x82\x88\xe3\x82\x8d\xe3\x81\x91"), 0x0u);
}

void helper_DoorRoot_0256b8ec(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u) != 0) {
        fieldAt<be<f32>>(self, 0x8cu) = -1.0f;
        fieldAt<be<f32>>(self, 0x84u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        fieldAt<be<f32>>(self, 0x88u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        botw::abi::call<void>(
            0x034c4060u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
            0x0u);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e20fcu>("Wait"), 0x0u);
    } else {
        botw::abi::call<void>(0x034c4118u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x100e20f4u>("Open"));
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e20fcu>("Wait"), 0x0u);
    }
}

void helper_DragonFireRoot_0256dea8() {
    botw::abi::call<void>(0x02e17664u, 0x0u, 0x0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10463c60u>()) == 0)) {
        botw::abi::call<void>(0x02b1cec4u,
                              static_cast<u32>(botw::global_at<be<u32>, 0x10463c60u>()), 0x0u);
    }
}

void helper_DragonIceWaitRunel_02574ebc(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

f32 helper_DragonReturn_025775f8(void* self) {
    const f32 target = fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u);
    const f32 current = fieldAt<be<f32>>(self, 0x50u);
    const f32 ratio = fieldAt<be<f32>>(self, 0x4cu);
    return std::fma(target - current, ratio, current);
}

void helper_DragonRoot_02579a1c(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xffffffdfu);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x434u) = static_cast<u8>(0x0u);
    fieldAt<be<u16>>(self, 0x158u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x158u)) | 0x8u));
}

void helper_DragonRoot_02579a48(void* self) {
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x434u) = static_cast<u8>(0x1u);
    fieldAt<be<u16>>(self, 0x158u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x158u)) & 0xfffffff7u));
}

void helper_DragonRoot_0257b528(void* self) {
    botw::abi::call<void>(0x02553f5cu, self);
    fieldAt<be<u32>>(self, 0x108u) = 0x1eu;
    fieldAt<be<u16>>(self, 0x158u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x158u)) | 0x14u));
}

f32 helper_DragonTurn_0257f2bc(void* self) {
    const f32 target = fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u);
    const f32 current = fieldAt<be<f32>>(self, 0x38u);
    const f32 ratio = fieldAt<be<f32>>(self, 0x34u);
    return std::fma(target - current, ratio, current);
}

void helper_DrawnSwordBowSelect_02581228(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e47b8u>("\xe6\x8a\x9c\xe5\x88\x80"),
                          param_b);
}

void helper_DrawnSwordBowSelect_025812ac(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e47c0u>("\xe6\x8a\x9c\xe5\xbc\x93"),
                          param_b);
}

void helper_DrawnSwordBowSelect_025812bc(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e47c8u>("\xe7\xb4\xa0\xe6\x89\x8b"),
                          param_b);
}

void helper_DrawnWeaponSelector_02581c08(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100e4988u>("\xe5\xbc\x93\xe8\xa3\x85\xe5\x82\x99"), param_b);
}

void helper_DrawnWeaponSelector_02581c18(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e4994u>("\xe5\x89\xa3\xe7\x9b\xbe\xe8\xa3\x85\xe5\x82\x99"), param_b);
}

void helper_DrawnWeaponSelector_02581c28(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100e49a4u>("\xe5\x89\xa3\xe8\xa3\x85\xe5\x82\x99"), param_b);
}

void helper_DrawnWeaponSelector_02581c38(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e49b0u>("\xe5\xa4\xa7\xe5\x89\xa3\xe8\xa3\x85\xe5\x82\x99"), param_b);
}

void helper_DrawnWeaponSelector_02581c48(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100e49c0u>("\xe6\xa7\x8d\xe8\xa3\x85\xe5\x82\x99"), param_b);
}

void helper_DrawnWeaponSelector_02581c58(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e49ccu>("\xe7\xb4\xa0\xe6\x89\x8b"),
                          param_b);
}

u32 helper_DuckRoot_02582488(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100e4b88u>("\xe6\xbb\x9d\xe6\x8e\xa5\xe8\xa7\xa6"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    return res == 0 ? botw::abi::call<u32>(0x027fc878u, self) : 0u;
}

u32 helper_DuckRoot_025824e4(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100e4b94u>("\xe6\xbb\x9d\xe6\x8e\xa5\xe8\xa7\xa6"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    return res == 0 ? botw::abi::call<u32>(0x027fc9d8u, self) : 0u;
}

void helper_DungeonRemainsFire_02585754(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0x30u);
    }
}

void helper_DungeonRotateTag_02586858(void* self) {
    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, (reinterpret_cast<u8*>(self) + 0x44u));
    fieldAt<be<u32>>(self, 0xa4u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<be<u32>>(self, 0xa8u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<f32>>(self, 0xb8u) = 0.0f;
    fieldAt<be<u32>>(self, 0xacu) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    virtualCall<void>(self, 0xcu, 35u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e5928u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_DungeonRotateTag_02586b74(u32 self) {
    botw::abi::call<void>(0x03c6fe90u, (self + 0x44u), (self + 0x74u), (self + 0x74u));
}

void helper_DungeonRotateTag4ElecApp_025878b8(void* self) {
    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    botw::abi::call<void>(0x025877f0u, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e5bacu>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_DungeonRotateTag4FireApp_02588244(void* self) {
    fieldAt<be<u32>>(self, 0x28u) = 0x2u;
    fieldAt<be<f32>>(self, 0x24u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
}

void helper_DungeonRotateTag4FireApp_0258825c(void* self) {
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
}

u32 helper_DungeonRotateTag4FireApp_02588720(void* self) {
    return (((static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) ^
              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u))) == 0u
                 ? 32u
                 : static_cast<u32>(
                       __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) ^
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)))))) >>
            0x5u);
}

void helper_DungeonRotateTag4WindApp_025893a8(void* self) {
    fieldAt<be<u32>>(self, 0x28u) = 0x1u;
    fieldAt<be<f32>>(self, 0x24u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
}

void helper_DungeonRotateTag4WindApp_025893c0(void* self) {
    fieldAt<be<u32>>(self, 0x28u) = 0x2u;
    fieldAt<be<f32>>(self, 0x24u) =
        (-static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
}

void helper_DungeonRotateTag4WindApp_025893dc(void* self) {
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
}

u32 helper_DungeonRotateTag4WindApp_02589950(void* self) {
    return (((static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) ^
              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u))) == 0u
                 ? 32u
                 : static_cast<u32>(
                       __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) ^
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)))))) >>
            0x5u);
}

void helper_DungeonRotateTagCont_02589ae8(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_DungeonRotateTagCont_02589b48(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 33u);
    if (res_2 == 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 4u);
        if (res_3 != 0) {
            virtualCall<void>(self, 0xcu, 43u);
        } else {
            const u32 res_4 = virtualCall<u32>(res, 0xcu, 3u);
            if (res_4 != 0) {
                virtualCall<void>(self, 0xcu, 43u);
            }
        }
        return;
    } else {
        const u32 res_5 = virtualCall<u32>(self, 0xcu, 34u);
        if (res_5 == 0) {
            const u32 res_6 = virtualCall<u32>(self, 0xcu, 35u);
            if (res_6 == 0) {
                const u32 res_7 = virtualCall<u32>(self, 0xcu, 36u);
                if (res_7 != 0) {
                    virtualCall<void>(self, 0xcu, 40u);
                }
                const u32 res_9 = virtualCall<u32>(self, 0xcu, 37u);
                if (res_9 != 0)
                    return;
                virtualCall<void>(self, 0xcu, 44u);
                return;
            } else {
                virtualCall<void>(self, 0xcu, 39u);
                const u32 res_11 = virtualCall<u32>(self, 0xcu, 37u);
                if (res_11 != 0)
                    return;
                virtualCall<void>(self, 0xcu, 44u);
                return;
            }
        } else {
            virtualCall<void>(self, 0xcu, 38u);
            const u32 res_13 = virtualCall<u32>(self, 0xcu, 37u);
            if (res_13 != 0)
                return;
            virtualCall<void>(self, 0xcu, 44u);
            return;
        }
    }
}

void helper_DungeonRotateTagCont_02589d00(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100e6374u>("TiltAngle"));
        botw::abi::call<void>(0x030ea03cu, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
}

u32 helper_DungeonRotateTagCont_0258a074(void* self) {
    return (((static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) ^
              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u))) == 0u
                 ? 32u
                 : static_cast<u32>(
                       __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) ^
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)))))) >>
            0x5u);
}

void helper_DungeonRotateTagWaterChemical_0258afac(void* self) {
    fieldAt<u8>(self, 0x30u) = static_cast<u8>(0xffffffffu);
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e6ae0u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

u32 helper_DynTargetStoneShootEnemyBattle_0258c20c(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_EnemyBaseArrowAttack_02591c0c(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0295aac0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(self, 0x80u) = res;
}

u32 helper_EnemyBaseArrowAttack_02593598(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        return 0x1u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x03396390u, res);
        if (res_2 == 0) {
            return 0x1u;
        } else {
            const u32 res_3 = botw::abi::call<u32>(
                0x02a26484u, (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u),
                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x78u);
            return res_3;
        }
    }
}

f32 helper_EnemyBaseArrowAttack_025951cc(void* self) {
    const f32 val = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
    return (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)) +
            val);
}

u32 helper_EnemyBaseArrowAttack_025953b4(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x02b67270u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return ((res ^ 0x1u) & 0xffu);
}

void helper_EnemyBattle_02597410(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0)
        return;
    botw::abi::call<void>(0x037b4dd0u);
}

u32 helper_EnemyBattle_02598168(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_EnemyBattle_025985c0(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_EnemyChaseShield_025992cc(void* self) {
    botw::abi::call<void>(0x030ea2e0u, self);
    botw::abi::call<void>(
        0x02599210u, self,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
}

u32 helper_EnemyChaseShield_0259bb78(void* self) {
    return botw::abi::call<u32>(
        0x0295545cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)),
        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)));
}

void helper_EnemyChemicalSelect_0259dad0(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100e9270u>("TargetActor"));
        botw::abi::call<void>(0x030ec8d0u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)),
                              key_0.ptr(), 0xffffffffu);
    }
}

f32 helper_EnemyCutRope_0259e728(void* self) {
    const f32 val = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) +
            val);
}

void helper_EnemyDefaultReaction_025a1ed0(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e9a1cu>("\xe7\xaa\x81\xe9\xa2\xa8"),
                          param_b);
}

void helper_EnemyDefaultReaction_025a1ee0(void* self, u32 param_b) {
    botw::abi::call<void>(0x0294bdd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e9a24u>("\xe3\x81\xb5\xe3\x81\xa3\xe3\x81\xa8\xe3\x81\xb3"), param_b);
}

void helper_EnemyDefaultReaction_025a1f30(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e9a34u>("\xe5\xb4\xa9\xe3\x82\x8c\xe8\x90\xbd\xe3\x81\xa1"), param_b);
}

void helper_EnemyDefaultReaction_025a1f40(void* self, u32 param_b) {
    botw::abi::call<void>(0x02b62e04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0294bdd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
          0xfcffffffu) |
         0x4000000u);
    botw::abi::call<void>(0x02b7b6fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e9a44u>("\xe6\xad\xbb\xe4\xba\xa1"),
                          param_b);
}

void helper_EnemyDefaultReaction_025a1fbc(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100e9a4cu>("\xe5\xa4\xa7\xe8\x90\xbd\xe4\xb8\x8b"), param_b);
}

void helper_EnemyDefaultReaction_025a1fcc(void* self) {
    fieldAt<u8>(self, 0x39u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x1u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x80000000u);
}

void helper_EnemyDefaultReaction_025a389c(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_EnemyEscape_025a43dc(void* self) {
    fieldAt<u8>(self, 0x44u) = static_cast<u8>((fieldAt<u8>(self, 0x44u) + 0x1u));
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100ea098u>("\xe3\x81\x93\xe3\x81\x91\xe3\x82\x8b"), 0x0u);
}

u32 helper_EnemyFeintBattle_025a9188(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_EnemyFindBadStatusFriend_025aa3b8(void* self) {
    return botw::abi::call<u32>(
        0x02b69a40u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)));
}

void helper_EnemyFortressWait_025ae7a4(void* self) {
    const u32 res = botw::abi::call<u32>(0x0378c788u, (reinterpret_cast<u8*>(self) + 0x2c0u));
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x2c0u));
        if (res_2 != 0) {
            botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x2c0u));
        }
        return;
    } else {
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x2c0u));
        return;
    }
}

void helper_EnemyFortressWait_025afc10(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x258u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24cu));
        if (!((reinterpret_cast<u8*>(self) + 0x23cu) == 0)) {
            fieldAt<be<u32>>(self, 0x244u) = 0x0u;
            fieldAt<be<u32>>(self, 0x248u) = 0x0u;
            fieldAt<be<u32>>(self, 0x240u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x23cu) = 0xffffffffu;
        }
        if (!((reinterpret_cast<u8*>(self) + 0x208u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x214u) == 0)) {
                fieldAt<be<u32>>(self, 0x21cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x220u) = 0x0u;
                fieldAt<be<u32>>(self, 0x218u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x214u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x208u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1f8u));
        if (!((reinterpret_cast<u8*>(self) + 0x1b4u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1d8u));
            if (!((reinterpret_cast<u8*>(self) + 0x1c0u) == 0)) {
                fieldAt<be<u32>>(self, 0x1c8u) = 0x0u;
                fieldAt<be<u32>>(self, 0x1ccu) = 0x0u;
                fieldAt<be<u32>>(self, 0x1c4u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x1c0u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1b4u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1a4u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x184u));
        if (!((reinterpret_cast<u8*>(self) + 0x13cu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x160u));
            if (!((reinterpret_cast<u8*>(self) + 0x148u) == 0)) {
                fieldAt<be<u32>>(self, 0x150u) = 0x0u;
                fieldAt<be<u32>>(self, 0x154u) = 0x0u;
                fieldAt<be<u32>>(self, 0x14cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x148u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x13cu));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x12cu));
        if (!((reinterpret_cast<u8*>(self) + 0xe8u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10cu));
            if (!((reinterpret_cast<u8*>(self) + 0xf4u) == 0)) {
                fieldAt<be<u32>>(self, 0xfcu) = 0x0u;
                fieldAt<be<u32>>(self, 0x100u) = 0x0u;
                fieldAt<be<u32>>(self, 0xf8u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xf4u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xe8u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xd8u));
        if (!((reinterpret_cast<u8*>(self) + 0x94u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xb8u));
            if (!((reinterpret_cast<u8*>(self) + 0xa0u) == 0)) {
                fieldAt<be<u32>>(self, 0xa8u) = 0x0u;
                fieldAt<be<u32>>(self, 0xacu) = 0x0u;
                fieldAt<be<u32>>(self, 0xa4u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xa0u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x94u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x60u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x84u));
            if (!((reinterpret_cast<u8*>(self) + 0x6cu) == 0)) {
                fieldAt<be<u32>>(self, 0x74u) = 0x0u;
                fieldAt<be<u32>>(self, 0x78u) = 0x0u;
                fieldAt<be<u32>>(self, 0x70u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x6cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x60u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x50u));
            if (!((reinterpret_cast<u8*>(self) + 0x38u) == 0)) {
                fieldAt<be<u32>>(self, 0x40u) = 0x0u;
                fieldAt<be<u32>>(self, 0x44u) = 0x0u;
                fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_EnemyFortressWait_025afff4(void* self) {
    fieldAt<u8>(self, 0x27cu) = static_cast<u8>(0x10u);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x0u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x258u));
    return 0x0u;
}

void helper_EnemyFortressWait_025b0674(void* self) {
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x0u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x025b05e4u, self);
    botw::abi::call<void>(
        0x037b8284u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
        rodataStr<0x100eb714u>("\xe5\x8f\x8d\xe5\xbf\x9c\xe5\xbe\x85\xe3\x81\xa1"), 0x0u);
}

void helper_EnemyFortressWait_025b1db8(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100eb87cu>("ReactDelayMin"));
        botw::abi::call<void>(0x030e9b44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                              (reinterpret_cast<u8*>(self) + 0x8u), key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100eb88cu>("ReactDelayMax"));
        botw::abi::call<void>(0x030e9b44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                              (reinterpret_cast<u8*>(self) + 0xcu), key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100eb89cu>("DanceReactRand"));
        botw::abi::call<void>(0x030e9b44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                              (reinterpret_cast<u8*>(self) + 0x10u), key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100eb850u>("TalkEndDelayMin"));
        botw::abi::call<void>(0x030e9b44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                              (reinterpret_cast<u8*>(self) + 0x14u), key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100eb860u>("TalkEndDelayMax"));
        botw::abi::call<void>(0x030e9b44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                              (reinterpret_cast<u8*>(self) + 0x18u), key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100eb8acu>("TalkChangeViewTargetTimerMin"));
        botw::abi::call<void>(0x030e9b44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                              (reinterpret_cast<u8*>(self) + 0x1cu), key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100eb8ccu>("TalkChangeViewTargetTimerMax"));
        botw::abi::call<void>(0x030e9b44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                              (reinterpret_cast<u8*>(self) + 0x20u), key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100eb870u>("FortressTag"));
        botw::abi::call<void>(0x030e9aa8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                              (reinterpret_cast<u8*>(self) + 0x24u), key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100eb8ecu>("IsNextActionReserved"));
        botw::abi::call<void>(0x030ea23cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)), self,
                              key_0.ptr());
    }
}

void helper_EnemyFortressWatchKeepingWait_025b325c(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_EnemyHide_025b3d94(u32 self) {
    botw::abi::call<void>(0x030ea2e0u, self);
    botw::abi::call<void>(0x025b3d84u, self);
}

void helper_EnemyHide_025b3f90(u32 self) {
    botw::abi::call<void>(0x030ea2ccu, self);
    botw::abi::call<void>(0x025b3d84u, self);
}

void helper_EnemyHide_025b40ac(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x188u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x188u)), 0x0u)) ==
              0)) {
            botw::abi::call<void>(
                0x034676b4u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x188u)), 0x0u)),
                (reinterpret_cast<u8*>(self) + 0x164u));
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x188u)), 0x4u) = 0x0u;
        }
    }
}

void helper_EnemyHide_025b4398(void* self) {
    const u32 res = botw::abi::call<u32>(0x025b3c64u, self);
    if (static_cast<s32>(res) != 2) {
        botw::abi::call<void>(0x025b3e30u, self);
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0) {
            botw::abi::call<void>(0x025b3e30u, self);
        } else {
            botw::abi::call<void>(0x025b3dc8u, self);
            u32 res_2;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x100ebb88u>("\xe8\xa6\x8b\xe3\x81\xbe\xe3\x82\x8f\xe3\x81\x99"));
                res_2 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (!((res_2 ^ 0x1u) == 0)) {
                botw::abi::call<void>(0x025b3e30u, self);
            }
        }
    }
}

void helper_EnemyHideShootingBattle_025b6978(void* self) {
    if (!(fieldAt<u8>(self, 0x9cu) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            botw::abi::call<void>(
                0x0370d910u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x98u)), 0x0u)),
                0x0u, 0x1u);
            botw::abi::call<void>(0x0370e02cu,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
            fieldAt<u8>(self, 0x9cu) = static_cast<u8>(0x0u);
        }
    }
}

void helper_EnemyLifeSelect_025b7ae8(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x40000000u);
    botw::abi::call<void>(0x034c0f1cu, static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ec518u>("\xe6\x89\x80\xe6\x8c\x81"),
                          0x0u);
}

void helper_EnemyLiftShootItem_025b94bc(void* self) {
    const u32 res = botw::abi::call<u32>(0x025b90c8u, self);
    const u32 res_2 = botw::abi::call<u32>(0x025b91a0u, self);
    if (res == 0) {
        botw::abi::call<void>(0x025b9414u, self);
        return;
    } else {
        if (res_2 == 0) {
            botw::abi::call<void>(0x025b936cu, self);
            return;
        } else {
            botw::abi::call<void>(0x025b9014u, self,
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
            return;
        }
    }
}

u32 helper_EnemyLiftShootItem_025ba6fc(void* self, u32 param_b) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        return 0x1u;
    } else {
        const u32 res = botw::abi::call<u32>(
            0x0313834cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
        if (res != 0) {
            const u32 res_2 = botw::abi::call<u32>(0x02b63ea0u, param_b,
                                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            return res_2;
        } else {
            return 0x1u;
        }
    }
}

void helper_EnemyLost_025bb5ac(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f5c4u, res);
    }
}

void helper_EnemyLost_025bb960(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f5ccu, res);
    }
}

u32 helper_EnemyMimicrySelect_025bdbf0(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_EnemyNoiseTarget_025bee94(void* self) {
    auto* res = botw::abi::call<void*>(0x0295aac0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(res, 0x8u) = 0x0u;
        fieldAt<be<u32>>(res, 0x4u) = 0xffffffffu;
    }
}

u32 helper_EnemyNoiseTarget_025c01c0(void* self) {
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) >= 0) {
        const u32 res =
            botw::abi::call<u32>(0x0294eeb4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        return res;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        return ((res_2 ^ 0x1u) & 0xffu);
    }
}

void helper_EnemyNoiseTarget_025c0210(void* self) {
    auto* res = botw::abi::call<void*>(0x0295aac0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) == 0)) {
            botw::abi::call<void>(0x03467784u, static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)),
                                  0.200000003f);
        }
        botw::abi::call<void>(0x02b3defcu);
    }
}

void helper_EnemyNoiseTarget_025c2d60(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100ed6c0u>("\xe3\x83\x97\xe3\x83\xac\xe3\x82\xa4\xe3\x83\xa4\xe3\x83\xbc"
                                   "\xe7\x99\xba\xe8\xa6\x8b"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        u32 res_2;
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100ed6b0u>(
                "\xe4\xb8\x8d\xe5\xaf\xa9\xe8\x80\x85\xe7\x99\xba\xe8\xa6\x8b"));
            res_2 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res_2 != 0) {
            botw::abi::call<void>(0x025c28d8u, self, 0x0u);
        }
    } else {
        botw::abi::call<void>(0x025c28d8u, self, 0x1u);
    }
}

void helper_EnemyNoiseTarget_025c2df8(void* self) {
    fieldAt<be<u32>>(self, 0x28cu) =
        (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffffbu);
    fieldAt<be<f32>>(self, 0x294u) = 0.0f;
}

void helper_EnemyNoiseTarget_025c314c(void* self) {
    botw::abi::call<void>(0x025c2e14u, self);
    botw::abi::call<void>(0x025c3030u, self);
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x2000000u) == 0) {
        fieldAt<be<u32>>(self, 0x28cu) =
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffffeu);
        return;
    } else {
        fieldAt<be<u32>>(self, 0x28cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) | 0x1u);
        return;
    }
}

void helper_EnemyNoiseTarget_025c4600(void* self, u32 param_b) {
    if (param_b == 0) {
        const u32 res =
            botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res != 0) {
            botw::abi::call<void>(0x0249901cu, res, 0x8u);
        }
    }
}

void helper_EnemyNoiseTarget_025c7a6c(void* self) {
    virtualCall<void>(self, 0xcu, 63u);
    virtualCall<void>(self, 0xcu, 36u);
}

f32 helper_EnemyNoiseTarget_025c84c4(void* self, u32 param_b) {
    if (param_b == 0) {
        return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x290u)), 0x0u));
    } else {
        const u32 res = botw::abi::call<u32>(0x0378da88u, param_b);
        if (res != 0) {
            const u32 res_2 = botw::abi::call<u32>(0x03396670u, param_b);
            if (res_2 == 0) {
                const u32 res_3 = botw::abi::call<u32>(0x03396390u, param_b);
                if (res_3 != 0) {
                    return (static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x290u)), 0x0u)) +
                            static_cast<f32>(fieldAt<be<f32>>(self, 0x294u)));
                } else {
                    const u32 res_4 = botw::abi::call<u32>(0x03397414u, param_b);
                    if (res_4 != 0) {
                        return (static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x290u)), 0x0u)) +
                                static_cast<f32>(fieldAt<be<f32>>(self, 0x294u)));
                    } else {
                        return static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x0u));
                    }
                }
            } else {
                return static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u));
            }
        } else {
            return static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x290u)), 0x0u));
        }
    }
}

void helper_EnemyNoiseTarget_025ca3dc(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0249901cu, res, 0x8u);
    }
    botw::abi::call<void>(0x0294e288u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

u32 helper_EnemyNoticeFearfulTarget_025ce31c(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x0294bf4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 = botw::abi::call<u32>(0x0378db34u, res);
    if (res_2 == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x0378dc60u, param_b, res);
        return 0x1u;
    }
}

void helper_EnemyNoticeTerror_025d2fbc(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_2 == 0) {
        if (res == 0) {
            botw::abi::call<void>(0x025d28ecu, self);
            return;
        } else {
            const u32 res_3 = botw::abi::call<u32>(
                0x02498f18u, res, (reinterpret_cast<u8*>(self) + 0x34u), 0x2u, 0x0u);
            if (res_3 == 0) {
                botw::abi::call<void>(0x02498cccu, res, (reinterpret_cast<u8*>(self) + 0x34u),
                                      0x2u);
                botw::abi::call<void>(0x025d28ecu, self);
                return;
            } else {
                virtualCall<void>(self, 0xcu, 34u);
                return;
            }
        }
    } else {
        const u32 res_4 =
            botw::abi::call<u32>(0x0378daccu, res_2, (reinterpret_cast<u8*>(self) + 0x34u));
        if (res_4 == 0) {
            if (res == 0) {
                botw::abi::call<void>(0x025d28ecu, self);
                return;
            } else {
                const u32 res_5 = botw::abi::call<u32>(
                    0x02498f18u, res, (reinterpret_cast<u8*>(self) + 0x34u), 0x2u, 0x0u);
                if (res_5 == 0) {
                    botw::abi::call<void>(0x02498cccu, res, (reinterpret_cast<u8*>(self) + 0x34u),
                                          0x2u);
                    botw::abi::call<void>(0x025d28ecu, self);
                    return;
                } else {
                    virtualCall<void>(self, 0xcu, 34u);
                    return;
                }
            }
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            return;
        }
    }
}

u32 helper_EnemyPursuingAttackCheck_025d63c0(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_EnemyRandomRepeatSideStep_025d75a0(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_EnemyRangeKeepMove_025db3f4(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_EnemyRoot_025e75b4(void* self) {
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x0u);
}

void helper_EnemyRoot_025e8858(void* self) {
    const u32 res = botw::abi::call<u32>(0x02b62ba8u);
    botw::abi::call<void>(0x0294e1d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res, 0x0u,
                          0x0u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f1638u>("\xe8\xbf\x91\xe6\x8e\xa5\xe6\xb9\xa7\xe5\x87\xba"), 0x0u);
}

void helper_EnemyRoot_025e88bc(void* self) {
    botw::abi::call<void>(
        0x02b7b4fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f1648u>("\xe6\xad\xbb\xe4\xba\xa1\xe7\x94\x9f\xe6\x88\x90"), 0x0u);
}

void helper_EnemyRoot_025e8d70(void* self) {
    fieldAt<u8>(self, 0x120u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f1690u>("\xe5\xa5\x88\xe8\x90\xbd"),
                          0x0u);
}

void helper_EnemyRoot_025e94a0(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100f13d4u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f13dcu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_EnemySearch_025ed488(u32 self) {
    const u32 res = botw::abi::call<u32>(0x025ed240u, self);
    const u32 res_2 = botw::abi::call<u32>(0x0378db34u, res);
    if (res_2 != 0) {
        botw::abi::call<void>(0x025e9c94u, self, res);
    }
}

void helper_EnemySearch_025ed4d8(u32 self, u32 param_b) {
    botw::abi::call<void>(0x025ed488u, self);
    botw::abi::call<void>(0x0277f22cu, self, param_b);
}

void helper_EnemySearch_025ed74c(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_EnemySearch_025ed990(void* self) {
    fieldAt<be<u32>>(self, 0x0u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xa4u)) +
         0xffffff60u);
}

void helper_EnemySearch_025edaa4(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<u8>(self, 0x0u) = static_cast<u8>(0x0u);
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<u8>(res, 0x0u) = static_cast<u8>(0x0u);
        }
    }
}

void helper_EnemySearchHorse_025ee6f0(void* self, u32 param_b) {
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f1c1cu>("\xe9\xa6\xac\xe6\x9c\xaa\xe7\x99\xba\xe8\xa6\x8b"), param_b);
}

void helper_EnemySearchHorse_025ef050(void* self) {
    const u32 res = botw::abi::call<u32>(0x025eee24u, self, (reinterpret_cast<u8*>(self) + 0x30u));
    if (res == 0) {
        botw::abi::call<void>(0x025ee6f0u, self, 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x025eefa8u, self);
        return;
    }
}

void helper_EnemySearchHorse_025eff18(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_EnemySearchShieldItemFindPlayer_025f0abc(void* self) {
    const u32 res = botw::abi::call<u32>(0x025f06d8u, self);
    const u32 res_2 = botw::abi::call<u32>(0x0378da88u, res);
    if (res_2 == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x144u), res);
        botw::abi::call<void>(0x025f0a14u, self);
        return 0x1u;
    }
}

void helper_EnemySearchShieldItemFindPlayer_025f12b0(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 34u);
    if (res == 0) {
        botw::abi::call<void>(0x02591cf0u, self);
        return;
    } else {
        virtualCall<void>(self, 0xcu, 39u);
        return;
    }
}

void helper_EnemySomeIgniteBattle_025f62ac(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_EnemySyncAttack_025f6c48(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x025f6af4u, self);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f2c68u>("\xe8\xa1\x8c\xe5\x8b\x95"),
                          param_b);
}

void helper_EnemySyncAttack_025f7144(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            botw::abi::call<void>(
                0x0370d910u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)),
                0x0u, 0x1u);
            botw::abi::call<void>(0x0370e02cu,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
        }
    }
}

void helper_EnemySyncAttack_025f7220(void* self) {
    auto* res = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x100f2c88u>("AtkEnemyBody"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x02c19d74u, res_2, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x0u);
    }
}

void helper_EnemySyncAttack_025f731c(void* self) {
    auto* res = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x100f2c98u>("AtkEnemyBody"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x02c1a140u, res_2, 0x0u);
    }
}

void helper_EnemySyncAttack_025f7418(void* self) {
    botw::abi::call<void>(0x025f6f44u, self, (reinterpret_cast<u8*>(self) + 0x38u));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f2cb8u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_EnemySyncAttack_025f778c(void* self) {
    auto* res = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x100f2cd0u>("AtkEnemyBody"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x02c19bfcu, res_2);
    }
}

void helper_EnemyTargetAction_025f7e38(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 34u);
    if (res == 0) {
        botw::abi::call<void>(0x025f7d90u, self);
        return;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 33u);
        if (res_2 == 0) {
            botw::abi::call<void>(0x025f7ce8u, self);
            return;
        } else {
            botw::abi::call<void>(0x025f7c28u, self);
            return;
        }
    }
}

void helper_EnemyTargetAction_025f8e8c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f311cu>(
            "\xe5\xaf\xbe\xe8\xb1\xa1\xe9\xab\x98\xe9\x80\x9f\xe3\x82\xae\xe3\x82\xa2"),
        param_b);
}

void helper_EnemyTargetAction_025f8e9c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f3130u>(
            "\xe5\xaf\xbe\xe8\xb1\xa1\xe4\xbd\x8e\xe9\x80\x9f\xe3\x82\xae\xe3\x82\xa2"),
        param_b);
}

void helper_EnemyTargetInSightSelect_025f9a7c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f3494u>("\xe8\xa6\x8b\xe3\x81\x88\xe3\x81\xa6\xe3\x82\x8b"), param_b);
}

void helper_EnemyTargetInSightSelect_025f9a8c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f34a4u>("\xe8\xa6\x8b\xe3\x81\x88\xe3\x81\xa6\xe3\x81\xaa\xe3\x81\x84"),
        param_b);
}

void helper_EnemyTargetInSightSelect_025fa690(void* self, u32 param_b, u32 param_c) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100f3698u>("CentralPos"));
        botw::abi::call<void>(0x030ec7dcu, param_c, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                              key_0.ptr(), 0xffffffffu);
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100f368cu>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, param_c, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                              key_0.ptr(), 0xffffffffu);
    }
}

u32 helper_EnemyTired_025fb6b8(void* self, u32 param_b, u32 param_c, f32 fval_a) {
    return botw::abi::call<u32>(0x02b64e60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                param_c, 0x0u, 0xffffffffu, fval_a + 2.0f);
}

void helper_EnemyVacuumWeaponTypeSelect_025fdb88(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    virtualCall<void>(res, 0xcu, 4u);
}

void helper_EnemyVacuumWeaponTypeSelect_025fdbc4(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    virtualCall<void>(res, 0xcu, 3u);
}

void helper_EnemyWarnNoticeSelect_02603aac(void* self) {
    fieldAt<u8>(self, 0x4eu) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100f49d4u>("\xe3\x82\xb5\xe3\x83\x9c\xe3\x82\x8a"), 0x0u);
}

void helper_EquipHaveSelector_02604ad8(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
        if (res_3 == 0) {
            u32 res_4;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x100f4e9cu>("\xe6\x89\x80\xe6\x8c\x81"));
                res_4 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if ((res_4 ^ 0x1u) != 0) {
                botw::abi::call<void>(0x037b8284u, self,
                                      rodataStr<0x100f4e9cu>("\xe6\x89\x80\xe6\x8c\x81"), 0x0u);
                return;
            } else {
                const u32 res_5 = virtualCall<u32>(res, 0xcu, 4u);
                if (res_5 == 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                }
            }
        } else {
            u32 res_6;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x100f4ea4u>("\xe9\x9d\x9e\xe6\x89\x80\xe6\x8c\x81"));
                res_6 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if ((res_6 ^ 0x1u) == 0) {
                const u32 res_7 = virtualCall<u32>(res, 0xcu, 4u);
                if (res_7 == 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                }
            } else {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x100f4ea4u>("\xe9\x9d\x9e\xe6\x89\x80\xe6\x8c\x81"), 0x0u);
                return;
            }
        }
    } else {
        const u32 res_8 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_8 == 0) {
            const u32 res_9 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_9 == 0)
                return;
            const u32 res_10 = virtualCall<u32>(self, 0xcu, 33u);
            if (res_10 == 0) {
                u32 res_11;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x100f4e9cu>("\xe6\x89\x80\xe6\x8c\x81"));
                    res_11 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if (!((res_11 ^ 0x1u) == 0)) {
                    botw::abi::call<void>(0x037b8284u, self,
                                          rodataStr<0x100f4e9cu>("\xe6\x89\x80\xe6\x8c\x81"), 0x0u);
                }
                return;
            } else {
                u32 res_12;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x100f4ea4u>("\xe9\x9d\x9e\xe6\x89\x80\xe6\x8c\x81"));
                    res_12 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if ((res_12 ^ 0x1u) == 0)
                    return;
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x100f4ea4u>("\xe9\x9d\x9e\xe6\x89\x80\xe6\x8c\x81"), 0x0u);
                return;
            }
        } else {
            const u32 res_13 = virtualCall<u32>(self, 0xcu, 33u);
            if (res_13 == 0) {
                u32 res_14;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x100f4e9cu>("\xe6\x89\x80\xe6\x8c\x81"));
                    res_14 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if ((res_14 ^ 0x1u) != 0) {
                    botw::abi::call<void>(0x037b8284u, self,
                                          rodataStr<0x100f4e9cu>("\xe6\x89\x80\xe6\x8c\x81"), 0x0u);
                    return;
                } else {
                    const u32 res_15 = virtualCall<u32>(res, 0xcu, 4u);
                    if (res_15 == 0) {
                        botw::abi::call<void>(0x030ea2e0u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    }
                }
            } else {
                u32 res_16;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x100f4ea4u>("\xe9\x9d\x9e\xe6\x89\x80\xe6\x8c\x81"));
                    res_16 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if ((res_16 ^ 0x1u) == 0) {
                    const u32 res_17 = virtualCall<u32>(res, 0xcu, 4u);
                    if (res_17 == 0) {
                        botw::abi::call<void>(0x030ea2e0u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(
                        0x037b8284u, self,
                        rodataStr<0x100f4ea4u>("\xe9\x9d\x9e\xe6\x89\x80\xe6\x8c\x81"), 0x0u);
                    return;
                }
            }
        }
    }
}

void helper_EquipHaveSelector_02604cc0(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100f4eb0u>("WeaponIdx"));
        botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
}

u32 helper_EquipHaveSelector_02604d00(void* self) {
    const u32 res = botw::abi::call<u32>(
        0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return (((~(res | res)) == 0u ? 32u : static_cast<u32>(__builtin_clz((~(res | res))))) >> 0x5u);
}

void helper_EquipShieldEnemySearchWeapon_026051fc(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100f50b0u>("\xe7\x9b\xbe\xe6\x8d\xa8\xe3\x81\xa6"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if ((res ^ 0x1u) == 0) {
        botw::abi::call<void>(0x025ebf28u, self);
        return;
    } else {
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x100f50b0u>("\xe7\x9b\xbe\xe6\x8d\xa8\xe3\x81\xa6"), 0x0u);
        return;
    }
}

void helper_EquipShieldEnemySearchWeapon_02605284(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100f50bcu>("\xe8\xa6\x8b\xe3\x81\xbe\xe3\x82\x8f\xe3\x81\x99"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if ((res ^ 0x1u) == 0) {
        botw::abi::call<void>(0x025ebf2cu, self);
        return;
    } else {
        fieldAt<u8>(self, 0x5c4u) = static_cast<u8>(0x1u);
        botw::abi::call<void>(0x0277e908u, self);
        return;
    }
}

BOTW_EXPORT(0x024bdc74, &helper_AddBasicLinkOn_024bdc74);
BOTW_EXPORT(0x024bdeec, &helper_AddCarriedBase_024bdeec);
BOTW_EXPORT(0x024bff98, &helper_AddCarriedBase_024bff98);
BOTW_EXPORT(0x024c2db4, &helper_AddSwarmMove_024c2db4);
BOTW_EXPORT(0x024c2e10, &helper_AddSwarmMove_024c2e10);
BOTW_EXPORT(0x024c3000, &helper_AddViewTargetPos_024c3000);
BOTW_EXPORT(0x024c303c, &helper_AddViewTargetPos_024c303c);
BOTW_EXPORT(0x024c4084, &helper_AirOctaBurnReaction_024c4084);
BOTW_EXPORT(0x024c65cc, &helper_AirOctaState_024c65cc);
BOTW_EXPORT(0x024c6b10, &helper_AirOctaState_024c6b10);
BOTW_EXPORT(0x024c8c24, &helper_AirOctaState_024c8c24);
BOTW_EXPORT(0x024c8c78, &helper_AirOctaState_024c8c78);
BOTW_EXPORT(0x024c9360, &helper_AirOctaState_024c9360);
BOTW_EXPORT(0x024c9e3c, &helper_AirOctaState_024c9e3c);
BOTW_EXPORT(0x024cdde8, &helper_AnimalAttackOtherTarget_024cdde8);
BOTW_EXPORT(0x024cf648, &helper_AnimalBattleAggressive_024cf648);
BOTW_EXPORT(0x024d14e4, &helper_AnimalEscapeAfterDamage_024d14e4);
BOTW_EXPORT(0x024d8720, &helper_AnimalRangeKeepMoveWithLOS_024d8720);
BOTW_EXPORT(0x024d90c4, &helper_AnimalRangeKeepMoveWithLOS_024d90c4);
BOTW_EXPORT(0x024d9468, &helper_AnimalRangeKeepMoveWithLOS_024d9468);
BOTW_EXPORT(0x024e2ed4, &helper_AppearFromTargetFrontGround_024e2ed4);
BOTW_EXPORT(0x024e4d44, &helper_AroundEnemyCheckSelect_024e4d44);
BOTW_EXPORT(0x024e6fc0, &helper_AssassinBattle_024e6fc0);
BOTW_EXPORT(0x024ea108, &helper_AssassinBattleRange_024ea108);
BOTW_EXPORT(0x024eac20, &helper_AssassinBossBattle_024eac20);
BOTW_EXPORT(0x024eeb2c, &helper_AssassinBossFirstBattle_024eeb2c);
BOTW_EXPORT(0x024eebcc, &helper_AssassinBossFirstBattle_024eebcc);
BOTW_EXPORT(0x024f13d0, &helper_AssassinBossFirstRoot_024f13d0);
BOTW_EXPORT(0x024f16a8, &helper_AssassinBossFirstRoot_024f16a8);
BOTW_EXPORT(0x024f46ac, &helper_AssassinBossRoot_024f46ac);
BOTW_EXPORT(0x024f5820, &helper_AssassinBossRoot_024f5820);
BOTW_EXPORT(0x024f58c0, &helper_AssassinBossRoot_024f58c0);
BOTW_EXPORT(0x024f68c4, &helper_AssassinBossRootBase_024f68c4);
BOTW_EXPORT(0x024f7124, &helper_AssassinBossRootBase_024f7124);
BOTW_EXPORT(0x024f7cb8, &helper_AssassinBossRootBase_024f7cb8);
BOTW_EXPORT(0x024f8130, &helper_AssassinCallSelect_024f8130);
BOTW_EXPORT(0x024f8ab0, &helper_AssassinFieldShooterBattle_024f8ab0);
BOTW_EXPORT(0x024fc2dc, &helper_AssassinMiddleAzitoRoot_024fc2dc);
BOTW_EXPORT(0x024fc364, &helper_AssassinMiddleAzitoRoot_024fc364);
BOTW_EXPORT(0x024fd968, &helper_AssassinMiddleAzitoRoot_024fd968);
BOTW_EXPORT(0x024fdce8, &helper_AssassinMiddleAzitoRoot_024fdce8);
BOTW_EXPORT(0x024fdf48, &helper_AssassinMiddleAzitoRootAccept_024fdf48);
BOTW_EXPORT(0x024fef00, &helper_AssassinMiddleAzitoRootAccept_024fef00);
BOTW_EXPORT(0x024fef80, &helper_AssassinMiddleAzitoRootAccept_024fef80);
BOTW_EXPORT(0x02500d60, &helper_AssassinMiddleRoot_02500d60);
BOTW_EXPORT(0x025013d4, &helper_AssassinMiddleRoot_025013d4);
BOTW_EXPORT(0x025015fc, &helper_AssassinRoot_025015fc);
BOTW_EXPORT(0x02501f10, &helper_AssassinRoot_02501f10);
BOTW_EXPORT(0x02503ce0, &helper_AssassinShooterJuniorAzitoRoot_02503ce0);
BOTW_EXPORT(0x02503d74, &helper_AssassinShooterJuniorAzitoRoot_02503d74);
BOTW_EXPORT(0x02505504, &helper_AttackGrave_02505504);
BOTW_EXPORT(0x02507d14, &helper_AwnSeal_02507d14);
BOTW_EXPORT(0x02509260, &helper_BackAttackEnemyBattle_02509260);
BOTW_EXPORT(0x0250ad18, &helper_BalloonPlantNormal_0250ad18);
BOTW_EXPORT(0x0250b0cc, &helper_BalloonPlantNormal_0250b0cc);
BOTW_EXPORT(0x0250ba74, &helper_BalloonPlantNormal_0250ba74);
BOTW_EXPORT(0x0250c8bc, &helper_BarrelBomb_0250c8bc);
BOTW_EXPORT(0x0250d5bc, &helper_BeamosCarried_0250d5bc);
BOTW_EXPORT(0x0250d62c, &helper_BeamosCarried_0250d62c);
BOTW_EXPORT(0x0250dac0, &helper_BeeBattle_0250dac0);
BOTW_EXPORT(0x0250e984, &helper_BeeSwarmNormal_0250e984);
BOTW_EXPORT(0x0250e9c8, &helper_BeeSwarmNormal_0250e9c8);
BOTW_EXPORT(0x0250eb7c, &helper_BeeSwarmNormal_0250eb7c);
BOTW_EXPORT(0x0250f23c, &helper_BeeSwarmReaction_0250f23c);
BOTW_EXPORT(0x0250f500, &helper_BeeSwarmReaction_0250f500);
BOTW_EXPORT(0x0251062c, &helper_BeeSwarmRoot_0251062c);
BOTW_EXPORT(0x02514fcc, &helper_BirdEscape_02514fcc);
BOTW_EXPORT(0x02514fe0, &helper_BirdEscape_02514fe0);
BOTW_EXPORT(0x0251529c, &helper_BirdEscape_0251529c);
BOTW_EXPORT(0x025152ec, &helper_BirdEscape_025152ec);
BOTW_EXPORT(0x02515c1c, &helper_BirdEscape_02515c1c);
BOTW_EXPORT(0x0251cc2c, &helper_BokoblinHoldArrow_0251cc2c);
BOTW_EXPORT(0x025212d8, &helper_BossBattleRoomRoot_025212d8);
BOTW_EXPORT(0x02521758, &helper_BossBattleRoomRoot_02521758);
BOTW_EXPORT(0x025235a8, &helper_BossBattleRoomRoot_025235a8);
BOTW_EXPORT(0x02524160, &helper_BowEquiped_02524160);
BOTW_EXPORT(0x0252b7d0, &helper_BowShoot_0252b7d0);
BOTW_EXPORT(0x0252e9cc, &helper_BreathAttackEnemyBattle_0252e9cc);
BOTW_EXPORT(0x0252f1f4, &helper_BreathAttackEnemyBattle_0252f1f4);
BOTW_EXPORT(0x025300a4, &helper_BreathEnemyRangeKeepMove_025300a4);
BOTW_EXPORT(0x0253084c, &helper_BreathEnemyRangeKeepMove_0253084c);
BOTW_EXPORT(0x02532fb4, &helper_CapturedActorReaction_02532fb4);
BOTW_EXPORT(0x0253302c, &helper_CapturedActorReaction_0253302c);
BOTW_EXPORT(0x0253388c, &helper_CapturedActorReactionChemical_0253388c);
BOTW_EXPORT(0x0253394c, &helper_CapturedActorReactionChemical_0253394c);
BOTW_EXPORT(0x0253395c, &helper_CapturedActorReactionChemical_0253395c);
BOTW_EXPORT(0x02535038, &helper_CapturedActorRoot_02535038);
BOTW_EXPORT(0x02535768, &helper_CapturedActorRoot_02535768);
BOTW_EXPORT(0x02537b98, &helper_CastleLynelBattle_02537b98);
BOTW_EXPORT(0x02538088, &helper_ChangeWeatherTagRoot_02538088);
BOTW_EXPORT(0x025380d4, &helper_ChangeWeatherTagRoot_025380d4);
BOTW_EXPORT(0x02539134, &helper_ChangeWeatherTagRoot_02539134);
BOTW_EXPORT(0x025397b4, &helper_ChaseSound_025397b4);
BOTW_EXPORT(0x0253b674, &helper_CheckLineOfSightSelector_0253b674);
BOTW_EXPORT(0x0253cbd0, &helper_ChemicalEnemyRoot_0253cbd0);
BOTW_EXPORT(0x0253e374, &helper_ChemicalWeaponRoot_0253e374);
BOTW_EXPORT(0x0253e8d4, &helper_ChemicalWeaponRoot_0253e8d4);
BOTW_EXPORT(0x0253e9b0, &helper_ChemicalWeaponRoot_0253e9b0);
BOTW_EXPORT(0x0253ea1c, &helper_ChemicalWeaponRoot_0253ea1c);
BOTW_EXPORT(0x0253ea50, &helper_ChemicalWeaponRoot_0253ea50);
BOTW_EXPORT(0x0253fce8, &helper_ChildDeviceReflectArrow_0253fce8);
BOTW_EXPORT(0x0253fd0c, &helper_ChildDeviceReflectArrow_0253fd0c);
BOTW_EXPORT(0x0254096c, &helper_ChildHaveSelect_0254096c);
BOTW_EXPORT(0x0254097c, &helper_ChildHaveSelect_0254097c);
BOTW_EXPORT(0x025422f0, &helper_ChmVolRateCheck_025422f0);
BOTW_EXPORT(0x02542f04, &helper_ChmVolRateCheckBlankOk_02542f04);
BOTW_EXPORT(0x025447d4, &helper_ChuchuNavMoveTarget_025447d4);
BOTW_EXPORT(0x02545838, &helper_ChuchuRoot_02545838);
BOTW_EXPORT(0x02546094, &helper_ChuchuTypeSelect_02546094);
BOTW_EXPORT(0x02546d70, &helper_ChuchuTypeSelect_02546d70);
BOTW_EXPORT(0x02547210, &helper_ChuchuTypeSelect_02547210);
BOTW_EXPORT(0x025484b0, &helper_CircleMoveInFluid_025484b0);
BOTW_EXPORT(0x025484d0, &helper_CircleMoveInFluid_025484d0);
BOTW_EXPORT(0x025484e4, &helper_CircleMoveInFluid_025484e4);
BOTW_EXPORT(0x0254a42c, &helper_CircleMovePos_0254a42c);
BOTW_EXPORT(0x0254a43c, &helper_CircleMovePos_0254a43c);
BOTW_EXPORT(0x0254a44c, &helper_CircleMovePos_0254a44c);
BOTW_EXPORT(0x0254bfb4, &helper_CliffDistanceSelectThreeAction_0254bfb4);
BOTW_EXPORT(0x0254d1cc, &helper_CliffDistanceSelectThreeAction_0254d1cc);
BOTW_EXPORT(0x0254f11c, &helper_CloseSmallAttack_0254f11c);
BOTW_EXPORT(0x0254f37c, &helper_CloseSmallAttack_0254f37c);
BOTW_EXPORT(0x0254fa04, &helper_ColGroundHitSelect_0254fa04);
BOTW_EXPORT(0x02551534, &helper_CommonPickedItem_02551534);
BOTW_EXPORT(0x02551c4c, &helper_CommonPickedItem_02551c4c);
BOTW_EXPORT(0x02555cb4, &helper_CookPotRoot_02555cb4);
BOTW_EXPORT(0x02555f2c, &helper_CookPotRoot_02555f2c);
BOTW_EXPORT(0x025560a8, &helper_CookPotRoot_025560a8);
BOTW_EXPORT(0x025571a8, &helper_CookPotRoot_025571a8);
BOTW_EXPORT(0x0255777c, &helper_CountSelect_0255777c);
BOTW_EXPORT(0x02557e94, &helper_CountSelect_02557e94);
BOTW_EXPORT(0x02559684, &helper_CreateActorWithTarget_02559684);
BOTW_EXPORT(0x02559774, &helper_CreateActorWithTarget_02559774);
BOTW_EXPORT(0x0255a088, &helper_CreateCarryActor_0255a088);
BOTW_EXPORT(0x0255a5e4, &helper_CreateOnFaceSelect_0255a5e4);
BOTW_EXPORT(0x0255a6ec, &helper_CreateOnFaceSelect_0255a6ec);
BOTW_EXPORT(0x0255b364, &helper_DamageTypeSelect_0255b364);
BOTW_EXPORT(0x0255b374, &helper_DamageTypeSelect_0255b374);
BOTW_EXPORT(0x0255bafc, &helper_DangerAvoidFlagSelect_0255bafc);
BOTW_EXPORT(0x0255e908, &helper_DeadOrOtherState_0255e908);
BOTW_EXPORT(0x02560b30, &helper_DgnObj_DLC_CogWheel2_02560b30);
BOTW_EXPORT(0x02562240, &helper_DgnObj_DLC_Faucet_02562240);
BOTW_EXPORT(0x02567440, &helper_DogNormal_02567440);
BOTW_EXPORT(0x025693ec, &helper_DomesticNormal_025693ec);
BOTW_EXPORT(0x02569aac, &helper_DomesticNormal_02569aac);
BOTW_EXPORT(0x0256b8ec, &helper_DoorRoot_0256b8ec);
BOTW_EXPORT(0x0256dea8, &helper_DragonFireRoot_0256dea8);
BOTW_EXPORT(0x02574ebc, &helper_DragonIceWaitRunel_02574ebc);
BOTW_EXPORT(0x025775f8, &helper_DragonReturn_025775f8);
BOTW_EXPORT(0x02579a1c, &helper_DragonRoot_02579a1c);
BOTW_EXPORT(0x02579a48, &helper_DragonRoot_02579a48);
BOTW_EXPORT(0x0257b528, &helper_DragonRoot_0257b528);
BOTW_EXPORT(0x0257f2bc, &helper_DragonTurn_0257f2bc);
BOTW_EXPORT(0x02581228, &helper_DrawnSwordBowSelect_02581228);
BOTW_EXPORT(0x025812ac, &helper_DrawnSwordBowSelect_025812ac);
BOTW_EXPORT(0x025812bc, &helper_DrawnSwordBowSelect_025812bc);
BOTW_EXPORT(0x02581c08, &helper_DrawnWeaponSelector_02581c08);
BOTW_EXPORT(0x02581c18, &helper_DrawnWeaponSelector_02581c18);
BOTW_EXPORT(0x02581c28, &helper_DrawnWeaponSelector_02581c28);
BOTW_EXPORT(0x02581c38, &helper_DrawnWeaponSelector_02581c38);
BOTW_EXPORT(0x02581c48, &helper_DrawnWeaponSelector_02581c48);
BOTW_EXPORT(0x02581c58, &helper_DrawnWeaponSelector_02581c58);
BOTW_EXPORT(0x02582488, &helper_DuckRoot_02582488);
BOTW_EXPORT(0x025824e4, &helper_DuckRoot_025824e4);
BOTW_EXPORT(0x02585754, &helper_DungeonRemainsFire_02585754);
BOTW_EXPORT(0x02586858, &helper_DungeonRotateTag_02586858);
BOTW_EXPORT(0x02586b74, &helper_DungeonRotateTag_02586b74);
BOTW_EXPORT(0x025878b8, &helper_DungeonRotateTag4ElecApp_025878b8);
BOTW_EXPORT(0x02588244, &helper_DungeonRotateTag4FireApp_02588244);
BOTW_EXPORT(0x0258825c, &helper_DungeonRotateTag4FireApp_0258825c);
BOTW_EXPORT(0x02588720, &helper_DungeonRotateTag4FireApp_02588720);
BOTW_EXPORT(0x025893a8, &helper_DungeonRotateTag4WindApp_025893a8);
BOTW_EXPORT(0x025893c0, &helper_DungeonRotateTag4WindApp_025893c0);
BOTW_EXPORT(0x025893dc, &helper_DungeonRotateTag4WindApp_025893dc);
BOTW_EXPORT(0x02589950, &helper_DungeonRotateTag4WindApp_02589950);
BOTW_EXPORT(0x02589ae8, &helper_DungeonRotateTagCont_02589ae8);
BOTW_EXPORT(0x02589b48, &helper_DungeonRotateTagCont_02589b48);
BOTW_EXPORT(0x02589d00, &helper_DungeonRotateTagCont_02589d00);
BOTW_EXPORT(0x0258a074, &helper_DungeonRotateTagCont_0258a074);
BOTW_EXPORT(0x0258afac, &helper_DungeonRotateTagWaterChemical_0258afac);
BOTW_EXPORT(0x0258c20c, &helper_DynTargetStoneShootEnemyBattle_0258c20c);
BOTW_EXPORT(0x02591c0c, &helper_EnemyBaseArrowAttack_02591c0c);
BOTW_EXPORT(0x02593598, &helper_EnemyBaseArrowAttack_02593598);
BOTW_EXPORT(0x025951cc, &helper_EnemyBaseArrowAttack_025951cc);
BOTW_EXPORT(0x025953b4, &helper_EnemyBaseArrowAttack_025953b4);
BOTW_EXPORT(0x02597410, &helper_EnemyBattle_02597410);
BOTW_EXPORT(0x02598168, &helper_EnemyBattle_02598168);
BOTW_EXPORT(0x025985c0, &helper_EnemyBattle_025985c0);
BOTW_EXPORT(0x025992cc, &helper_EnemyChaseShield_025992cc);
BOTW_EXPORT(0x0259bb78, &helper_EnemyChaseShield_0259bb78);
BOTW_EXPORT(0x0259dad0, &helper_EnemyChemicalSelect_0259dad0);
BOTW_EXPORT(0x0259e728, &helper_EnemyCutRope_0259e728);
BOTW_EXPORT(0x025a1ed0, &helper_EnemyDefaultReaction_025a1ed0);
BOTW_EXPORT(0x025a1ee0, &helper_EnemyDefaultReaction_025a1ee0);
BOTW_EXPORT(0x025a1f30, &helper_EnemyDefaultReaction_025a1f30);
BOTW_EXPORT(0x025a1f40, &helper_EnemyDefaultReaction_025a1f40);
BOTW_EXPORT(0x025a1fbc, &helper_EnemyDefaultReaction_025a1fbc);
BOTW_EXPORT(0x025a1fcc, &helper_EnemyDefaultReaction_025a1fcc);
BOTW_EXPORT(0x025a389c, &helper_EnemyDefaultReaction_025a389c);
BOTW_EXPORT(0x025a43dc, &helper_EnemyEscape_025a43dc);
BOTW_EXPORT(0x025a9188, &helper_EnemyFeintBattle_025a9188);
BOTW_EXPORT(0x025aa3b8, &helper_EnemyFindBadStatusFriend_025aa3b8);
BOTW_EXPORT(0x025ae7a4, &helper_EnemyFortressWait_025ae7a4);
BOTW_EXPORT(0x025afc10, &helper_EnemyFortressWait_025afc10);
BOTW_EXPORT(0x025afff4, &helper_EnemyFortressWait_025afff4);
BOTW_EXPORT(0x025b0674, &helper_EnemyFortressWait_025b0674);
BOTW_EXPORT(0x025b1db8, &helper_EnemyFortressWait_025b1db8);
BOTW_EXPORT(0x025b325c, &helper_EnemyFortressWatchKeepingWait_025b325c);
BOTW_EXPORT(0x025b3d94, &helper_EnemyHide_025b3d94);
BOTW_EXPORT(0x025b3f90, &helper_EnemyHide_025b3f90);
BOTW_EXPORT(0x025b40ac, &helper_EnemyHide_025b40ac);
BOTW_EXPORT(0x025b4398, &helper_EnemyHide_025b4398);
BOTW_EXPORT(0x025b6978, &helper_EnemyHideShootingBattle_025b6978);
BOTW_EXPORT(0x025b7ae8, &helper_EnemyLifeSelect_025b7ae8);
BOTW_EXPORT(0x025b94bc, &helper_EnemyLiftShootItem_025b94bc);
BOTW_EXPORT(0x025ba6fc, &helper_EnemyLiftShootItem_025ba6fc);
BOTW_EXPORT(0x025bb5ac, &helper_EnemyLost_025bb5ac);
BOTW_EXPORT(0x025bb960, &helper_EnemyLost_025bb960);
BOTW_EXPORT(0x025bdbf0, &helper_EnemyMimicrySelect_025bdbf0);
BOTW_EXPORT(0x025bee94, &helper_EnemyNoiseTarget_025bee94);
BOTW_EXPORT(0x025c01c0, &helper_EnemyNoiseTarget_025c01c0);
BOTW_EXPORT(0x025c0210, &helper_EnemyNoiseTarget_025c0210);
BOTW_EXPORT(0x025c2d60, &helper_EnemyNoiseTarget_025c2d60);
BOTW_EXPORT(0x025c2df8, &helper_EnemyNoiseTarget_025c2df8);
BOTW_EXPORT(0x025c314c, &helper_EnemyNoiseTarget_025c314c);
BOTW_EXPORT(0x025c4600, &helper_EnemyNoiseTarget_025c4600);
BOTW_EXPORT(0x025c7a6c, &helper_EnemyNoiseTarget_025c7a6c);
BOTW_EXPORT(0x025c84c4, &helper_EnemyNoiseTarget_025c84c4);
BOTW_EXPORT(0x025ca3dc, &helper_EnemyNoiseTarget_025ca3dc);
BOTW_EXPORT(0x025ce31c, &helper_EnemyNoticeFearfulTarget_025ce31c);
BOTW_EXPORT(0x025d2fbc, &helper_EnemyNoticeTerror_025d2fbc);
BOTW_EXPORT(0x025d63c0, &helper_EnemyPursuingAttackCheck_025d63c0);
BOTW_EXPORT(0x025d75a0, &helper_EnemyRandomRepeatSideStep_025d75a0);
BOTW_EXPORT(0x025db3f4, &helper_EnemyRangeKeepMove_025db3f4);
BOTW_EXPORT(0x025e75b4, &helper_EnemyRoot_025e75b4);
BOTW_EXPORT(0x025e8858, &helper_EnemyRoot_025e8858);
BOTW_EXPORT(0x025e88bc, &helper_EnemyRoot_025e88bc);
BOTW_EXPORT(0x025e8d70, &helper_EnemyRoot_025e8d70);
BOTW_EXPORT(0x025e94a0, &helper_EnemyRoot_025e94a0);
BOTW_EXPORT(0x025ed488, &helper_EnemySearch_025ed488);
BOTW_EXPORT(0x025ed4d8, &helper_EnemySearch_025ed4d8);
BOTW_EXPORT(0x025ed74c, &helper_EnemySearch_025ed74c);
BOTW_EXPORT(0x025ed990, &helper_EnemySearch_025ed990);
BOTW_EXPORT(0x025edaa4, &helper_EnemySearch_025edaa4);
BOTW_EXPORT(0x025ee6f0, &helper_EnemySearchHorse_025ee6f0);
BOTW_EXPORT(0x025ef050, &helper_EnemySearchHorse_025ef050);
BOTW_EXPORT(0x025eff18, &helper_EnemySearchHorse_025eff18);
BOTW_EXPORT(0x025f0abc, &helper_EnemySearchShieldItemFindPlayer_025f0abc);
BOTW_EXPORT(0x025f12b0, &helper_EnemySearchShieldItemFindPlayer_025f12b0);
BOTW_EXPORT(0x025f62ac, &helper_EnemySomeIgniteBattle_025f62ac);
BOTW_EXPORT(0x025f6c48, &helper_EnemySyncAttack_025f6c48);
BOTW_EXPORT(0x025f7144, &helper_EnemySyncAttack_025f7144);
BOTW_EXPORT(0x025f7220, &helper_EnemySyncAttack_025f7220);
BOTW_EXPORT(0x025f731c, &helper_EnemySyncAttack_025f731c);
BOTW_EXPORT(0x025f7418, &helper_EnemySyncAttack_025f7418);
BOTW_EXPORT(0x025f778c, &helper_EnemySyncAttack_025f778c);
BOTW_EXPORT(0x025f7e38, &helper_EnemyTargetAction_025f7e38);
BOTW_EXPORT(0x025f8e8c, &helper_EnemyTargetAction_025f8e8c);
BOTW_EXPORT(0x025f8e9c, &helper_EnemyTargetAction_025f8e9c);
BOTW_EXPORT(0x025f9a7c, &helper_EnemyTargetInSightSelect_025f9a7c);
BOTW_EXPORT(0x025f9a8c, &helper_EnemyTargetInSightSelect_025f9a8c);
BOTW_EXPORT(0x025fa690, &helper_EnemyTargetInSightSelect_025fa690);
BOTW_EXPORT(0x025fb6b8, &helper_EnemyTired_025fb6b8);
BOTW_EXPORT(0x025fdb88, &helper_EnemyVacuumWeaponTypeSelect_025fdb88);
BOTW_EXPORT(0x025fdbc4, &helper_EnemyVacuumWeaponTypeSelect_025fdbc4);
BOTW_EXPORT(0x02603aac, &helper_EnemyWarnNoticeSelect_02603aac);
BOTW_EXPORT(0x02604ad8, &helper_EquipHaveSelector_02604ad8);
BOTW_EXPORT(0x02604cc0, &helper_EquipHaveSelector_02604cc0);
BOTW_EXPORT(0x02604d00, &helper_EquipHaveSelector_02604d00);
BOTW_EXPORT(0x026051fc, &helper_EquipShieldEnemySearchWeapon_026051fc);
BOTW_EXPORT(0x02605284, &helper_EquipShieldEnemySearchWeapon_02605284);

} // namespace uking::ai
