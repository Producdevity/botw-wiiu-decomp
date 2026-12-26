// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_SiteBossLswordAttackRoot_028b67c8(void* self) {
    fieldAt<be<u32>>(self, 0x58u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(self, 0x5cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<be<u32>>(self, 0x60u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
    fieldAt<be<u32>>(self, 0x68u) = 0x0u;
}

void helper_SiteBossLswordFireBallRoot_028bc598(void* self, u32 param_b) {
    botw::abi::call<void>(0x028c71a0u);
    if (param_b != 0) {
        const u32 res = botw::abi::call<u32>(0x0248bc38u);
        if (res != 0) {
            {
                botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10156c14u>("WearFlame"));
                botw::abi::call<void>(0x02488b20u, param_b, key_0.ptr());
            }
            botw::abi::call<void>(0x02488680u, param_b,
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
    }
}

u32 helper_SiteBossReaction_028bfb38(u32 self, void* param_b) {
    if (param_b == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(param_b, 0xedcu)) == 0) {
            return 0x2u;
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0xedcu))) == 4) {
                return 0x2u;
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0xedcu))) != 8) {
                    return 0x0u;
                } else {
                    return 0x2u;
                }
            }
        }
    }
}

u32 helper_SiteBossReaction_028bfb6c(u32 self, void* param_b) {
    if (param_b == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(param_b, 0xedcu)) == 0) {
            if ((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xf00u)) & 0x200u) != 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0xedcu))) == 4) {
                if ((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xf00u)) & 0x200u) != 0) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0xedcu))) != 8) {
                    return 0x0u;
                } else {
                    if ((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xf00u)) & 0x200u) != 0) {
                        return 0x0u;
                    } else {
                        return 0x1u;
                    }
                }
            }
        }
    }
}

void helper_SiteBossRecognizeRoot_028c25ac(u32 self, u32 param_b) {
    botw::abi::call<void>(0x0271dfc8u, self, param_b);
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10157aa0u>("IsCancelAttack"));
        botw::abi::call<void>(0x030ec860u, param_b, 0x0u, key_0.ptr(), 0xffffffffu);
    }
}

u32 helper_SiteBossRecognizeRoot_028c2604(void* self) {
    const u32 res = botw::abi::call<u32>(0x0271dea8u, self);
    const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
    if (res_2 == 0) {
        return res;
    } else {
        fieldAt<be<u32>>(self, 0x54u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) + 0x1u);
        if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) + 1)) >=
            static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)))) {
            return res;
        } else {
            return 0x0u;
        }
    }
}

void helper_SiteBossReflectArrowRoot_028c442c(u32 self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x028c3f04u, self, param_b);
    if (res == 0) {
        botw::abi::call<void>(0x028ccd7cu, self, param_b);
    }
}

void helper_SiteBossReflectArrowRoot_028c4b00(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_SiteBossRoot_028c5ed8(u32 self, void* param_b) {
    auto* res = botw::abi::call<void*>(0x02b62bc8u, param_b);
    if (res == 0)
        return;
    const u32 res_2 = virtualCall<u32>(res, 0x1cu, 3u);
    if (static_cast<s32>(res_2) <= 0) {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(param_b) + 0xefcu), 1.0f);
        return;
    } else {
        const u32 res_3 = virtualCall<u32>(res, 0x1cu, 6u);
        if (static_cast<s32>(res_3) != 3) {
            botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(param_b) + 0xefcu), 1.0f);
            return;
        } else {
            fieldAt<be<f32>>(param_b, 0xefcu) = 0.0f;
            return;
        }
    }
}

u32 helper_SiteBossSpearAttackRoot_028d08b0(void* self) {
    const u32 res = botw::abi::call<u32>(
        0x028d07f0u, self,
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)));
    return ((res ^ 0x1u) & 0xffu);
}

void helper_SiteBossSpearAttackRoot_028d23c8(void* self, void* param_b) {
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

void helper_SiteBossSpearLifeSelector_028d7bb4(u32 self, u32 param_b) {
    botw::abi::call<void>(0x03c6fe08u, param_b, self, self);
}

void helper_SiteBossSpearLifeSelector_028d7d60(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0x10u);
    }
}

void helper_SiteBossSpearLifeSelector_028d7db0(void* self) {
    fieldAt<be<f32>>(self, 0xcu) = 1.0f;
    fieldAt<be<f32>>(self, 0x0u) = 0.0f;
    fieldAt<be<f32>>(self, 0x4u) = 0.0f;
    fieldAt<be<f32>>(self, 0x8u) = 0.0f;
}

void helper_SiteBossSpearLifeSelector_028d80b8(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0x30u);
    }
}

u32 helper_SiteBossSpearLifeSelector_028d8178(u32 self, u32 param_b) {
    botw::abi::call<void>(0x03c6fe5cu, param_b, self);
    return self;
}

u32 helper_SiteBossSpearLifeSelector_028d81b0(u32 self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x03c6ff74u, param_b, self);
    return (((res ^ 0x1u) == 0u ? 32u : static_cast<u32>(__builtin_clz((res ^ 0x1u)))) >> 0x5u);
}

void helper_SiteBossSpearThrow_028d8dfc(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) != 0) {
        const u32 res = botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x38u));
        if (res != 0) {
            botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x38u));
            botw::abi::call<void>(0x028d8bd8u, self);
        }
    } else {
        if (fieldAt<u8>(self, 0x3cu) == 0) {
            botw::abi::call<void>(0x028d8bd8u, self);
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x38u));
            if (res_2 != 0) {
                botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x38u));
                botw::abi::call<void>(0x028d8bd8u, self);
            }
        }
    }
}

void helper_SiteBossSpearThrow_028dcb78(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_SiteBossSwordApproachRoot_028de320(void* self) {
    fieldAt<be<u16>>(self, 0x90u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x90u)) | 0x1u));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015a78cu>(
            "\xe3\x82\xb1\xe3\x83\x9f\xe3\x82\xab\xe3\x83\xab\xe4\xbb\x98\xe4\xb8\x8e"),
        0x0u);
}

void helper_SiteBossSwordIronPileRoot_028e13a4(void* self) {
    const u32 res = botw::abi::call<u32>(0x0383f578u, (reinterpret_cast<u8*>(self) + 0x80u), 0x1u);
    if (res != 0) {
        botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x80u));
    }
}

void helper_SiteBossSwordIronPileRoot_028e17d8(void* self) {
    const u32 res = botw::abi::call<u32>(0x0383f578u, (reinterpret_cast<u8*>(self) + 0x80u), 0x1u);
    if (res == 0) {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x1015ad08u, 0x1u, (reinterpret_cast<u8*>(self) + 0x80u));
    }
}

void helper_SiteBossSwordIronPileRoot_028e1a5c(void* self) { fieldAt<be<f32>>(self, 0x48u) = 0.0f; }

void helper_SleepBedRoot_028e7db4(void* self) {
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

void helper_SnowOctarockBattle_028eaa90(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x02b67054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    if (res == 0) {
        fieldAt<be<u32>>(self, 0x5cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) + 0x1u);
    }
    botw::abi::call<void>(0x0259766cu, self);
}

void helper_SnowOctarockBattle_028eace8(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x0294eb44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1015c5a8u>("TargetVel"));
        botw::abi::call<void>(0x030ec7dcu, param_b, res, key_0.ptr(), 0xffffffffu);
    }
}

u32 helper_SnowOctarockBattle_028eb01c(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_StalEnemyReaction_028efe7c(void* self, u32 param_b) {
    botw::abi::call<void>(0x0294bdd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015d3e0u>("\xe3\x81\xb5\xe3\x81\xa3\xe3\x81\xa8\xe3\x81\xb3"), param_b);
}

void helper_StalEnemyReaction_028efedc(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015d3f0u>("\xe3\x81\xb5\xe3\x81\xa3\xe3\x81\xa8\xe3\x81\xb3"), param_b);
}

void helper_StalEnemyRoot_028f1bc4(u32 self, u32 param_b) {
    if (param_b != 0) {
        const u32 res = botw::abi::call<u32>(0x0317f544u, param_b);
        if (res == 0) {
            botw::abi::call<void>(0x0317f638u, param_b);
        }
    }
}

void helper_StalEnemyRoot_028f236c(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        const u32 res = botw::abi::call<u32>(
            0x0317f544u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
        if (res == 0) {
            botw::abi::call<void>(0x0317f638u,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
        }
        botw::abi::call<void>(
            0x0317f94cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            1.0f);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015d844u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_StalEnemyRoot_028f2544(void* self) {
    fieldAt<u8>(self, 0x20cu) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015d84cu>("\xe5\xa5\x88\xe8\x90\xbd"),
                          0x0u);
}

void helper_StalEnemyRoot_028f27ac(void* self) {
    botw::abi::call<void>(
        0x028f1bc4u, self,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015d878u>("\xe6\xb0\xb4\xe4\xb8\xad"),
                          0x0u);
    botw::abi::call<void>(
        0x028f1bc4u, self,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
}

void helper_StalEnemyRoot_028f2cac(void* self) {
    botw::abi::call<void>(
        0x028f1bc4u, self,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015d880u>("\xe6\x8b\xbe\xe3\x81\x84\xe5\x90\x88\xe4\xbd\x93"), 0x0u);
    botw::abi::call<void>(
        0x028f1bc4u, self,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
}

void* helper_StalEnemyRoot_028f5854(void* self, void* param_b) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (self == nullptr)
            return nullptr;
    }
    fieldAt<gptr<void>>(self, 0x0u) = param_b;
    fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
    return self;
}

u32 helper_StalEnemySleep_028f655c(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u) == 0) {
        return 0x0u;
    } else {
        auto* res =
            botw::abi::call<void*>(0x02b5c8fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res == 0) {
            return 0x0u;
        } else {
            return ((fieldAt<u8>(res, 0x4u) >> 0x6u) & 0x1u);
        }
    }
}

u32 helper_StalEnemySleep_028f65f8(void* self, void* param_b) {
    if (param_b == 0) {
        return 0x0u;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x44u));
        fieldAt<be<u32>>(param_b, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x48u));
        fieldAt<be<u32>>(param_b, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
        return 0x1u;
    }
}

void helper_StalGiantEnemyReaction_028f6be0(void* self, u32 param_b) {
    botw::abi::call<void>(0x0294bdd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015de60u>("\xe3\x81\xb5\xe3\x81\xa3\xe3\x81\xa8\xe3\x81\xb3"), param_b);
}

void helper_StalGiantSleepNormal_028f9850(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x02b5b7f0u, (reinterpret_cast<u8*>(self) + 0xa8u), 0x2u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_StalGiantSleepNormal_028f9d20(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f7bcu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x0u);
        botw::abi::call<void>(
            0x0317f7bcu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x2u);
        if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) != 0)) {
            botw::abi::call<void>(
                0x0317f7bcu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x1u);
        }
    }
    botw::abi::call<void>(0x02b7b6fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015e460u>("\xe5\xb4\xa9\xe3\x82\x8c\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_StalGiantSleepNormal_028f9db0(void* self) {
    botw::abi::call<void>(0x02b7b6fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1015e470u>("\xe5\xb4\xa9\xe3\x82\x8c\xe3\x82\x8b"), 0x0u);
}

void helper_StalGiantSleepNormal_028f9f94(void* self) {
    if (!(fieldAt<u8>(self, 0x71u) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
              0)) {
            botw::abi::call<void>(
                0x0317f700u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x0u);
        }
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015e498u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

u32 helper_StalGiantSleepNormal_028fa1f8(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        return 0x1u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
            0) {
            return 0x0u;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                    0x238u)) == 0) {
                return 0x0u;
            } else {
                const u32 res_2 = botw::abi::call<u32>(
                    0x028f9ff4u, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (res_2 != 0) {
                    return 0x0u;
                } else {
                    const u32 res_3 =
                        botw::abi::call<u32>(0x028fa064u, self,
                                             static_cast<u32>(fieldAt<be<u32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                                             0x1u);
                    if (res_3 != 0) {
                        return 0x1u;
                    } else {
                        const u32 res_4 = botw::abi::call<u32>(
                            0x028fa064u, self,
                            static_cast<u32>(
                                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                            0x0u);
                        if (res_4 != 0) {
                            return 0x1u;
                        } else {
                            const u32 res_5 = botw::abi::call<u32>(
                                0x028fa064u, self,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                                0x3u);
                            if (res_5 == 0) {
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

void helper_StalHeadPartRoot_028fbd24(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1015e7f8u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015e800u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_StalPartNormal_028fcfc0(void* self) {
    botw::abi::call<void>(0x02b74ac8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015ec88u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_StalPartNormal_028fd00c(void* self) {
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015ec90u>("\xe8\xa1\x8c\xe5\x8b\x95\xe7\xa6\x81\xe6\xad\xa2"), 0x0u);
}

void helper_StalPartNormal_028fd050(void* self, u32 param_b) {
    if (param_b == 0) {
        aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1015eca0u>("UsePick"));
        aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1015ecb4u>("NoticeDo"));
        aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1015eca8u>("NameBalloon"));
        return;
    } else {
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1015eca0u>("UsePick"));
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1015ecb4u>("NoticeDo"));
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1015eca8u>("NameBalloon"));
        return;
    }
}

u32 helper_StoneOctarockBattle_02900d1c(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_StoneOctarockWait_0290175c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x029016bcu, self, 0x1u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015fa4cu>("\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89\xe5\xbe\x85\xe6\xa9\x9f"),
        param_b);
}

void helper_StoneOctarockWait_02901870(u32 self, u32 param_b) {
    botw::abi::call<void>(0x029016bcu, self, 0x1u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015fa68u>(
            "\xe9\xab\x98\xe9\x80\x9f\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89\xe9\x96\x8b\xe5\xa7\x8b"),
        param_b);
}

void helper_StoneOctarockWait_029018c0(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015fa80u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          param_b);
}

void helper_StoneOctarockWait_02901a44(u32 self, u32 param_b) {
    botw::abi::call<void>(0x029016bcu, self, 0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015fa88u>("\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89\xe7\xb5\x82\xe4\xba\x86"),
        param_b);
}

void helper_StoneShootEnemyBattle_02902614(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1015fcd8u>("IgniteHandle"));
        botw::abi::call<void>(0x030ec604u, param_b, (reinterpret_cast<u8*>(self) + 0x54u),
                              key_0.ptr(), 0xau, 0xffffffffu);
    }
}

