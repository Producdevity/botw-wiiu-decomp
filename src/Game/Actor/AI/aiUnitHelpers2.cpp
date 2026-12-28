// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_EquipStand_0260681c(void* self) {
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2du) = static_cast<u8>(0x0u);
}

u32 helper_ExplodeCheck_0260a644(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    if (res == 0) {
        auto* res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            if (static_cast<s32>(fieldAt<u8>(res_2, 0x88u)) == 4) {
                return 0x1u;
            } else {
                if ((static_cast<u32>(fieldAt<be<u32>>(res_2, 0x80u)) & 0x10u) == 0) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res, 0x0u))) <= 0) {
            return 0x1u;
        } else {
            auto* res_3 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
            if (res_3 == 0) {
                return 0x0u;
            } else {
                if (static_cast<s32>(fieldAt<u8>(res_3, 0x88u)) == 4) {
                    return 0x1u;
                } else {
                    if ((static_cast<u32>(fieldAt<be<u32>>(res_3, 0x80u)) & 0x10u) == 0) {
                        return 0x0u;
                    } else {
                        return 0x1u;
                    }
                }
            }
        }
    }
}

void helper_FishRoot_0260d65c(void* self, void* param_b) {
    fieldAt<be<u16>>(self, 0x0u) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u16>>(self, 0x2u) = static_cast<u16>(0xffffffffu);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) =
        static_cast<u8>(botw::global_at<u8, 0x10263a00u>());
    botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(param_b) + 0x7cu),
                          (reinterpret_cast<u8*>(self) + 0x7cu));
    botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(param_b) + 0x4cu),
                          (reinterpret_cast<u8*>(self) + 0x4cu));
    fieldAt<be<f32>>(self, 0xacu) = 0.0f;
    fieldAt<be<f32>>(self, 0xb0u) = 0.0f;
    fieldAt<be<f32>>(self, 0xb4u) = 0.0f;
    fieldAt<be<f32>>(self, 0xc0u) = static_cast<f32>(fieldAt<be<f32>>(param_b, 0xc0u));
}

void helper_FishRoot_0260defc(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x100f6710u>("Body"), rodataStr<0x100f6810u>("FoodMover"));
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x03485c18u, res);
        if (res_2 != 0) {
            botw::abi::call<void>(0x03485f68u, res);
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x03486c10u, res);
            if (res_3 != 0) {
                botw::abi::call<void>(0x03485f68u, res);
            }
        }
    }
}

void helper_FishRoot_0260df68(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x12cu)) == 0)) {
        botw::abi::call<void>(0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(self, 0x12cu)));
    }
    fieldAt<be<u32>>(self, 0x12cu) = 0x0u;
}

void helper_FishRoot_0260dfa8(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)) == 0)) {
        botw::abi::call<void>(0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)));
    }
    fieldAt<be<u32>>(self, 0x130u) = 0x0u;
}

void helper_FishRoot_0260ed20(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100f68ccu>("\xe5\xbe\x85\xe6\xa9\x9f"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f68ccu>("\xe5\xbe\x85\xe6\xa9\x9f"),
                              0x0u);
    }
}

void helper_FishRoot_0260f068(void* self) {
    fieldAt<be<f32>>(self, 0xecu) = -1.0f;
    fieldAt<be<f32>>(self, 0xe4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xb4u)), 0x0u));
    fieldAt<be<f32>>(self, 0xe8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xb4u)), 0x0u));
}

void helper_FishRoot_0260f088(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100f6924u>("\xe5\x9c\xb0\xe4\xb8\x8a\xe5\xbe\x85\xe6\xa9\x9f"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 != 0) {
            botw::abi::call<void>(0x0344bafcu, res_2);
            botw::abi::call<void>(0x0344f68cu, res_2, 0x1u);
        }
        fieldAt<be<u32>>(self, 0x128u) = 0x0u;
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100f6924u>("\xe5\x9c\xb0\xe4\xb8\x8a\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
    }
}

void helper_FishRoot_0260f2e8(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100f6938u>("\xe3\x82\xb8\xe3\x83\xa3\xe3\x83\xb3\xe3\x83\x97"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100f6938u>("\xe3\x82\xb8\xe3\x83\xa3\xe3\x83\xb3\xe3\x83\x97"), 0x0u);
    }
}

void helper_FishRoot_026110f8(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344bafcu, res);
    }
    botw::abi::call<void>(0x02535768u, self);
}

u32 helper_FixableLiftable_02614dec(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
            0) {
            return 0x0u;
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x0u) == 0) {
                return 0x0u;
            } else {
                const u32 res = botw::abi::call<u32>(
                    0x0348609cu, static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
                if (res == 0) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}

void helper_FixableLiftable_02615158(void* self) {
    fieldAt<be<f32>>(self, 0x88u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u));
}

void helper_FlyingEnemyDistanceKeepMove_02618388(void* self, void* param_b) {
    auto* res = botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(param_b, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(param_b, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(param_b, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
    fieldAt<be<f32>>(param_b, 0x4u) =
        (static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u)) +
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u)));
}

void helper_FlyingEnemyFindPlayer_02618c04(u32 self) {
    const u32 res = botw::abi::call<u32>(0x02618bfcu, self);
    botw::abi::call<void>(0x02618920u, self, res);
}

void helper_FlyingEnemyFindPlayer_02618c3c(u32 self) {
    const u32 res = botw::abi::call<u32>(0x02618bfcu, self);
    botw::abi::call<void>(0x02618920u, self, res);
}

void helper_FlyingEnemySideKeepMove_0261976c(void* self) {
    if (!(static_cast<s32>(static_cast<u32>(
              fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))) == 1)) {
        if (!(static_cast<s32>(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))) == 2)) {
            botw::abi::call<void>(0x031251acu, (reinterpret_cast<u8*>(self) + 0x54u), -1.0f);
            if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x58u)) > 0.0f)) {
                fieldAt<be<f32>>(self, 0x58u) = 15.0f;
                botw::abi::call<void>(0x02619370u, self);
            }
        }
    }
    botw::abi::call<void>(0x02617c88u, self);
}

u32 helper_FlyMoveToTarget_0261ba4c(u32 self, u32 param_b, u32 param_c) {
    const u32 res =
        botw::abi::call<u32>(0x02b675a0u, param_b, param_c, 0x0u, 0x0u, 0x0u, 0x0u, 0.0f);
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_FlyMoveToTarget_0261be58(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res == 0) {
        return 0x0u;
    } else {
        if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(res, 0x258u)) & 0xffffu)) == 23) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}

void helper_ForbidDoubleNoticeSelect_0261d6a0(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100f86d0u>("ShootItem"));
            botw::abi::call<void>(0x030ec8d0u, param_b, 0x1057f3c4u, key_0.ptr(), 0xffffffffu);
        }
    } else {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100f86d0u>("ShootItem"));
            botw::abi::call<void>(0x030ec8d0u, param_b, res, key_0.ptr(), 0xffffffffu);
        }
    }
}

u32 helper_ForbidDoubleNoticeSelect_0261da28(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_ForestGiantChanceWait_0261e54c(void* self) {
    return (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) *
             static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
}

void helper_ForestGiantClosestAttackSelect_0261f864(void* self, u32 param_b) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu))) >= 0) {
        fieldAt<be<u32>>(self, 0x2cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0x1u);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x100f8c4cu>("\xe3\x83\x92\xe3\x83\x83\xe3\x83\x97\xe3\x83"
                                                     "\x89\xe3\x83\xad\xe3\x83\x83\xe3\x83\x97"),
                              param_b);
        return;
    } else {
        fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x100f8c4cu>("\xe3\x83\x92\xe3\x83\x83\xe3\x83\x97\xe3\x83"
                                                     "\x89\xe3\x83\xad\xe3\x83\x83\xe3\x83\x97"),
                              param_b);
        return;
    }
}

void helper_ForestGiantClosestAttackSelect_0261f89c(void* self, u32 param_b) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu))) <= 0) {
        fieldAt<be<u32>>(self, 0x2cu) =
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x100f8c64u>("\xe8\xb6\xb3\xe8\xb8\x8f\xe3\x81\xbf"),
                              param_b);
        return;
    } else {
        fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x100f8c64u>("\xe8\xb6\xb3\xe8\xb8\x8f\xe3\x81\xbf"),
                              param_b);
        return;
    }
}

void helper_ForestGiantNormal_026207c0(void* self) {
    fieldAt<be<u32>>(self, 0x28cu) =
        (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffff7u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f9064u>("\xe6\x9a\x97\xe9\x97\x87\xe7\x9b\xae\xe8\xa6\x9a\xe3\x82\x81"),
        0x0u);
}

void helper_ForestGiantNoticeSound_02621c18(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
        botw::abi::call<void>(0x029505e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
        return;
    } else {
        botw::abi::call<void>(0x02950718u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
        return;
    }
}

u32 helper_ForestGiantReaction_026221ec(void* self, void* param_b) {
    auto* res = botw::abi::call<void*>(0x02c19610u);
    virtualCall<void>(res, 0x4u, 2u);
    virtualCall<void>(param_b, 0x4u, 2u);
    return botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)));
}

u32 helper_ForestGiantReaction_026223c0(void* self, void* param_b) {
    auto* res = botw::abi::call<void*>(0x02c19614u);
    virtualCall<void>(res, 0x4u, 2u);
    virtualCall<void>(param_b, 0x4u, 2u);
    return botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)));
}

void helper_ForestGiantRoot_02625f34(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0)
        return;
    if (param_b == 0) {
        botw::abi::call<void>(0x02951750u, res);
        return;
    } else {
        botw::abi::call<void>(0x029514b4u, res, 0x0u, 0x0u, 0x1u, 0x0u, 0x0u, 0x1u);
        return;
    }
}

void helper_ForestGiantRoot_02626508(void* self) {
    const u32 res = botw::abi::call<u32>(
        0x029534d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x13u, 0x0u, 0x0u, 0x0u);
    if (res == 0) {
        if (((fieldAt<u8>(self, 0x329u) >> 0x2u) & 0x1u) == 0) {
            fieldAt<u8>(self, 0x329u) =
                static_cast<u8>(((fieldAt<u8>(self, 0x329u) | 0x4u) & 0xfcu));
            botw::abi::call<void>(0x02626068u, self, 0x104d7584u, 0x104d7594u, 0x104d758cu,
                                  0x10549fecu);
            botw::abi::call<void>(0x02625f34u, self, 0x1u);
            return;
        } else {
            if ((((fieldAt<u8>(self, 0x329u) >> 0x1u) & 0x1u) |
                 ((fieldAt<u8>(self, 0x329u) >> 0x0u) & 0x1u)) == 0)
                return;
            fieldAt<u8>(self, 0x329u) =
                static_cast<u8>(((fieldAt<u8>(self, 0x329u) | 0x4u) & 0xfcu));
            botw::abi::call<void>(0x02626068u, self, 0x104d7584u, 0x104d7594u, 0x104d758cu,
                                  0x10549fecu);
            return;
        }
    } else {
        if (((fieldAt<u8>(self, 0x329u) >> 0x2u) & 0x1u) == 0) {
            const u32 res_2 = botw::abi::call<u32>(0x02625fa8u, self);
            if (res_2 == 0) {
                if (((fieldAt<u8>(self, 0x329u) >> 0x0u) & 0x1u) != 0)
                    return;
                fieldAt<u8>(self, 0x329u) =
                    static_cast<u8>(((fieldAt<u8>(self, 0x329u) | 0x1u) & 0xfdu));
                botw::abi::call<void>(0x02626068u, self, 0x104d758cu, 0x104d7584u, 0x10549fecu,
                                      0x10549fecu);
                return;
            } else {
                if (((fieldAt<u8>(self, 0x329u) >> 0x1u) & 0x1u) != 0)
                    return;
                fieldAt<u8>(self, 0x329u) =
                    static_cast<u8>(((fieldAt<u8>(self, 0x329u) | 0x2u) & 0xfffffffeu));
                botw::abi::call<void>(0x02626068u, self, 0x104d7584u, 0x104d758cu, 0x10549fecu,
                                      0x10549fecu);
                return;
            }
        } else {
            botw::abi::call<void>(0x02625f34u, self, 0x0u);
            const u32 res_3 = botw::abi::call<u32>(0x02625fa8u, self);
            if (res_3 == 0) {
                fieldAt<u8>(self, 0x329u) =
                    static_cast<u8>(((fieldAt<u8>(self, 0x329u) | 0x1u) & 0xf9u));
                botw::abi::call<void>(0x02626068u, self, 0x104d7594u, 0x104d7584u, 0x104d758cu,
                                      0x10549fecu);
                return;
            } else {
                fieldAt<u8>(self, 0x329u) =
                    static_cast<u8>(((fieldAt<u8>(self, 0x329u) | 0x2u) & 0xfau));
                botw::abi::call<void>(0x02626068u, self, 0x104d7594u, 0x104d758cu, 0x104d7584u,
                                      0x10549fecu);
                return;
            }
        }
    }
}

void helper_ForestGiantRoot_026276f0(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x100f9d38u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f9d40u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

u32 helper_ForestGiantStoneShootBattle_02628178(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_FromPopPoolDamageSelect_0262b1c8(void* self) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x100fb104u>("Open"));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fb10cu>(
            "\xe3\x82\xaa\xe3\x83\xbc\xe3\x83\x97\xe3\x83\xb3\xe5\xbe\x85\xe6\xa9\x9f"),
        0x0u);
}

void helper_FromPopPoolDamageSelect_0262bd80(void* self) {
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

void helper_GanonApproachOnFloorRoot_0262eeb8(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_GanonBeastRoot_02638910(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100fcc18u>("GrudeRainObject"));
        botw::abi::call<void>(0x030e9aa8u, param_b, (reinterpret_cast<u8*>(self) + 0x34u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100fcc28u>("GrudeRainObject2"));
        botw::abi::call<void>(0x030e9aa8u, param_b, (reinterpret_cast<u8*>(self) + 0x3cu),
                              key_0.ptr());
    }
}

void helper_GanonBeastSufferChanger_0263a2d0(void* self) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fd0d4u>("\xe5\xbc\xb1\xe7\x82\xb9\xe9\x9c\xb2\xe5\x87\xba"), 0x0u);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) = static_cast<u8>(0x1u);
}

