// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_AddSwarmMove_024c2e20(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    virtualCall<void>(self, 0xcu, 33u, local_buf.ptr());
    botw::abi::call<void>(0x029505e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          local_buf.ptr());
    return;
}

u32 helper_AnimalRoam_024dc7b0(void* self, void* param_b) {
    if (param_b == 0) {
        return 0x0u;
    } else {
        auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        if (res == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(res) + 0x198u));
            fieldAt<be<u32>>(param_b, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x15cu));
            fieldAt<be<u32>>(param_b, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x160u));
            fieldAt<be<u32>>(param_b, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x164u));
            botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(res) + 0x198u));
            return 0x1u;
        }
    }
}

void helper_AppearFromTarget_024e13c8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x6c0u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfffdffffu);
    virtualCall<void>(self, 0xcu, 37u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b);
    botw::abi::call<void>(0x0339dfccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x037986e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0x20u,
                          0x34u, 0x24e196cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6b8u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cbb84u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100cbb7cu>("\346\271\247\345\207\272"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0)) {
        botw::abi::call<void>(
            0x034bfe18u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u, 0x0u,
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u)));
    }
    botw::abi::call<void>(0x0339e0c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x10549dd0u);
    botw::abi::call<void>(0x0339e1a4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x10549dd0u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0x20u,
                          0x34u, 0x24e1a08u, 0x0u);
    return;
}

u32 helper_AssassinRoot_02502c4c(u32 self) {
    const u32 res = botw::abi::call<u32>(0x02502adcu, self);
    u32 phi_3 = 0u;
    if (res != 0) {
        phi_3 = 0x1u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x02502bc8u, self);
        phi_3 = res_2;
    }
    return phi_3;
}

u32 helper_BowShoot_02527614(u32 self, void* param_b) {
    if (param_b == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x448u)) == 0) {
            return 0x0u;
        } else {
            auto* res = botw::abi::call<void*>(
                0x032a1a80u, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x448u)), 0x0u);
            if (res == 0) {
                return 0x0u;
            } else {
                const u32 res_2 =
                    virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(res, 0xcu)), 0x0u, 15u,
                                     static_cast<u32>(fieldAt<be<u32>>(res, 0x1fcu)));
                if (res_2 == 0) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}

u32 helper_ChildDeviceReflectArrow_02540078(u32 self, void* param_b, u32 param_c) {
    auto* res = botw::abi::call<void*>(0x030ec10cu, self, param_c, 0x4u, 0x1u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x0u;
    } else {
        fieldAt<u8>(res, 0x0u) = static_cast<u8>(fieldAt<u8>(param_b, 0x0u));
        phi_2 = 0x1u;
    }
    return phi_2;
}

void helper_ChuchuTypeSelect_025462cc(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    virtualCall<void>(self, 0xcu, 33u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2547620u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100db560u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100db56cu>("\350\277\221\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25476bcu, 0x0u);
    return;
}

u32 helper_CookPotRoot_02555c64(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x0u;
    } else {
        phi_2 = (((fieldAt<u8>(res, 0x88u) ^ 0x2u) == 0u
                      ? 32u
                      : static_cast<u32>(__builtin_clz((fieldAt<u8>(res, 0x88u) ^ 0x2u)))) >>
                 0x5u);
    }
    return phi_2;
}

void helper_DragonRoot_0257b0e0(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    botw::abi::call<void>(0x025544ccu, self, 0.100000001f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    botw::abi::call<void>(0x02554d5cu, self, 0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    virtualCall<void>(self, 0xcu, 39u, -1.0f);
    return;
}

u32 helper_DrawnSwordBowSelect_02581364(u32 self) {
    const u32 res = botw::abi::call<u32>(0x025811b4u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x02581238u, self);
        u32 phi_3 = 0u;
        if (res_2 == 0) {
            phi_3 = 0x2u;
        } else {
            phi_3 = 0x1u;
        }
        return phi_3;
    } else {
        return 0x0u;
    }
}

void helper_DungeonRotateTag4FireApp_025883a8(void* self) {
    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    virtualCall<void>(self, 0xcu, 42u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e5dd4u>("\345\276\205\346\251\237"),
                          0x0u);
    return;
}

void helper_DungeonRotateTag4FireApp_025883fc(void* self) {
    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) != 0) {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u))) != 2) {
        } else {
        }
        virtualCall<void>(self, 0xcu, 42u);
        botw::abi::call<void>(0x02589d50u, self);
    } else {
        virtualCall<void>(self, 0xcu, 42u);
        botw::abi::call<void>(0x02589d50u, self);
    }
    return;
}