u32 helper_StoneShootEnemyBattle_02902774(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_StoneStickRoot_029037a0(void* self, u32 param_b) {
    botw::abi::call<void>(0x030e0790u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)));
}

void helper_StunBossReaction_029047cc(void* self, u32 param_b) {
    botw::abi::call<void>(0x02b62e04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10160434u>("\xe6\xad\xbb\xe4\xba\xa1"),
                          param_b);
}

void helper_StunBossReaction_0290481c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016043cu>("\xe7\x89\xb9\xe5\x8a\xb9"),
                          param_b);
}

void helper_StunBossReaction_0290482c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10160444u>("\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89"), param_b);
}

void helper_StunBossReaction_0290483c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10160450u>("\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8"), param_b);
}

void helper_StunBossReaction_0290484c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10160460u>("\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xb3"), param_b);
}

void helper_StunWithDamageReaction_02904fb0(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016061cu>("\xe6\xb0\x97\xe7\xb5\xb6"),
                          param_b);
}

void helper_StunWithDamageReaction_029050a8(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10160630u>("\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8"), param_b);
}

void helper_SunazarashiRoot_02909120(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xf7ffffffu);
    fieldAt<be<f32>>(self, 0x1a8u) = 0.0f;
    fieldAt<be<f32>>(self, 0x1b0u) = 1.0f;
    fieldAt<u8>(self, 0x191u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x198u) = 3.14159274f;
    fieldAt<be<f32>>(self, 0x1acu) = 0.0f;
    fieldAt<be<f32>>(self, 0x1b4u) = 150.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10161198u>("\xe7\x89\xbd\xe5\xbc\x95"),
                          0x0u);
}

void helper_SunazarashiRoot_02909178(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xf7ffffffu);
    fieldAt<be<f32>>(self, 0x1b4u) = 150.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101611a0u>("\xe7\xa0\x82\xe5\x9c\xb0\xe5\xbe\xa9\xe5\xb8\xb0"), 0x0u);
}

void helper_SunazarashiRoot_0290959c(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xf7ffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101611d0u>("\xe3\x81\xb3\xe3\x81\xa3\xe3\x81\x8f\xe3\x82\x8a"), 0x0u);
}

void helper_SunazarashiRoot_029099ac(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10161220u>("\xe7\x89\xbd\xe5\xbc\x95"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x027fd3b0u, self);
    }
}

void helper_SwarmReaction_0290d6e4(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 29u);
    fieldAt<be<u32>>(res, 0x0u) = res_2;
}

u32 helper_SwarmReaction_0290db0c(void* self) {
    auto* res = botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        return 0x0u;
    } else {
        const u32 res_2 = virtualCall<u32>(res, 0x1cu, 7u);
        if (static_cast<s32>(res_2) == -1) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}

void helper_SwarmRoot_0290e670(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10161e4cu>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10161e54u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

u32 helper_SwimEnemyFindPlayer_0290fdd0(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0) {
        return 0x0u;
    } else {
        auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        if (res == 0) {
            const u32 res_2 = botw::abi::call<u32>(0x025953b4u, self);
            return res_2;
        } else {
            if (static_cast<s32>(fieldAt<u8>(res, 0x194u)) != 13) {
                const u32 res_3 = botw::abi::call<u32>(0x025953b4u, self);
                return res_3;
            } else {
                if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(res, 0x258u)) & 0xffffu)) !=
                    7) {
                    const u32 res_4 = botw::abi::call<u32>(0x025953b4u, self);
                    return res_4;
                } else {
                    return 0x0u;
                }
            }
        }
    }
}

u32 helper_SwimEnemyFindPlayer_02910118(u32 self) {
    const u32 res = botw::abi::call<u32>(0x0290fe58u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0290f37cu, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x0291005cu, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x0290ffacu, self);
        return 0x1u;
    }
}

u32 helper_SwimEnemyFindPlayer_0291019c(u32 self) {
    const u32 res = botw::abi::call<u32>(0x0290fe58u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0290f37cu, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x0291005cu, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x0290ffacu, self);
        return 0x1u;
    }
}

u32 helper_SwimEnemyFindPlayer_02910220(void* self) {
    const u32 res = botw::abi::call<u32>(0x0290fe58u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0290f37cu, self);
        if (res_2 == 0) {
            const u32 res_3 = virtualCall<u32>(self, 0xcu, 37u);
            if (res_3 == 0) {
                return 0x0u;
            } else {
                botw::abi::call<void>(0x02591c40u, self);
                return 0x1u;
            }
        } else {
            botw::abi::call<void>(0x0291005cu, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x0290ffacu, self);
        return 0x1u;
    }
}

u32 helper_SwimEnemyFindPlayer_029102dc(u32 self) {
    const u32 res = botw::abi::call<u32>(0x0290fe58u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0290f37cu, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x0291005cu, self);
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x0290ffacu, self);
        return 0x1u;
    }
}

void helper_SwimEnemyRoam_02912918(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_SwimEnemyRoam_02912974(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    if (res == 0) {
        virtualCall<void>(self, 0xcu, 39u);
        return;
    } else {
        virtualCall<void>(self, 0xcu, 40u);
        return;
    }
}

void helper_SwimEnemyRoam_029129e8(void* self) {
    virtualCall<void>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 34u);
    if (res_2 == 0) {
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 35u);
        if (res_3 == 0) {
            const u32 res_4 = virtualCall<u32>(self, 0xcu, 37u);
            if (res_4 == 0) {
                const u32 res_5 = virtualCall<u32>(self, 0xcu, 36u);
                if (res_5 == 0) {
                    virtualCall<void>(self, 0xcu, 38u);
                    return;
                } else {
                    virtualCall<void>(self, 0xcu, 40u);
                    return;
                }
            } else {
                virtualCall<void>(self, 0xcu, 39u);
                return;
            }
        } else {
            virtualCall<void>(self, 0xcu, 41u);
            return;
        }
    } else {
        virtualCall<void>(self, 0xcu, 42u);
        return;
    }
}

void helper_SwitchElectric_02913f48(void* self) {
    botw::abi::call<void>(0x02912b28u);
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101630a4u>("WaitTime"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
}

void helper_SwitchElectric_029141d4(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101630e0u>("\xe3\x82\xaa\xe3\x83\x95\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_SwitchElectric_029141f0(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101630f0u>("\xe3\x82\xaa\xe3\x83\xb3\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_SwitchRightAndWrong_02915248(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 43u);
    if (res != 0) {
        virtualCall<void>(self, 0xcu, 44u);
    }
}

void helper_SwitchRightAndWrong_029152d0(void* self) {
    fieldAt<u8>(self, 0x2au) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2bu) = static_cast<u8>(0x1u);
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10163708u>("\xe3\x82\xaa\xe3\x83\x95\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_SwitchRightAndWrong_029152f8(void* self) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10163718u>("\xe3\x82\xaa\xe3\x83\xb3\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_SwitchRightAndWrong_02915318(void* self) {
    fieldAt<u8>(self, 0x2au) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10163728u>("\xe3\x82\xaa\xe3\x83\x95"),
                          0x0u);
}

void helper_SwitchRightAndWrong_0291532c(void* self) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10163730u>("\xe3\x82\xaa\xe3\x83\xb3"),
                          0x0u);
}

void helper_SwitchRightAndWrong_02915340(void* self) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2bu) = static_cast<u8>(0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10163738u>("\xe5\x88\x9d\xe5\x9b\x9e\xe3\x82\xaa\xe3\x83\xb3"), 0x0u);
}

void helper_SwitchTimeLag_02915604(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101638f4u>("\xe3\x82\xaa\xe3\x83\xb3"),
                          0x0u);
}

void helper_SwitchTimeLag_02915620(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101638fcu>("\xe3\x82\xaa\xe3\x83\x95"),
                          0x0u);
}

void helper_SwitchTimeLimited_02915a4c(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10163a6cu>("\xe3\x82\xaa\xe3\x83\x95"),
                          0x0u);
}

void helper_SwitchTimeLimited_02915a6c(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10163a74u>("\xe3\x82\xaa\xe3\x83\xb3"),
                          0x0u);
}

void helper_SwitchTimer_02915ea8(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10163be4u>("\xe3\x82\xaa\xe3\x83\xb3\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_SwitchTimer_02915ec4(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10163bf4u>("\xe3\x82\xaa\xe3\x83\x95\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_SwitchTimer_02915f6c(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10163c04u>("\xe3\x82\xaa\xe3\x83\x95"),
                          0x0u);
}

void helper_SwitchTimer_02915f88(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10163c0cu>("\xe3\x82\xaa\xe3\x83\xb3"),
                          0x0u);
}

void helper_SwitchWindHit_02917a20(void* self) {
    fieldAt<u8>(self, 0x2au) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10164208u>("\xe3\x82\xaa\xe3\x83\x95\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_SwitchWindHit_02917a40(void* self) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10164218u>("\xe3\x82\xaa\xe3\x83\xb3\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
}

void helper_TargetAbsolutePos_02917ea4(void* self, void* param_b) {
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<f32>>(param_b, 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x4u));
    fieldAt<be<f32>>(param_b, 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x8u));
}

void helper_TargetAngerSelect_029198b0(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_TargetAngerSelect_02919b40(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101649fcu>("OnEnterOnly"));
        botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
}

void helper_TargetAngerSelect_02919f78(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    virtualCall<void>(res, 0xcu, 4u);
}

void helper_TargetAngerSelect_02919fb4(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    virtualCall<void>(res, 0xcu, 3u);
}

void helper_TargetAttackAttitudeTgtSelect_0291c04c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101650d0u>("\xe3\x81\x9d\xe3\x81\xae\xe4\xbb\x96"), param_b);
}

void helper_TargetAttackAttitudeTgtSelect_0291c05c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101650dcu>("\xe8\x99\xab"), param_b);
}

void helper_TargetClimbSelect_0291df9c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101655bcu>(
            "\xe5\xaf\xbe\xe8\xb1\xa1\xe3\x82\x88\xe3\x81\x98\xe7\x99\xbb\xe3\x82\x8a"),
        param_b);
}

void helper_TargetClimbSelect_0291dfac(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101655d0u>("\xe5\xaf\xbe\xe8\xb1\xa1\xe9\x80\x9a\xe5\xb8\xb8"), param_b);
}

void helper_TargetDirLRSelect_0291eb9c(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101658ccu>("\xe5\xb7\xa6\xe5\x81\xb4"),
                          param_b);
}

void helper_TargetDirLRSelect_0291ebac(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101658d4u>("\xe5\x8f\xb3\xe5\x81\xb4"),
                          param_b);
}

void helper_TargetDirLRSelect_0291ec5c(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        auto* res_3 = virtualCall<void*>(self, 0xcu, 25u);
        const u32 res_4 = virtualCall<u32>(res_3, 0xcu, 4u);
        if (res_4 == 0) {
            botw::abi::call<void>(0x030ea2e0u, self);
            return;
        } else {
            botw::abi::call<void>(0x030ea2ccu, self);
            return;
        }
    } else {
        const u32 res_5 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_5 == 0)
            return;
        auto* res_6 = virtualCall<void*>(self, 0xcu, 25u);
        const u32 res_7 = virtualCall<u32>(res_6, 0xcu, 4u);
        if (res_7 == 0) {
            botw::abi::call<void>(0x030ea2e0u, self);
            return;
        } else {
            botw::abi::call<void>(0x030ea2ccu, self);
            return;
        }
    }
}

void helper_TargetElevationGapSelect_029208e0(void* self, void* param_b) {
    auto* res = botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x0u));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x4u));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x8u));
}