void helper_GanonDemoMoveSeqTwoAction_0263b9c8(void* self, void* param_b) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        const u32 res =
            botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res == 0) {
            auto* res_2 = botw::abi::call<void*>(0x02b62a40u);
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(fieldAt<be<f32>>(res_2, 0x0u));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(fieldAt<be<f32>>(res_2, 0x4u));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(fieldAt<be<f32>>(res_2, 0x8u));
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x0378da88u, res);
            if (res_3 == 0) {
                auto* res_4 = botw::abi::call<void*>(0x02b62a40u);
                fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(fieldAt<be<f32>>(res_4, 0x0u));
                fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(fieldAt<be<f32>>(res_4, 0x4u));
                fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(fieldAt<be<f32>>(res_4, 0x8u));
            } else {
                const u32 res_5 = botw::abi::call<u32>(0x03396390u, res);
                if (res_5 == 0) {
                    auto* res_6 = botw::abi::call<void*>(0x02b62a40u);
                    fieldAt<be<f32>>(param_b, 0x0u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_6, 0x0u));
                    fieldAt<be<f32>>(param_b, 0x4u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_6, 0x4u));
                    fieldAt<be<f32>>(param_b, 0x8u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_6, 0x8u));
                } else {
                    auto* res_7 = botw::abi::call<void*>(
                        0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    fieldAt<be<f32>>(param_b, 0x0u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_7, 0x0u));
                    fieldAt<be<f32>>(param_b, 0x4u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_7, 0x4u));
                    fieldAt<be<f32>>(param_b, 0x8u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_7, 0x8u));
                }
            }
        }
    }
}

void helper_GanonFlameBall_0263ed00(u32 self) {
    botw::abi::call<void>(0x0263e624u, self, 0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fdc00u>("\xe5\xbc\xb7\xe5\x88\xb6\xe6\xb6\x88\xe6\xbb\x85"), 0x0u);
}

void helper_GanonFlameBall_0263f35c(u32 self) {
    botw::abi::call<void>(0x0263e624u, self, 0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fdc50u>("\xe8\x87\xaa\xe7\x84\xb6\xe6\xb6\x88\xe6\xbb\x85"), 0x0u);
}

void helper_GanonFlameBall_0264163c(void* self, u32 param_b) {
    botw::abi::call<void>(0x02c199ecu, param_b, 0x0u);
    botw::abi::call<void>(0x02c19d74u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          0x0u);
}

void helper_GanonGrudgeNormal_02641c7c(void* self) {
    fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e00u>());
    fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e04u>());
    fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e08u>());
}

u32 helper_GanonGrudgeNormal_02641da4(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 54u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_GanonGrudgeNormal_026421b4(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x2000000u) == 0) {
        botw::abi::call<void>(0x025c7ab8u, self);
        return;
    } else {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fe014u>("\xe6\xb6\x88\xe5\xa4\xb1"),
                              0x0u);
        return;
    }
}

void helper_GanonGrudgeNormal_026421d8(void* self) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
            0xacu))) == 5) {
        botw::abi::call<void>(0x025c76e4u, self);
        return;
    } else {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fe01cu>("\xe5\x87\xba\xe7\x8f\xbe"),
                              0x0u);
        return;
    }
}

void helper_GanonGrudgeNormal_02642200(void* self, void* param_b) {
    fieldAt<be<u32>>(param_b, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x2a4u));
    fieldAt<be<u32>>(param_b, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x2a8u));
    fieldAt<be<u32>>(param_b, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x2acu));
}

void helper_GanonNormalRoot_02644718(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_GanonNormalRoot_026447b0(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_GanonReaction_02644fa0(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0x1u);
    return 0x0u;
}

void helper_GerudoQueenBattle_026505e4(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0420cd64u, self, 0x4u, 0x8u, 0x26505d0u, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_GerudoQueenBattle_02650a80(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x18u), 0x2u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_GetItemNormal_02651340(void* self) {
    aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x101004a8u>("NoticeDo"));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101004a0u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_GetItemNormal_026513d4(void* self) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x101004c0u>("NoticeDo"));
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101004b4u>("\xe3\x82\xb2\xe3\x83\x83\xe3\x83\x88"), 0x0u);
}

void helper_GiantEscapeFromDamageWater_02654338(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

u32 helper_GiantNavMoveTarget_02654be8(void* self) {
    const f32 result = botw::abi::call<f32>(0x02654b98u, self);
    return botw::abi::call<u32>(0x02b64e60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)), 0x0u, 0xffffffffu,
                                result);
}

u32 helper_GiantNavMoveTarget_02654c28(void* self) {
    return (
        ((~(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u)) |
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u)))) ==
                 0u
             ? 32u
             : static_cast<u32>(__builtin_clz(
                   (~(static_cast<u32>(
                          fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u)) |
                      static_cast<u32>(
                          fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u))))))) >>
        0x5u);
}

u32 helper_GiantNavMoveTarget_02654e14(void* self) {
    return (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u)) ^
              0x1u) == 0u
                 ? 32u
                 : static_cast<u32>(
                       __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u)) ^
                                      0x1u)))) >>
            0x5u);
}

u32 helper_GiantNavMoveTarget_02655324(void* self) {
    return (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u)) ^
              0x2u) == 0u
                 ? 32u
                 : static_cast<u32>(
                       __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u)) ^
                                      0x2u)))) >>
            0x5u);
}

u32 helper_GiantNavMoveTarget_0265533c(void* self) {
    return (
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u)) == 0u
             ? 32u
             : static_cast<u32>(__builtin_clz(static_cast<u32>(
                   fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u))))) >>
        0x5u);
}

void helper_GiantRoamSelect_02657aec(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x0u);
    }
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101015f8u>("\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8b"),
        0x0u);
}

u32 helper_GiantRoamSelect_02657e4c(u32 self, u32 param_b, u32 param_c) {
    const u32 res = botw::abi::call<u32>(0x03487148u, param_c);
    return (((res ^ 0x3u) == 0u ? 32u : static_cast<u32>(__builtin_clz((res ^ 0x3u)))) >> 0x5u);
}

void helper_GiantStoneShootAngrySelect_02658934(void* self) {
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10101924u>("\xe6\x80\x92\xe3\x82\x8a"),
                          0x0u);
}

void helper_GolemClimbedTimeSelect_0265aa28(void* self) {
    const u32 result =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x029505e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), result);
}

void helper_GolemNormal_0265b838(void* self) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
            0xacu))) == 5) {
        botw::abi::call<void>(0x025c76e4u, self);
        return;
    } else {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10102644u>("\xe5\x88\x9d\xe6\x9c\x9f\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
        return;
    }
}

void helper_GolemNormal_0265bb1c(u32 self) {
    botw::abi::call<void>(0x0265b5c0u, self);
    botw::abi::call<void>(0x025c7c54u, self);
}

void helper_GolemPartsSelect_0265e848(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x4000000u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10102f80u>("\xe6\xad\xbb\xe4\xba\xa1"),
                          0x0u);
}

u32 helper_GolemPartsSelect_0265e868(void* self) {
    return botw::abi::call<u32>(0x029534d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x13u,
                                0x0u, 0x0u, 0x0u);
}

u32 helper_GolemPartsSelect_0265e880(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (res == 0) {
        return 0x0u;
    } else {
        const u32 res_2 = virtualCall<u32>(res, 0x1cu, 6u);
        return (((res_2 ^ 0x4u) == 0u ? 32u : static_cast<u32>(__builtin_clz((res_2 ^ 0x4u)))) >>
                0x5u);
    }
}

void helper_GolemPartsSelect_0265ed34(void* self) {
    botw::abi::call<void>(0x02b3277cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 30.0f);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10102f8cu>("\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8b"),
        0x0u);
}

u32 helper_GolemPartsSelect_0266010c(void* self, u32 param_b, u32 param_c) {
    return (((param_c ^ static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4u)), 0xa8u))) == 0u
                 ? 32u
                 : static_cast<u32>(__builtin_clz(
                       (param_c ^ static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x4u)), 0xa8u)))))) >>
            0x5u);
}

void helper_GolemRoot_02660274(void* self, void* param_b, void* param_c, void* param_d,
                               void* param_e) {
    fieldAt<gptr<void>>(self, 0xcu) = param_d;
    fieldAt<gptr<void>>(self, 0x8u) = param_c;
    fieldAt<gptr<void>>(self, 0x10u) = param_e;
    fieldAt<gptr<void>>(self, 0x0u) = param_b;
}

void helper_GolemRootBase_02663e30(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10103608u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10103610u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

u32 helper_GolemRootBase_02663ea0(void* self) {
    const u32 res = botw::abi::call<u32>(0x025e8af0u, self);
    if (res != 0) {
        return 0x1u;
    } else {
        if ((static_cast<u16>(fieldAt<be<u16>>(self, 0x1c8u)) & 0x1u) != 0) {
            return 0x0u;
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x02b328b8u, (reinterpret_cast<u8*>(self) + 0x1bcu));
            if (res_2 == 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

void helper_GolemSleepTypeSelect_02667070(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_GoronCannon_02669b4c(void* self) {
    botw::abi::call<void>(0x02512d14u, self);
    fieldAt<u8>(self, 0x99u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x98u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10104768u>("\xe7\x99\xba\xe5\xb0\x84"),
                          0x0u);
}

void helper_GoronHeroDescendentRoot_0266ad88(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10104e00u>("Fire_Relic_YunboStopGo"));
        res = botw::abi::call<u32>(0x02e1cc84u, key_0.ptr(), 0x0u);
    }
    if (res == 0) {
        botw::abi::call<void>(0x0266ac84u, self);
        return;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02e1cc84u, (reinterpret_cast<u8*>(self) + 0x3cu), 0x0u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x0266ac84u, self);
            return;
        } else {
            botw::abi::call<void>(0x0266ab80u, self);
            return;
        }
    }
}

void helper_GoronHeroDescendentRoot_0266f6fc(void* self) {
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

void helper_GoronHeroDescendentRoot_0266f744(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_GroundAngleSelect_02670630(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101056a4u>("\xe6\x8e\xa5\xe5\x9c\xb0"),
                          param_b);
}

void helper_GroundAngleSelect_02670640(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101056acu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          param_b);
}

void helper_GroundHitSelect_02670cc8(u32 self) {
    botw::abi::call<void>(0x02670c0cu, self);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10105874u>("\xe9\x96\x8b\xe3\x81\x91\xe3\x81\xa6\xe5\xbe\x85\xe6\xa9\x9f"),
        0x0u);
}

void helper_GroundHitSelect_02670dc8(void* self) {
    if (!(fieldAt<u8>(self, 0x3cu) != 0)) {
        botw::abi::call<void>(0x02670d08u, self);
    }
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10105884u>("\xe9\x96\x89\xe3\x81\x98\xe3\x81\xa6\xe5\xbe\x85\xe6\xa9\x9f"),
        0x0u);
}

void helper_GroundHitSelect_02670e90(u32 self) {
    botw::abi::call<void>(0x02670c0cu, self);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10105894u>("\xe7\x99\xba\xe8\xa6\x8b"),
                          0x0u);
}

void helper_GroundHitSelect_02670ed0(void* self) {
    if (!(fieldAt<u8>(self, 0x3cu) != 0)) {
        botw::abi::call<void>(0x02670d08u, self);
    }
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1010589cu>("\xe9\x96\x89\xe3\x81\x98\xe3\x82\x8b"), 0x0u);
}

void helper_GuardAndRevenge_02672348(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10105c78u>("\xe7\x9b\xbe\xe6\xa7\x8b\xe3\x81\x88"), param_b);
}

void helper_GuardAndRevenge_02672358(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10105c84u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          param_b);
}

void helper_GuardFrequencySelect_02672a44(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10105e20u>("\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89"), param_b);
}

void helper_GuardFrequencySelect_02672a54(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10105e2cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          param_b);
}

void helper_GuardianBeam_02675b90(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
        botw::abi::call<void>(0x03485f68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0)) {
        botw::abi::call<void>(0x03485f68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
    }
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10106754u>("\xe7\x88\x86\xe7\x99\xba\xe5\xbe\x8c"), 0x0u);
}

void helper_GuardianBeamAttack_026776f4(u32 self) {
    const u32 res = botw::abi::call<u32>(0x0267ad10u, self);
    if (res == 0) {
        botw::abi::call<void>(0x026775d8u, self);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x020415c8u, res);
        if (res_2 == 0) {
            botw::abi::call<void>(0x026775d8u, self);
            return;
        } else {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x10106a64u>("\xe7\x99\xba\xe5\xb0\x84"), 0x0u);
            return;
        }
    }
}

void helper_GuardianBeamAttack_02678b4c(void* self) {
    fieldAt<be<u16>>(self, 0x1eu) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u16>>(self, 0x1cu) = static_cast<u16>(0xffffffffu);
}

void helper_GuardianBeamAttack_02678c58(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x1cu), 0x2u);
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_GuardianMini2ndBattle_0267cae4(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_GuardianMini2ndBattleAttack_0267d264(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
        botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x5u,
                              (reinterpret_cast<u8*>(self) + 0x6cu));
        const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x03197e04u, res_2, 0x1u);
            botw::abi::call<void>(0x03197ee4u, res_2, 0x1u);
            botw::abi::call<void>(0x03197fb8u, res_2, 0x1u);
        }
    }
}

void helper_GuardianMini2ndBattleAttack_0267d704(u32 self) {
    botw::abi::call<void>(0x0267d5dcu, self);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10107fc8u>(
            "\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83\xe7\xb5\x82\xe4\xba\x86"),
        0x0u);
}

void helper_GuardianMini2ndBattleAttack_0267da64(void* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x54u));
}

void helper_GuardianMini2ndBattleAttack_0267da74(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              (reinterpret_cast<u8*>(self) + 0x6cu));
        const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x03197e04u, res_2, 0x0u);
            botw::abi::call<void>(0x03197ee4u, res_2, 0x0u);
            botw::abi::call<void>(0x03197fb8u, res_2, 0x0u);
        }
    }
}

void helper_GuardianMiniBattle_0267e3d4(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0)) {
                botw::abi::call<void>(0x0370e02cu,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
                botw::abi::call<void>(0x0370de48u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      0x1u);
            }
        }
    }
}

u32 helper_GuardianMiniBattle_026820cc(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_GuardianMiniBattleStateSelect_02682378(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10108850u>("\xe7\xac\xac\xe4\xb8\x80\xe6\xae\xb5\xe9\x9a\x8e"), param_b);
}

void helper_GuardianMiniBattleStateSelect_02682388(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10108860u>("\xe6\x9c\x80\xe7\xb5\x82\xe6\xae\xb5\xe9\x9a\x8e"), param_b);
}