void helper_DungeonRotateTag4WindApp_02589614(void* self) {
    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    virtualCall<void>(self, 0xcu, 42u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
    botw::abi::call<void>(0x02589d40u, self);
    return;
}

void helper_DungeonRotateTag4WindApp_0258965c(void* self) {
    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    virtualCall<void>(self, 0xcu, 42u);
    botw::abi::call<void>(0x02589d50u, self);
    return;
}

void helper_EnemyBaseArrowAttack_02595354(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    virtualCall<void>(self, 0xcu, 38u, res, param_b);
    return;
}

void helper_EnemyBattle_025975ac(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2597d20u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e83f8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e8404u>("\346\210\246\351\227\230\346\272\226\345\202\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2597dbcu, 0x0u);
    return;
}

void helper_EnemyBattle_0259766c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2597d20u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e8414u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    virtualCall<void>(self, 0xcu, 42u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e8420u>("\346\210\246\351\227\230\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2597dbcu, 0x0u);
    return;
}

u32 helper_EnemyDefaultReaction_025a1e94(u32 self, void* param_b) {
    const u32 res = virtualCall<u32>(param_b, 0x1cu, 6u);
    return (((res ^ 0x1u) == 0u ? 32u : static_cast<u32>(__builtin_clz((res ^ 0x1u)))) >> 0x5u);
}

u32 helper_EnemyNoiseTarget_025bf414(void* self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x0378db34u, param_b);
    u32 phi_3 = 0u;
    if (res == 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(
            0x02b68d54u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), param_b,
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)));
        phi_3 = res_2;
    }
    return phi_3;
}

u32 helper_EnemyNoiseTarget_025c463c(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 =
        botw::abi::call<u32>(0x0294bf4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return virtualCall<u32>(self, 0xcu, 44u, res, res_2, param_b);
}

u32 helper_EnemyNoiseTarget_025c5278(void* self, void* param_b, u32 param_c, void* param_d) {
    const u32 res = virtualCall<u32>(self, 0xcu, 50u);
    const u32 res_2 = botw::abi::call<u32>(0x025c4fbcu, self, res, param_c,
                                           static_cast<u32>(fieldAt<be<u32>>(param_d, 0x4u)),
                                           (reinterpret_cast<u8*>(param_d) + 0x8u));
    if (res_2 == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x025c5248u, param_b, res_2);
        if ((static_cast<u16>(fieldAt<be<u16>>(param_d, 0x8u)) & 0x4u) == 0) {
            fieldAt<u8>(param_b, 0x40u) =
                static_cast<u8>((fieldAt<u8>(param_b, 0x40u) & 0xfffffffeu));
            return 0x1u;
        } else {
            fieldAt<u8>(param_b, 0x40u) = static_cast<u8>((fieldAt<u8>(param_b, 0x40u) | 0x1u));
            return 0x1u;
        }
    }
}

void helper_EnemyNoiseTarget_025c7b60(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(self, 0x28cu) =
        (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffff7u);
    botw::abi::call<void>(0x025c2df8u, self);
    virtualCall<void>(self, 0xcu, 40u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
    fieldAt<be<f32>>(self, 0x24cu) = 0.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25cb524u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    virtualCall<void>(self, 0xcu, 47u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed9f4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ed9ecu>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25cb5c0u, 0x0u);
    return;
}

u32 helper_EnemyNoiseTarget_025c8374(void* self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x02b62a40u);
    const u32 res_2 = botw::abi::call<u32>(0x02b62ba8u);
    return virtualCall<u32>(self, 0xcu, 44u, res, res_2, param_b);
}