void helper_TargetExistSelect_02921018(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0292204cu, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_TargetExistSelect_0292107c(void* self) {
    botw::abi::call<void>(0x02922440u, self);
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1016608cu>("Height"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                              key_0.ptr());
    }
}

void helper_TargetInFanAreaSelect_02922c60(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101668a8u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                              key_0.ptr(), 0xffffffffu);
    }
}

void helper_TargetInFanAreaSelect_02922cac(void* self, void* param_b) {
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(param_b, 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(param_b, 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
}

void helper_TargetInFanAreaSelect_02922ccc(void* self, void* param_b) {
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(param_b, 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x210u));
    fieldAt<be<f32>>(param_b, 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x220u));
}

u32 helper_TargetLostCheck_02926780(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        return 0x1u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294ee18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (static_cast<s32>(res_2) == 2) {
            return 0x0u;
        } else {
            if (static_cast<s32>(res_2) == 5) {
                return 0x0u;
            } else {
                if (static_cast<s32>(res_2) != 3) {
                    if (static_cast<s32>(res_2) != 4) {
                        return 0x1u;
                    } else {
                        return fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u);
                    }
                } else {
                    return fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u);
                }
            }
        }
    }
}

void helper_TargetPosAnchorOffsetTarget_0292a738(void* self, u32 param_b) {
    botw::abi::call<void>(
        0x02955efcu, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        (reinterpret_cast<u8*>(self) + 0x28u),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
}

void helper_TargetPosOnNavFaceSelect_0292dbf4(void* self, void* param_b) {
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<f32>>(param_b, 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x4u));
    fieldAt<be<f32>>(param_b, 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x8u));
}

void helper_TargetPosTracking_0292f348(void* self) {
    const u32 res = botw::abi::call<u32>(0x02b628fcu);
    if (res != 0) {
        fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x1u);
    }
}

void helper_TemperatureRandSelect_0293447c(void* self) {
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

void helper_Towing_029384a4(void* self) {
    if (!(fieldAt<u8>(self, 0x5du) == 0)) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x38u));
        if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x38u)) > 1.1920929e-07f)) {
            botw::abi::call<void>(0x030ea2ccu, self);
        }
    }
    virtualCall<void>(self, 0xcu, 33u);
    virtualCall<void>(self, 0xcu, 34u);
    virtualCall<void>(self, 0xcu, 35u);
    virtualCall<void>(self, 0xcu, 36u);
    virtualCall<void>(self, 0xcu, 37u);
}

u32 helper_Towing_0293a084(void* self) {
    return botw::abi::call<u32>(0x0379253cu, (reinterpret_cast<u8*>(self) + 0x50u),
                                (static_cast<f32>(botw::global_at<be<f32>, 0x1046342cu>()) -
                                 static_cast<f32>(botw::global_at<be<f32>, 0x10463430u>())));
}

void helper_TreasureBox_0293cb50(void* self) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x1016b7f8u>("Open"));
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) == 0)) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x20u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1016b800u>(
            "\xe3\x82\xaa\xe3\x83\xbc\xe3\x83\x97\xe3\x83\xb3\xe5\xbe\x85\xe6\xa9\x9f"),
        0x0u);
}

void helper_TreasureBox_0293cd58(void* self) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x1016b830u>("Open"));
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1016b838u>("\xe5\xa3\x8a\xe3\x82\x8c\xe3\x82\x8b"), 0x0u);
}

void helper_TreasureBox_0293dd18(void* self) {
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

void helper_TreasureSpot_0293f29c(void* self) {
    botw::abi::call<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x28u));
    botw::abi::call<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x88u));
    botw::abi::call<void>(0x02551418u, self);
}

void helper_TreasureSpot_0293f320(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0339be40u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1016bca4u>("NoticeDo"));
        return;
    } else {
        if (static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u))) == 1) {
            aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 rodataStr<0x1016bca4u>("NoticeDo"));
            return;
        } else {
            aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 rodataStr<0x1016bca4u>("NoticeDo"));
            return;
        }
    }
}

void helper_TwnObjDlcFlightTrainingTarget_02945d9c(void* self) {
    const u32 res = botw::abi::call<u32>(0x02945d94u);
    if (res != 0) {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x1016c8e4u, 0x2u, 0x0u);
    }
}

void helper_TwnObjDlcFlightTrainingTarget_02945de8(void* self) {
    botw::abi::call<void>(
        0x03985a50u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)), 0x1u,
        0x0u);
    botw::abi::call<void>(0x02c1a484u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0339a0c4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02945d9cu, self);
}

void helper_TwnObjDlcFlightTrainingTarget_02945fe8(void* self) {
    const u32 res = botw::abi::call<u32>(0x02945d94u);
    if (res != 0) {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x1016c908u, 0x2u, 0x0u);
    }
}

void helper_TwnObjDlcFlightTrainingTarget_02946034(void* self) {
    botw::abi::call<void>(0x02945e7cu, self);
    botw::abi::call<void>(0x0383eb7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2u);
    botw::abi::call<void>(0x02945fe8u, self);
    botw::abi::call<void>(0x03796ed8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(
        0x03985a50u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)), 0x0u,
        0x0u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        botw::abi::call<void>(0x03485f68u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
    }
    botw::abi::call<void>(0x02c1a5fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0339a080u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void helper_TwnObjDlcFlightTrainingTarget_029460b8(void* self) {
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 29u);
    auto* res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(res_2, 0x0u) = res;
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        botw::abi::call<void>(0x03485e4cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
    }
}

void helper_UnarmedEnemyNoiseTarget_02949504(u32 self, u32 param_b) {
    botw::abi::call<void>(0x0294929cu, self);
    botw::abi::call<void>(0x0277f22cu, self, param_b);
}

void helper_UnarmedEnemyNoiseTarget_0294abdc(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1016ce78u>("\xe8\xa6\x8b\xe3\x81\xbe\xe3\x82\x8f\xe3\x81\x99"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (!((res ^ 0x1u) == 0)) {
        botw::abi::call<void>(0x0277e908u, self);
    }
}

void helper_UnarmedEnemyNoiseTarget_0294ac38(void* self) {
    botw::abi::call<void>(0x0277e908u, self);
    fieldAt<u8>(self, 0x5c4u) = static_cast<u8>(0x1u);
}

void helper_VacuumedBombDamageSelect_0295bb34(void* self, u32 param_b) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1016da20u;
        auto* res =
            botw::abi::call<void*>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res != 0) {
            if (!(static_cast<s32>(fieldAt<u8>(res, 0x54u)) != 2)) {
                botw::abi::call<void>(0x0378a374u, res, 0x0u);
            }
        }
        botw::abi::call<void>(0x025e7324u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_VacuumedBombDamageSelect_0295bce8(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1016d9a4u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016d9acu>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

u32 helper_ViewMove_0295fb40(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        u32 res_3;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x1016e408u>("\xe5\xbe\x85\xe6\xa9\x9f"));
            res_3 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res_3 == 0) {
            u32 res_4;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x1016e410u>("\xe5\x9b\x9e\xe8\xbb\xa2"));
                res_4 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (res_4 == 0) {
                return 0x0u;
            } else {
                virtualCall<void>(self, 0xcu, 35u);
                return 0x1u;
            }
        } else {
            botw::abi::call<void>(0x030ea2ccu, self);
            return 0x0u;
        }
    } else {
        const u32 res_5 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_5 == 0) {
            return 0x0u;
        } else {
            u32 res_6;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x1016e408u>("\xe5\xbe\x85\xe6\xa9\x9f"));
                res_6 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (res_6 == 0) {
                u32 res_7;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x1016e410u>("\xe5\x9b\x9e\xe8\xbb\xa2"));
                    res_7 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if (res_7 == 0) {
                    return 0x0u;
                } else {
                    virtualCall<void>(self, 0xcu, 35u);
                    return 0x1u;
                }
            } else {
                botw::abi::call<void>(0x030ea2ccu, self);
                return 0x0u;
            }
        }
    }
}

void helper_ViewWaitWithInstDynActor_02963728(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1016ebd8u>("TargetActor"));
        botw::abi::call<void>(0x030ec8d0u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                              key_0.ptr(), 0xffffffffu);
    }
}

u32 helper_WaitNearTarget_029663f0(void* self) {
    const f32 result = botw::abi::call<f32>(0x02966348u, self);
    return botw::abi::call<u32>(0x02b64e60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), 0x0u, 0xffffffffu,
                                result);
}

void helper_WarpSafeTagRoot_02969d80(void* self) {
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2du) = static_cast<u8>(0x0u);
}

void helper_WaterSurface_0296bfdc(u32 self) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10170414u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
    botw::abi::call<void>(0x0296d3b0u, self);
}

void helper_WaterSurface_0296c01c(u32 self) {
    const u32 res = botw::abi::call<u32>(0x0296bc18u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0296bfdcu, self);
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0296bb90u, self);
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x0296be54u, self);
            if (res_3 == 0) {
                botw::abi::call<void>(0x0296bfdcu, self);
            }
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x0296bca0u, self);
            if (res_4 == 0) {
                botw::abi::call<void>(0x0296bfdcu, self);
            }
        }
    }
}

void helper_WaterSurface4RemainsLava_0296c5cc(void* self) {
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
    fieldAt<u8>(self, 0x64u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0296bfdcu, self);
}

void helper_WillBallFollowAttackWithDynAng_02976b60(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10172658u>("Angle"));
        botw::abi::call<void>(0x030ec7dcu, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)),
                              key_0.ptr(), 0xffffffffu);
    }
}

void helper_WillBallOperated_02977798(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101728a0u>("\xe6\xb6\x88\xe6\xbb\x85"),
                          0x0u);
}

void helper_WithoutWeaponArrow_0297df30(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res != 0) {
        if (!(static_cast<s32>(fieldAt<u8>(res, 0x88u)) == 4)) {
            botw::abi::call<void>(0x03197c64u, res);
        }
    }
}

u32 helper_WithoutWeaponArrow_0297e1b8(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res != 0) {
        return (
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(res, 0x14u)), 0x19cu)) >>
             0x4u) &
            0x1u);
    } else {
        return 0x0u;
    }
}

void helper_WithoutWeaponArrow_0297e210(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u) == 0) {
        botw::abi::call<void>(0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        return;
    }
}

void helper_WizzrobeBlownOff_0297e644(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10173778u>("\xe3\x81\xb5\xe3\x81\xa3\xe3\x81\xa8\xe3\x81\xb3"), param_b);
}

void helper_WizzrobeBlownOff_0297e66c(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10173788u>(
            "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x82\xa4\xe3\x83\xa0"),
        param_b);
}

void helper_WizzrobeBlownOff_0297e684(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101737a0u>(
            "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a\xe5\x87\x8d\xe7\xb5\x90"),
        param_b);
}

void helper_WizzrobeBlownOff_0297e824(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101737bcu>("\xe6\xb0\xb4\xe6\xad\xbb"),
                          param_b);
}

void helper_WizzrobeBlownOff_0297e83c(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101737c4u>(
            "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xb3\xe3\x82\xb9\xe5\x87\x8d\xe7\xb5\x90"),
        param_b);
}

void helper_WizzrobeBlownOff_0297e854(void* self, u32 param_b) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x101737e0u>("\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf"
                                   "\xe3\x82\xa4\xe3\x83\xa0"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        fieldAt<u8>(self, 0x29u) = static_cast<u8>(0x0u);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101737d8u>("\xe5\x87\x8d\xe7\xb5\x90"),
                              param_b);
        return;
    } else {
        botw::abi::call<void>(0x0297e83cu, self, 0x0u);
        return;
    }
}

void helper_WizzrobeCombat_02983270(void* self) {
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

void helper_WizzrobeCombatMove_029839fc(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x4cu) == 0)) {
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(self) + 0xd4u), 0x10u, 0x8u,
                                  0x298325cu, 0x0u);
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(self) + 0x50u), 0x10u, 0x8u,
                                  0x298325cu, 0x0u);
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_WizzrobeRoot_02988b54(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1017474cu>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10174754u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_WolfLinkBattleRoot_0298e170(u32 self) {
    const u32 res = botw::abi::call<u32>(0x0298db44u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0298e0f0u, self);
        return;
    } else {
        botw::abi::call<void>(0x0298e0e0u, self);
        return;
    }
}