void helper_GuardianMiniBattleStateSelect_02682398(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10108870u>("\xe7\xac\xac\xe4\xba\x8c\xe6\xae\xb5\xe9\x9a\x8e"), param_b);
}

u32 helper_GuardianMiniBeamAttack_02684764(void* self, void* param_b) {
    if (param_b == 0) {
        return 0x0u;
    } else {
        auto* res =
            botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x0u));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x4u));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x8u));
        return 0x1u;
    }
}

void helper_GuardianMiniBlownOff_02688f6c(void* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x40u));
}

void helper_GuardianMiniBlownOff_02689a84(void* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x40u));
}

void helper_GuardianMiniBlownOff_02689a94(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0)) {
            botw::abi::call<void>(0x0370e02cu,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
            botw::abi::call<void>(
                0x0370de48u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x1u);
        }
    }
}

void helper_GuardianMiniChangeWeapon_0268a274(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0)) {
                botw::abi::call<void>(0x0370d910u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)),
                                      0x0u, 0x1u);
                botw::abi::call<void>(0x0370d910u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u)),
                                      0x0u, 0x1u);
                botw::abi::call<void>(0x0370d910u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u)),
                                      0x0u, 0x1u);
                botw::abi::call<void>(0x0370e02cu,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
                botw::abi::call<void>(0x0370de48u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      0x1u);
            }
        }
    }
}

void helper_GuardianMiniChangeWeapon_0268a320(void* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x7cu));
}

void helper_GuardianMiniChangeWeapon_0268a36c(void* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x5u,
                          (reinterpret_cast<u8*>(self) + 0x94u));
}

void helper_GuardianMiniChangeWeapon_0268a600(u32 self) {
    botw::abi::call<void>(0x0268a4c4u, self);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10109af8u>(
            "\xe6\x88\xa6\xe9\x97\x98\xe4\xba\x88\xe5\x85\x86\xe7\x82\xb9\xe6\xbb\x85"),
        0x0u);
}

void helper_GuardianMiniChangeWeapon_0268ab78(void* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x7cu));
}

void helper_GuardianMiniChangeWeapon_0268ab88(void* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x94u));
}

void helper_GuardianMiniChangeWeapon_0268acf0(void* self) {
    fieldAt<u8>(self, 0x78u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x0268a274u, self);
    botw::abi::call<void>(0x0268a320u, self);
    botw::abi::call<void>(0x0268a36cu, self);
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    const u32 res =
        botw::abi::call<u32>(0x0294c4acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0318f55cu, res, static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)));
        botw::abi::call<void>(0x0318f588u, res, static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)));
    }
    botw::abi::call<void>(0x0259766cu, self);
}

u32 helper_GuardianMiniChangeWeapon_0268b3dc(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_GuardianMiniGuardSelect_0268cd14(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0)) {
                botw::abi::call<void>(0x0370d910u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)),
                                      0x0u, 0x1u);
                botw::abi::call<void>(0x0370d910u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)),
                                      0x0u, 0x1u);
                botw::abi::call<void>(0x0370d910u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)),
                                      0x0u, 0x1u);
                botw::abi::call<void>(0x0370e02cu,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
                botw::abi::call<void>(0x0370de48u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      0x1u);
            }
        }
    }
}

void helper_GuardianMiniGuardSelect_0268d7f8(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010a4b0u>("\xe7\x9b\xbe\xe3\x81\xaf\xe3\x81\x82\xe3\x82\x8b"), param_b);
}

void helper_GuardianMiniGuardSelect_0268d808(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010a4c0u>("\xe6\xad\xa6\xe5\x99\xa8\xe3\x81\x8c\xe3\x81\xaa\xe3\x81\x84"),
        param_b);
}

void helper_GuardianMiniGuardSelect_0268d818(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010a4d0u>("\xe6\xad\xa6\xe5\x99\xa8\xe3\x81\x8c\xe3\x81\x82\xe3\x82\x8b"),
        param_b);
}

void helper_GuardianMiniNoWeaponSelect_0268e5e0(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010a6a8u>("\xe3\x83\x8a\xe3\x83\x93\xe3\x83\xa1\xe3\x83\x83\xe3\x82\xb7\xe3"
                               "\x83\xa5\xe3\x81\xaa\xe3\x81\x97"),
        param_b);
}

void helper_GuardianMiniNoWeaponSelect_0268e8c4(void* self) {
    if ((static_cast<u16>(fieldAt<be<u16>>(self, 0x3cu)) & 0x1u) == 0) {
        if (!((static_cast<u16>(fieldAt<be<u16>>(self, 0x3cu)) & 0x2u) == 0)) {
            const u32 res = botw::abi::call<u32>(
                0x02c1b6c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
            if (res != 0) {
                fieldAt<be<u16>>(self, 0x3cu) = static_cast<u16>(
                    ((static_cast<u16>(fieldAt<be<u16>>(self, 0x3cu)) & 0xfffdu) | 0x4u));
                botw::abi::call<void>(0x0268e74cu, self);
            }
        }
        return;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02c1b6c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        if (res_2 != 0)
            return;
        fieldAt<be<u16>>(self, 0x3cu) =
            static_cast<u16>(((static_cast<u16>(fieldAt<be<u16>>(self, 0x3cu)) & 0xfffeu) | 0x2u));
        return;
    }
}

void helper_GuardianMiniReaction_0268fb0c(void* self, u32 param_b) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0)) {
                botw::abi::call<void>(0x0370e02cu,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
                botw::abi::call<void>(0x0370de48u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                      param_b);
            }
        }
    }
}

void helper_GuardianMiniReaction_0268fc60(u32 self) {
    botw::abi::call<void>(0x0268fb0cu, self, 0x1u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010ab5cu>("\xe6\xad\xa6\xe5\x99\xa8\xe5\x88\x87\xe6\x9b\xbf"), 0x0u);
}

void helper_GuardianMiniRecognizeTarget_02698290(void* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
    fieldAt<u8>(self, 0x1ccu) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x02693b34u, self);
    botw::abi::call<void>(0x02698260u, self, 0x1u);
    botw::abi::call<void>(0x02693d1cu, self);
    botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x1bcu));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010b8d0u>("\xe5\x9b\x9e\xe8\xbb\xa2\xe7\xb5\x82\xe4\xba\x86"), 0x0u);
}

void helper_GuardianMiniRecognizeTarget_0269872c(void* self) {
    botw::abi::call<void>(0x02694664u, self);
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
}

void helper_GuardianMiniRecognizeTarget_0269881c(void* self) {
    botw::abi::call<void>(0x02694664u, self);
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
}

void helper_GuardianMiniRecognizeTarget_02698854(void* self) {
    botw::abi::call<void>(0x02694664u, self);
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
}

void helper_GuardianMiniRoot_0269d4dc(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0269d440u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)) == 0)
        return;
    if ((static_cast<u16>(fieldAt<be<u16>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x26u)) &
         0x1u) != 0) {
        if (!((static_cast<u32>(fieldAt<be<u32>>(
                   rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                   0x14u)) &
               0x2000000u) == 0)) {
            fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                0x14u) =
                (static_cast<u32>(fieldAt<be<u32>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x14u)) &
                 0xfdffffffu);
        }
        return;
    } else {
        fieldAt<be<u16>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x26u) =
            static_cast<u16>(
                (static_cast<u16>(fieldAt<be<u16>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x26u)) |
                 0x1u));
        return;
    }
}

void helper_GuardianMiniRoot_0269e620(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
        fieldAt<be<u32>>(self, 0x8u) = 0x0u;
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x10u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0xcu) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
            fieldAt<be<u32>>(res, 0x8u) = 0x0u;
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
        }
    }
}

void helper_GuardianMiniRoot_0269e6e0(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1010bb88u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1010bb90u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_GuardianMiniTransformSelect_026a02c8(void* self) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x68u)), 0x0u) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0)) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                        0x394u)) == 0)) {
                    botw::abi::call<void>(0x0370e02cu,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
                    botw::abi::call<void>(0x0370de48u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                          0x1u);
                }
            }
        }
    }
}

void helper_GuardianRoot_026a1834(u32 self) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1010c9ccu>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
    botw::abi::call<void>(0x02674e00u, self, 0x0u);
    botw::abi::call<void>(0x02674e3cu, self, 0x0u);
}

void helper_GuardianRoot_026a19d4(void* self) {
    auto* res = botw::abi::call<void*>(0x02674b2cu, self);
    if (res != 0) {
        auto* res_2 = botw::abi::call<void*>(0x0204151cu, res);
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res_2, 0x3cu))) != 1)) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(res, 0xf4u)) == 0)) {
                botw::abi::call<void>(0x0348da08u, static_cast<u32>(fieldAt<be<u32>>(res, 0xf4u)),
                                      0x0u, 0x1u);
                botw::abi::call<void>(0x03487a04u, static_cast<u32>(fieldAt<be<u32>>(res, 0xf4u)),
                                      0x1u);
                botw::abi::call<void>(0x03487ae4u, static_cast<u32>(fieldAt<be<u32>>(res, 0xf4u)),
                                      0x1u);
            }
        }
    }
    fieldAt<be<u32>>(self, 0x28u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) & 0xfffffffeu);
    if (res != 0) {
        botw::abi::call<void>(0x0339a080u, res);
    }
    botw::abi::call<void>(0x02674e00u, self, 0xdu);
    botw::abi::call<void>(0x02674e3cu, self, 0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1010c9dcu>("\xe8\xb5\xb7\xe5\x8b\x95"),
                          0x0u);
}

void helper_GuardianRoot_026a1da8(u32 self) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1010ca34u>("\xe8\xa6\x8b\xe5\xa4\xb1\xe3\x81\x84"), 0x0u);
    botw::abi::call<void>(0x02674e00u, self, 0x6u);
    botw::abi::call<void>(0x02674e3cu, self, 0x0u);
}

void helper_GuardianRoot_026a2db0(void* self) {
    fieldAt<be<u16>>(self, 0x28u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x28u)) | 0x100u));
}

void helper_GuideBeamAttackEnemyBattle_026a5428(void* self) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) == 0)) {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1010d2b8u>("Target_End"));
            botw::abi::call<void>(0x02b12fe8u, (reinterpret_cast<u8*>(self) + 0x88u), key_0.ptr());
        }
    }
    botw::abi::call<void>(0x026a528cu, self);
}

void helper_GuideBeamAttackEnemyBattle_026a5538(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 34u);
    fieldAt<be<f32>>(self, 0x144u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x0u));
    fieldAt<be<f32>>(self, 0x148u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x4u));
    fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(fieldAt<be<f32>>(res, 0x8u));
    botw::abi::call<void>(0x0252ea14u, self);
}

void helper_HeightSelectTwoAction_026a80bc(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x20u) == 0) {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1010dd00u>("\xe9\x80\x80\xe5\xa0\xb4"),
                              0x0u);
        return;
    } else {
        botw::abi::call<void>(0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        return;
    }
}

void helper_HeightSelectTwoAction_026a8834(void* self) {
    fieldAt<u8>(self, 0x60u) = static_cast<u8>(0x0u);
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1010dd6cu>("\xe9\x80\x80\xe5\xa0\xb4"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (!((res ^ 0x1u) == 0)) {
        botw::abi::call<void>(0x026a80bcu, self);
    }
}

void helper_HiddenKorokRoot_026a90f8(void* self, u32 param_b) {
    const u32 res = aiCallWithName<u32>(
        0x03171cd8u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)),
        rodataStr<0x1010e1c0u>("Check"));
    if (res != 0) {
        botw::abi::call<void>(0x031707e4u, res, param_b);
    }
}

void helper_HiddenKorokRoot_026aa868(void* self) {
    botw::abi::call<void>(0x0383ec68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1au, 0x0u,
                          0x0u);
    botw::abi::call<void>(0x026a9158u, self);
}

void helper_HiddenOctarockFindPlayer_026ab604(void* self) {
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

void helper_HiddenOctarockFindPlayer_026abdb8(u32 self) {
    botw::abi::call<void>(0x026abcd0u, self, 0x0u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1010e534u>("\xe9\x9a\xa0\xe3\x82\x8c\xe3\x82\x8b"), 0x0u);
}

void helper_HiddenOctarockNormal_026acef4(void* self) {
    fieldAt<be<u32>>(self, 0x28cu) =
        (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffff7u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010e7acu>("\xe3\x83\xaa\xe3\x83\xad\xe3\x83\xbc\xe3\x83\x89"), 0x0u);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2b8u)), 0x0u) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
              0)) {
            botw::abi::call<void>(
                0x0317f7bcu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x0u);
        }
    }
}

void helper_HiddenOctarockNormal_026acf60(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344bafcu, res);
    }
}

void helper_HiddenOctarockNormal_026ada28(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2acu)), 0x0u) == 0)) {
            botw::abi::call<void>(0x0344bafcu, res);
        }
    }
}

void helper_HiddenOctarockNormal_026add04(void* self) {
    fieldAt<be<u32>>(self, 0x28cu) =
        (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffff7u);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2a8u)), 0x0u) == 0)) {
        botw::abi::call<void>(0x026adc44u, self);
    }
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1010e88cu>("\xe9\x9a\xa0\xe3\x82\x8c\xe3\x82\x8b"), 0x0u);
}

void helper_HiddenOctarockNormal_026add64(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2b4u)), 0x0u) == 0) {
        if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2a8u)), 0x0u) == 0)) {
            botw::abi::call<void>(0x026adc44u, self);
        }
        botw::abi::call<void>(0x025c76e4u, self);
        return;
    } else {
        const u32 res = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
        if (res != 0) {
            botw::abi::call<void>(0x026add04u, self);
            return;
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
            if (res_2 != 0) {
                botw::abi::call<void>(0x026add04u, self);
                return;
            } else {
                const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x4u);
                if (res_3 == 0) {
                    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2a8u)), 0x0u) == 0)) {
                        botw::abi::call<void>(0x026adc44u, self);
                    }
                    botw::abi::call<void>(0x025c76e4u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x026add04u, self);
                    return;
                }
            }
        }
    }
}

void helper_HiddenOctarockNormal_026adfdc(void* self, void* param_b) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1010e8b8u>("\xe6\x94\xbb\xe6\x92\x83\xe5\x8f\x8d\xe5\xbf\x9c"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        }
    }
}

void helper_HiddenOctarockNormal_026ae0f0(void* self) {
    botw::abi::call<void>(0x025c7b60u, self);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2b8u)), 0x0u) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
              0)) {
            botw::abi::call<void>(
                0x0317f7bcu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x0u);
        }
    }
}