u32 helper_EnemyNoiseTarget_025c83e4(void* self, u32 param_b, u32 param_c, u32 param_d) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    if (param_d != 0) {
        const u32 res = botw::abi::call<u32>(0x0378db34u, param_c);
        if (res == 0) {
            return 0x0u;
        } else {
            const u32 res_2 = virtualCall<u32>(self, 0xcu, 45u, param_b, param_c);
            if (res_2 != 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    } else {
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 45u, local_buf.ptr(), param_c);
        if (res_3 == 0) {
            return 0x1u;
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x0378db34u, param_c);
            if (res_4 == 0) {
                return 0x0u;
            } else {
                const u32 res_5 = virtualCall<u32>(self, 0xcu, 45u, param_b, param_c);
                if (res_5 != 0) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}

void helper_EnemyNoiseTarget_025c8b40(void* self) {
    fieldAt<be<u32>>(self, 0x28cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) | 0x4u);
    f32 fphi = 0.0f;
    if (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x290u)), 0x0u)) >
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u)) +
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u)))) {
        fphi = static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u));
    } else {
        fphi =
            (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x290u)), 0x0u)) *
             0.5f);
    }
    fieldAt<be<f32>>(self, 0x294u) = (-fphi);
    return;
}

u32 helper_EnemyRangeKeepMove_025db420(u32 self, void* param_b, u32 param_c) {
    auto* res = botw::abi::call<void*>(0x030ec10cu, self, param_c, 0x1u, 0x1u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x0u;
    } else {
        fieldAt<be<u32>>(res, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
        phi_2 = 0x1u;
    }
    return phi_2;
}

u32 helper_EnemyRangeKeepSwimMove_025dda88(u32 self, void* param_b, u32 param_c) {
    auto* res = botw::abi::call<void*>(0x030ec10cu, self, param_c, 0x1u, 0x1u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x0u;
    } else {
        fieldAt<be<u32>>(res, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
        phi_2 = 0x1u;
    }
    return phi_2;
}

BOTW_EXPORT(0x024c2e20, &helper_AddSwarmMove_024c2e20);
BOTW_EXPORT(0x024dc7b0, &helper_AnimalRoam_024dc7b0);
BOTW_EXPORT(0x024e13c8, &helper_AppearFromTarget_024e13c8);
BOTW_EXPORT(0x02502c4c, &helper_AssassinRoot_02502c4c);
BOTW_EXPORT(0x02527614, &helper_BowShoot_02527614);
BOTW_EXPORT(0x02540078, &helper_ChildDeviceReflectArrow_02540078);
BOTW_EXPORT(0x025462cc, &helper_ChuchuTypeSelect_025462cc);
BOTW_EXPORT(0x02555c64, &helper_CookPotRoot_02555c64);
BOTW_EXPORT(0x0257b0e0, &helper_DragonRoot_0257b0e0);
BOTW_EXPORT(0x02581364, &helper_DrawnSwordBowSelect_02581364);
BOTW_EXPORT(0x025883a8, &helper_DungeonRotateTag4FireApp_025883a8);
BOTW_EXPORT(0x025883fc, &helper_DungeonRotateTag4FireApp_025883fc);
BOTW_EXPORT(0x02589614, &helper_DungeonRotateTag4WindApp_02589614);
BOTW_EXPORT(0x0258965c, &helper_DungeonRotateTag4WindApp_0258965c);
BOTW_EXPORT(0x02595354, &helper_EnemyBaseArrowAttack_02595354);
BOTW_EXPORT(0x025975ac, &helper_EnemyBattle_025975ac);
BOTW_EXPORT(0x0259766c, &helper_EnemyBattle_0259766c);
BOTW_EXPORT(0x025a1e94, &helper_EnemyDefaultReaction_025a1e94);
BOTW_EXPORT(0x025bf414, &helper_EnemyNoiseTarget_025bf414);
BOTW_EXPORT(0x025c463c, &helper_EnemyNoiseTarget_025c463c);
BOTW_EXPORT(0x025c5278, &helper_EnemyNoiseTarget_025c5278);
BOTW_EXPORT(0x025c7b60, &helper_EnemyNoiseTarget_025c7b60);
BOTW_EXPORT(0x025c8374, &helper_EnemyNoiseTarget_025c8374);
BOTW_EXPORT(0x025c83e4, &helper_EnemyNoiseTarget_025c83e4);
BOTW_EXPORT(0x025c8b40, &helper_EnemyNoiseTarget_025c8b40);
BOTW_EXPORT(0x025db420, &helper_EnemyRangeKeepMove_025db420);
BOTW_EXPORT(0x025dda88, &helper_EnemyRangeKeepSwimMove_025dda88);

} // namespace uking::ai