u32 helper_WolfLinkNormalRoot_02994e40(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 25u);
    if (res == 0) {
        return 0x0u;
    } else {
        auto* res_2 = virtualCall<void*>(self, 0xcu, 25u);
        const u32 res_3 = virtualCall<u32>(res_2, 0xcu, 4u);
        if (res_3 != 0) {
            return 0x1u;
        } else {
            const u32 res_4 = virtualCall<u32>(res_2, 0xcu, 3u);
            if (res_4 == 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

u32 helper_WolfLinkNormalRoot_02995644(void* self) {
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    return botw::abi::call<u32>(0x02b83104u, 0x0u, res, (reinterpret_cast<u8*>(self) + 0x104u),
                                2.0f);
}

void helper_WolfLinkNormalRoot_029983dc(void* self) {
    const f32 val = botw::abi::call<f32>(0x029981ccu, self);
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0x130u), 0x0u) = val;
    const f32 val_2 = botw::abi::call<f32>(0x02998290u, self);
    fieldAt<be<f32>>(self, 0x138u) = val_2;
}

u32 helper_WolfLinkNormalRoot_02998424(void* self) {
    if ((static_cast<u16>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x1014u)) &
         0x10u) != 0) {
        return 0x1u;
    } else {
        if (fieldAt<u8>(self, 0xe4u) != 0) {
            return 0x1u;
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x11cu))) == 12) {
                return 0x1u;
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x11cu))) != 6) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}

void helper_WolfLinkRoot_0299c370(void* self) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1017680cu>(
            "\xe3\x83\xaa\xe3\x82\xa2\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7\xe3\x83\xb3"),
        0x0u);
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void helper_WolfLinkRoot_0299c580(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1017683cu>(
            "\xe3\x83\xaa\xe3\x82\xa2\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7\xe3\x83\xb3"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0)
        return;
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 34u);
    if (res_2 == 0) {
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
        if (res_3 == 0) {
            virtualCall<void>(self, 0xcu, 5u);
            return;
        } else {
            botw::abi::call<void>(0x0299c3b0u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x0299c370u, self);
        return;
    }
}

void helper_WolfLinkRoot_0299c718(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        botw::abi::call<void>(0x0299c64cu, self);
    } else {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 != 0) {
            botw::abi::call<void>(0x0299c64cu, self);
        }
    }
}

void helper_WolfLinkRoot_0299c798(void* self) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1017686cu>("\xe5\x87\xba\xe7\x8f\xbe"),
                          0x0u);
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void helper_WolfLinkRoot_0299c7d8(void* self) {
    if (fieldAt<u8>(self, 0x98u) != 0) {
        auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
        if (res == 0) {
            botw::abi::call<void>(0x0299c64cu, self);
            return;
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res, 0x0u))) > 0) {
                botw::abi::call<void>(0x0299c64cu, self);
                return;
            } else {
                botw::abi::call<void>(0x0299c370u, self);
                return;
            }
        }
    } else {
        fieldAt<u8>(self, 0x98u) = static_cast<u8>(0x1u);
        botw::abi::call<void>(0x0299c798u, self);
        return;
    }
}

void helper_WolfLinkSeqAttack_0299e8e0(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10176d04u>("\xe3\x83\x9f\xe3\x82\xb9"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10176d04u>("\xe3\x83\x9f\xe3\x82\xb9"),
                              0x0u);
    }
}

void helper_WolfLinkSeqAttack_0299e948(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10176d0cu>("\xe6\x94\xbb\xe6\x92\x83"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10176d0cu>("\xe6\x94\xbb\xe6\x92\x83"),
                              0x0u);
    }
}

void helper_WolfLinkWarp_029a0a30(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)) == 0)) {
        botw::abi::call<void>(0x03479bc8u,
                              static_cast<u32>(botw::global_at<be<u32>, 0x1046fe50u>()),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)));
        fieldAt<be<u32>>(self, 0x70u) = 0x0u;
    }
}

void helper_WolfLinkWarp_029a0a78(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) == 0)) {
        botw::abi::call<void>(0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)));
        fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
    }
}

void helper_WolfLinkWarp_029a1acc(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x20u) != 0) {
        botw::abi::call<void>(0x034c9f68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(self) + 0x44u));
        fieldAt<be<u16>>(self, 0x74u) = static_cast<u16>(
            ((static_cast<u16>(fieldAt<be<u16>>(self, 0x74u)) & (~0x20u)) | 0x40u));
        botw::abi::call<void>(0x029a0a78u, self);
    } else {
        fieldAt<be<u16>>(self, 0x74u) = static_cast<u16>(
            ((static_cast<u16>(fieldAt<be<u16>>(self, 0x74u)) & (~0x20u)) | 0x80u));
        botw::abi::call<void>(0x029a0a78u, self);
    }
}

void helper_WolfLinkWarp_029a2328(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0xffffffdfu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10177264u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\xbe\x8c"), 0x0u);
    } else {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 != 0) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                (static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                 0xffffffdfu);
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x10177264u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe5\xbe\x8c"), 0x0u);
        }
    }
}

void helper_WolfLinkWarp_029a23c4(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        botw::abi::call<void>(0x030ea2ccu, self);
    } else {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 != 0) {
            botw::abi::call<void>(0x030ea2ccu, self);
        }
    }
}

void helper_YunBoCannon_029a33d4(void* self) {
    fieldAt<be<u16>>(self, 0x174u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x174u)) & 0xff98u));
}

void helper_YunBoCannon_029a375c(void* self) {
    fieldAt<be<u16>>(self, 0x174u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x174u)) & 0xfffffffeu));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1017754cu>("\xe8\xa3\x85\xe5\xa1\xab\xe5\xae\x8c\xe4\xba\x86"), 0x0u);
}

void helper_YunBoCannonBallRoot_029a452c(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_ZoraHeroRelicBattleRidePlayer_029aa0d0(void* self) {
    const u32 res = botw::abi::call<u32>(0x029aa028u, self);
    if (res != 0) {
        botw::abi::call<void>(0x02b855c8u, res, 0x4u, 0x0u);
    }
    fieldAt<u8>(self, 0x7cu) = static_cast<u8>(0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10177f4cu>("\xe8\xb7\xb3\xe3\x81\xad\xe3\x81\x82\xe3\x81\x92\xe3\x82\x8b"),
        0x0u);
}

void helper_ZoraHeroRelicBattleRidePlayer_029aa128(void* self) {
    const u32 res = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x30u));
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x02e1aeecu, 0x0u);
        if (res_2 == 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
        }
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x3cu));
        if (res_3 != 0) {
            const u32 res_4 = botw::abi::call<u32>(0x02e1aeecu, 0x0u);
            if (res_4 == 0) {
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
            }
        } else {
            const u32 res_5 =
                botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x24u));
            if (res_5 != 0) {
                const u32 res_6 = botw::abi::call<u32>(0x02e1aeecu, 0x0u);
                if (res_6 == 0) {
                    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
                    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
                    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
                }
            }
        }
    }
}

void helper_ZoraHeroRelicBattleRidePlayer_029aa1a8(void* self) {
    const u32 res = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x24u));
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x30u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x30u),
                                  (reinterpret_cast<u8*>(self) + 0x24u));
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x3cu));
            if (res_3 == 0) {
                botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x3cu),
                                      (reinterpret_cast<u8*>(self) + 0x24u));
            }
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
    }
}

void helper_ZoraHeroRelicBattleRidePlayer_029aa728(u32 self) {
    const u32 res = botw::abi::call<u32>(0x02e1aeecu, 0x0u);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x029aa028u, self);
        if (res_2 != 0) {
            botw::abi::call<void>(0x02b855c8u, res_2, 0x1u, 0x0u);
        }
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10177f8cu>("\xe5\x91\xa8\xe5\x9b\x9e"),
                          0x0u);
}

void helper_ZoraHeroRelicBattleRoot_029ab5a8(void* self) {
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* res = botw::abi::call<void*>(0x02c19610u);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x10178194u>("Body"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x0348799cu, res_2);
    }
    botw::abi::call<void>(0x02b74adcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_3 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_3 != 0) {
        botw::abi::call<void>(0x0344bafcu, res_3);
    }
    botw::abi::call<void>(0x0339a0c4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x029ab2dcu, self, 0x1u);
    auto* res_4 = botw::abi::call<void*>(0x02c19614u);
    virtualCall<void>(res_4, 0x4u, 2u);
    const u32 res_5 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res_4, 0x0u)), rodataStr<0x1017819cu>("HeadSensor"));
    if (res_5 != 0) {
        botw::abi::call<void>(0x03485f68u, res_5);
    }
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101781a8u>("\xe9\xa8\x8e\xe4\xb9\x97\xe5\xbe\x85\xe3\x81\xa1"), 0x0u);
}

void helper_ZoraHeroWarp2Player_029ac918(void* self, void* param_b) {
    fieldAt<be<u32>>(param_b, 0x0u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(param_b, 0x4u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x4u));
    fieldAt<be<u32>>(param_b, 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x8u));
    fieldAt<be<f32>>(param_b, 0x4u) =
        (static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u)) -
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
}

u32 helper_CameraBow_02bfaf10(void* self) {
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    return 0x1u;
}

void helper_CameraEditRoot_02bfbd78(void* self, u32 param_b) {
    if (self != 0) {
        if (self != 0) {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bd460u;
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
            if (!((param_b & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        } else {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bda20u;
            if (!((param_b & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        }
    }
}

void helper_CameraEventReturnSavePoint_02bfc3c4(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    if (res == 0) {
        botw::abi::call<void>(0x030ea2ccu, self);
    } else {
        const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x030ea2ccu, self);
        } else {
            const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
            if (res_3 != 0) {
                botw::abi::call<void>(0x030ea2ccu, self);
            }
        }
    }
}

f32 helper_CameraEventTalkAIRet_02bfeb5c(void* self) {
    if (static_cast<s32>(fieldAt<u8>(self, 0x3eu)) != 1) {
        return -1.0f;
    } else {
        return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
    }
}

void helper_CameraEventTalkAIRet_02bfeb80(void* self) {
    fieldAt<be<u32>>(self, 0x4cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u));
    const u32 res = botw::abi::call<u32>(
        0x02c10774u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)));
    if (res == 0) {
        fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
    }
}

void helper_CameraEventTalkAIRet_02bfecd4(void* self, u32 param_b) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101be24cu>("Return"));
        botw::abi::call<void>(
            0x030ec860u, param_b,
            (((fieldAt<u8>(self, 0x3eu) ^ 0x1u) == 0u
                  ? 32u
                  : static_cast<u32>(__builtin_clz((fieldAt<u8>(self, 0x3eu) ^ 0x1u)))) >>
             0x5u),
            key_0.ptr(), 0xffffffffu);
    }
}

void helper_CameraGameRoot_02bff454(void* self) {
    auto* res = botw::abi::call<void*>(0x02c0378cu, (reinterpret_cast<u8*>(self) + 0x20u));
    if (res != 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x02c0f17cu, (reinterpret_cast<u8*>(res) + 0xcb8u), 0x1u);
        if (res_2 == 0) {
            const u32 res_3 = virtualCall<u32>(self, 0xcu, 25u);
            if (res_3 == 0) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x101be454u>("\343\203\253\343\203\274\343\203\210AI"), 0x0u);
            }
        }
    }
}

u32 helper_CameraRoot_02bffc94(void* self) {
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    return 0x1u;
}

void helper_CameraRoot_02bfffd0(void* self) {
    fieldAt<u8>(self, 0x39u) = static_cast<u8>(0x25u);
    fieldAt<be<f32>>(self, 0x34u) = 45.0f;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x25u);
    botw::abi::call<void>(0x02bffca8u, (reinterpret_cast<u8*>(self) + 0x3au));
    botw::abi::call<void>(0x02bffcb4u, self);
    botw::abi::call<void>(0x030ea2ccu, self);
    auto* res = botw::abi::call<void*>(0x02c0378cu, (reinterpret_cast<u8*>(self) + 0x20u));
    if (res != 0) {
        if ((static_cast<u16>(fieldAt<be<u16>>(res, 0xcaeu)) & 0x1u) == 0) {
            fieldAt<be<u16>>((reinterpret_cast<u8*>(res) + 0x550u), 0x75cu) =
                static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(res, 0xcacu)) & 0xfffffffeu));
            botw::abi::call<void>(0x02c0f260u, (reinterpret_cast<u8*>(res) + 0xcb8u), 0x100u);
            botw::abi::call<void>(0x02c0f260u, (reinterpret_cast<u8*>(res) + 0xcb8u), 0x20000u);
            fieldAt<u8>((reinterpret_cast<u8*>(res) + 0x550u), 0x77au) = static_cast<u8>(0x0u);
        } else {
            fieldAt<be<u16>>((reinterpret_cast<u8*>(res) + 0x550u), 0x75cu) =
                static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(res, 0xcacu)) | 0x1u));
            botw::abi::call<void>(0x02c0f260u, (reinterpret_cast<u8*>(res) + 0xcb8u), 0x100u);
            botw::abi::call<void>(0x02c0f260u, (reinterpret_cast<u8*>(res) + 0xcb8u), 0x20000u);
            fieldAt<u8>((reinterpret_cast<u8*>(res) + 0x550u), 0x77au) = static_cast<u8>(0x0u);
        }
    }
}

void helper_CameraRoot_02c000a0(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x0u) = static_cast<u8>((fieldAt<u8>(self, 0x0u) & (~param_b)));
}