void helper_HiddenOctarockSearchTarget_026ae81c(u32 self) {
    botw::abi::call<void>(0x026ae7fcu, self);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010ebb4u>("\xe5\x87\xba\xe7\x8f\xbe\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

u32 helper_HiddenOctarockSearchTarget_026aeda4(void* self) {
    return botw::abi::call<u32>(0x02953498u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x3bu,
                                0x0u, 0x0u, 0x0u);
}

void* helper_HomePosDistanceSelector_026b2708(void* self, void* param_b) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (self == nullptr)
            return nullptr;
    }
    fieldAt<gptr<void>>(self, 0x0u) = param_b;
    fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
    return self;
}

void helper_HomePosDistanceSelector_026b2758(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x0u) = static_cast<u8>((fieldAt<u8>(self, 0x0u) | param_b));
}

u32 helper_HorseNotRidden_026b7824(void* self) {
    return (((fieldAt<u8>(self, 0x84u) & 0x2u) == 0u
                 ? 32u
                 : static_cast<u32>(__builtin_clz((fieldAt<u8>(self, 0x84u) & 0x2u)))) >>
            0x5u);
}

u32 helper_HorseNotRidden_026b784c(void* self) {
    return (((fieldAt<u8>(self, 0x84u) & 0x2u) == 0u
                 ? 32u
                 : static_cast<u32>(__builtin_clz((fieldAt<u8>(self, 0x84u) & 0x2u)))) >>
            0x5u);
}

void* helper_HorseNotRidden_026bc77c(void* self, void* param_b) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (self == nullptr)
            return nullptr;
    }
    fieldAt<gptr<void>>(self, 0x0u) = param_b;
    fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
    return self;
}

void helper_HorsePrevRiddenStatusSelector_026bd0ac(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10110298u>(
            "\xe3\x83\x97\xe3\x83\xac\xe3\x82\xa4\xe3\x83\xa4\xe3\x83\xbc\xe9\xa8\x8e\xe4\xb9\x97"),
        param_b);
}

void helper_HorsePrevRiddenStatusSelector_026bd0bc(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101102b0u>("NPC\xe9\xa8\x8e\xe4\xb9\x97"),
                          param_b);
}

void helper_HorsePrevRiddenStatusSelector_026bd0cc(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101102bcu>("\xe6\x95\xb5\xe9\xa8\x8e\xe4\xb9\x97"), param_b);
}

void helper_HorsePrevRiddenStatusSelector_026bd0dc(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101102c8u>("\xe9\xa8\x8e\xe4\xb9\x97\xe7\x84\xa1\xe3\x81\x97"), param_b);
}

void* helper_HorseRiddenByNPC_026c04e8(void* self, void* param_b) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (self == nullptr)
            return nullptr;
    }
    fieldAt<gptr<void>>(self, 0x0u) = param_b;
    fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
    return self;
}

u32 helper_HorseRiddenByNPC_026c0564(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x0u)) ==
            0) {
            return 0x0u;
        } else {
            if ((((static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) ^
                   static_cast<u32>(fieldAt<be<u32>>(
                       rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x0u)),
                       0x0u))) == 0u
                      ? 32u
                      : static_cast<u32>(
                            __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) ^
                                           static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(
                                                   rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x0u)),
                                               0x0u)))))) >>
                 0x5u) == 0) {
                return 0x0u;
            } else {
                if ((((static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)) ^
                       static_cast<u32>(
                           fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x0u)),
                                            0x4u))) == 0u
                          ? 32u
                          : static_cast<u32>(__builtin_clz(
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)) ^
                                 static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x0u)),
                                     0x4u)))))) >>
                     0x5u) == 0) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}

void helper_HorseRideChargeAttack_026c0f34(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    virtualCall<void>(res, 0xcu, 4u);
}

void helper_HorseRideChaseBattleAttackMove_026c2648(void* self, void* param_b) {
    const u32 res =
        botw::abi::call<u32>(0x02b7a610u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        if (param_b != 0) {
            fieldAt<gptr<void>>(self, 0x64u) = param_b;
            botw::abi::call<void>(0x02b38a18u, (reinterpret_cast<u8*>(self) + 0x54u), res, 0x1u);
        } else {
            botw::abi::call<void>(0x02b38a18u, (reinterpret_cast<u8*>(self) + 0x68u), res, 0x1u);
        }
    }
}

u32 helper_HorseRideDamagedSelector_026c51f8(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_HorseRideShootingEnemyBattle_026c82d8(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e49cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_HorseRideShootingEnemyBattle_026c8b3c(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_IAIAttack_026cb06c(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0)) {
        botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
        fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
        botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
        fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0)) {
        botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
        fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    }
}

void helper_IAIAttack_026cb278(void* self) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011298cu>("\xe5\xae\x8c\xe5\x85\xa8\xe5\x81\x9c\xe6\xad\xa2"), 0x0u);
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x0u);
}

void helper_IAIAttack_026cb2b8(void* self) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011299cu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
}

void helper_IAIAttack_026cb868(void* self) {
    if (fieldAt<u8>(self, 0x20u) == 0) {
        botw::abi::call<void>(0x026cb70cu, self);
        return;
    } else {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101129b4u>("Waterfall"));
            botw::abi::call<void>(0x026cb5c0u, self, (reinterpret_cast<u8*>(self) + 0x30u),
                                  key_0.ptr());
        }
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101129b4u>("Waterfall"));
            botw::abi::call<void>(0x026cb5c0u, self, (reinterpret_cast<u8*>(self) + 0x38u),
                                  key_0.ptr());
        }
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101129acu>("Basin"));
            botw::abi::call<void>(0x026cb5c0u, self, (reinterpret_cast<u8*>(self) + 0x40u),
                                  key_0.ptr());
        }
        botw::abi::call<void>(0x026cb684u, self, (reinterpret_cast<u8*>(self) + 0x30u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
        botw::abi::call<void>(0x026cb684u, self, (reinterpret_cast<u8*>(self) + 0x38u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
        botw::abi::call<void>(0x026cb684u, self, (reinterpret_cast<u8*>(self) + 0x40u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
        return;
    }
}

void helper_IAIAttack_026cb960(void* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 106u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101129c0u>("\xe5\x81\x9c\xe6\xad\xa2\xe4\xb8\xad"), 0x0u);
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
}

u32 helper_IceEnemyFeintBattle_026cc390(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_IceMakerBlock_026ccbcc(void* self) {
    auto* res = botw::abi::call<void*>(0x02c19614u);
    virtualCall<void>(res, 0x4u, 2u);
    return botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)),
                                rodataStr<0x10112ea0u>("Water"));
}

u32 helper_IceMakerBlock_026ccfd4(void* self) {
    auto* res = botw::abi::call<void*>(0x02c19628u);
    virtualCall<void>(res, 0x4u, 2u);
    return botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)),
                                rodataStr<0x10112eccu>("NPCSensor"));
}

u32 helper_IceMakerBlock_026cd030(void* self) {
    auto* res = botw::abi::call<void*>(0x02c19628u);
    virtualCall<void>(res, 0x4u, 2u);
    return botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)),
                                rodataStr<0x10112ed8u>("PlayerSensor"));
}

u32 helper_InsectFairyRoot_026d2ca8(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10113a5cu>("\xe8\xa7\xa3\xe5\x87\x8d\xe5\xbe\x8c"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    return res == 0 ? botw::abi::call<u32>(0x026d4a20u, self) : 0u;
}

void helper_InsectFairyRoot_026d2db8(void* self) {
    virtualCall<void>(self, 0xcu, 44u);
    fieldAt<u8>(self, 0x9du) = static_cast<u8>(0x0u);
}

void helper_InTerritorySelector_026d56b0(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10114254u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          param_b);
}

void helper_InTerritorySelector_026d5734(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011425cu>(
            "\xe3\x83\xaa\xe3\x82\xa2\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7\xe3\x83\xb3"),
        param_b);
}

void helper_InvincibleNearTargetBase_026d6924(void* self) {
    botw::abi::call<void>(0x026d6690u, self);
    if ((static_cast<u16>(fieldAt<be<u16>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)), 0xd2u)) &
         0x2u) == 0) {
        const u32 res = virtualCall<u32>(self, 0xcu, 33u);
        if (res == 0) {
            botw::abi::call<void>(0x026d687cu, self);
            return;
        } else {
            botw::abi::call<void>(0x026d6798u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x026d66d4u, self);
        return;
    }
}

void helper_ItemConductor_026da3a8(void* self) {
    const u32 res = botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x30u));
    if (res != 0) {
        botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x30u));
    }
}

void helper_ItemConductor_026da844(void* self) {
    const u32 res = botw::abi::call<u32>(0x026da6b4u);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x026da704u);
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x026da754u);
            if (res_3 == 0) {
                const u32 res_4 = botw::abi::call<u32>(0x026da7a4u);
                if (res_4 == 0) {
                    const u32 res_5 = botw::abi::call<u32>(0x026da7f4u);
                    if (res_5 != 0) {
                        botw::abi::call<void>(
                            0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            0x10115218u, 0x2u, (reinterpret_cast<u8*>(self) + 0x30u));
                    }
                } else {
                    botw::abi::call<void>(0x0383e968u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                          0x101151ecu, 0x2u, (reinterpret_cast<u8*>(self) + 0x30u));
                }
            } else {
                botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x10115224u, 0x2u, (reinterpret_cast<u8*>(self) + 0x30u));
            }
        } else {
            botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x10115208u, 0x2u, (reinterpret_cast<u8*>(self) + 0x30u));
        }
    } else {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x101151f8u, 0x2u, (reinterpret_cast<u8*>(self) + 0x30u));
    }
}

void helper_ItemOnTree_026dbba8(void* self) {
    fieldAt<be<u32>>(self, 0x58u) = 0x0u;
    fieldAt<u8>(self, 0x64u) = static_cast<u8>(0x0u);
}

void helper_ItemOnTree_026dc18c(void* self) {
    botw::abi::call<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x44u));
    botw::abi::call<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x4cu));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101154d8u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_ItemOnTree_026dc1ec(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        botw::abi::call<void>(
            0x03489294u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            0x0u);
        if (!((static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3a4u) == 0)) {
            botw::abi::call<void>(0x0312a090u,
                                  (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3a4u));
        }
    }
    botw::abi::call<void>(0x02b69fb0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x44u));
    botw::abi::call<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x4cu));
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101154e0u>("\xe3\x82\x82\xe3\x81\x92\xe3\x82\x8b"), 0x0u);
}

void helper_KakarikoKokkoTimeline_026ddcdc(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) ==
          0)) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) !=
            botw::global_at<u8, 0x10263a00u>()) {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x0u) ==
                botw::global_at<u8, 0x10263a00u>()) {
                if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x0u) ==
                    botw::global_at<u8, 0x10263a00u>()) {
                    const u32 res = botw::abi::call<u32>(0x03277244u, self);
                    botw::abi::call<void>(0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x74u), res);
                    {
                        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10115b28u>(""));
                        botw::abi::call<void>(
                            0x030b0cb8u,
                            (static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                             0x60u),
                            key_0.ptr());
                    }
                } else {
                    const u32 res_2 = botw::abi::call<u32>(
                        0x02e1cc84u, (reinterpret_cast<u8*>(self) + 0x5cu), 0x0u);
                    if (res_2 != 0) {
                        const u32 res_3 = botw::abi::call<u32>(
                            0x02e1cc84u, (reinterpret_cast<u8*>(self) + 0x6cu), 0x0u);
                        if (res_3 == 0) {
                            const u32 res_4 = botw::abi::call<u32>(0x03277244u, self);
                            botw::abi::call<void>(0x030b0cb8u,
                                                  (reinterpret_cast<u8*>(self) + 0x74u), res_4);
                            {
                                botw::GuestLocal<sead::SafeString> key_0(
                                    rodataStr<0x10115b28u>(""));
                                botw::abi::call<void>(
                                    0x030b0cb8u,
                                    (static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                     0x60u),
                                    key_0.ptr());
                            }
                        } else {
                            botw::abi::call<void>(0x030b0cb8u,
                                                  (reinterpret_cast<u8*>(self) + 0x74u),
                                                  (reinterpret_cast<u8*>(self) + 0x54u));
                            botw::abi::call<void>(
                                0x030b0cb8u,
                                (static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                 0x60u),
                                (reinterpret_cast<u8*>(self) + 0x74u));
                        }
                    } else {
                        const u32 res_5 = botw::abi::call<u32>(0x03277244u, self);
                        botw::abi::call<void>(0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x74u),
                                              res_5);
                        {
                            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10115b28u>(""));
                            botw::abi::call<void>(
                                0x030b0cb8u,
                                (static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                 0x60u),
                                key_0.ptr());
                        }
                    }
                }
            } else {
                const u32 res_6 =
                    botw::abi::call<u32>(0x02e1cc84u, (reinterpret_cast<u8*>(self) + 0x64u), 0x0u);
                if (res_6 == 0) {
                    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x0u) ==
                        botw::global_at<u8, 0x10263a00u>()) {
                        const u32 res_7 = botw::abi::call<u32>(0x03277244u, self);
                        botw::abi::call<void>(0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x74u),
                                              res_7);
                        {
                            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10115b28u>(""));
                            botw::abi::call<void>(
                                0x030b0cb8u,
                                (static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                 0x60u),
                                key_0.ptr());
                        }
                    } else {
                        const u32 res_8 = botw::abi::call<u32>(
                            0x02e1cc84u, (reinterpret_cast<u8*>(self) + 0x5cu), 0x0u);
                        if (res_8 != 0) {
                            const u32 res_9 = botw::abi::call<u32>(
                                0x02e1cc84u, (reinterpret_cast<u8*>(self) + 0x6cu), 0x0u);
                            if (res_9 == 0) {
                                const u32 res_10 = botw::abi::call<u32>(0x03277244u, self);
                                botw::abi::call<void>(
                                    0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x74u), res_10);
                                {
                                    botw::GuestLocal<sead::SafeString> key_0(
                                        rodataStr<0x10115b28u>(""));
                                    botw::abi::call<void>(
                                        0x030b0cb8u,
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                         0x60u),
                                        key_0.ptr());
                                }
                            } else {
                                botw::abi::call<void>(0x030b0cb8u,
                                                      (reinterpret_cast<u8*>(self) + 0x74u),
                                                      (reinterpret_cast<u8*>(self) + 0x54u));
                                botw::abi::call<void>(
                                    0x030b0cb8u,
                                    (static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                     0x60u),
                                    (reinterpret_cast<u8*>(self) + 0x74u));
                            }
                        } else {
                            const u32 res_11 = botw::abi::call<u32>(0x03277244u, self);
                            botw::abi::call<void>(0x030b0cb8u,
                                                  (reinterpret_cast<u8*>(self) + 0x74u), res_11);
                            {
                                botw::GuestLocal<sead::SafeString> key_0(
                                    rodataStr<0x10115b28u>(""));
                                botw::abi::call<void>(
                                    0x030b0cb8u,
                                    (static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                     0x60u),
                                    key_0.ptr());
                            }
                        }
                    }
                } else {
                    const u32 res_12 = botw::abi::call<u32>(0x03277244u, self);
                    botw::abi::call<void>(0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x74u),
                                          res_12);
                    {
                        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10115b28u>(""));
                        botw::abi::call<void>(
                            0x030b0cb8u,
                            (static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                             0x60u),
                            key_0.ptr());
                    }
                }
            }
        } else {
            const u32 res_13 = botw::abi::call<u32>(0x03277244u, self);
            botw::abi::call<void>(0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x74u), res_13);
            {
                botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10115b28u>(""));
                botw::abi::call<void>(0x030b0cb8u,
                                      (static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                       0x60u),
                                      key_0.ptr());
            }
        }
    }
}

void helper_KeepBackSelect_026deb14(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10115d14u>("\xe8\xa7\x92\xe5\xba\xa6\xe5\xa4\x96"), param_b);
}

void helper_KeeseHangOnCeil_026df970(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x1u);
        botw::abi::call<void>(
            0x0317f7bcu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x0u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101160f4u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_KeeseHangOnCeil_026dfe78(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x1u);
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x0u);
    }
    if (!(fieldAt<u8>(self, 0x80u) == 0)) {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xa0u))) != 1)) {
            fieldAt<u8>(self, 0x80u) = static_cast<u8>(0x0u);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x64u));
            virtualCall<void>(reinterpret_cast<u8*>(self) + 0x64u, 0x20u, 2u);
        }
    }
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10116114u>("\xe9\x9f\xb3\xe6\xb0\x97\xe3\x81\xa5\xe3\x81\x8d"), 0x0u);
}

u32 helper_KeeseHangOnCeil_026dffdc(u32 self, u32 param_b, u32 param_c) {
    const u32 res = botw::abi::call<u32>(0x0294f5c4u, param_c);
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_KeeseHangOnCeil_026e0254(void* self, u32 param_b, void* param_c, void* param_d) {
    const u32 res =
        botw::abi::call<u32>(0x0294f588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        return 0x0u;
    } else {
        if (fieldAt<u8>(self, 0x80u) == 0) {
            return 0x0u;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0xa0u)) != 0) {
                return 0x0u;
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xa4u))) != 2) {
                    return 0x0u;
                } else {
                    if (static_cast<f32>(fieldAt<be<f32>>(self, 0xbcu)) > 0.0f) {
                        return 0x0u;
                    } else {
                        botw::abi::call<void>(0x0378dc60u, param_b,
                                              (reinterpret_cast<u8*>(self) + 0x88u));
                        fieldAt<be<f32>>(param_d, 0x0u) =
                            static_cast<f32>(fieldAt<be<f32>>(self, 0xa8u));
                        fieldAt<be<f32>>(param_d, 0x4u) =
                            static_cast<f32>(fieldAt<be<f32>>(self, 0xacu));
                        fieldAt<be<f32>>(param_d, 0x8u) =
                            static_cast<f32>(fieldAt<be<f32>>(self, 0xb0u));
                        fieldAt<be<u32>>(param_c, 0x0u) =
                            static_cast<u32>(fieldAt<be<u32>>(self, 0xa4u));
                        return 0x1u;
                    }
                }
            }
        }
    }
}

void helper_KeeseNormal_026e2334(u32 self, void* param_b, u32 param_c) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10116434u>("\xe9\x80\xa3\xe6\x90\xba"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    }
}

void helper_KokkoAngryTargetSelect_026e6c04(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101173c0u>("IsJump"));
        botw::abi::call<void>(0x030ec860u, param_b, fieldAt<u8>(self, 0xd8u), key_0.ptr(),
                              0xffffffffu);
    }
}

void helper_KokkoRoot_026e79f8(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1011796cu>("\xe6\x80\x92\xe3\x82\x8a"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x027fce20u, self);
    }
}

void helper_KokkoRoot_026e7a50(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10117974u>("\xe6\x80\x92\xe3\x82\x8a"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x027fd0b0u, self);
    }
}

void helper_KokkoRoot_026e7b34(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        u32 res_3;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x1011797cu>("\xe6\x80\x92\xe3\x82\x8a"));
            res_3 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res_3 == 0) {
            botw::abi::call<void>(0x027fd3b0u, self);
            return;
        } else {
            botw::abi::call<void>(0x026e7aa8u, self);
            fieldAt<be<u32>>(self, 0x158u) = 0x0u;
            aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 rodataStr<0x10117984u>("Grab"));
            botw::abi::call<void>(0x027fc0f0u, self);
            return;
        }
    } else {
        const u32 res_4 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_4 == 0) {
            botw::abi::call<void>(0x027fd3b0u, self);
            return;
        } else {
            u32 res_5;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x1011797cu>("\xe6\x80\x92\xe3\x82\x8a"));
                res_5 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (res_5 == 0) {
                botw::abi::call<void>(0x027fd3b0u, self);
                return;
            } else {
                botw::abi::call<void>(0x026e7aa8u, self);
                fieldAt<be<u32>>(self, 0x158u) = 0x0u;
                aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                     rodataStr<0x10117984u>("Grab"));
                botw::abi::call<void>(0x027fc0f0u, self);
                return;
            }
        }
    }
}

void helper_KokkoRoot_026e7c2c(u32 self) {
    const u32 res = botw::abi::call<u32>(0x026e722cu, self);
    if (res == 0) {
        botw::abi::call<void>(0x027fc0f0u, self);
        return;
    } else {
        botw::abi::call<void>(0x026e72f4u, self);
        return;
    }
}

void helper_KokkoRoot_026e8f20(void* self) {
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

void helper_KorokGoalTimerRootAI_026eaee0(void* self, u32 param_b) {
    botw::abi::call<void>(0x0383f67cu, param_b);
    botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          rodataStr<0x101184d4u>("Korog_GoalTaimer_off"), 0x2u, param_b);
    if (fieldAt<be<u32>>(self, 0x158u) == 1u) {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              rodataStr<0x101184b4u>("DisappearGoal"), 0x2u,
                              reinterpret_cast<u8*>(self) + 0x19cu);
    } else {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              rodataStr<0x101184c4u>("DisappearBall"), 0x2u, param_b);
    }
}

void helper_KorokPinWheelRoot_026ed148(void* self) {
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

void helper_KorokStoneLift_026f1c74(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_KorokTargetRailMove_026f2360(void* self) {
    auto* res = botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        const u32 res_2 = virtualCall<u32>(res, 0x1cu, 7u);
        if (static_cast<s32>(res_2) == 31) {
            fieldAt<u8>(self, 0x8cu) = static_cast<u8>(0x1u);
        } else {
            if (!(static_cast<s32>(res_2) != 30)) {
                fieldAt<u8>(self, 0x8cu) = static_cast<u8>(0x1u);
            }
        }
    }
}

u32 helper_LandHumEnemyFindBait_026f3864(void* self) {
    return botw::abi::call<u32>(0x0295545cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)),
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 999.0f, 999.0f,
                                3.14159274f);
}

u32 helper_LandHumEnemyFindPlayer_026f82f0(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10119a0cu>("\xe5\x8d\xb1\xe9\x99\xba\xe5\x9b\x9e\xe9\x81\xbf"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        return 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x026f8158u, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xf8u));
            const u32 res_3 = botw::abi::call<u32>(
                0x02954b60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc4u)), 0x0u)),
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x0u)),
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xccu)), 0x0u)));
            const u32 res_4 = botw::abi::call<u32>(0x0378da88u, res_3);
            if (res_4 == 0) {
                return 0x0u;
            } else {
                botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0xf8u), res_3);
                botw::abi::call<void>(0x026f8238u, self);
                return 0x1u;
            }
        }
    }
}

void helper_LandHumEnemyFindPlayer_026f9d44(u32 self) {
    const u32 res = botw::abi::call<u32>(0x026f9a44u, self);
    if (res == 0) {
        botw::abi::call<void>(0x025954a0u, self);
        return;
    } else {
        botw::abi::call<void>(0x026f9c94u, self);
        return;
    }
}

u32 helper_LandHumEnemyFindPlayer_026f9d98(void* self) {
    if (!(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xe8u)), 0x0u)) >
          0.0f)) {
        const u32 res = botw::abi::call<u32>(0x0259572cu, self);
        return res;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294ee18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (static_cast<s32>(res_2) != 3) {
            const u32 res_3 = botw::abi::call<u32>(0x0259572cu, self);
            return res_3;
        } else {
            return 0x0u;
        }
    }
}

u32 helper_LandHumEnemyFindPlayer_026fa1ec(u32 self) {
    const u32 res = botw::abi::call<u32>(0x026fa098u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x026f7dd0u, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x026f83c8u, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x026f9e08u, self);
        return 0x1u;
    }
}

u32 helper_LandHumEnemyFindPlayer_026fa270(u32 self) {
    const u32 res = botw::abi::call<u32>(0x026fa098u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x026f7dd0u, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x026f83c8u, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x026f9e08u, self);
        return 0x1u;
    }
}

u32 helper_LandHumEnemyFindPlayer_026fa2f4(u32 self) {
    const u32 res = botw::abi::call<u32>(0x026fa098u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x026f7dd0u, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x026f83c8u, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x026f9e08u, self);
        return 0x1u;
    }
}

u32 helper_LandHumEnemyFindPlayer_026fa378(void* self) {
    const u32 res = botw::abi::call<u32>(0x026fa098u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x026f7dd0u, self);
        if (res_2 == 0) {
            const u32 res_3 = virtualCall<u32>(self, 0xcu, 37u);
            if (res_3 == 0) {
                return 0x0u;
            } else {
                botw::abi::call<void>(0x02591c40u, self);
                return 0x1u;
            }
        } else {
            botw::abi::call<void>(0x026f83c8u, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x026f9e08u, self);
        return 0x1u;
    }
}

u32 helper_LandHumEnemyFindPlayer_026fa434(u32 self) {
    const u32 res = botw::abi::call<u32>(0x026fa098u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x026f7dd0u, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x026f83c8u, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x026f9e08u, self);
        return 0x1u;
    }
}

void helper_LandHumEnemyNormal_026fade8(u32 self, void* param_b, u32 param_c) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10119ec0u>("\xe5\x8d\xb1\xe9\x99\xba\xe5\x9b\x9e\xe9\x81\xbf"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x025c923cu, self, param_b, param_c);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    }
}

void helper_LandHumEnemyNormal_026fafb4(u32 self, void* param_b) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10119f00u>("\xe6\xb5\xae\xe9\x81\x8a\xe7\x89\xa9\xe7\x99\xba\xe8\xa6\x8b"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<be<u32>>(param_b, 0x0u) = 0x1u;
        return;
    } else {
        u32 res_2;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x10119f10u>("\xe5\x8d\xb1\xe9\x99\xba\xe5\x9b\x9e\xe9\x81\xbf"));
            res_2 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res_2 == 0) {
            botw::abi::call<void>(0x025c9fdcu, self, param_b);
            return;
        } else {
            fieldAt<be<u32>>(param_b, 0x0u) = 0x1u;
            return;
        }
    }
}

void helper_LandHumEnemyNormal_026fb06c(void* self, void* param_b) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10119f20u>("\xe6\xb5\xae\xe9\x81\x8a\xe7\x89\xa9\xe7\x99\xba\xe8\xa6\x8b"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x025ca228u, self, param_b);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(self) + 0x2b4u));
        if (res_2 != 0) {
            botw::abi::call<void>(0x025ca228u, self, param_b);
            return;
        } else {
            fieldAt<be<u32>>(param_b, 0x0u) = 0x1u;
            return;
        }
    }
}

u32 helper_LandHumEnemyNormal_026fb1d0(void* self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(
        0x02954b60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2a8u)), 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2acu)), 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2b0u)), 0x0u)));
    const u32 res_2 = botw::abi::call<u32>(0x0378db34u, res);
    if (res_2 == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x025c492cu, param_b, res);
        return 0x1u;
    }
}

void helper_Arrow_026fc870(void* self) {
    botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0xbcu));
    botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0xccu));
}

void helper_Arrow_026fce54(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x03195b04u, res);
    }
}

void helper_Arrow_026fcf10(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x03199310u, res, param_b);
    }
}

void helper_Arrow_026fcf54(void* self) {
    fieldAt<u8>(self, 0x8cu) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x026fcd20u, self, 0x0u);
    const u32 res = botw::abi::call<u32>(0x026fcde0u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x026fce88u, self);
        if (res_2 != 0) {
            botw::abi::call<void>(0x026fcf10u, self, 0x0u);
        }
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x1011a3f4u>("\xe6\x89\x80\xe6\x8c\x81\xe5\x89\x8d"), 0x0u);
    } else {
        botw::abi::call<void>(0x026fce54u, self);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x1011a3f4u>("\xe6\x89\x80\xe6\x8c\x81\xe5\x89\x8d"), 0x0u);
    }
}

void helper_Arrow_026fd38c(void* self) {
    const u32 res = botw::abi::call<u32>(0x0383f578u, (reinterpret_cast<u8*>(self) + 0xecu), 0x0u);
    if (res == 0) {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x1011a408u, 0x2u, (reinterpret_cast<u8*>(self) + 0xecu));
    }
}

void helper_Arrow_026fd3e0(void* self, u32 param_b) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)) == 0)
        return;
    auto* res = botw::abi::call<void*>(
        0x032a0f48u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)), 0x0u);
    if (res == 0)
        return;
    if (param_b == 0) {
        fieldAt<be<u32>>(res, 0x18u) =
            (static_cast<u32>(fieldAt<be<u32>>(res, 0x18u)) & 0xfffffdffu);
        return;
    } else {
        fieldAt<be<u32>>(res, 0x18u) = (static_cast<u32>(fieldAt<be<u32>>(res, 0x18u)) | 0x200u);
        return;
    }
}