u32 helper_CameraRoot_02c000b0(void* self, u32 param_b) {
    return (
        ((fieldAt<u8>(self, 0x0u) & (param_b & 0xffu)) == 0u
             ? 32u
             : static_cast<u32>(__builtin_clz((fieldAt<u8>(self, 0x0u) & (param_b & 0xffu))))) >>
        0x5u);
}

void helper_CameraRoot_02c000c8(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x0u) = static_cast<u8>((fieldAt<u8>(self, 0x0u) | param_b));
}

void helper_CameraRoot_02c00928(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x0u) = static_cast<u8>((fieldAt<u8>(self, 0x0u) | param_b));
}

void helper_CameraRoot_02c0195c(u32 self) {
    auto* res = botw::abi::call<void*>(0x02c0378cu, (self + 0x20u));
    if (res != 0) {
        fieldAt<u8>(res, 0xcd0u) = static_cast<u8>(0x0u);
        fieldAt<be<u16>>(res, 0xcacu) =
            static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(res, 0xcacu)) & 0xfffffffeu));
        botw::abi::call<void>(0x02c0f2d0u, (reinterpret_cast<u8*>(res) + 0xcb8u), 0x100u);
        fieldAt<u8>(res, 0xccau) = static_cast<u8>(0x0u);
    }
}

u32 helper_CameraTool_02c021a8(void* self) {
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    return 0x1u;
}

void helper_CameraTool_02c021bc(void* self) {
    botw::abi::call<void>(0x02c03380u, (reinterpret_cast<u8*>(self) + 0x28u));
    fieldAt<be<u32>>(self, 0x84u) = 0x0u;
}

void helper_PlayerDead_02d053a8(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
            fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PlayerDead_02d054a0(void* self) {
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

u32 helper_PlayerNormal_02d0cc00(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x02d857ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x8ecu) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x8ecu)) |
             0x1u);
    }
    botw::abi::call<void>(0x031729e8u, static_cast<u32>(botw::global_at<be<u32>, 0x1046ce48u>()),
                          0x0u);
    botw::abi::call<void>(
        0x030e9a40u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)), 0x5u);
    botw::abi::call<void>(0x02d0a544u, self, 0x101e0374u, 0x0u);
    return 0x1u;
}

u32 helper_PlayerNormal_02d0e0e4(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x101e043cu>("\xe6\xb3\xa8\xe7\x9b\xae\xe5\xbe\x85\xe6\xa9\x9f"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x02d0a544u, self, 0x101e043cu, 0x0u);
        return 0x1u;
    } else {
        return 0x0u;
    }
}

u32 helper_PlayerNormal_02d0e16c(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x101e044cu>("\xe5\xbe\x85\xe6\xa9\x9f"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x02d0a544u, self, 0x101e044cu, 0x0u);
        return 0x1u;
    } else {
        return 0x0u;
    }
}

void helper_PlayerNormal_02d0e1f4(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x900u) == 0) {
        botw::abi::call<void>(0x02d0e16cu, self);
        return;
    } else {
        botw::abi::call<void>(0x02d0e0e4u, self);
        return;
    }
}

u32 helper_PlayerNormal_02d12dac(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x840u)) &
         0x100u) != 0) {
        return 0x0u;
    } else {
        if (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1814u)) >
            1.1920929e-07f) {
            return 0x0u;
        } else {
            const u32 res =
                botw::abi::call<u32>(0x02d9ae98u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res == 0) {
                return 0x0u;
            } else {
                botw::abi::call<void>(0x02d98dc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                return 0x1u;
            }
        }
    }
}

u32 helper_PlayerNormal_02d143e0(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x101e063cu>("\xe6\xb3\xa8\xe7\x9b\xae\xe7\xa7\xbb\xe5\x8b\x95"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x02d0a544u, self, 0x101e063cu, 0x0u);
        return 0x1u;
    } else {
        return 0x0u;
    }
}

u32 helper_PlayerNormal_02d14468(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x844u)) &
         0x80u) != 0) {
        return 0x0u;
    } else {
        u32 res;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x101e064cu>("\xe7\xa7\xbb\xe5\x8b\x95"));
            res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res == 0) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x16a8u) = static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x169cu));
            botw::abi::call<void>(0x02d0a544u, self, 0x101e064cu, 0x0u);
            return 0x1u;
        } else {
            return 0x0u;
        }
    }
}

u32 helper_PlayerNormal_02d16114(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x840u)) &
         0x200000u) != 0) {
        return 0x0u;
    } else {
        if (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x18c8u)) >
            1.1920929e-07f) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x02d0a544u, self, 0x101e0728u, 0x0u);
            return 0x1u;
        }
    }
}

u32 helper_PlayerNormal_02d1649c(u32 self) {
    const u32 res = botw::abi::call<u32>(0x02d149a0u, self);
    if (res == 0) {
        botw::abi::call<void>(0x02d0a544u, self, 0x101e07f0u, 0x0u);
    }
    return 0x1u;
}

void helper_PlayerNormal_02d217e0(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
            fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PlayerNormal_02d218ec(void* self) {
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

void helper_PlayerNormal_02d2b610(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
            fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PlayerNormal_02d2b89c(void* self) {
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

void helper_PlayerSit_02d2f798(void* self) {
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

void helper_PlayerZoraRide_02d32c20(void* self, u32 param_b) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x0u) = 0x101e2f50u;
        fieldAt<be<u32>>(self, 0xf0u) = 0x101e2f60u;
        fieldAt<be<u32>>(self, 0xecu) = 0x101e2f78u;
        fieldAt<be<u32>>(self, 0x838u) = 0x101e3ad0u;
        botw::abi::call<void>(0x02de22c4u, (reinterpret_cast<u8*>(self) + 0x129cu), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x11ccu), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x1184u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x1134u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x10f0u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x10b0u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x1070u), 0x2u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1064u));
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x1028u), 0x2u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x101cu));
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xfe0u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xf84u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xf44u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xf04u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xec4u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xe84u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xe44u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xe04u), 0x2u);
        if (!((reinterpret_cast<u8*>(self) + 0xdc8u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xdccu));
        }
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xd8cu), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xd4cu), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xca0u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0xa68u), 0x2u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xa5cu));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xa50u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xa44u));
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x898u), 0x2u);
        botw::abi::call<void>(0x030bb614u, (reinterpret_cast<u8*>(self) + 0x858u), 0x2u);
        botw::abi::call<void>(0x02007998u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PlayerZoraRide_02d32e08(u32 self, u32 param_b) {
    botw::abi::call<void>(0x031f9dc0u, param_b, self);
}

u32 helper_PlayerZoraRide_02d331b4(u32 self, u32 param_b) {
    return (0x10523770u + (param_b << 0x3u));
}

u32 helper_PlayerZoraRide_02d33208(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(self, 0x854u)) & 0x20000u) != 0) {
        return 0x0u;
    } else {
        const u32 res = virtualCall<u32>(self, 0xe8u, 201u);
        if (res != 0) {
            return 0x0u;
        } else {
            const u32 res_2 = virtualCall<u32>(self, 0xe8u, 291u);
            if (res_2 == 0) {
                const u32 res_3 = botw::abi::call<u32>(
                    0x02de42bcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x1298u)), 0x1au);
                return res_3;
            } else {
                return 0x0u;
            }
        }
    }
}

void helper_PlayerZoraRide_02d33580(void* self) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xf84u));
    fieldAt<u8>((reinterpret_cast<u8*>(self) + 0xf84u), 0x3cu) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xf84u));
}

f32 helper_PlayerZoraRide_02d335e8(void* self) {
    auto* res = virtualCall<void*>(self, 0xe8u, 96u);
    if (res == 0) {
        return 0.0f;
    } else {
        return static_cast<f32>(fieldAt<be<f32>>(res, 0x164u));
    }
}

u32 helper_PlayerZoraRide_02d33650(u32 self) {
    botw::abi::call<void>(0x0378f2d4u, static_cast<u32>(botw::global_at<be<u32>, 0x1047c244u>()),
                          self, 0x0u);
    return self;
}

u32 helper_PlayerZoraRide_02d33b3c(u32 self) {
    return botw::abi::call<u32>(
        0x02a2d934u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 0x0u, self);
}

u32 helper_PlayerZoraRide_02d33b54(u32 self) {
    return botw::abi::call<u32>(
        0x02a2d934u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 0x1u, self);
}

u32 helper_PlayerZoraRide_02d33b6c(u32 self) {
    return botw::abi::call<u32>(
        0x02a2d934u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 0x2u, self);
}

u32 helper_PlayerZoraRide_02d33b84(u32 self) {
    return botw::abi::call<u32>(
        0x02a2d934u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 0x4u, self);
}

u32 helper_PlayerZoraRide_02d33b9c(u32 self) {
    return botw::abi::call<u32>(
        0x02a2d934u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 0x3u, self);
}

u32 helper_PlayerZoraRide_02d33bb4(u32 self) {
    return botw::abi::call<u32>(
        0x02a2d934u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 0x5u, self);
}

u32 helper_PlayerZoraRide_02d33c5c(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(self, 0x8e0u)) & 0x800000u) == 0) {
        return 0x0u;
    } else {
        auto* res = virtualCall<void*>(self, 0xe8u, 263u);
        if (static_cast<u32>(fieldAt<be<u32>>(res, 0x6cu)) == 0) {
            return 0x0u;
        } else {
            return ((static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(res, 0x6cu)), 0x5cu)) >>
                     0x0u) &
                    0x1u);
        }
    }
}

u32 helper_PlayerZoraRide_02d34434(void* self) {
    const u32 res = botw::abi::call<u32>(0x02e29840u,
                                         static_cast<u32>(botw::global_at<be<u32>, 0x10467be0u>()));
    if (res != 0) {
        return 0x0u;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xe8u, 192u);
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x02d340e0u, self);
            return res_3;
        } else {
            return 0x0u;
        }
    }
}

u32 helper_PlayerZoraRide_02d3535c(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(self, 0x8e4u)) & 0x8000u) == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x914u)) != 0) {
            const u32 res = virtualCall<u32>(self, 0xe8u, 226u);
            if (res == 0) {
                return 0x0u;
            } else {
                return 0x2u;
            }
        } else {
            return 0x1u;
        }
    }
}

void helper_PlayerZoraRide_02d35aa0(void* self) {
    fieldAt<be<f32>>(self, 0x8fcu) = 0.0f;
    fieldAt<be<u32>>(self, 0x8f0u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x8ecu));
    fieldAt<be<f32>>(self, 0x8f8u) = 0.0f;
    fieldAt<be<u32>>(self, 0x8ecu) = 0x0u;
    fieldAt<be<f32>>(self, 0x8f4u) = 0.0f;
}

u32 helper_PlayerZoraRide_02d37764(void* self, u32 param_b) {
    if ((static_cast<u32>(fieldAt<be<u32>>(self, 0x83cu)) & 0x4000u) == 0) {
        return 0x0u;
    } else {
        if (param_b != 0) {
            botw::abi::call<void>(0x0378dc60u, param_b, (reinterpret_cast<u8*>(self) + 0xdccu));
            return 0x1u;
        } else {
            return 0x0u;
        }
    }
}

void helper_PlayerZoraRide_02d377bc(void* self, u32 param_b) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0x11ccu));
    botw::abi::call<void>(0x03c6fe5cu, param_b, (reinterpret_cast<u8*>(self) + 0x1208u));
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0x898u));
    fieldAt<be<u32>>(self, 0x8d4u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x8d4u)) | 0x80u);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0x898u));
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0x11ccu));
}

void helper_PlayerZoraRide_02d379a4() {
    const u32 res = botw::abi::call<u32>(0x02d49908u,
                                         static_cast<u32>(botw::global_at<be<u32>, 0x10463f38u>()));
    botw::abi::call<void>(0x02d49a0cu, static_cast<u32>(botw::global_at<be<u32>, 0x10463f38u>()),
                          res);
}

void helper_PlayerZoraRide_02d37e38(void* self) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xe84u));
    fieldAt<u8>((reinterpret_cast<u8*>(self) + 0xe84u), 0x3cu) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xe84u));
}

void helper_PlayerZoraRide_02d37f68(void* self, u32 param_b) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x48u) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x4cu) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x40u) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x3cu) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x44u) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x50u) = 0.0f;
    if (param_b == 0) {
        fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x1cu) = 0.0f;
        fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x20u) = 0.0f;
        fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x18u) = 0x0u;
        fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x24u) = 0.0f;
    }
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x28u) = 0x0u;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x4cu) = 0.0f;
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x48u) = 0x0u;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x5cu) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x6cu) = 0.0f;
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x60u) = 0x0u;
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x50u) = 0x0u;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x3cu) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x2cu) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x34u) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x44u) = 0.0f;
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x58u) = 0x0u;
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x68u) = 0x0u;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x64u) = 0.0f;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x54u) = 0.0f;
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x40u) = 0x0u;
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x38u) = 0x0u;
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xcdcu), 0x30u) = 0x0u;
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
}