void helper_Arrow_026fd4ec(void* self, u32 param_b) {
    auto* res =
        botw::abi::call<void*>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res == 0)
        return;
    if (param_b != 0) {
        fieldAt<be<u32>>(res, 0x8u) =
            ((static_cast<u32>(fieldAt<be<u32>>(res, 0x8u)) | 0x4000u) | 0x4000000u);
        return;
    } else {
        fieldAt<be<u32>>(res, 0x8u) = (static_cast<u32>(fieldAt<be<u32>>(res, 0x8u)) & 0xffffbfffu);
        return;
    }
}

void helper_Arrow_026fd55c(void* self) {
    const u32 res = botw::abi::call<u32>(0x0383f578u, (reinterpret_cast<u8*>(self) + 0xfcu), 0x0u);
    if (res == 0) {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x1011a410u, 0x0u, (reinterpret_cast<u8*>(self) + 0xfcu));
    }
}

void helper_Arrow_027002f0(void* self) {
    botw::abi::call<void>(0x0383ea00u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          rodataStr<0x1011a660u>("ArrowHead"), 0x1u,
                          (reinterpret_cast<u8*>(self) + 0xdcu));
}

void helper_Arrow_02700c7c(u32 self) {
    botw::abi::call<void>(0x0270030cu, self);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011a674u>("\xe6\xb6\x88\xe6\xbb\x85"),
                          0x0u);
}

void helper_Arrow_02701e84(u32 self) {
    botw::abi::call<void>(0x026fcd20u, self, 0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011a690u>("\xe5\x9b\x9e\xe5\x8f\x8e"),
                          0x0u);
}

void helper_Arrow_0270293c(void* self) {
    fieldAt<be<f32>>(self, 0x4cu) = 10.0f;
    fieldAt<be<f32>>(self, 0x54u) = -1.0f;
    fieldAt<be<f32>>(self, 0x50u) = 10.0f;
    botw::abi::call<void>(0x027028d0u, self);
    botw::abi::call<void>(0x026fcd0cu, self, 0x0u);
    botw::abi::call<void>(0x026fd3e0u, self, 0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011a6e4u>("\xe8\xb7\xb3\xe3\x81\xad\xe8\xbf\x94\xe3\x82\x8b"), 0x0u);
}

void helper_Arrow_02706fdc(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res != 0) {
        if (!(static_cast<s32>(fieldAt<u8>(res, 0x88u)) == 4)) {
            botw::abi::call<void>(0x03197c64u, res);
        }
    }
}

void helper_Arrow_02707024(void* self) {
    botw::abi::call<void>(0x026fc8b0u, self);
    botw::abi::call<void>(0x026fc8a8u, self);
    botw::abi::call<void>(0x02706fdcu, self);
    botw::abi::call<void>(0x026fc8b8u, self);
    botw::abi::call<void>(0x0379c1b4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2cu, 0x0u);
    botw::abi::call<void>(0x0379c1b4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x20u, 0x1u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011a8c0u>("\xe7\x88\x86\xe7\x99\xba"),
                          0x0u);
}

void helper_Arrow_027070f4(u32 self, u32 param_b) {
    botw::abi::call<void>(0x0270030cu, self);
    botw::abi::call<void>(0x0378a374u, param_b, 0x0u);
}

u32 helper_LandHumEnemyThrowWeapon_0270da50(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1011af00u>("\xe5\x8d\xb1\xe9\x99\xba\xe5\x9b\x9e\xe9\x81\xbf"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        return 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0270bb40u, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xb0u));
            const u32 res_3 = botw::abi::call<u32>(
                0x02954b60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
                (static_cast<f32>(
                     fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) -
                 2.0f),
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x0u)),
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u)));
            const u32 res_4 = botw::abi::call<u32>(0x0378db34u, res_3);
            if (res_4 == 0) {
                return 0x0u;
            } else {
                botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0xb0u), res_3);
                botw::abi::call<void>(0x0270d838u, self);
                return 0x1u;
            }
        }
    }
}

u32 helper_LandHumEnemyThrowWeapon_0270fc2c(void* self, u32 param_b) {
    return botw::abi::call<u32>(
        0x0295545cu, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)) +
         0.200000003f),
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x0u)) +
         0.100000001f),
        1.57079637f);
}

void helper_LandHumEnemyThrowWeapon_02710fc8(u32 self, u32 param_b) {
    botw::abi::call<void>(0x02710c2cu, self);
    botw::abi::call<void>(0x0277f22cu, self, param_b);
}

void helper_LandHumEnemyThrowWeapon_0271123c(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_LandHumEnemyThrowWeapon_02711480(void* self) {
    fieldAt<be<u32>>(self, 0x0u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xa4u)) +
         0xffffff60u);
}

void helper_LandHumEnemyThrowWeapon_02711594(void* self) {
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

void helper_LandHumGourmandEnemyNormal_0271365c(u32 self, void* param_b) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1011b548u>("\xe9\xa4\x8c\xe7\x99\xba\xe8\xa6\x8b"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x026fafb4u, self, param_b);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0x1u;
        return;
    }
}

void helper_LandHumGourmandEnemyNormal_02713f24(void* self, u32 param_b) {
    if (self != 0) {
        if (self != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_LargeCannonAttackRoot_02714b5c(void* self) {
    fieldAt<be<f32>>(self, 0x24u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011ba64u>("\xe6\x94\xbb\xe6\x92\x83\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_LargeCannonAttackRoot_02715564(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        virtualCall<void>(self, 0xcu, 39u);
    } else {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 != 0) {
            virtualCall<void>(self, 0xcu, 39u);
        }
    }
}

void helper_LargeCannonAttackRoot_027155f0(void* self) {
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011bc90u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_LastBossNormalWarpRoot_0271b620(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    if (res == 0)
        return;
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        u32 res_3;
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1011cc94u>(
                "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\x89\x8d\xe8\xa1\x8c\xe5\x8b\x95"));
            res_3 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res_3 == 0) {
            u32 res_4;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x1011cc88u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"));
                res_4 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (res_4 == 0) {
                u32 res_5;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x1011cca8u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\xbe\x8c"
                                               "\xe8\xa1\x8c\xe5\x8b\x95"));
                    res_5 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if (res_5 == 0)
                    return;
                const u32 res_6 = virtualCall<u32>(res, 0xcu, 4u);
                if (res_6 == 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                } else {
                    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) != 0) {
                        botw::abi::call<void>(0x030ea2e0u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    }
                }
            } else {
                virtualCall<void>(self, 0xcu, 36u);
                return;
            }
        } else {
            virtualCall<void>(self, 0xcu, 35u);
            return;
        }
    } else {
        const u32 res_7 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_7 == 0)
            return;
        u32 res_8;
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1011cc94u>(
                "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\x89\x8d\xe8\xa1\x8c\xe5\x8b\x95"));
            res_8 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res_8 == 0) {
            u32 res_9;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x1011cc88u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"));
                res_9 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (res_9 == 0) {
                u32 res_10;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x1011cca8u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\xbe\x8c"
                                               "\xe8\xa1\x8c\xe5\x8b\x95"));
                    res_10 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if (res_10 == 0)
                    return;
                const u32 res_11 = virtualCall<u32>(res, 0xcu, 4u);
                if (res_11 == 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                } else {
                    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) != 0) {
                        botw::abi::call<void>(0x030ea2e0u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    }
                }
            } else {
                virtualCall<void>(self, 0xcu, 36u);
                return;
            }
        } else {
            virtualCall<void>(self, 0xcu, 35u);
            return;
        }
    }
}

void helper_LastBossNormalWarpRoot_0271c0cc(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1011cd74u>("IsReturnHome"));
        botw::abi::call<void>(0x030ec860u, param_b,
                              fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u),
                              key_0.ptr(), 0xffffffffu);
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1011cd68u>("IsForceWarp"));
        botw::abi::call<void>(0x030ec860u, param_b,
                              fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u),
                              key_0.ptr(), 0xffffffffu);
    }
}

void helper_LastBossNormalWarpRoot_0271d0e0(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1011cfb8u>("RailIndex"));
        botw::abi::call<void>(
            0x030ec67cu, param_b,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)),
            key_0.ptr(), 0xffffffffu);
    }
}

void helper_LastBossShootNormalArrowRoot_027246b8(void* self) {
    const u32 res = botw::abi::call<u32>(
        0x029534d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2cu, 0x0u, 0x0u, 0x0u);
    if (res != 0) {
        botw::abi::call<void>(0x027234dcu, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x50u)));
    }
}

void helper_LeadToTarget_0272a4f4(void* self) {
    fieldAt<be<f32>>(self, 0x40u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<f32>>(self, 0x44u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
}

void helper_LifeChangeDemoCaller_0272d144(void* self) {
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

void helper_Lifted_0272d704(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x40000000u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011f444u>("\xe6\x89\x80\xe6\x8c\x81"),
                          0x0u);
}

void helper_Lifted_0272e8e0(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u) = 0x0u;
}

void* helper_Lifted_0272eaf0(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) !=
        botw::global_at<u8, 0x10263a00u>()) {
        return (reinterpret_cast<u8*>(self) + 0x34u);
    } else {
        return (reinterpret_cast<u8*>(self) + 0x28u);
    }
}

void helper_Lifted_0272eef0(void* self) {
    const u32 res = botw::abi::call<u32>(0x0272ee28u, self);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u) = res;
}

void helper_Lifted_0272f5c4(void* self, u32 param_b) {
    if (self != 0) {
        if (self != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_LinkageEnemyNormal_02730224(u32 self, void* param_b, u32 param_c) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1011fa78u>("\xe9\x80\xa3\xe6\x90\xba"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    }
}

u32 helper_LinkTagCheck_02730798(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) < 0x1u) {
        const u32 res =
            botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        return res;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
            0x1u) {
            const u32 res_2 =
                botw::abi::call<u32>(0x0339a2b4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            return res_2;
        } else {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0x2u) {
                const u32 res_3 = botw::abi::call<u32>(
                    0x0339a164u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                return res_3;
            } else {
                return 0x0u;
            }
        }
    }
}

void helper_LinkTagCheck_0273091c(u32 self) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011fd28u>("\xe3\x82\xaa\xe3\x83\x95"),
                          0x0u);
    botw::abi::call<void>(0x027307ccu, self);
}

void helper_LumberjackFallenTree_0273264c(void* self) {
    botw::abi::call<void>(0x03177798u, (reinterpret_cast<u8*>(self) + 0x84u));
    botw::abi::call<void>(0x03177798u, (reinterpret_cast<u8*>(self) + 0x10cu));
}

u32 helper_LumberjackFallenTree_027327b8(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x03177824u, (reinterpret_cast<u8*>(self) + 0x84u), param_b);
    const u32 res_2 =
        botw::abi::call<u32>(0x03177824u, (reinterpret_cast<u8*>(self) + 0x10cu), param_b);
    return (((res >> 0x0u) & 0x1u) & res_2);
}

void helper_LumberjackFallenTree_02732fe4(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)) ==
          0)) {
        const u32 res = botw::abi::call<u32>(0x03177ba0u, (reinterpret_cast<u8*>(self) + 0x84u));
        if (res == 0) {
            botw::abi::call<void>(
                0x03177698u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)),
                (reinterpret_cast<u8*>(self) + 0x84u));
        }
        const u32 res_2 = botw::abi::call<u32>(0x03177ba0u, (reinterpret_cast<u8*>(self) + 0x10cu));
        if (res_2 == 0) {
            botw::abi::call<void>(
                0x03177698u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)),
                (reinterpret_cast<u8*>(self) + 0x10cu));
        }
    }
}

void helper_LumberjackFallenTree_0273305c(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)) ==
          0)) {
        botw::abi::call<void>(
            0x03177734u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)),
            (reinterpret_cast<u8*>(self) + 0x84u));
        botw::abi::call<void>(
            0x03177734u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)),
            (reinterpret_cast<u8*>(self) + 0x10cu));
    }
}

u32 helper_LumberjackFallenTree_02733c98(void* self) {
    const u32 res = botw::abi::call<u32>(0x0317780cu, (reinterpret_cast<u8*>(self) + 0x84u));
    const u32 res_2 = botw::abi::call<u32>(0x0317780cu, (reinterpret_cast<u8*>(self) + 0x10cu));
    return (((res >> 0x0u) & 0x1u) & res_2);
}

void helper_LumberjackFallenTree_027344fc(void* self, u32 param_b) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x84u) = 0x10120310u;
        botw::abi::call<void>(0x03177798u, self);
        botw::abi::call<void>(0x03176280u, (reinterpret_cast<u8*>(self) + 0x10u), 0x2u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_LumberjackFallenTree_02735d08(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    if (res != 0) {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res, 0x0u))) > 0)) {
            auto* res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
            fieldAt<be<u32>>(res_2, 0x0u) = 0x0u;
            fieldAt<u8>(self, 0x1f1u) = static_cast<u8>(0x1u);
        }
    }
}

u32 helper_LumberjackFallenTree_02735f68(void* self) {
    const u32 res = botw::abi::call<u32>(
        0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x170cf1e2u);
    if (res == 0) {
        return 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(
            0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x882953b0u);
        if (res_2 != 0) {
            return 0x0u;
        } else {
            const u32 res_3 = botw::abi::call<u32>(
                0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xa40dd51cu);
            if (res_3 == 0) {
                return 0x1u;
            } else {
                return 0x0u;
            }
        }
    }
}

void helper_LumberjackFallenTree_02736044(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1f4u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x1047c390u>()),
                                                0x1cu)) == 0)) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(
                      rawPtr(fieldAt<gptr<void>>(rawPtr(botw::global_at<gptr<void>, 0x1047c390u>()),
                                                 0x1cu)),
                      0x4u)) == 0)) {
                botw::abi::call<void>(
                    0x0355fa20u,
                    static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(
                            rawPtr(botw::global_at<gptr<void>, 0x1047c390u>()), 0x1cu)),
                        0x4u)),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x1f4u)));
            }
        }
    }
    fieldAt<be<u32>>(self, 0x1f4u) = 0x0u;
}

void helper_LumberjackFallenTree_02736164(void* self) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x101208b0u>("LockOn"));
    botw::abi::call<void>(0x02736044u, self);
    botw::abi::call<void>(0x031b078cu,
                          (static_cast<u32>(botw::global_at<be<u32>, 0x1047c210u>()) + 0x71ccu),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x027360a4u, self);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101208b8u>("\xe4\xbc\x90\xe6\x8e\xa1"),
                          0x0u);
}

void helper_LynelArrowAttackSelectOnce_0273a010(void* self) {
    fieldAt<be<u32>>(self, 0x60u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)) + 0xffffffffu);
    botw::abi::call<void>(0x0259766cu, self);
}

u32 helper_LynelArrowAttackSelectOnce_0273a1e8(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_LynelBackStepFromTarget_0273ec50(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(self, 0x0u) = 0x10263a00u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(res, 0x0u) = 0x10263a00u;
        }
    }
}

u32 helper_LynelCloseBattle_02740e48(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_LynelFindPlayer_027433e4(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xbcu)), 0x0u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xbcu)), 0x0u)) &
         0xffffffdfu);
    botw::abi::call<void>(0x025954a0u, self);
}

f32 helper_LynelNavMoveNoStop_02744f20(void* self) {
    const f32 val = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) +
            val);
}

u32 helper_LynelNavMoveNoStop_02745054(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res != 0) {
        botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(res) + 0x198u));
        botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(res) + 0x198u));
        return (((fieldAt<u8>(res, 0x248u) ^ 0x1u) == 0u
                     ? 32u
                     : static_cast<u32>(__builtin_clz((fieldAt<u8>(res, 0x248u) ^ 0x1u)))) >>
                0x5u);
    } else {
        return 0x0u;
    }
}

void helper_LynelNavMoveNoStop_02745540(void* self) {
    if ((static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) >
         0.0f)) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x34u));
        if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x34u)) > 1.1920929e-07f)) {
            botw::abi::call<void>(0x02744dd4u, self);
        }
    }
}

void helper_LynelNormal_027479c8(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2c8u)), 0x0u) = 0x0u;
    botw::abi::call<void>(0x025c7b60u, self);
}