u32 helper_PlayerZoraRide_02d38694(void* self) {
    auto* res = virtualCall<void*>(self, 0xe8u, 96u);
    if (res == 0) {
        return 0x0u;
    } else {
        if (static_cast<s32>(fieldAt<u8>(res, 0x148u)) != 3) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}

u32 helper_PlayerZoraRide_02d386ec(void* self) {
    auto* res = virtualCall<void*>(self, 0xe8u, 96u);
    if (res == 0) {
        return 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0319893cu, res);
        if (static_cast<s32>(res_2) > 0) {
            return 0x1u;
        } else {
            if ((static_cast<u32>(fieldAt<be<u32>>(res, 0x80u)) & 0x10u) == 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

u32 helper_PlayerZoraRide_02d38760(void* self) {
    const u32 res = virtualCall<u32>(self, 0xe8u, 96u);
    if (res != 0) {
        return botw::abi::call<u32>(0x03198f20u, res);
    }
    return 0u;
}

void helper_PlayerZoraRide_02d3886c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> position;
    botw::abi::call<void>(0x0348957cu, param_b, position.ptr());
}

void helper_PlayerZoraRide_02d42ab0(void* self) {
    fieldAt<be<u32>>(self, 0x854u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x854u)) | 0x400000u);
}

void helper_PlayerZoraRide_02d42b08(void* self) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0x858u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x858u), 0x3cu) =
        (static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x858u), 0x3cu)) | 0x40u);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0x858u));
}

void helper_PlayerZoraRide_02d43008(u32 self, void* param_b, void* param_c) {
    fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
    fieldAt<be<u32>>(param_c, 0x0u) = 0x0u;
}

void helper_PlayerZoraRide_02d430a4(void* self) {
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

void helper_Fork2AI_031593ec(void* self) {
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

void helper_BasicStatusRoot_0327105c(void* self, u32 param_b) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x0u) = 0x1029c65cu;
        fieldAt<be<u32>>(self, 0xf0u) = 0x1029c66cu;
        fieldAt<be<u32>>(self, 0xecu) = 0x1029c684u;
        botw::abi::call<void>(0x03796418u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_BasicStatusRoot_032712e4(u32 self, void* param_b, void* param_c) {
    fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
    fieldAt<be<u32>>(param_c, 0x0u) = 0x0u;
}

void helper_EventTagRootAI_03271c88(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x48u) = static_cast<u8>(res);
}

u32 helper_EventTagRootAI_03271d90(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        return fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u);
    } else {
        return fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u);
    }
}

u32 helper_EventTagRootAI_03271e44(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x03797790u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x3cu);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(
            0x03797790u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x3du);
        if (res_2 == 0) {
            return 0x4u;
        } else {
            return 0x1u;
        }
    } else {
        return 0x3u;
    }
}

u32 helper_EventTagRootAI_032721e8(u32 self) {
    const u32 res = botw::abi::call<u32>(0x03271ec8u, self);
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x032720e8u, self);
        if (res_2 == 0) {
            return 0x4u;
        } else {
            return 0x2u;
        }
    } else {
        return 0x3u;
    }
}

void helper_OptionalWeaponAI_03272d90(void* self) {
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

void helper_OptionalWeaponAI_032741b0(void* self) {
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

void helper_OptionalWeaponAI_03274cc4(u32 self, void* param_b) {
    fieldAt<be<u32>>(param_b, 0x20u) = 0x0u;
    fieldAt<u8>(param_b, 0x28u) = static_cast<u8>(0x1u);
}

void helper_SoundTriggerTag_0327658c(void* self) {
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

u32 helper_SoundTriggerTag_03277244(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) == 0) {
        return 0x10549fecu;
    } else {
        return (
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
            0x50u);
    }
}

void helper_TimelineAI_03277840(void* self) {
    const u32 res = botw::abi::call<u32>(0x03277778u, self);
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x03195b04u, res_2);
            botw::abi::call<void>(
                0x0315c31cu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
                0x1u, 0x0u);
            botw::abi::call<void>(0x03197e04u, res_2, 0x1u);
        }
    }
}

void helper_TimelineAI_032778b8(void* self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x03277778u, self);
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x03199310u, res_2, param_b);
        }
    }
}

void helper_TimelineAI_03277914(void* self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x03277778u, self);
    if (res != 0)
        return;
    auto* res_2 =
        botw::abi::call<void*>(0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res_2 == 0)
        return;
    if (((param_b ^ 0x1u) & 0xffu) == 0) {
        fieldAt<u8>(res_2, 0x87u) = static_cast<u8>((fieldAt<u8>(res_2, 0x87u) & 0xfffffffdu));
        return;
    } else {
        fieldAt<u8>(res_2, 0x87u) = static_cast<u8>((fieldAt<u8>(res_2, 0x87u) | 0x2u));
        return;
    }
}

u32 helper_TimelineAI_0327857c(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) !=
            0) {
            const u32 res = aiCallWithName<u32>(
                0x0370d704u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                rodataStr<0x1029dcd0u>("ChangeColor"));
            return res;
        } else {
            return 0x0u;
        }
    }
}

void helper_WeaponEquipedAI_0327a5d4(void* self) {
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

u32 helper_WeaponEquipedAI_0327a894(void* self) {
    auto* res = botw::abi::call<void*>(0x033a4318u);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x1029def0u>("Body"));
    if (res_2 != 0) {
        const f32 val_3 = botw::abi::call<f32>(0x03488c5cu, res_2);
        fieldAt<be<f32>>(self, 0x80u) = val_3;
    }
    return 0x1u;
}

u32 helper_WeaponEquipedAI_0327a910(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0) {
        return 0x13u;
    } else {
        const u32 res = botw::abi::call<u32>(
            0x03487148u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
        return res;
    }
}

void helper_WeaponEquipedAI_0327ad98(void* self) {
    fieldAt<u8>(self, 0x21u) = static_cast<u8>(0x0u);
    virtualCall<void>(self, 0xcu, 34u);
    virtualCall<void>(self, 0xcu, 44u);
    virtualCall<void>(self, 0xcu, 36u);
    botw::abi::call<void>(0x0327ab0cu, self);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1029df0cu>("\xe5\x90\x8a\xe3\x82\x8b\xe3\x81\x99"), 0x0u);
}

void helper_WeaponEquipedAI_0327b0a8(void* self, u32 param_b) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0)) {
        const u32 res = aiCallWithName<u32>(
            0x034bcbbcu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
            rodataStr<0x1029df30u>("Body"));
        if (res != 0) {
            const u32 res_2 = aiCallWithName<u32>(0x034a9a10u, res, rodataStr<0x1029df30u>("Body"));
            if (res_2 != 0) {
                botw::abi::call<void>(0x03489294u, res_2, param_b);
            }
        }
    }
}

void helper_WeaponEquipedAI_0327b138(void* self) {
    fieldAt<u8>(self, 0x7au) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x78u) = static_cast<u8>(0x0u);
    virtualCall<void>(self, 0xcu, 44u);
    fieldAt<u8>(self, 0x21u) = static_cast<u8>(0x1u);
    virtualCall<void>(self, 0xcu, 33u);
    botw::abi::call<void>(0x0327b0a8u, self, 0x1u);
    botw::abi::call<void>(0x0327a954u, self, 0x0u);
    botw::abi::call<void>(0x0327ab0cu, self);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1029df38u>("Fixed\xe9\x85\x8d\xe7\xbd\xae"), 0x0u);
}

void helper_WeaponEquipedAI_0327b1dc(void* self) {
    fieldAt<u8>(self, 0x7au) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x78u) = static_cast<u8>(0x0u);
    virtualCall<void>(self, 0xcu, 33u);
    fieldAt<be<f32>>(self, 0x34u) = 2.0f;
    fieldAt<be<f32>>(self, 0x38u) = 2.0f;
    fieldAt<be<f32>>(self, 0x5cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x30u) = -1.0f;
    fieldAt<be<f32>>(self, 0x60u) = -1.0f;
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    fieldAt<be<f32>>(self, 0x3cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x4cu) = 10.0f;
    fieldAt<be<f32>>(self, 0x58u) = 0.0f;
    fieldAt<be<f32>>(self, 0x54u) = -1.0f;
    fieldAt<be<f32>>(self, 0x50u) = 10.0f;
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u) == 0)) {
        virtualCall<void>(self, 0xcu, 44u);
        botw::abi::call<void>(0x0327ab04u, self);
    }
    botw::abi::call<void>(0x0327ab0cu, self);
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x0u);
    virtualCall<void>(self, 0xcu, 36u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1029df4cu>("\xe9\x9d\x9e\xe8\xa3\x85\xe5\x82\x99"), 0x0u);
}

void helper_WeaponEquipedAI_0327c1d4(void* self) {
    fieldAt<u8>(self, 0x7au) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x78u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x21u) = static_cast<u8>(0x0u);
    virtualCall<void>(self, 0xcu, 34u);
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0327c0e0u, self);
    virtualCall<void>(self, 0xcu, 39u);
    botw::abi::call<void>(0x0327ab0cu, self);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1029dfc4u>("\xe6\x8a\x9c\xe3\x81\x91\xe3\x82\x8b"), 0x0u);
}

void helper_WeaponEquipedAI_0327e3f8(void* self) {
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res != 0) {
        botw::abi::call<void>(0x031983c8u, res, 0x1u);
    }
}

void helper_WeaponEquipedAI_0327e438(void* self) {
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res != 0) {
        botw::abi::call<void>(0x031983c8u, res, 0x0u);
    }
}

void helper_WeaponEquipedAI_0327e478(void* self) {
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x1029e0d0u>("CatchBoomerang"));
}