BOTW_EXPORT(0x0260681c, &helper_EquipStand_0260681c);
BOTW_EXPORT(0x0260a644, &helper_ExplodeCheck_0260a644);
BOTW_EXPORT(0x0260d65c, &helper_FishRoot_0260d65c);
BOTW_EXPORT(0x0260defc, &helper_FishRoot_0260defc);
BOTW_EXPORT(0x0260df68, &helper_FishRoot_0260df68);
BOTW_EXPORT(0x0260dfa8, &helper_FishRoot_0260dfa8);
BOTW_EXPORT(0x0260ed20, &helper_FishRoot_0260ed20);
BOTW_EXPORT(0x0260f068, &helper_FishRoot_0260f068);
BOTW_EXPORT(0x0260f088, &helper_FishRoot_0260f088);
BOTW_EXPORT(0x0260f2e8, &helper_FishRoot_0260f2e8);
BOTW_EXPORT(0x026110f8, &helper_FishRoot_026110f8);
BOTW_EXPORT(0x02614dec, &helper_FixableLiftable_02614dec);
BOTW_EXPORT(0x02615158, &helper_FixableLiftable_02615158);
BOTW_EXPORT(0x02618388, &helper_FlyingEnemyDistanceKeepMove_02618388);
BOTW_EXPORT(0x02618c04, &helper_FlyingEnemyFindPlayer_02618c04);
BOTW_EXPORT(0x02618c3c, &helper_FlyingEnemyFindPlayer_02618c3c);
BOTW_EXPORT(0x0261976c, &helper_FlyingEnemySideKeepMove_0261976c);
BOTW_EXPORT(0x0261ba4c, &helper_FlyMoveToTarget_0261ba4c);
BOTW_EXPORT(0x0261be58, &helper_FlyMoveToTarget_0261be58);
BOTW_EXPORT(0x0261d6a0, &helper_ForbidDoubleNoticeSelect_0261d6a0);
BOTW_EXPORT(0x0261da28, &helper_ForbidDoubleNoticeSelect_0261da28);
BOTW_EXPORT(0x0261e54c, &helper_ForestGiantChanceWait_0261e54c);
BOTW_EXPORT(0x0261f864, &helper_ForestGiantClosestAttackSelect_0261f864);
BOTW_EXPORT(0x0261f89c, &helper_ForestGiantClosestAttackSelect_0261f89c);
BOTW_EXPORT(0x026207c0, &helper_ForestGiantNormal_026207c0);
BOTW_EXPORT(0x02621c18, &helper_ForestGiantNoticeSound_02621c18);
BOTW_EXPORT(0x026221ec, &helper_ForestGiantReaction_026221ec);
BOTW_EXPORT(0x026223c0, &helper_ForestGiantReaction_026223c0);
BOTW_EXPORT(0x02625f34, &helper_ForestGiantRoot_02625f34);
BOTW_EXPORT(0x02626508, &helper_ForestGiantRoot_02626508);
BOTW_EXPORT(0x026276f0, &helper_ForestGiantRoot_026276f0);
BOTW_EXPORT(0x02628178, &helper_ForestGiantStoneShootBattle_02628178);
BOTW_EXPORT(0x0262b1c8, &helper_FromPopPoolDamageSelect_0262b1c8);
BOTW_EXPORT(0x0262bd80, &helper_FromPopPoolDamageSelect_0262bd80);
BOTW_EXPORT(0x0262eeb8, &helper_GanonApproachOnFloorRoot_0262eeb8);
BOTW_EXPORT(0x02638910, &helper_GanonBeastRoot_02638910);
BOTW_EXPORT(0x0263a2d0, &helper_GanonBeastSufferChanger_0263a2d0);
BOTW_EXPORT(0x0263b9c8, &helper_GanonDemoMoveSeqTwoAction_0263b9c8);
BOTW_EXPORT(0x0263ed00, &helper_GanonFlameBall_0263ed00);
BOTW_EXPORT(0x0263f35c, &helper_GanonFlameBall_0263f35c);
BOTW_EXPORT(0x0264163c, &helper_GanonFlameBall_0264163c);
BOTW_EXPORT(0x02641c7c, &helper_GanonGrudgeNormal_02641c7c);
BOTW_EXPORT(0x02641da4, &helper_GanonGrudgeNormal_02641da4);
BOTW_EXPORT(0x026421b4, &helper_GanonGrudgeNormal_026421b4);
BOTW_EXPORT(0x026421d8, &helper_GanonGrudgeNormal_026421d8);
BOTW_EXPORT(0x02642200, &helper_GanonGrudgeNormal_02642200);
BOTW_EXPORT(0x02644718, &helper_GanonNormalRoot_02644718);
BOTW_EXPORT(0x026447b0, &helper_GanonNormalRoot_026447b0);
BOTW_EXPORT(0x02644fa0, &helper_GanonReaction_02644fa0);
BOTW_EXPORT(0x026505e4, &helper_GerudoQueenBattle_026505e4);
BOTW_EXPORT(0x02650a80, &helper_GerudoQueenBattle_02650a80);
BOTW_EXPORT(0x02651340, &helper_GetItemNormal_02651340);
BOTW_EXPORT(0x026513d4, &helper_GetItemNormal_026513d4);
BOTW_EXPORT(0x02654338, &helper_GiantEscapeFromDamageWater_02654338);
BOTW_EXPORT(0x02654be8, &helper_GiantNavMoveTarget_02654be8);
BOTW_EXPORT(0x02654c28, &helper_GiantNavMoveTarget_02654c28);
BOTW_EXPORT(0x02654e14, &helper_GiantNavMoveTarget_02654e14);
BOTW_EXPORT(0x02655324, &helper_GiantNavMoveTarget_02655324);
BOTW_EXPORT(0x0265533c, &helper_GiantNavMoveTarget_0265533c);
BOTW_EXPORT(0x02657aec, &helper_GiantRoamSelect_02657aec);
BOTW_EXPORT(0x02657e4c, &helper_GiantRoamSelect_02657e4c);
BOTW_EXPORT(0x02658934, &helper_GiantStoneShootAngrySelect_02658934);
BOTW_EXPORT(0x0265aa28, &helper_GolemClimbedTimeSelect_0265aa28);
BOTW_EXPORT(0x0265b838, &helper_GolemNormal_0265b838);
BOTW_EXPORT(0x0265bb1c, &helper_GolemNormal_0265bb1c);
BOTW_EXPORT(0x0265e848, &helper_GolemPartsSelect_0265e848);
BOTW_EXPORT(0x0265e868, &helper_GolemPartsSelect_0265e868);
BOTW_EXPORT(0x0265e880, &helper_GolemPartsSelect_0265e880);
BOTW_EXPORT(0x0265ed34, &helper_GolemPartsSelect_0265ed34);
BOTW_EXPORT(0x0266010c, &helper_GolemPartsSelect_0266010c);
BOTW_EXPORT(0x02660274, &helper_GolemRoot_02660274);
BOTW_EXPORT(0x02663e30, &helper_GolemRootBase_02663e30);
BOTW_EXPORT(0x02663ea0, &helper_GolemRootBase_02663ea0);
BOTW_EXPORT(0x02667070, &helper_GolemSleepTypeSelect_02667070);
BOTW_EXPORT(0x02669b4c, &helper_GoronCannon_02669b4c);
BOTW_EXPORT(0x0266ad88, &helper_GoronHeroDescendentRoot_0266ad88);
BOTW_EXPORT(0x0266f6fc, &helper_GoronHeroDescendentRoot_0266f6fc);
BOTW_EXPORT(0x0266f744, &helper_GoronHeroDescendentRoot_0266f744);
BOTW_EXPORT(0x02670630, &helper_GroundAngleSelect_02670630);
BOTW_EXPORT(0x02670640, &helper_GroundAngleSelect_02670640);
BOTW_EXPORT(0x02670cc8, &helper_GroundHitSelect_02670cc8);
BOTW_EXPORT(0x02670dc8, &helper_GroundHitSelect_02670dc8);
BOTW_EXPORT(0x02670e90, &helper_GroundHitSelect_02670e90);
BOTW_EXPORT(0x02670ed0, &helper_GroundHitSelect_02670ed0);
BOTW_EXPORT(0x02672348, &helper_GuardAndRevenge_02672348);
BOTW_EXPORT(0x02672358, &helper_GuardAndRevenge_02672358);
BOTW_EXPORT(0x02672a44, &helper_GuardFrequencySelect_02672a44);
BOTW_EXPORT(0x02672a54, &helper_GuardFrequencySelect_02672a54);
BOTW_EXPORT(0x02675b90, &helper_GuardianBeam_02675b90);
BOTW_EXPORT(0x026776f4, &helper_GuardianBeamAttack_026776f4);
BOTW_EXPORT(0x02678b4c, &helper_GuardianBeamAttack_02678b4c);
BOTW_EXPORT(0x02678c58, &helper_GuardianBeamAttack_02678c58);
BOTW_EXPORT(0x0267cae4, &helper_GuardianMini2ndBattle_0267cae4);
BOTW_EXPORT(0x0267d264, &helper_GuardianMini2ndBattleAttack_0267d264);
BOTW_EXPORT(0x0267d704, &helper_GuardianMini2ndBattleAttack_0267d704);
BOTW_EXPORT(0x0267da64, &helper_GuardianMini2ndBattleAttack_0267da64);
BOTW_EXPORT(0x0267da74, &helper_GuardianMini2ndBattleAttack_0267da74);
BOTW_EXPORT(0x0267e3d4, &helper_GuardianMiniBattle_0267e3d4);
BOTW_EXPORT(0x026820cc, &helper_GuardianMiniBattle_026820cc);
BOTW_EXPORT(0x02682378, &helper_GuardianMiniBattleStateSelect_02682378);
BOTW_EXPORT(0x02682388, &helper_GuardianMiniBattleStateSelect_02682388);
BOTW_EXPORT(0x02682398, &helper_GuardianMiniBattleStateSelect_02682398);
BOTW_EXPORT(0x02684764, &helper_GuardianMiniBeamAttack_02684764);
BOTW_EXPORT(0x02688f6c, &helper_GuardianMiniBlownOff_02688f6c);
BOTW_EXPORT(0x02689a84, &helper_GuardianMiniBlownOff_02689a84);
BOTW_EXPORT(0x02689a94, &helper_GuardianMiniBlownOff_02689a94);
BOTW_EXPORT(0x0268a274, &helper_GuardianMiniChangeWeapon_0268a274);
BOTW_EXPORT(0x0268a320, &helper_GuardianMiniChangeWeapon_0268a320);
BOTW_EXPORT(0x0268a36c, &helper_GuardianMiniChangeWeapon_0268a36c);
BOTW_EXPORT(0x0268a600, &helper_GuardianMiniChangeWeapon_0268a600);
BOTW_EXPORT(0x0268ab78, &helper_GuardianMiniChangeWeapon_0268ab78);
BOTW_EXPORT(0x0268ab88, &helper_GuardianMiniChangeWeapon_0268ab88);
BOTW_EXPORT(0x0268acf0, &helper_GuardianMiniChangeWeapon_0268acf0);
BOTW_EXPORT(0x0268b3dc, &helper_GuardianMiniChangeWeapon_0268b3dc);
BOTW_EXPORT(0x0268cd14, &helper_GuardianMiniGuardSelect_0268cd14);
BOTW_EXPORT(0x0268d7f8, &helper_GuardianMiniGuardSelect_0268d7f8);
BOTW_EXPORT(0x0268d808, &helper_GuardianMiniGuardSelect_0268d808);
BOTW_EXPORT(0x0268d818, &helper_GuardianMiniGuardSelect_0268d818);
BOTW_EXPORT(0x0268e5e0, &helper_GuardianMiniNoWeaponSelect_0268e5e0);
BOTW_EXPORT(0x0268e8c4, &helper_GuardianMiniNoWeaponSelect_0268e8c4);
BOTW_EXPORT(0x0268fb0c, &helper_GuardianMiniReaction_0268fb0c);
BOTW_EXPORT(0x0268fc60, &helper_GuardianMiniReaction_0268fc60);
BOTW_EXPORT(0x02698290, &helper_GuardianMiniRecognizeTarget_02698290);
BOTW_EXPORT(0x0269872c, &helper_GuardianMiniRecognizeTarget_0269872c);
BOTW_EXPORT(0x0269881c, &helper_GuardianMiniRecognizeTarget_0269881c);
BOTW_EXPORT(0x02698854, &helper_GuardianMiniRecognizeTarget_02698854);
BOTW_EXPORT(0x0269d4dc, &helper_GuardianMiniRoot_0269d4dc);
BOTW_EXPORT(0x0269e620, &helper_GuardianMiniRoot_0269e620);
BOTW_EXPORT(0x0269e6e0, &helper_GuardianMiniRoot_0269e6e0);
BOTW_EXPORT(0x026a02c8, &helper_GuardianMiniTransformSelect_026a02c8);
BOTW_EXPORT(0x026a1834, &helper_GuardianRoot_026a1834);
BOTW_EXPORT(0x026a19d4, &helper_GuardianRoot_026a19d4);
BOTW_EXPORT(0x026a1da8, &helper_GuardianRoot_026a1da8);
BOTW_EXPORT(0x026a2db0, &helper_GuardianRoot_026a2db0);
BOTW_EXPORT(0x026a5428, &helper_GuideBeamAttackEnemyBattle_026a5428);
BOTW_EXPORT(0x026a5538, &helper_GuideBeamAttackEnemyBattle_026a5538);
BOTW_EXPORT(0x026a80bc, &helper_HeightSelectTwoAction_026a80bc);
BOTW_EXPORT(0x026a8834, &helper_HeightSelectTwoAction_026a8834);
BOTW_EXPORT(0x026a90f8, &helper_HiddenKorokRoot_026a90f8);
BOTW_EXPORT(0x026aa868, &helper_HiddenKorokRoot_026aa868);
BOTW_EXPORT(0x026ab604, &helper_HiddenOctarockFindPlayer_026ab604);
BOTW_EXPORT(0x026abdb8, &helper_HiddenOctarockFindPlayer_026abdb8);
BOTW_EXPORT(0x026acef4, &helper_HiddenOctarockNormal_026acef4);
BOTW_EXPORT(0x026acf60, &helper_HiddenOctarockNormal_026acf60);
BOTW_EXPORT(0x026ada28, &helper_HiddenOctarockNormal_026ada28);
BOTW_EXPORT(0x026add04, &helper_HiddenOctarockNormal_026add04);
BOTW_EXPORT(0x026add64, &helper_HiddenOctarockNormal_026add64);
BOTW_EXPORT(0x026adfdc, &helper_HiddenOctarockNormal_026adfdc);
BOTW_EXPORT(0x026ae0f0, &helper_HiddenOctarockNormal_026ae0f0);
BOTW_EXPORT(0x026ae81c, &helper_HiddenOctarockSearchTarget_026ae81c);
BOTW_EXPORT(0x026aeda4, &helper_HiddenOctarockSearchTarget_026aeda4);
BOTW_EXPORT(0x026b2708, &helper_HomePosDistanceSelector_026b2708);
BOTW_EXPORT(0x026b2758, &helper_HomePosDistanceSelector_026b2758);
BOTW_EXPORT(0x026b7824, &helper_HorseNotRidden_026b7824);
BOTW_EXPORT(0x026b784c, &helper_HorseNotRidden_026b784c);
BOTW_EXPORT(0x026bc77c, &helper_HorseNotRidden_026bc77c);
BOTW_EXPORT(0x026bd0ac, &helper_HorsePrevRiddenStatusSelector_026bd0ac);
BOTW_EXPORT(0x026bd0bc, &helper_HorsePrevRiddenStatusSelector_026bd0bc);
BOTW_EXPORT(0x026bd0cc, &helper_HorsePrevRiddenStatusSelector_026bd0cc);
BOTW_EXPORT(0x026bd0dc, &helper_HorsePrevRiddenStatusSelector_026bd0dc);
BOTW_EXPORT(0x026c04e8, &helper_HorseRiddenByNPC_026c04e8);
BOTW_EXPORT(0x026c0564, &helper_HorseRiddenByNPC_026c0564);
BOTW_EXPORT(0x026c0f34, &helper_HorseRideChargeAttack_026c0f34);
BOTW_EXPORT(0x026c2648, &helper_HorseRideChaseBattleAttackMove_026c2648);
BOTW_EXPORT(0x026c51f8, &helper_HorseRideDamagedSelector_026c51f8);
BOTW_EXPORT(0x026c82d8, &helper_HorseRideShootingEnemyBattle_026c82d8);
BOTW_EXPORT(0x026c8b3c, &helper_HorseRideShootingEnemyBattle_026c8b3c);
BOTW_EXPORT(0x026cb06c, &helper_IAIAttack_026cb06c);
BOTW_EXPORT(0x026cb278, &helper_IAIAttack_026cb278);
BOTW_EXPORT(0x026cb2b8, &helper_IAIAttack_026cb2b8);
BOTW_EXPORT(0x026cb868, &helper_IAIAttack_026cb868);
BOTW_EXPORT(0x026cb960, &helper_IAIAttack_026cb960);
BOTW_EXPORT(0x026cc390, &helper_IceEnemyFeintBattle_026cc390);
BOTW_EXPORT(0x026ccbcc, &helper_IceMakerBlock_026ccbcc);
BOTW_EXPORT(0x026ccfd4, &helper_IceMakerBlock_026ccfd4);
BOTW_EXPORT(0x026cd030, &helper_IceMakerBlock_026cd030);
BOTW_EXPORT(0x026d2ca8, &helper_InsectFairyRoot_026d2ca8);
BOTW_EXPORT(0x026d2db8, &helper_InsectFairyRoot_026d2db8);
BOTW_EXPORT(0x026d56b0, &helper_InTerritorySelector_026d56b0);
BOTW_EXPORT(0x026d5734, &helper_InTerritorySelector_026d5734);
BOTW_EXPORT(0x026d6924, &helper_InvincibleNearTargetBase_026d6924);
BOTW_EXPORT(0x026da3a8, &helper_ItemConductor_026da3a8);
BOTW_EXPORT(0x026da844, &helper_ItemConductor_026da844);
BOTW_EXPORT(0x026dbba8, &helper_ItemOnTree_026dbba8);
BOTW_EXPORT(0x026dc18c, &helper_ItemOnTree_026dc18c);
BOTW_EXPORT(0x026dc1ec, &helper_ItemOnTree_026dc1ec);
BOTW_EXPORT(0x026ddcdc, &helper_KakarikoKokkoTimeline_026ddcdc);
BOTW_EXPORT(0x026deb14, &helper_KeepBackSelect_026deb14);
BOTW_EXPORT(0x026df970, &helper_KeeseHangOnCeil_026df970);
BOTW_EXPORT(0x026dfe78, &helper_KeeseHangOnCeil_026dfe78);
BOTW_EXPORT(0x026dffdc, &helper_KeeseHangOnCeil_026dffdc);
BOTW_EXPORT(0x026e0254, &helper_KeeseHangOnCeil_026e0254);
BOTW_EXPORT(0x026e2334, &helper_KeeseNormal_026e2334);
BOTW_EXPORT(0x026e6c04, &helper_KokkoAngryTargetSelect_026e6c04);
BOTW_EXPORT(0x026e79f8, &helper_KokkoRoot_026e79f8);
BOTW_EXPORT(0x026e7a50, &helper_KokkoRoot_026e7a50);
BOTW_EXPORT(0x026e7b34, &helper_KokkoRoot_026e7b34);
BOTW_EXPORT(0x026e7c2c, &helper_KokkoRoot_026e7c2c);
BOTW_EXPORT(0x026e8f20, &helper_KokkoRoot_026e8f20);
BOTW_EXPORT(0x026eaee0, &helper_KorokGoalTimerRootAI_026eaee0);
BOTW_EXPORT(0x026ed148, &helper_KorokPinWheelRoot_026ed148);
BOTW_EXPORT(0x026f1c74, &helper_KorokStoneLift_026f1c74);
BOTW_EXPORT(0x026f2360, &helper_KorokTargetRailMove_026f2360);
BOTW_EXPORT(0x026f3864, &helper_LandHumEnemyFindBait_026f3864);
BOTW_EXPORT(0x026f82f0, &helper_LandHumEnemyFindPlayer_026f82f0);
BOTW_EXPORT(0x026f9d44, &helper_LandHumEnemyFindPlayer_026f9d44);
BOTW_EXPORT(0x026f9d98, &helper_LandHumEnemyFindPlayer_026f9d98);
BOTW_EXPORT(0x026fa1ec, &helper_LandHumEnemyFindPlayer_026fa1ec);
BOTW_EXPORT(0x026fa270, &helper_LandHumEnemyFindPlayer_026fa270);
BOTW_EXPORT(0x026fa2f4, &helper_LandHumEnemyFindPlayer_026fa2f4);
BOTW_EXPORT(0x026fa378, &helper_LandHumEnemyFindPlayer_026fa378);
BOTW_EXPORT(0x026fa434, &helper_LandHumEnemyFindPlayer_026fa434);
BOTW_EXPORT(0x026fade8, &helper_LandHumEnemyNormal_026fade8);
BOTW_EXPORT(0x026fafb4, &helper_LandHumEnemyNormal_026fafb4);
BOTW_EXPORT(0x026fb06c, &helper_LandHumEnemyNormal_026fb06c);
BOTW_EXPORT(0x026fb1d0, &helper_LandHumEnemyNormal_026fb1d0);
BOTW_EXPORT(0x026fc870, &helper_Arrow_026fc870);
BOTW_EXPORT(0x026fce54, &helper_Arrow_026fce54);
BOTW_EXPORT(0x026fcf10, &helper_Arrow_026fcf10);
BOTW_EXPORT(0x026fcf54, &helper_Arrow_026fcf54);
BOTW_EXPORT(0x026fd38c, &helper_Arrow_026fd38c);
BOTW_EXPORT(0x026fd3e0, &helper_Arrow_026fd3e0);
BOTW_EXPORT(0x026fd4ec, &helper_Arrow_026fd4ec);
BOTW_EXPORT(0x026fd55c, &helper_Arrow_026fd55c);
BOTW_EXPORT(0x027002f0, &helper_Arrow_027002f0);
BOTW_EXPORT(0x02700c7c, &helper_Arrow_02700c7c);
BOTW_EXPORT(0x02701e84, &helper_Arrow_02701e84);
BOTW_EXPORT(0x0270293c, &helper_Arrow_0270293c);
BOTW_EXPORT(0x02706fdc, &helper_Arrow_02706fdc);
BOTW_EXPORT(0x02707024, &helper_Arrow_02707024);
BOTW_EXPORT(0x027070f4, &helper_Arrow_027070f4);
BOTW_EXPORT(0x0270da50, &helper_LandHumEnemyThrowWeapon_0270da50);
BOTW_EXPORT(0x0270fc2c, &helper_LandHumEnemyThrowWeapon_0270fc2c);
BOTW_EXPORT(0x02710fc8, &helper_LandHumEnemyThrowWeapon_02710fc8);
BOTW_EXPORT(0x0271123c, &helper_LandHumEnemyThrowWeapon_0271123c);
BOTW_EXPORT(0x02711480, &helper_LandHumEnemyThrowWeapon_02711480);
BOTW_EXPORT(0x02711594, &helper_LandHumEnemyThrowWeapon_02711594);
BOTW_EXPORT(0x0271365c, &helper_LandHumGourmandEnemyNormal_0271365c);
BOTW_EXPORT(0x02713f24, &helper_LandHumGourmandEnemyNormal_02713f24);
BOTW_EXPORT(0x02714b5c, &helper_LargeCannonAttackRoot_02714b5c);
BOTW_EXPORT(0x02715564, &helper_LargeCannonAttackRoot_02715564);
BOTW_EXPORT(0x027155f0, &helper_LargeCannonAttackRoot_027155f0);
BOTW_EXPORT(0x0271b620, &helper_LastBossNormalWarpRoot_0271b620);
BOTW_EXPORT(0x0271c0cc, &helper_LastBossNormalWarpRoot_0271c0cc);
BOTW_EXPORT(0x0271d0e0, &helper_LastBossNormalWarpRoot_0271d0e0);
BOTW_EXPORT(0x027246b8, &helper_LastBossShootNormalArrowRoot_027246b8);
BOTW_EXPORT(0x0272a4f4, &helper_LeadToTarget_0272a4f4);
BOTW_EXPORT(0x0272d144, &helper_LifeChangeDemoCaller_0272d144);
BOTW_EXPORT(0x0272d704, &helper_Lifted_0272d704);
BOTW_EXPORT(0x0272e8e0, &helper_Lifted_0272e8e0);
BOTW_EXPORT(0x0272eaf0, &helper_Lifted_0272eaf0);
BOTW_EXPORT(0x0272eef0, &helper_Lifted_0272eef0);
BOTW_EXPORT(0x0272f5c4, &helper_Lifted_0272f5c4);
BOTW_EXPORT(0x02730224, &helper_LinkageEnemyNormal_02730224);
BOTW_EXPORT(0x02730798, &helper_LinkTagCheck_02730798);
BOTW_EXPORT(0x0273091c, &helper_LinkTagCheck_0273091c);
BOTW_EXPORT(0x0273264c, &helper_LumberjackFallenTree_0273264c);
BOTW_EXPORT(0x027327b8, &helper_LumberjackFallenTree_027327b8);
BOTW_EXPORT(0x02732fe4, &helper_LumberjackFallenTree_02732fe4);
BOTW_EXPORT(0x0273305c, &helper_LumberjackFallenTree_0273305c);
BOTW_EXPORT(0x02733c98, &helper_LumberjackFallenTree_02733c98);
BOTW_EXPORT(0x027344fc, &helper_LumberjackFallenTree_027344fc);
BOTW_EXPORT(0x02735d08, &helper_LumberjackFallenTree_02735d08);
BOTW_EXPORT(0x02735f68, &helper_LumberjackFallenTree_02735f68);
BOTW_EXPORT(0x02736044, &helper_LumberjackFallenTree_02736044);
BOTW_EXPORT(0x02736164, &helper_LumberjackFallenTree_02736164);
BOTW_EXPORT(0x0273a010, &helper_LynelArrowAttackSelectOnce_0273a010);
BOTW_EXPORT(0x0273a1e8, &helper_LynelArrowAttackSelectOnce_0273a1e8);
BOTW_EXPORT(0x0273ec50, &helper_LynelBackStepFromTarget_0273ec50);
BOTW_EXPORT(0x02740e48, &helper_LynelCloseBattle_02740e48);
BOTW_EXPORT(0x027433e4, &helper_LynelFindPlayer_027433e4);
BOTW_EXPORT(0x02744f20, &helper_LynelNavMoveNoStop_02744f20);
BOTW_EXPORT(0x02745054, &helper_LynelNavMoveNoStop_02745054);
BOTW_EXPORT(0x02745540, &helper_LynelNavMoveNoStop_02745540);
BOTW_EXPORT(0x027479c8, &helper_LynelNormal_027479c8);

} // namespace uking::ai