void helper_HorseRiddenByNPCBase_032c1f04(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
            fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_HorseRiddenByNPCBase_032c28f0(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
            fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_DefWanderAI_032c2bec(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037e6024u, (reinterpret_cast<u8*>(self) + 0x18u), 0x2u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_HorseEscapeRouteRailAI_032d7120(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
            fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_HorseGoToEatAI_032d7d38(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
            fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_NPCTerrorAI_0332acd8(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
            fieldAt<be<u32>>(self, 0x20u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_EnvSeEmitPointRootAI_0350ef50(u32 self) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x102d4088u>("\xe5\x86\x8d\xe7\x94\x9f"),
                          0x0u);
    botw::abi::call<void>(0x0350eebcu, self);
}

void helper_EnvSeEmitPointRootAI_0350f024(u32 self) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x102d4090u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
    botw::abi::call<void>(0x0350ef90u, self);
}

void helper_HorseLoopTarget_03894b44(void* self, void* param_b) {
    auto* res =
        botw::abi::call<void*>(0x0314dba0u, static_cast<u32>(fieldAt<be<u32>>(param_b, 0xe8u)),
                               static_cast<u32>(fieldAt<be<u32>>(param_b, 0xe0u)));
    fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
}

u32 helper_HorseLoopTarget_03894e68(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        return 0x0u;
    } else {
        const u32 res = botw::abi::call<u32>(
            0x0313834cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
        if (res == 0) {
            return 0x0u;
        } else {
            auto* res_2 = botw::abi::call<void*>(
                0x0313834cu, static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
            return static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u));
        }
    }
}

BOTW_EXPORT(0x028b67c8, &helper_SiteBossLswordAttackRoot_028b67c8);
BOTW_EXPORT(0x028bc598, &helper_SiteBossLswordFireBallRoot_028bc598);
BOTW_EXPORT(0x028bfb38, &helper_SiteBossReaction_028bfb38);
BOTW_EXPORT(0x028bfb6c, &helper_SiteBossReaction_028bfb6c);
BOTW_EXPORT(0x028c25ac, &helper_SiteBossRecognizeRoot_028c25ac);
BOTW_EXPORT(0x028c2604, &helper_SiteBossRecognizeRoot_028c2604);
BOTW_EXPORT(0x028c442c, &helper_SiteBossReflectArrowRoot_028c442c);
BOTW_EXPORT(0x028c4b00, &helper_SiteBossReflectArrowRoot_028c4b00);
BOTW_EXPORT(0x028c5ed8, &helper_SiteBossRoot_028c5ed8);
BOTW_EXPORT(0x028d08b0, &helper_SiteBossSpearAttackRoot_028d08b0);
BOTW_EXPORT(0x028d23c8, &helper_SiteBossSpearAttackRoot_028d23c8);
BOTW_EXPORT(0x028d7bb4, &helper_SiteBossSpearLifeSelector_028d7bb4);
BOTW_EXPORT(0x028d7d60, &helper_SiteBossSpearLifeSelector_028d7d60);
BOTW_EXPORT(0x028d7db0, &helper_SiteBossSpearLifeSelector_028d7db0);
BOTW_EXPORT(0x028d80b8, &helper_SiteBossSpearLifeSelector_028d80b8);
BOTW_EXPORT(0x028d8178, &helper_SiteBossSpearLifeSelector_028d8178);
BOTW_EXPORT(0x028d81b0, &helper_SiteBossSpearLifeSelector_028d81b0);
BOTW_EXPORT(0x028d8dfc, &helper_SiteBossSpearThrow_028d8dfc);
BOTW_EXPORT(0x028dcb78, &helper_SiteBossSpearThrow_028dcb78);
BOTW_EXPORT(0x028de320, &helper_SiteBossSwordApproachRoot_028de320);
BOTW_EXPORT(0x028e13a4, &helper_SiteBossSwordIronPileRoot_028e13a4);
BOTW_EXPORT(0x028e17d8, &helper_SiteBossSwordIronPileRoot_028e17d8);
BOTW_EXPORT(0x028e1a5c, &helper_SiteBossSwordIronPileRoot_028e1a5c);
BOTW_EXPORT(0x028e7db4, &helper_SleepBedRoot_028e7db4);
BOTW_EXPORT(0x028eaa90, &helper_SnowOctarockBattle_028eaa90);
BOTW_EXPORT(0x028eace8, &helper_SnowOctarockBattle_028eace8);
BOTW_EXPORT(0x028eb01c, &helper_SnowOctarockBattle_028eb01c);
BOTW_EXPORT(0x028efe7c, &helper_StalEnemyReaction_028efe7c);
BOTW_EXPORT(0x028efedc, &helper_StalEnemyReaction_028efedc);
BOTW_EXPORT(0x028f1bc4, &helper_StalEnemyRoot_028f1bc4);
BOTW_EXPORT(0x028f236c, &helper_StalEnemyRoot_028f236c);
BOTW_EXPORT(0x028f2544, &helper_StalEnemyRoot_028f2544);
BOTW_EXPORT(0x028f27ac, &helper_StalEnemyRoot_028f27ac);
BOTW_EXPORT(0x028f2cac, &helper_StalEnemyRoot_028f2cac);
BOTW_EXPORT(0x028f5854, &helper_StalEnemyRoot_028f5854);
BOTW_EXPORT(0x028f655c, &helper_StalEnemySleep_028f655c);
BOTW_EXPORT(0x028f65f8, &helper_StalEnemySleep_028f65f8);
BOTW_EXPORT(0x028f6be0, &helper_StalGiantEnemyReaction_028f6be0);
BOTW_EXPORT(0x028f9850, &helper_StalGiantSleepNormal_028f9850);
BOTW_EXPORT(0x028f9d20, &helper_StalGiantSleepNormal_028f9d20);
BOTW_EXPORT(0x028f9db0, &helper_StalGiantSleepNormal_028f9db0);
BOTW_EXPORT(0x028f9f94, &helper_StalGiantSleepNormal_028f9f94);
BOTW_EXPORT(0x028fa1f8, &helper_StalGiantSleepNormal_028fa1f8);
BOTW_EXPORT(0x028fbd24, &helper_StalHeadPartRoot_028fbd24);
BOTW_EXPORT(0x028fcfc0, &helper_StalPartNormal_028fcfc0);
BOTW_EXPORT(0x028fd00c, &helper_StalPartNormal_028fd00c);
BOTW_EXPORT(0x028fd050, &helper_StalPartNormal_028fd050);
BOTW_EXPORT(0x02900d1c, &helper_StoneOctarockBattle_02900d1c);
BOTW_EXPORT(0x0290175c, &helper_StoneOctarockWait_0290175c);
BOTW_EXPORT(0x02901870, &helper_StoneOctarockWait_02901870);
BOTW_EXPORT(0x029018c0, &helper_StoneOctarockWait_029018c0);
BOTW_EXPORT(0x02901a44, &helper_StoneOctarockWait_02901a44);
BOTW_EXPORT(0x02902614, &helper_StoneShootEnemyBattle_02902614);
BOTW_EXPORT(0x02902774, &helper_StoneShootEnemyBattle_02902774);
BOTW_EXPORT(0x029037a0, &helper_StoneStickRoot_029037a0);
BOTW_EXPORT(0x029047cc, &helper_StunBossReaction_029047cc);
BOTW_EXPORT(0x0290481c, &helper_StunBossReaction_0290481c);
BOTW_EXPORT(0x0290482c, &helper_StunBossReaction_0290482c);
BOTW_EXPORT(0x0290483c, &helper_StunBossReaction_0290483c);
BOTW_EXPORT(0x0290484c, &helper_StunBossReaction_0290484c);
BOTW_EXPORT(0x02904fb0, &helper_StunWithDamageReaction_02904fb0);
BOTW_EXPORT(0x029050a8, &helper_StunWithDamageReaction_029050a8);
BOTW_EXPORT(0x02909120, &helper_SunazarashiRoot_02909120);
BOTW_EXPORT(0x02909178, &helper_SunazarashiRoot_02909178);
BOTW_EXPORT(0x0290959c, &helper_SunazarashiRoot_0290959c);
BOTW_EXPORT(0x029099ac, &helper_SunazarashiRoot_029099ac);
BOTW_EXPORT(0x0290d6e4, &helper_SwarmReaction_0290d6e4);
BOTW_EXPORT(0x0290db0c, &helper_SwarmReaction_0290db0c);
BOTW_EXPORT(0x0290e670, &helper_SwarmRoot_0290e670);
BOTW_EXPORT(0x0290fdd0, &helper_SwimEnemyFindPlayer_0290fdd0);
BOTW_EXPORT(0x02910118, &helper_SwimEnemyFindPlayer_02910118);
BOTW_EXPORT(0x0291019c, &helper_SwimEnemyFindPlayer_0291019c);
BOTW_EXPORT(0x02910220, &helper_SwimEnemyFindPlayer_02910220);
BOTW_EXPORT(0x029102dc, &helper_SwimEnemyFindPlayer_029102dc);
BOTW_EXPORT(0x02912918, &helper_SwimEnemyRoam_02912918);
BOTW_EXPORT(0x02912974, &helper_SwimEnemyRoam_02912974);
BOTW_EXPORT(0x029129e8, &helper_SwimEnemyRoam_029129e8);
BOTW_EXPORT(0x02913f48, &helper_SwitchElectric_02913f48);
BOTW_EXPORT(0x029141d4, &helper_SwitchElectric_029141d4);
BOTW_EXPORT(0x029141f0, &helper_SwitchElectric_029141f0);
BOTW_EXPORT(0x02915248, &helper_SwitchRightAndWrong_02915248);
BOTW_EXPORT(0x029152d0, &helper_SwitchRightAndWrong_029152d0);
BOTW_EXPORT(0x029152f8, &helper_SwitchRightAndWrong_029152f8);
BOTW_EXPORT(0x02915318, &helper_SwitchRightAndWrong_02915318);
BOTW_EXPORT(0x0291532c, &helper_SwitchRightAndWrong_0291532c);
BOTW_EXPORT(0x02915340, &helper_SwitchRightAndWrong_02915340);
BOTW_EXPORT(0x02915604, &helper_SwitchTimeLag_02915604);
BOTW_EXPORT(0x02915620, &helper_SwitchTimeLag_02915620);
BOTW_EXPORT(0x02915a4c, &helper_SwitchTimeLimited_02915a4c);
BOTW_EXPORT(0x02915a6c, &helper_SwitchTimeLimited_02915a6c);
BOTW_EXPORT(0x02915ea8, &helper_SwitchTimer_02915ea8);
BOTW_EXPORT(0x02915ec4, &helper_SwitchTimer_02915ec4);
BOTW_EXPORT(0x02915f6c, &helper_SwitchTimer_02915f6c);
BOTW_EXPORT(0x02915f88, &helper_SwitchTimer_02915f88);
BOTW_EXPORT(0x02917a20, &helper_SwitchWindHit_02917a20);
BOTW_EXPORT(0x02917a40, &helper_SwitchWindHit_02917a40);
BOTW_EXPORT(0x02917ea4, &helper_TargetAbsolutePos_02917ea4);
BOTW_EXPORT(0x029198b0, &helper_TargetAngerSelect_029198b0);
BOTW_EXPORT(0x02919b40, &helper_TargetAngerSelect_02919b40);
BOTW_EXPORT(0x02919f78, &helper_TargetAngerSelect_02919f78);
BOTW_EXPORT(0x02919fb4, &helper_TargetAngerSelect_02919fb4);
BOTW_EXPORT(0x0291c04c, &helper_TargetAttackAttitudeTgtSelect_0291c04c);
BOTW_EXPORT(0x0291c05c, &helper_TargetAttackAttitudeTgtSelect_0291c05c);
BOTW_EXPORT(0x0291df9c, &helper_TargetClimbSelect_0291df9c);
BOTW_EXPORT(0x0291dfac, &helper_TargetClimbSelect_0291dfac);
BOTW_EXPORT(0x0291eb9c, &helper_TargetDirLRSelect_0291eb9c);
BOTW_EXPORT(0x0291ebac, &helper_TargetDirLRSelect_0291ebac);
BOTW_EXPORT(0x0291ec5c, &helper_TargetDirLRSelect_0291ec5c);
BOTW_EXPORT(0x029208e0, &helper_TargetElevationGapSelect_029208e0);
BOTW_EXPORT(0x02921018, &helper_TargetExistSelect_02921018);
BOTW_EXPORT(0x0292107c, &helper_TargetExistSelect_0292107c);
BOTW_EXPORT(0x02922c60, &helper_TargetInFanAreaSelect_02922c60);
BOTW_EXPORT(0x02922cac, &helper_TargetInFanAreaSelect_02922cac);
BOTW_EXPORT(0x02922ccc, &helper_TargetInFanAreaSelect_02922ccc);
BOTW_EXPORT(0x02926780, &helper_TargetLostCheck_02926780);
BOTW_EXPORT(0x0292a738, &helper_TargetPosAnchorOffsetTarget_0292a738);
BOTW_EXPORT(0x0292dbf4, &helper_TargetPosOnNavFaceSelect_0292dbf4);
BOTW_EXPORT(0x0292f348, &helper_TargetPosTracking_0292f348);
BOTW_EXPORT(0x0293447c, &helper_TemperatureRandSelect_0293447c);
BOTW_EXPORT(0x029384a4, &helper_Towing_029384a4);
BOTW_EXPORT(0x0293a084, &helper_Towing_0293a084);
BOTW_EXPORT(0x0293cb50, &helper_TreasureBox_0293cb50);
BOTW_EXPORT(0x0293cd58, &helper_TreasureBox_0293cd58);
BOTW_EXPORT(0x0293dd18, &helper_TreasureBox_0293dd18);
BOTW_EXPORT(0x0293f29c, &helper_TreasureSpot_0293f29c);
BOTW_EXPORT(0x0293f320, &helper_TreasureSpot_0293f320);
BOTW_EXPORT(0x02945d9c, &helper_TwnObjDlcFlightTrainingTarget_02945d9c);
BOTW_EXPORT(0x02945de8, &helper_TwnObjDlcFlightTrainingTarget_02945de8);
BOTW_EXPORT(0x02945fe8, &helper_TwnObjDlcFlightTrainingTarget_02945fe8);
BOTW_EXPORT(0x02946034, &helper_TwnObjDlcFlightTrainingTarget_02946034);
BOTW_EXPORT(0x029460b8, &helper_TwnObjDlcFlightTrainingTarget_029460b8);
BOTW_EXPORT(0x02949504, &helper_UnarmedEnemyNoiseTarget_02949504);
BOTW_EXPORT(0x0294abdc, &helper_UnarmedEnemyNoiseTarget_0294abdc);
BOTW_EXPORT(0x0294ac38, &helper_UnarmedEnemyNoiseTarget_0294ac38);
BOTW_EXPORT(0x0295bb34, &helper_VacuumedBombDamageSelect_0295bb34);
BOTW_EXPORT(0x0295bce8, &helper_VacuumedBombDamageSelect_0295bce8);
BOTW_EXPORT(0x0295fb40, &helper_ViewMove_0295fb40);
BOTW_EXPORT(0x02963728, &helper_ViewWaitWithInstDynActor_02963728);
BOTW_EXPORT(0x029663f0, &helper_WaitNearTarget_029663f0);
BOTW_EXPORT(0x02969d80, &helper_WarpSafeTagRoot_02969d80);
BOTW_EXPORT(0x0296bfdc, &helper_WaterSurface_0296bfdc);
BOTW_EXPORT(0x0296c01c, &helper_WaterSurface_0296c01c);
BOTW_EXPORT(0x0296c5cc, &helper_WaterSurface4RemainsLava_0296c5cc);
BOTW_EXPORT(0x02976b60, &helper_WillBallFollowAttackWithDynAng_02976b60);
BOTW_EXPORT(0x02977798, &helper_WillBallOperated_02977798);
BOTW_EXPORT(0x0297df30, &helper_WithoutWeaponArrow_0297df30);
BOTW_EXPORT(0x0297e1b8, &helper_WithoutWeaponArrow_0297e1b8);
BOTW_EXPORT(0x0297e210, &helper_WithoutWeaponArrow_0297e210);
BOTW_EXPORT(0x0297e644, &helper_WizzrobeBlownOff_0297e644);
BOTW_EXPORT(0x0297e66c, &helper_WizzrobeBlownOff_0297e66c);
BOTW_EXPORT(0x0297e684, &helper_WizzrobeBlownOff_0297e684);
BOTW_EXPORT(0x0297e824, &helper_WizzrobeBlownOff_0297e824);
BOTW_EXPORT(0x0297e83c, &helper_WizzrobeBlownOff_0297e83c);
BOTW_EXPORT(0x0297e854, &helper_WizzrobeBlownOff_0297e854);
BOTW_EXPORT(0x02983270, &helper_WizzrobeCombat_02983270);
BOTW_EXPORT(0x029839fc, &helper_WizzrobeCombatMove_029839fc);
BOTW_EXPORT(0x02988b54, &helper_WizzrobeRoot_02988b54);
BOTW_EXPORT(0x0298e170, &helper_WolfLinkBattleRoot_0298e170);
BOTW_EXPORT(0x02994e40, &helper_WolfLinkNormalRoot_02994e40);
BOTW_EXPORT(0x02995644, &helper_WolfLinkNormalRoot_02995644);
BOTW_EXPORT(0x029983dc, &helper_WolfLinkNormalRoot_029983dc);
BOTW_EXPORT(0x02998424, &helper_WolfLinkNormalRoot_02998424);
BOTW_EXPORT(0x0299c370, &helper_WolfLinkRoot_0299c370);
BOTW_EXPORT(0x0299c580, &helper_WolfLinkRoot_0299c580);
BOTW_EXPORT(0x0299c718, &helper_WolfLinkRoot_0299c718);
BOTW_EXPORT(0x0299c798, &helper_WolfLinkRoot_0299c798);
BOTW_EXPORT(0x0299c7d8, &helper_WolfLinkRoot_0299c7d8);
BOTW_EXPORT(0x0299e8e0, &helper_WolfLinkSeqAttack_0299e8e0);
BOTW_EXPORT(0x0299e948, &helper_WolfLinkSeqAttack_0299e948);
BOTW_EXPORT(0x029a0a30, &helper_WolfLinkWarp_029a0a30);
BOTW_EXPORT(0x029a0a78, &helper_WolfLinkWarp_029a0a78);
BOTW_EXPORT(0x029a1acc, &helper_WolfLinkWarp_029a1acc);
BOTW_EXPORT(0x029a2328, &helper_WolfLinkWarp_029a2328);
BOTW_EXPORT(0x029a23c4, &helper_WolfLinkWarp_029a23c4);
BOTW_EXPORT(0x029a33d4, &helper_YunBoCannon_029a33d4);
BOTW_EXPORT(0x029a375c, &helper_YunBoCannon_029a375c);
BOTW_EXPORT(0x029a452c, &helper_YunBoCannonBallRoot_029a452c);
BOTW_EXPORT(0x029aa0d0, &helper_ZoraHeroRelicBattleRidePlayer_029aa0d0);
BOTW_EXPORT(0x029aa128, &helper_ZoraHeroRelicBattleRidePlayer_029aa128);
BOTW_EXPORT(0x029aa1a8, &helper_ZoraHeroRelicBattleRidePlayer_029aa1a8);
BOTW_EXPORT(0x029aa728, &helper_ZoraHeroRelicBattleRidePlayer_029aa728);
BOTW_EXPORT(0x029ab5a8, &helper_ZoraHeroRelicBattleRoot_029ab5a8);
BOTW_EXPORT(0x029ac918, &helper_ZoraHeroWarp2Player_029ac918);
BOTW_EXPORT(0x02bfaf10, &helper_CameraBow_02bfaf10);
BOTW_EXPORT(0x02bfbd78, &helper_CameraEditRoot_02bfbd78);
BOTW_EXPORT(0x02bfc3c4, &helper_CameraEventReturnSavePoint_02bfc3c4);
BOTW_EXPORT(0x02bfeb5c, &helper_CameraEventTalkAIRet_02bfeb5c);
BOTW_EXPORT(0x02bfeb80, &helper_CameraEventTalkAIRet_02bfeb80);
BOTW_EXPORT(0x02bfecd4, &helper_CameraEventTalkAIRet_02bfecd4);
BOTW_EXPORT(0x02bff454, &helper_CameraGameRoot_02bff454);
BOTW_EXPORT(0x02bffc94, &helper_CameraRoot_02bffc94);
BOTW_EXPORT(0x02bfffd0, &helper_CameraRoot_02bfffd0);
BOTW_EXPORT(0x02c000a0, &helper_CameraRoot_02c000a0);
BOTW_EXPORT(0x02c000b0, &helper_CameraRoot_02c000b0);
BOTW_EXPORT(0x02c000c8, &helper_CameraRoot_02c000c8);
BOTW_EXPORT(0x02c00928, &helper_CameraRoot_02c00928);
BOTW_EXPORT(0x02c0195c, &helper_CameraRoot_02c0195c);
BOTW_EXPORT(0x02c021a8, &helper_CameraTool_02c021a8);
BOTW_EXPORT(0x02c021bc, &helper_CameraTool_02c021bc);
BOTW_EXPORT(0x02d053a8, &helper_PlayerDead_02d053a8);
BOTW_EXPORT(0x02d054a0, &helper_PlayerDead_02d054a0);
BOTW_EXPORT(0x02d0cc00, &helper_PlayerNormal_02d0cc00);
BOTW_EXPORT(0x02d0e0e4, &helper_PlayerNormal_02d0e0e4);
BOTW_EXPORT(0x02d0e16c, &helper_PlayerNormal_02d0e16c);
BOTW_EXPORT(0x02d0e1f4, &helper_PlayerNormal_02d0e1f4);
BOTW_EXPORT(0x02d12dac, &helper_PlayerNormal_02d12dac);
BOTW_EXPORT(0x02d143e0, &helper_PlayerNormal_02d143e0);
BOTW_EXPORT(0x02d14468, &helper_PlayerNormal_02d14468);
BOTW_EXPORT(0x02d16114, &helper_PlayerNormal_02d16114);
BOTW_EXPORT(0x02d1649c, &helper_PlayerNormal_02d1649c);
BOTW_EXPORT(0x02d217e0, &helper_PlayerNormal_02d217e0);
BOTW_EXPORT(0x02d218ec, &helper_PlayerNormal_02d218ec);
BOTW_EXPORT(0x02d2b610, &helper_PlayerNormal_02d2b610);
BOTW_EXPORT(0x02d2b89c, &helper_PlayerNormal_02d2b89c);
BOTW_EXPORT(0x02d2f798, &helper_PlayerSit_02d2f798);
BOTW_EXPORT(0x02d32c20, &helper_PlayerZoraRide_02d32c20);
BOTW_EXPORT(0x02d32e08, &helper_PlayerZoraRide_02d32e08);
BOTW_EXPORT(0x02d331b4, &helper_PlayerZoraRide_02d331b4);
BOTW_EXPORT(0x02d33208, &helper_PlayerZoraRide_02d33208);
BOTW_EXPORT(0x02d33580, &helper_PlayerZoraRide_02d33580);
BOTW_EXPORT(0x02d335e8, &helper_PlayerZoraRide_02d335e8);
BOTW_EXPORT(0x02d33650, &helper_PlayerZoraRide_02d33650);
BOTW_EXPORT(0x02d33b3c, &helper_PlayerZoraRide_02d33b3c);
BOTW_EXPORT(0x02d33b54, &helper_PlayerZoraRide_02d33b54);
BOTW_EXPORT(0x02d33b6c, &helper_PlayerZoraRide_02d33b6c);
BOTW_EXPORT(0x02d33b84, &helper_PlayerZoraRide_02d33b84);
BOTW_EXPORT(0x02d33b9c, &helper_PlayerZoraRide_02d33b9c);
BOTW_EXPORT(0x02d33bb4, &helper_PlayerZoraRide_02d33bb4);
BOTW_EXPORT(0x02d33c5c, &helper_PlayerZoraRide_02d33c5c);
BOTW_EXPORT(0x02d34434, &helper_PlayerZoraRide_02d34434);
BOTW_EXPORT(0x02d3535c, &helper_PlayerZoraRide_02d3535c);
BOTW_EXPORT(0x02d35aa0, &helper_PlayerZoraRide_02d35aa0);
BOTW_EXPORT(0x02d37764, &helper_PlayerZoraRide_02d37764);
BOTW_EXPORT(0x02d377bc, &helper_PlayerZoraRide_02d377bc);
BOTW_EXPORT(0x02d379a4, &helper_PlayerZoraRide_02d379a4);
BOTW_EXPORT(0x02d37e38, &helper_PlayerZoraRide_02d37e38);
BOTW_EXPORT(0x02d37f68, &helper_PlayerZoraRide_02d37f68);
BOTW_EXPORT(0x02d38694, &helper_PlayerZoraRide_02d38694);
BOTW_EXPORT(0x02d386ec, &helper_PlayerZoraRide_02d386ec);
BOTW_EXPORT(0x02d38760, &helper_PlayerZoraRide_02d38760);
BOTW_EXPORT(0x02d3886c, &helper_PlayerZoraRide_02d3886c);
BOTW_EXPORT(0x02d42ab0, &helper_PlayerZoraRide_02d42ab0);
BOTW_EXPORT(0x02d42b08, &helper_PlayerZoraRide_02d42b08);
BOTW_EXPORT(0x02d43008, &helper_PlayerZoraRide_02d43008);
BOTW_EXPORT(0x02d430a4, &helper_PlayerZoraRide_02d430a4);
BOTW_EXPORT(0x031593ec, &helper_Fork2AI_031593ec);
BOTW_EXPORT(0x0327105c, &helper_BasicStatusRoot_0327105c);
BOTW_EXPORT(0x032712e4, &helper_BasicStatusRoot_032712e4);
BOTW_EXPORT(0x03271c88, &helper_EventTagRootAI_03271c88);
BOTW_EXPORT(0x03271d90, &helper_EventTagRootAI_03271d90);
BOTW_EXPORT(0x03271e44, &helper_EventTagRootAI_03271e44);
BOTW_EXPORT(0x032721e8, &helper_EventTagRootAI_032721e8);
BOTW_EXPORT(0x03272d90, &helper_OptionalWeaponAI_03272d90);
BOTW_EXPORT(0x032741b0, &helper_OptionalWeaponAI_032741b0);
BOTW_EXPORT(0x03274cc4, &helper_OptionalWeaponAI_03274cc4);
BOTW_EXPORT(0x0327658c, &helper_SoundTriggerTag_0327658c);
BOTW_EXPORT(0x03277244, &helper_SoundTriggerTag_03277244);
BOTW_EXPORT(0x03277840, &helper_TimelineAI_03277840);
BOTW_EXPORT(0x032778b8, &helper_TimelineAI_032778b8);
BOTW_EXPORT(0x03277914, &helper_TimelineAI_03277914);
BOTW_EXPORT(0x0327857c, &helper_TimelineAI_0327857c);
BOTW_EXPORT(0x0327a5d4, &helper_WeaponEquipedAI_0327a5d4);
BOTW_EXPORT(0x0327a894, &helper_WeaponEquipedAI_0327a894);
BOTW_EXPORT(0x0327a910, &helper_WeaponEquipedAI_0327a910);
BOTW_EXPORT(0x0327ad98, &helper_WeaponEquipedAI_0327ad98);
BOTW_EXPORT(0x0327b0a8, &helper_WeaponEquipedAI_0327b0a8);
BOTW_EXPORT(0x0327b138, &helper_WeaponEquipedAI_0327b138);
BOTW_EXPORT(0x0327b1dc, &helper_WeaponEquipedAI_0327b1dc);
BOTW_EXPORT(0x0327c1d4, &helper_WeaponEquipedAI_0327c1d4);
BOTW_EXPORT(0x0327e3f8, &helper_WeaponEquipedAI_0327e3f8);
BOTW_EXPORT(0x0327e438, &helper_WeaponEquipedAI_0327e438);
BOTW_EXPORT(0x0327e478, &helper_WeaponEquipedAI_0327e478);
BOTW_EXPORT(0x032c1f04, &helper_HorseRiddenByNPCBase_032c1f04);
BOTW_EXPORT(0x032c28f0, &helper_HorseRiddenByNPCBase_032c28f0);
BOTW_EXPORT(0x032c2bec, &helper_DefWanderAI_032c2bec);
BOTW_EXPORT(0x032d7120, &helper_HorseEscapeRouteRailAI_032d7120);
BOTW_EXPORT(0x032d7d38, &helper_HorseGoToEatAI_032d7d38);
BOTW_EXPORT(0x0332acd8, &helper_NPCTerrorAI_0332acd8);
BOTW_EXPORT(0x0350ef50, &helper_EnvSeEmitPointRootAI_0350ef50);
BOTW_EXPORT(0x0350f024, &helper_EnvSeEmitPointRootAI_0350f024);
BOTW_EXPORT(0x03894b44, &helper_HorseLoopTarget_03894b44);
BOTW_EXPORT(0x03894e68, &helper_HorseLoopTarget_03894e68);

} // namespace uking::ai
