// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

u32 helper_ai_02589f98(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048bb78u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048bb78u>() = 1u;
        botw::global_at<be<u32>, 0x1048bb7cu>() = 0x100e6360u;
    }
    if (param_b != 0x1048bb7cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x100e6350u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x100e6340u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02591e4c(void* self) {
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) >= 0) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const u32 res_2 =
            botw::abi::call<u32>(0x0294ee18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const u32 res_3 = botw::abi::call<u32>(0x0294e318u, tmp_1);
        u32 val_6 = 1u;
        if (!(res_3 == 0u)) {
            const u32 res_4 = virtualCall<u32>(self, 0xcu, 41u, res_2);
            u32 val_5 = 1u;
            if (!(res_4 != 0u)) {
                val_5 = 0u;
            }
            val_6 = val_5;
        }
        return (val_6 & 0xffu);
    } else {
        const u32 res_8 =
            botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        return ((res_8 ^ 0x1u) & 0xffu);
    }
}

void helper_ai_02599210(void* self, u32 param_b) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100e89f8u;
        ptr_val_3 = tmp_1;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                u32 val_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x83cu));
                if (!(param_b >= static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x838u)))) {
                    val_5 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x83cu)) +
                             static_cast<u32>(static_cast<s32>(param_b) * 12));
                }
                botw::abi::call<void>(0x0378da14u, val_5);
                const u32 tmp_6 = (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0xa08u)) &
                                   ~((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))));
                fieldAt<u8>(ptr_val_3, 0xa08u) = static_cast<u8>(tmp_6);
            }
        }
    }
    return;
}

u32 helper_ai_025db98c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104877e8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104877e8u>() = 1u;
        botw::global_at<be<u32>, 0x104877e4u>() = 0x100efc98u;
    }
    if (param_b != 0x104877e4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104877e0u>()) != 0u)) {
            botw::global_at<be<u32>, 0x104877e0u>() = 1u;
            botw::global_at<be<u32>, 0x104877dcu>() = 0x100efca8u;
        }
        u32 val_2 = 0u;
        if (param_b != 0x104877dcu) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x100efc68u;
            }
            val_2 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_2 = 1u;
        }
        return (val_2 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_025dbad4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b3d0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b3d0u>() = 1u;
        botw::global_at<be<u32>, 0x1048b3d4u>() = 0x100efcf8u;
    }
    if (param_b != 0x1048b3d4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b3e0u>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048b3e0u>() = 1u;
            botw::global_at<be<u32>, 0x1048b3e4u>() = 0x100efca8u;
        }
        u32 val_2 = 0u;
        if (param_b != 0x1048b3e4u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x100efc68u;
            }
            val_2 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_2 = 1u;
        }
        return (val_2 & 0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_025e9c94(void* self, u32 param_b) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f18d8u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x0201975cu, ptr_val_2,
                                      (reinterpret_cast<u8*>(self) + 0x3cu));
                botw::abi::call<void>(0x020195d8u, ptr_val_2, param_b);
            }
        }
    }
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x3cu), param_b);
    return;
}

u32 helper_ai_0263abfc(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488980u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10488980u>() = 1u;
        botw::global_at<be<u32>, 0x10488984u>() = 0x100fd070u;
    }
    if (param_b != 0x10488984u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488988u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10488988u>() = 1u;
            botw::global_at<be<u32>, 0x1048898cu>() = 0x100fd080u;
        }
        u32 val_2 = 0u;
        if (param_b != 0x1048898cu) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x100fd040u;
            }
            val_2 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_2 = 1u;
        }
        return (val_2 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0269b34c(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1010bd20u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_6 = 0u;
            if (!(ptr_val_2 == nullptr)) {
                const u32 res_4 = botw::abi::call<u32>(0x02007a2cu, ptr_val_2);
                u32 val_5 = 0u;
                if (!(res_4 != 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            return (val_6 & 0xffu);
        }
    }
}

u32 helper_ai_026d6084(void* self, f32 fparam_1) {
    const u32 res_1 = botw::abi::call<u32>(0x026d5e78u, self);
    if (res_1 == 0u) {
        const u32 res_2 = botw::abi::call<u32>(0x026d72bcu, self, static_cast<f32>(fparam_1));
        return res_2;
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x026d72bcu, self, static_cast<f32>(fparam_1));
        u32 val_6 = 0u;
        if (!(res_3 == 0u)) {
            const u32 res_4 = botw::abi::call<u32>(
                0x02957ee8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u,
                static_cast<f32>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u))));
            u32 val_5 = 0u;
            if (!(res_4 != 0u)) {
                val_5 = 1u;
            }
            val_6 = val_5;
        }
        return (val_6 & 0xffu);
    }
}

void helper_ai_02709c74(void* self, u32 param_b) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011ae08u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x0201975cu, ptr_val_2,
                                      (reinterpret_cast<u8*>(self) + 0x8cu));
                botw::abi::call<void>(0x020195d8u, ptr_val_2, param_b);
            }
        }
    }
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x8cu), param_b);
    return;
}

void helper_ai_0270c0b8(void* self, u32 param_b) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011ae08u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x0201975cu, ptr_val_2,
                                      (reinterpret_cast<u8*>(self) + 0x98u));
                botw::abi::call<void>(0x020195d8u, ptr_val_2, param_b);
            }
        }
    }
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x98u), param_b);
    return;
}

u32 helper_ai_02713e68(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c48u>() = 1u;
        botw::global_at<be<u32>, 0x10487c4cu>() = 0x1011b350u;
    }
    if (param_b != 0x10487c4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10487c50u>() = 1u;
            botw::global_at<be<u32>, 0x10487c54u>() = 0x1011b3a0u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10487c54u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x1011b2c0u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0272f508(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c48u>() = 1u;
        botw::global_at<be<u32>, 0x10487c4cu>() = 0x1011f684u;
    }
    if (param_b != 0x10487c4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10487c50u>() = 1u;
            botw::global_at<be<u32>, 0x10487c54u>() = 0x1011f6a4u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10487c54u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x1011f614u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02760210(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x101269f0u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_6 = 0u;
            if (!(ptr_val_2 == nullptr)) {
                const u32 res_4 = botw::abi::call<u32>(0x024a7224u, ptr_val_2);
                u32 val_5 = 0u;
                if (!(res_4 == 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            return (val_6 & 0xffu);
        }
    }
}

u32 helper_ai_0277fe54(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048bc40u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048bc40u>() = 1u;
        botw::global_at<be<u32>, 0x1048bc44u>() = 0x1012b538u;
    }
    if (param_b != 0x1048bc44u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x1012b528u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x1012b518u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027840d4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104877e8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104877e8u>() = 1u;
        botw::global_at<be<u32>, 0x104877e4u>() = 0x1012b96cu;
    }
    if (param_b != 0x104877e4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104877e0u>()) != 0u)) {
            botw::global_at<be<u32>, 0x104877e0u>() = 1u;
            botw::global_at<be<u32>, 0x104877dcu>() = 0x1012b97cu;
        }
        u32 val_2 = 0u;
        if (param_b != 0x104877dcu) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x1012b93cu;
            }
            val_2 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_2 = 1u;
        }
        return (val_2 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0278421c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b3d0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b3d0u>() = 1u;
        botw::global_at<be<u32>, 0x1048b3d4u>() = 0x1012b9ccu;
    }
    if (param_b != 0x1048b3d4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b3e0u>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048b3e0u>() = 1u;
            botw::global_at<be<u32>, 0x1048b3e4u>() = 0x1012b97cu;
        }
        u32 val_2 = 0u;
        if (param_b != 0x1048b3e4u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x1012b93cu;
            }
            val_2 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_2 = 1u;
        }
        return (val_2 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0278814c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048cba8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048cba8u>() = 1u;
        botw::global_at<be<u32>, 0x1048cbacu>() = 0x1012c7d4u;
    }
    if (param_b != 0x1048cbacu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x1012c7c4u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x1012c7b4u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027dd4e4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c48u>() = 1u;
        botw::global_at<be<u32>, 0x10487c4cu>() = 0x10134820u;
    }
    if (param_b != 0x10487c4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10487c50u>() = 1u;
            botw::global_at<be<u32>, 0x10487c54u>() = 0x101347d0u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10487c54u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x101346f8u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027df134(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<gptr<void>>(local_buf.ptr(), 0x14u) = tmp_1;
        fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x101b1314u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
        u32 val_4 = 0u;
        if (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x1c4u)) != 0u) {
            const u32 res_3 = botw::abi::call<u32>(
                0x03180344u,
                static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_2) + 0x1c4u), 0x0u)),
                local_buf.ptr());
            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
            val_4 = res_3;
        } else {
            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
            val_4 = 0u;
        }
        return val_4;
    } else {
        return 0u;
    }
}

u32 helper_ai_027fca68(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0xd4u)));
    if (res_1 == 0u) {
        return 0u;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101399f4u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_5 = 0u;
        if (!(res_2 == 0u)) {
            const u32 res_3 = botw::abi::call<u32>(0x0344a570u, res_1);
            u32 val_4 = 0u;
            if (!(res_3 != 0u)) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        if (val_5 == 0u) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_02858620(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048d6f0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048d6f0u>() = 1u;
        botw::global_at<be<u32>, 0x1048d6f4u>() = 0x10147414u;
    }
    if (param_b != 0x1048d6f4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x10147404u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x101473f4u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02868398(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c48u>() = 1u;
        botw::global_at<be<u32>, 0x10487c4cu>() = 0x1014929cu;
    }
    if (param_b != 0x10487c4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10487c50u>() = 1u;
            botw::global_at<be<u32>, 0x10487c54u>() = 0x101492bcu;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10487c54u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x101491b4u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_028a29b4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b590u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b590u>() = 1u;
        botw::global_at<be<u32>, 0x1048b594u>() = 0x10153314u;
    }
    if (param_b != 0x1048b594u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x10153304u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x101532f4u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_028a48ec(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c48u>() = 1u;
        botw::global_at<be<u32>, 0x10487c4cu>() = 0x101539a8u;
    }
    if (param_b != 0x10487c4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10487c50u>() = 1u;
            botw::global_at<be<u32>, 0x10487c54u>() = 0x101539b8u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10487c54u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x10153938u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02912c48(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048dd74u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048dd74u>() = 1u;
        botw::global_at<be<u32>, 0x1048dd78u>() = 0x10162b18u;
    }
    if (param_b != 0x1048dd78u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x10162b08u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x10162af8u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02919ebc(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048cf60u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048cf60u>() = 1u;
        botw::global_at<be<u32>, 0x1048cf5cu>() = 0x101649ccu;
    }
    if (param_b != 0x1048cf5cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x101649bcu;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x101649acu;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_0292604c(void* self, void* param_b) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10167300u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(0.0f);
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(0.0f);
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(0.0f);
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(0.0f);
        } else {
            if (ptr_val_2 == nullptr) {
                fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(0.0f);
            } else {
                const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x9b0u));
                fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_4);
                const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x9c0u));
                fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_6);
                const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x9d0u));
                fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_8);
            }
        }
    }
    return;
}

void helper_ai_02946e3c(void* self, u32 param_b) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1016cb18u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x0201975cu, ptr_val_2,
                                      (reinterpret_cast<u8*>(self) + 0x74u));
                botw::abi::call<void>(0x020195d8u, ptr_val_2, param_b);
            }
        }
    }
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x74u), param_b);
    return;
}

u32 helper_ai_03271110(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10492944u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10492944u>() = 1u;
        botw::global_at<be<u32>, 0x10492948u>() = 0x1029c1a0u;
    }
    if (param_b != 0x10492948u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x1029c190u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10485cdcu) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd0u>() = 1u;
                botw::global_at<be<u32>, 0x10485cd4u>() = 0x1029c180u;
            }
            val_3 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10485cd4u))) << 27u) |
                      (static_cast<u32>(std::countl_zero((param_b ^ 0x10485cd4u))) >> 5u)) &
                     0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_03272e34(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048823cu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x1048823cu>() = 1u;
        botw::global_at<be<u32>, 0x10488240u>() = 0x1029cd8cu;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_6 = 0u;
            if (!(ptr_val_2 == nullptr)) {
                const u32 res_4 = botw::abi::call<u32>(0x033af068u, ptr_val_2);
                u32 val_5 = 0u;
                if (!(res_4 == 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            return (val_6 & 0xffu);
        }
    }
}

u32 helper_ai_032730f8(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048823cu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x1048823cu>() = 1u;
        botw::global_at<be<u32>, 0x10488240u>() = 0x1029cd8cu;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_6 = 0u;
            if (!(ptr_val_2 == nullptr)) {
                const u32 res_4 = botw::abi::call<u32>(0x033af1a4u, ptr_val_2);
                u32 val_5 = 0u;
                if (!(res_4 == 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            return (val_6 & 0xffu);
        }
    }
}

u32 helper_ai_02524d78(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 != nullptr) {
                u32 val_6 = 1u;
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x768u))) ==
                      6)) {
                    u32 val_5 = 1u;
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x768u))) ==
                          7)) {
                        val_5 = 0u;
                    }
                    val_6 = val_5;
                }
                return (val_6 & 0xffu);
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02527440(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 != nullptr) {
                u32 val_6 = 1u;
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x768u))) ==
                      6)) {
                    u32 val_5 = 1u;
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x768u))) ==
                          7)) {
                        val_5 = 0u;
                    }
                    val_6 = val_5;
                }
                return (val_6 & 0xffu);
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02568524(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
        rodataStr<0x100e18d4u>("\345\276\230\345\276\212");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    u32 val_12 = 0u;
    if (res_1 != 0u) {
        const u32 tmp_4 = static_cast<u32>(
            std::countl_zero((static_cast<u32>(fieldAt<be<u16>>(self, 0x31cu)) & 0x10u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 4u;
        u32 val_5 = 0u;
        if (!((((tmp_4 << 27u) | (tmp_4 >> 5u)) & 0x7ffffffu) == 0u)) {
            val_5 = 1u;
        }
        val_12 = val_5;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100e18dcu;
        const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        u32 val_11 = 0u;
        if (!(res_6 == 0u)) {
            const u32 tmp_9 = static_cast<u32>(
                std::countl_zero((static_cast<u32>(fieldAt<be<u16>>(self, 0x31cu)) & 0x10u)));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 4u;
            u32 val_10 = 0u;
            if (!((((tmp_9 << 27u) | (tmp_9 >> 5u)) & 0x7ffffffu) == 0u)) {
                val_10 = 1u;
            }
            val_11 = val_10;
        }
        val_12 = val_11;
    }
    return (val_12 & 0xffu);
}

void helper_ai_02665088(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b78u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486b78u>() = 1u;
        botw::global_at<be<u32>, 0x10486b7cu>() = 0x10103ca4u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<u8>(ptr_val_4, 0xeecu) = static_cast<u8>(0u);
            }
        }
    }
    botw::abi::call<void>(0x02b3277cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          static_cast<f32>(30.0f));
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10103d34u>("\350\265\267\343\201\215\344\270\212\343\201\214\343\202\213"),
        nullptr);
    return;
}

void helper_ai_02711fb8(void* self) {
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2e4u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c48u>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2e4u)), 0x0u));
        botw::global_at<be<u32>, 0x10487c48u>() = 1u;
        botw::global_at<be<u32>, 0x10487c4cu>() = 0x1011b350u;
        ptr_val_5 = tmp_3;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x0u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                const u32 res_7 = botw::abi::call<u32>(
                    0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (!(res_7 == 0u)) {
                    botw::abi::call<void>(0x02498e5cu, res_7,
                                          (reinterpret_cast<u8*>(ptr_val_5) + 0x4u), 0x10u);
                }
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(ptr_val_5) + 0x4u));
            }
        }
    }
    return;
}

void helper_ai_02732b2c(void* self, u32 param_b) {
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u, param_b);
    if (!(ptr_res_1 == nullptr)) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486254u>() = 1u;
            botw::global_at<be<u32>, 0x10486510u>() = 0x10120330u;
        }
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_res_1 == nullptr)) {
                virtualCall<void>(ptr_res_1, 0x1cu, 10u, 4u, param_b);
            }
        }
    }
    return;
}

u32 helper_ai_027815a4(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const u32 res_1 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res_1 == 0u) {
        return 0u;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 33u);
        botw::abi::call<void>(0x03467808u, res_1, local_buf.ptr(),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), res_2);
        const u32 res_4 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
        botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
        return res_4;
    }
}

void helper_ai_0286200c(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    const u32 res_1 = botw::abi::call<u32>(0x02d41c94u, local_buf.ptr());
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x02d419e0u, local_buf.ptr());
        if (!(res_2 == 0u)) {
            fieldAt<be<u32>>(self, 0x40u) =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) + 0x1u);
            if (!(static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) + 0x1u)) <=
                  static_cast<s32>(static_cast<u32>(botw::global_at<be<u32>, 0x10463388u>())))) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x3000007u;
                botw::abi::call<void>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x03799f3cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                fieldAt<be<u32>>(self, 0x40u) = 0u;
            }
        }
    }
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void helper_ai_028697c4(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0u)) {
        if (param_c == 0u) {
            const u32 tmp_1 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
            botw::abi::call<void>(
                0x03488b40u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
            const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
            const f32 ftmp_6 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) +
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))));
            const f32 ftmp_7 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) +
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))));
            const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
            const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_10;
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_4) + static_cast<f64>(ftmp_8)));
            const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_12;
            botw::abi::call<void>(0x03489708u, tmp_1,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                  static_cast<f32>(1.1920929e-07f));
        } else {
            botw::abi::call<void>(
                0x03489708u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                param_b, static_cast<f32>(1.1920929e-07f));
        }
    }
    return;
}

u32 helper_ai_02884e60(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x02b67270u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 == 0u) {
        return 0u;
    } else {
        const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        if (res_2 == 0u) {
            return 0u;
        } else {
            botw::abi::call<void>(0x034677b0u, res_2, local_buf.ptr(),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), param_b);
            const u32 res_3 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
            botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
            if (res_3 == 0u) {
                return 0u;
            } else {
                return 1u;
            }
        }
    }
}

u32 helper_ai_028967ec(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    u32 val_12 = 1u;
    if (!(((static_cast<u32>(fieldAt<u8>(self, 0xbu)) >> 1u) & 0x1u) != 0u)) {
        u32 val_11 = 0u;
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) != 0u) {
            auto* child_1 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_2 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            u32 val_3 = 1u;
            if (!(flag_2)) {
                val_3 = 0u;
            }
            val_11 = val_3;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10150bc0u;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_10 = 0u;
            if (res_6 == 0u) {
                val_10 = 0u;
            } else {
                auto* child_7 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_8 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_7));
                u32 val_9 = 1u;
                if (!(flag_8)) {
                    val_9 = 0u;
                }
                val_10 = val_9;
            }
            val_11 = val_10;
        }
        val_12 = val_11;
    }
    return (val_12 & 0xffu);
}

u32 helper_ai_028f504c(void* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_8 = 1u;
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_7 = 1u;
        if (!(flag_3)) {
            auto* child_4 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_5 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
            u32 val_6 = 1u;
            if (!(flag_5)) {
                val_6 = 0u;
            }
            val_7 = val_6;
        }
        val_8 = val_7;
    }
    return (val_8 & 0xffu);
}

u32 helper_ai_02d32eac(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(self, 0xe8u, 126u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486254u>() = 1u;
        botw::global_at<be<u32>, 0x10486510u>() = 0x101e2914u;
    }
    if (ptr_res_1 == nullptr) {
        return 0u;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        if (res_3 == 0u) {
            return 0u;
        } else {
            if (ptr_res_1 == nullptr) {
                return 0u;
            } else {
                if (((static_cast<u32>(fieldAt<be<u16>>(ptr_res_1, 0x18eu)) >> 2u) & 0x1u) == 0u) {
                    return 0u;
                } else {
                    return 1u;
                }
            }
        }
    }
}

u32 helper_ai_0251752c(void* self, u32 param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, param_b,
                                       static_cast<f32>(fparam_1));
    if (res_1 != 0u) {
        botw::abi::call<void>(0x034677b0u, res_1, local_buf.ptr(), 0u, param_b);
        const u32 res_3 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
        botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
        return res_3;
    } else {
        return 0u;
    }
}

u32 helper_ai_0254e980(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    u32 val_7 = 1u;
    if (!((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u)) {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 34u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_1;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_6 = 0u;
        if (res_2 == 0u) {
            val_6 = 0u;
        } else {
            auto* child_3 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_4 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
            u32 val_5 = 1u;
            if (!(flag_4)) {
                val_5 = 0u;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

void helper_ai_0265ee88(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 tmp_3 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) ^
         0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
    const f64 ftmp_4 =
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10102ec1u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(self, 0xa0u) = static_cast<f32>(static_cast<f32>(ftmp_4));
    fieldAt<be<f32>>(self, 0x9cu) = static_cast<f32>(static_cast<f32>(ftmp_4));
    fieldAt<be<f32>>(self, 0xa4u) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(
        0x0265ea68u, self, (reinterpret_cast<u8*>(self) + 0x6cu),
        (reinterpret_cast<u8*>(self) + 0x74u), local_buf.ptr(),
        (reinterpret_cast<u8*>(self) + 0x2cu), (reinterpret_cast<u8*>(self) + 0x7cu),
        (reinterpret_cast<u8*>(self) + 0x84u), (reinterpret_cast<u8*>(self) + 0x64u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10102facu>("\343\201\265\343\201\243\343\201\250\343\201\263"),
                     nullptr);
    return;
}

void helper_ai_0265ef3c(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 tmp_3 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) ^
         0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
    const f64 ftmp_4 =
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10102ec0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(self, 0xa0u) = static_cast<f32>(static_cast<f32>(ftmp_4));
    fieldAt<be<f32>>(self, 0x9cu) = static_cast<f32>(static_cast<f32>(ftmp_4));
    fieldAt<be<f32>>(self, 0xa4u) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(
        0x0265ea68u, self, (reinterpret_cast<u8*>(self) + 0x44u),
        (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(),
        (reinterpret_cast<u8*>(self) + 0x34u), (reinterpret_cast<u8*>(self) + 0x54u),
        (reinterpret_cast<u8*>(self) + 0x5cu), (reinterpret_cast<u8*>(self) + 0x3cu));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10102fbcu>("\343\201\265\343\201\243\343\201\250\343\201\263"),
                     nullptr);
    return;
}

void helper_ai_02794b74(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x02794a68u, self, 0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x279578cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012db6cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012db64u>("\350\277\275\350\267\241"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2795828u, 0u);
    return;
}

void helper_ai_028d073c(void* self) {
    fieldAt<be<u32>>(self, 0x78u) = 0u;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101592b8u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xf00u)) & 0xffffdfffu);
                fieldAt<be<u32>>(ptr_val_3, 0xf00u) = tmp_5;
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1015939cu>("\346\247\215\345\276\251\346\264\273"), nullptr);
    return;
}

void helper_ai_029323e8(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x4u));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_6);
    auto* ptr_res_8 =
        botw::abi::call<void*>(0x0294eb44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const f32 ftmp_12 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    const f32 ftmp_16 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_8, 0x0u))) *
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
    const f32 ftmp_17 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_8, 0x4u))) *
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_16);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_17);
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_20 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_8, 0x8u))) *
                         static_cast<f64>(ftmp_12));
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_18;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_20);
    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_19;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_24;
    const f32 ftmp_29 = static_cast<f32>(
        static_cast<f64>(ftmp_14) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    const f32 ftmp_30 = static_cast<f32>(
        static_cast<f64>(ftmp_15) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
    const f32 ftmp_31 = static_cast<f32>(
        static_cast<f64>(ftmp_22) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_29);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_30);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_31);
    return;
}

void helper_ai_029811a0(void* self, u32 param_b) {
    botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<be<u32>>(self, 0x58u) = 0u;
    fieldAt<be<u32>>(self, 0x314u) = 0u;
    const u32 res_1 = botw::abi::call<u32>(0x02981020u, self, param_b);
    if (!(static_cast<s32>(res_1) < 0)) {
        void* ptr_val_2 = (reinterpret_cast<u8*>(self) + 0x5cu);
        if (!(res_1 >= 2u)) {
            ptr_val_2 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x5cu)) +
                         static_cast<u32>(static_cast<s32>(res_1) * 344));
        }
        fieldAt<gptr<void>>(self, 0x58u) = ptr_val_2;
        virtualCall<void>(ptr_val_2, 0x4u, 2u);
        botw::abi::call<void>(0x037b5e8cu,
                              static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                              static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x0u)),
                              static_cast<u32>(fieldAt<be<u32>>(
                                  rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                              (reinterpret_cast<u8*>(self) + 0x50u), 0u, 0u, 1u);
    }
    return;
}

void helper_ai_024d1fd8(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    botw::abi::call<void>(0x0379864cu, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    const f32 ftmp_11 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) -
        static_cast<f64>(ftmp_6));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_11);
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_13) - static_cast<f64>(ftmp_15)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_14) - static_cast<f64>(ftmp_16)));
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_18;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_19;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_17;
    virtualCall<void>(self, 0xcu, 33u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    return;
}

u32 helper_ai_025337dc(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
        botw::global_at<be<u32>, 0x10485ce4u>() = 0x100d7ee4u;
        ptr_val_3 = tmp_1;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 != nullptr) {
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 150u, 3u);
                return res_5;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_0253389c(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
        botw::global_at<be<u32>, 0x10485ce4u>() = 0x100d7ee4u;
        ptr_val_3 = tmp_1;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 != nullptr) {
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 150u, 4u);
                return res_5;
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_0253c72c(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        const u32 tmp_1 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
        const u32 tmp_3 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
        const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x100d9540u>());
        const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x100d9544u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_4;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_5;
        botw::abi::call<void>(0x0370e720u, tmp_1, 0u, 1u, local_buf.ptr());
        const u32 tmp_6 = static_cast<u32>(botw::global_at<be<u32>, 0x100d954cu>());
        const u32 tmp_7 = static_cast<u32>(botw::global_at<be<u32>, 0x100d9548u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_7;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_6;
        botw::abi::call<void>(0x0370e720u, tmp_3, 0u, 1u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    }
    return;
}

void helper_ai_02695230(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u)) {
        u32 loop_val_1 = 3u;
        u32 loop_val_2 = 0u;
        while (true) {
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x1010b5b8u>("Right");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
            botw::abi::call<void>(0x0294d048u, tmp_3, loop_val_2, 1u,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u, 1u, 1u, 0u,
                                  static_cast<f32>(1.0f), static_cast<f32>(1.0f));
            if ((loop_val_1 + 0xffffffffu) != 0u) {
                loop_val_1 = (loop_val_1 + 0xffffffffu);
                loop_val_2 = (loop_val_2 + 0x1u);
                continue;
            } else {
                loop_val_1 = (loop_val_1 + 0xffffffffu);
                loop_val_2 = (loop_val_2 + 0x1u);
                break;
            }
        }
    }
    return;
}

f32 helper_ai_0273f1d0(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_4);
    auto* ptr_res_6 = botw::abi::call<void*>(0x0294e940u, tmp_1);
    f32 fval_7 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_2) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_2) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_4) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_4) - static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(ptr_res_6, 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_7 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_2) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_2) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_4) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_4) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_res_6, 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_2) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_2) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_4) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_4) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_res_6, 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(ftmp_2) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(ftmp_2) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_4) - static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                         static_cast<f64>(
                             static_cast<f32>(static_cast<f64>(ftmp_4) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_6, 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>((
                    1.0 /
                    std::sqrt(static_cast<f64>(static_cast<f32>((
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_2) - static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_2) - static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(ftmp_4) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                            static_cast<f64>(
                                static_cast<f32>(static_cast<f64>(ftmp_4) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_6, 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return static_cast<f32>(
        static_cast<f64>(fval_7) *
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(ftmp_2) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(ftmp_2) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_4) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_4) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u)))))))))));
}

f32 helper_ai_02749398(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_4);
    auto* ptr_res_6 = botw::abi::call<void*>(0x0294e940u, tmp_1);
    f32 fval_7 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_2) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_2) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_4) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_4) - static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(ptr_res_6, 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_7 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_2) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_2) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_4) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_4) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_res_6, 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_2) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_2) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_4) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_4) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_res_6, 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(ftmp_2) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(ftmp_2) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_4) - static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                         static_cast<f64>(
                             static_cast<f32>(static_cast<f64>(ftmp_4) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_6, 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>((
                    1.0 /
                    std::sqrt(static_cast<f64>(static_cast<f32>((
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_2) - static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_2) - static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(ftmp_4) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                            static_cast<f64>(
                                static_cast<f32>(static_cast<f64>(ftmp_4) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_6, 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return static_cast<f32>(
        static_cast<f64>(fval_7) *
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(ftmp_2) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(ftmp_2) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_4) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_4) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u)))))))))));
}

void helper_ai_02839840(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0282feb4u, self);
    if (!(ptr_res_1 == nullptr)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) | 0x1u);
        fieldAt<be<u32>>(ptr_res_1, 0x64u) = tmp_2;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        if (!(((~((tmp_2 & 0x1u) + 0xffffffffu)) + (tmp_2 & 0x1u) +
               ((static_cast<u64>((tmp_2 & 0x1u)) + 0xffffffffull) >> 32)) == 0u)) {
            const u32 tmp_7 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x0u));
            fieldAt<be<u32>>(self, 0xa4u) = tmp_7;
            fieldAt<be<u32>>(ptr_res_1, 0x74u) = 0u;
            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(self, 0x8acu));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 2u;
            fieldAt<be<u32>>(self, 0x8acu) = (tmp_8 | 0x4u);
            fieldAt<be<f32>>(self, 0xa8u) = static_cast<f32>(0.0f);
            const u32 tmp_11 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) | 0x10000u);
            fieldAt<be<u32>>(ptr_res_1, 0x64u) = tmp_11;
        }
    }
    return;
}

u32 helper_ai_028ded10(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015a5d0u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                return 0u;
            } else {
                if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xf00u)) >> 3u) & 0x1u) == 0u) {
                    return 0u;
                } else {
                    const u32 tmp_7 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xf00u)) & 0xfffffff7u);
                    fieldAt<be<u32>>(ptr_val_3, 0xf00u) = tmp_7;
                    return 1u;
                }
            }
        }
    }
}

u32 helper_ai_028df40c(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015a5d0u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                return 0u;
            } else {
                if (((static_cast<u32>(fieldAt<be<u16>>(ptr_val_3, 0xea4u)) >> 1u) & 0x1u) == 0u) {
                    return 0u;
                } else {
                    if (((static_cast<u32>(fieldAt<be<u16>>(ptr_val_3, 0xea4u)) >> 2u) & 0x1u) ==
                        0u) {
                        return 0u;
                    } else {
                        return 1u;
                    }
                }
            }
        }
    }
}

void helper_ai_02910cc4(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    virtualCall<void>(self, 0xcu, 47u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_4) - static_cast<f64>(ftmp_8)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_5) - static_cast<f64>(ftmp_9)));
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_10)));
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_14;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_16;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_15;
    const f32 fres_17 =
        botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    if (!(static_cast<f64>(fres_17) > static_cast<f64>(5.0f))) {
        botw::abi::call<void>(0x025cad04u, self);
    }
    return;
}

void helper_ai_02d38894(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(botw::global_at<be<u32>, 0x104640d0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
    auto* ptr_res_2 = botw::abi::call<void*>(0x02de2e08u, tmp_1, local_buf.ptr());
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486450u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486450u>() = 1u;
        botw::global_at<be<u32>, 0x1048b630u>() = 0x101e2944u;
    }
    if (ptr_res_2 == nullptr) {
        fieldAt<be<u32>>(self, 0x1298u) = 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_2, 0x130u, 0u);
        if (res_4 == 0u) {
            fieldAt<be<u32>>(self, 0x1298u) = 0u;
        } else {
            fieldAt<gptr<void>>(self, 0x1298u) = (reinterpret_cast<u8*>(ptr_res_2) - 0x4u);
        }
    }
    return;
}

u32 helper_ai_032d89f8(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048688cu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x1048688cu>() = 1u;
        botw::global_at<be<u32>, 0x104868f0u>() = 0x102aa130u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        const u32 res_3 = botw::abi::call<u32>(0x03894e68u, self);
        return res_3;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_4 == 0u) {
            const u32 res_5 = botw::abi::call<u32>(0x03894e68u, self);
            return res_5;
        } else {
            if (ptr_val_2 != nullptr) {
                return static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x794u));
            } else {
                const u32 res_6 = botw::abi::call<u32>(0x03894e68u, self);
                return res_6;
            }
        }
    }
}

void helper_ai_025330a4(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100d7d38u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xa0cu)) | 0x8u);
                fieldAt<be<u32>>(ptr_val_2, 0xa0cu) = tmp_4;
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100d7d58u>("\346\255\273\344\272\241"), nullptr);
    return;
}

void helper_ai_02596f00(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    auto* ptr_res_6 = virtualCall<void*>(tmp_4, 0xe8u, 44u);
    if (!(ptr_res_6 == nullptr)) {
    }
    botw::abi::call<void>(0x02b68074u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    return;
}

u32 helper_ai_025aa4c4(void* self) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294eb44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    f32 fval_2 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u)))))))) >
            static_cast<f64>(0.0f)))) {
        fval_2 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) *
                                         static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))) +
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_1, 0x8u))) *
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))) *
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) *
                                         static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))) +
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_1, 0x8u))) *
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))))) *
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) *
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>((
                         (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) *
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))) *
                static_cast<f64>(0.5f))));
    }
    u32 val_5 = 0u;
    if (!(!(static_cast<f64>(static_cast<f32>(
                static_cast<f64>(fval_2) *
                static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) *
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u)))))))))) <
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)))))) {
        const u32 res_3 = botw::abi::call<u32>(0x025aa3d8u, self);
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

void helper_ai_025d9ac8(void* self) {
    if (!(static_cast<u32>(fieldAt<u8>(self, 0xa0u)) == 0u)) {
        auto* ptr_res_1 =
            botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        f32 fval_2 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 ptr_res_1, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_2 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(
                                                  static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(
                                                  static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(self, 0x9cu))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(self, 0x9cu))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(
                                                  static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(
                                                  static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(self, 0x9cu))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(self, 0x9cu))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_1, 0x8u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>((
                         (static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        if (!(!(static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(fval_2) *
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u)))))))))))) >
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x0u)))))) {
            fieldAt<u8>(self, 0xa0u) = static_cast<u8>(0u);
        }
    }
    return;
}

void helper_ai_025e8af8(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f14a4u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) & 0xffffdfffu);
                fieldAt<be<u32>>(ptr_val_3, 0xa0cu) = tmp_5;
            }
        }
    }
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100f1664u>(
            "\343\203\252\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        nullptr);
    return;
}

void helper_ai_025e8c84(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f14a4u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) & 0xffffdfffu);
                fieldAt<be<u32>>(ptr_val_3, 0xa0cu) = tmp_5;
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f1688u>("\346\211\200\346\214\201"), nullptr);
    return;
}

u32 helper_ai_02622268(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b78u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486b78u>() = 1u;
        botw::global_at<be<u32>, 0x10486b7cu>() = 0x100f95ecu;
        ptr_val_3 = tmp_1;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                return 0u;
            } else {
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 150u, 2u);
                return res_5;
            }
        }
    }
}

u32 helper_ai_02622314(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b78u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486b78u>() = 1u;
        botw::global_at<be<u32>, 0x10486b7cu>() = 0x100f95ecu;
        ptr_val_3 = tmp_1;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                return 0u;
            } else {
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 150u, 4u);
                return res_5;
            }
        }
    }
}

void helper_ai_02693d1c(void* self) {
    botw::GuestLocal<LocalStorage<0x30u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u)) {
        u32 loop_val_1 = 3u;
        u32 loop_val_2 = 0u;
        while (true) {
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<u8>(local_buf.ptr(), 0x28u) = static_cast<u8>(0u);
            fieldAt<u8>(local_buf.ptr(), 0x14u) = static_cast<u8>(0u);
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(1.0f);
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(1.0f);
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0xffffffffu;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 1u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 1u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 1u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0u;
            botw::abi::call<void>(0x0294cbccu, tmp_3, loop_val_2, local_buf.ptr());
            if ((loop_val_1 + 0xffffffffu) != 0u) {
                loop_val_1 = (loop_val_1 + 0xffffffffu);
                loop_val_2 = (loop_val_2 + 0x1u);
                continue;
            } else {
                loop_val_1 = (loop_val_1 + 0xffffffffu);
                loop_val_2 = (loop_val_2 + 0x1u);
                break;
            }
        }
    }
    return;
}

void helper_ai_027db084(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        void* ptr_val_4 =
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488cc8u>()) != 0u)) {
            auto* tmp_2 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
            botw::global_at<be<u32>, 0x10488cc8u>() = 1u;
            botw::global_at<be<u32>, 0x10488cccu>() = 0x101344f4u;
            ptr_val_4 = tmp_2;
        }
        if (!(ptr_val_4 == nullptr)) {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0x0u, 0u);
            if (!(res_5 == 0u)) {
                if (!(ptr_val_4 == nullptr)) {
                    botw::abi::call<void>(0x02b44578u, ptr_val_4, 0u);
                }
            }
        }
    }
    return;
}

u32 helper_ai_0280599c(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x02805924u, self);
    if (res_1 != 0u) {
        u32 val_8 = 0u;
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xd4u))) == 4)) {
            u32 val_7 = 0u;
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xd4u))) == 5)) {
                u32 val_6 = 0u;
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xd4u))) == 6)) {
                    u32 val_5 = 0u;
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xd4u))) == 7)) {
                        u32 val_4 = 0u;
                        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xd4u))) ==
                              8)) {
                            const u32 res_2 = botw::abi::call<u32>(
                                0x02a269f0u,
                                (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) +
                                 0x3d0u),
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                            u32 val_3 = 0u;
                            if (!(res_2 == 0u)) {
                                val_3 = 1u;
                            }
                            val_4 = val_3;
                        }
                        val_5 = val_4;
                    }
                    val_6 = val_5;
                }
                val_7 = val_6;
            }
            val_8 = val_7;
        }
        return (val_8 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_028759d4() {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    const u32 res_1 = botw::abi::call<u32>(0x02d3ee34u, local_buf.ptr());
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        fieldAt<u8>(local_buf.ptr(), 0x14u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0xcu) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
        botw::abi::call<void>(0x02d41c94u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        const u32 res_2 =
            botw::abi::call<u32>(0x02d3e838u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_028a3888(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x4cu>> local_buf;
    u32 val_1 = 1u;
    if (!((param_c & 0x1u) != 0u)) {
        val_1 = 0xffffffffu;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = ((val_1 * (param_c + 0x1u)) ^ 0x80000000u);
    const f32 ftmp_2 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x10u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(0.5f))) *
        static_cast<f64>(0.0174532924f));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x020225b4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          local_buf.ptr());
    botw::abi::call<void>(0x03c6fe08u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), param_b,
                          param_b);
    return;
}

u32 helper_ai_028bc618(void* self, u32 param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x028c6888u, self, param_b);
    if (param_b == 0u) {
        return res_1;
    } else {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        if (child_2 == nullptr) {
            return 0u;
        } else {
            auto* ptr_res_3 =
                botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (ptr_res_3 == nullptr) {
                return res_1;
            } else {
                const u32 res_4 = virtualCall<u32>(ptr_res_3, 0x1cu, 7u);
                if ((res_4 + 0xfffffff7u) > 5u) {
                    return res_1;
                } else {
                    return 0u;
                }
            }
        }
    }
}

u32 helper_ai_028bf7f4(u32 self, void* param_b, void* param_c) {
    u32 val_8 = 1u;
    if (!(((static_cast<u32>(fieldAt<be<u16>>(param_c, 0xea4u)) >> 13u) & 0x1u) != 0u)) {
        u32 val_7 = 1u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(param_c, 0xf00u)) >> 26u) & 0x1u) != 0u)) {
            const u32 res_1 = virtualCall<u32>(param_b, 0x1cu, 8u, 1u);
            u32 val_6 = 0u;
            if (res_1 == 0u) {
                val_6 = 0u;
            } else {
                const u32 res_2 = virtualCall<u32>(param_b, 0x1cu, 6u);
                u32 val_5 = 1u;
                if (!(static_cast<s32>(res_2) == 3)) {
                    const u32 res_3 = virtualCall<u32>(param_b, 0x1cu, 6u);
                    u32 val_4 = 1u;
                    if (!(static_cast<s32>(res_3) == 16)) {
                        val_4 = 0u;
                    }
                    val_5 = val_4;
                }
                val_6 = val_5;
            }
            val_7 = val_6;
        }
        val_8 = val_7;
    }
    return (val_8 & 0xffu);
}

void helper_ai_028de33c(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015a5d0u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 tmp_4 =
                    (static_cast<u32>(fieldAt<be<u16>>(ptr_val_2, 0xea4u)) & 0xffffff7fu);
                fieldAt<be<u16>>(ptr_val_2, 0xea4u) = static_cast<u16>(tmp_4);
            }
        }
    }
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1015a7a0u>("\343\203\223\343\203\274\343\203\240\346\224\273\346\222\203"),
        nullptr);
    return;
}

u32 helper_ai_02917974(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10164200u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_7 = 0u;
    if (res_2 == 0u) {
        u32 val_3 = 1u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x2au)) != 0u)) {
            val_3 = 0u;
        }
        val_7 = val_3;
    } else {
        const bool flag_4 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_6 = 1u;
        if (!(flag_4)) {
            u32 val_5 = 1u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x2au)) != 0u)) {
                val_5 = 0u;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

u32 helper_ai_0294b0a4(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_5;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_11;
    const f32 ftmp_16 =
        static_cast<f32>(static_cast<f64>(ftmp_12) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_16);
    u32 val_20 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) == 0u)) {
        const u32 res_18 =
            botw::abi::call<u32>(0x02b678a8u, local_buf.ptr(),
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0u, 0u);
        u32 val_19 = 0u;
        if (!(res_18 != 0u)) {
            val_19 = 1u;
        }
        val_20 = val_19;
    }
    return (val_20 & 0xffu);
}

u32 helper_ai_0327bdf4(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029ded8u;
        ptr_val_3 = tmp_1;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 != nullptr) {
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 148u);
                return res_5;
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_024dc13c(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x024daf0cu, self);
    if (res_1 == 0u) {
        return;
    } else {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u)) == 0u) {
            return;
        } else {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
            botw::abi::call<void>(0x02b83600u);
            return;
        }
    }
}

u32 helper_ai_02524b1c(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return 0u;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return 0u;
        } else {
            if (ptr_val_4 != nullptr) {
                return (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x988u)) ^ 0x1u) == 0u)
                            ? 1u
                            : 0u);
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02524bc4(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return 0u;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return 0u;
        } else {
            if (ptr_val_4 != nullptr) {
                return (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x988u)) ^ 0x2u) == 0u)
                            ? 1u
                            : 0u);
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_0252e338(void* self) {
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)) == 0u)) {
        auto* ptr_res_1 =
            botw::abi::call<void*>(0x0378de50u, (reinterpret_cast<u8*>(self) + 0x54u), 0u, 0u);
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d71c8u;
        }
        if (!(ptr_res_1 == nullptr)) {
            const u32 res_2 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
            if (!(res_2 == 0u)) {
                if (!(ptr_res_1 == nullptr)) {
                    botw::abi::call<void>(0x0378a374u, ptr_res_1, 0u);
                }
            }
        }
    }
    return;
}

void helper_ai_02570100(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e2c70u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<be<u32>>(self, 0x1f8u) = 5u;
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x100e2eacu>(
                        "\343\203\251\343\203\215\343\203\274\343\203\253\345\261\261\351\240\202"
                        "\343\201\213\343\202\211\347\251\272\343\201\270"),
                    nullptr);
            }
        }
    }
    return;
}

u32 helper_ai_025b209c(void* self) {
    if (((static_cast<u32>(fieldAt<u8>(self, 0x27cu)) >> 3u) & 0x1u) == 0u) {
        const u32 res_1 = botw::abi::call<u32>(0x03662994u);
        if (res_1 != 0u) {
            const u32 res_2 = botw::abi::call<u32>(0x0366b708u);
            u32 val_5 = 1u;
            if (!(res_2 != 0u)) {
                const u32 res_3 = botw::abi::call<u32>(0x0366b778u);
                u32 val_4 = 1u;
                if (!(res_3 != 0u)) {
                    val_4 = 0u;
                }
                val_5 = val_4;
            }
            return (val_5 & 0xffu);
        } else {
            return 0u;
        }
    } else {
        return 1u;
    }
}

u32 helper_ai_025cb1cc(u32 self, void* param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104865b4u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104865b4u>() = 1u;
        botw::global_at<be<u32>, 0x10486c48u>() = 0x100ed5d0u;
    }
    if (param_b == nullptr) {
        return 1u;
    } else {
        const u32 res_2 = virtualCall<u32>(param_b, 0x0u, 0u);
        if (res_2 == 0u) {
            return 1u;
        } else {
            if (param_b == nullptr) {
                return 1u;
            } else {
                if ((static_cast<u32>(fieldAt<be<u32>>(param_b, 0x34u)) & 0x40u) == 0u) {
                    return 1u;
                } else {
                    return 0u;
                }
            }
        }
    }
}

void helper_ai_02644254(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100fe590u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_3, 0xa18u) = 4u;
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fe610u>("\347\231\272\350\246\213"), nullptr);
    return;
}

void helper_ai_026442fc(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100fe590u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_3, 0xa18u) = 1u;
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fe618u>("\346\234\252\347\231\272\350\246\213"), nullptr);
    return;
}

u32 helper_ai_0266b1c8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 =
        virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, param_b);
    u32 val_4 = 0u;
    u32 val_5 = 0u;
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x034677b0u, res_1, local_buf.ptr(), 0u, param_b);
        const u32 res_2 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = 1u;
        val_5 = val_3;
    }
    if (!(val_4 == 0u)) {
        botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
    }
    return ((~(val_5 + 0xffffffffu)) + val_5 + ((static_cast<u64>(val_5) + 0xffffffffull) >> 32));
}

u32 helper_ai_026a70fc(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr) {
        return 0u;
    } else {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
        const u32 tmp_3 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_9);
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_8;
        const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
        const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_13;
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_14;
        auto* tmp_19 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_17) - static_cast<f64>(ftmp_15)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_16)));
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) <
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_19, 0x0u)))) {
            return 0u;
        } else {
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) >
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))) {
                return 1u;
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_026bce38(void* self, u32 param_b) {
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x1010fd14u>("");
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x38u)) == 0u)) {
            if (!(rawPtr(fieldAt<gptr<void>>(self, 0x1cu)) == nullptr)) {
                auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x1cu));
                fieldAt<be<u32>>(self, 0x1cu) = 0u;
                botw::abi::call<void>(0x0308e808u, (reinterpret_cast<u8*>(self) + 0x10u));
                fieldAt<be<u32>>(tmp_2, 0x8u) =
                    (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x8u)) + 0xffffffffu);
            }
            fieldAt<u8>(self, 0x38u) = static_cast<u8>(0u);
        }
        botw::abi::call<void>(0x030a5ab4u, self, 0u);
        if (!((param_b & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void helper_ai_027a8730(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (param_b == 0u) {
        if (!(param_c == 0u)) {
            botw::abi::call<void>(0x030b0cb8u,
                                  (static_cast<u32>(fieldAt<be<u32>>(self, 0x194u)) + 0xb64u),
                                  0x10549fecu);
        }
        botw::abi::call<void>(
            0x030b0cb8u,
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
             0x60u),
            0x10549fecu);
    } else {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x194u));
        const u32 res_2 = botw::abi::call<u32>(0x030ea5e4u, self);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_2;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        botw::abi::call<void>(0x030b0cb8u, (tmp_1 + 0xb64u), local_buf.ptr());
        botw::abi::call<void>(
            0x030b0cb8u,
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
             0x60u),
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
             0x50u));
    }
    return;
}

void helper_ai_027fd2d4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10139a60u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 33u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    if (val_4 != 0u) {
        botw::abi::call<void>(0x027fc0f0u, self);
    } else {
        const u32 res_5 = virtualCall<u32>(self, 0xcu, 37u);
        if (!(res_5 == 0u)) {
            botw::abi::call<void>(0x027fc0f0u, self);
        }
    }
    return;
}

u32 helper_ai_0287716c(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x1014b910u;
        ptr_val_3 = tmp_2;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_val_3 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_5 = ptr_val_3;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    u32 val_9 = 0u;
    if (!(ptr_val_6 == nullptr)) {
        u32 val_8 = 0u;
        if (rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x970u)) == nullptr) {
            val_8 = 1u;
        } else {
            u32 val_7 = 0u;
            if (!((static_cast<u32>(
                       fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x970u)), 0x10u)) &
                   0x1u) != 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    return (val_9 & 0xffu);
}

void helper_ai_0287ed34(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488d50u>() = 1u;
        botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014ca54u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x02480f64u, ptr_val_2);
            }
        }
    }
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1014ca80u>("\343\201\264\343\202\210\343\202\212\351\226\213\345\247\213"),
        nullptr);
    return;
}

void helper_ai_0287ee18(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488d50u>() = 1u;
        botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014ca54u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x02480f64u, ptr_val_2);
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1014cab4u>("\345\276\214\346\224\273\346\222\203"), nullptr);
    return;
}

u32 helper_ai_02896744(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    u32 val_7 = 1u;
    if (!((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10150bb4u>("\345\276\214\350\241\214\345\213\225");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_6 = 0u;
        if (res_2 == 0u) {
            val_6 = 0u;
        } else {
            auto* child_3 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_4 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
            u32 val_5 = 1u;
            if (!(flag_4)) {
                val_5 = 0u;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

void helper_ai_028f9edc(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b78u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486b78u>() = 1u;
        botw::global_at<be<u32>, 0x10486b7cu>() = 0x1015e42cu;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                fieldAt<u8>(ptr_val_3, 0xeecu) = static_cast<u8>(0u);
            }
        }
    }
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1015e480u>("\347\265\204\343\201\277\343\201\202\343\201\214\343\202\213"),
        nullptr);
    return;
}

void helper_ai_028fcd40(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(param_b, 0x2cu));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0x2cu)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_4;
    botw::abi::call<void>(0x03c6fe08u, param_c, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x2cu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x1cu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_9);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_7) + static_cast<f64>(ftmp_5)));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_15) + static_cast<f64>(ftmp_13)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_16) + static_cast<f64>(ftmp_14)));
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(self, 0x0u) = tmp_18;
    fieldAt<be<u32>>(self, 0x4u) = tmp_19;
    fieldAt<be<u32>>(self, 0x8u) = tmp_17;
    return;
}

void helper_ai_029756bc(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<u32>>(param_b, 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(param_b, 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(param_b, 0x8u) = tmp_4;
    const u32 tmp_5 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_5 ^ 0x80000000u);
    const f32 fres_6 = botw::abi::call<f32>(
        0x04210514u,
        static_cast<f32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(6.28318548f) /
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)))))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))))));
    const f32 ftmp_8 =
        static_cast<f32>(((static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) *
                           static_cast<f64>(fres_6)) +
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u)))));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_8);
    return;
}

void helper_ai_0327bc14(void* self, u32 param_b) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029ded8u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                virtualCall<void>(ptr_val_4, 0xe8u, 209u, param_b, 0u, 0u);
            }
        }
    }
    return;
}

u32 helper_ai_0252ebf0(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100d71f8u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    u32 val_7 = 0u;
    if (!(ptr_val_5 == nullptr)) {
        u32 val_6 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_5, 0x9f4u))) >
              static_cast<f64>(1.1920929e-07f))) {
            val_6 = 1u;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

u32 helper_ai_0263b090(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100fd380u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    u32 val_7 = 0u;
    if (!(ptr_val_5 == nullptr)) {
        u32 val_6 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_5, 0x9f4u))) >
              static_cast<f64>(1.1920929e-07f))) {
            val_6 = 1u;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

u32 helper_ai_02713288(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2e4u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c48u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2e4u)), 0x0u));
        botw::global_at<be<u32>, 0x10487c48u>() = 1u;
        botw::global_at<be<u32>, 0x10487c4cu>() = 0x1011b350u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0x0u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                return 0u;
            } else {
                const u32 res_5 =
                    botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(ptr_val_3) + 0x4u));
                return res_5;
            }
        }
    }
}

void helper_ai_02880a80(void* self, void* param_b, f32 fparam_1, f32 fparam_2) {
    if (!(param_b == nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
        const u32 tmp_2 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
        fieldAt<be<u32>>(param_b, 0x0u) = tmp_2;
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
        fieldAt<be<u32>>(param_b, 0x4u) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
        fieldAt<be<u32>>(param_b, 0x8u) = tmp_4;
        const f32 fres_5 = botw::abi::call<f32>(0x04210514u, static_cast<f32>(fparam_1));
        const f32 ftmp_6 =
            static_cast<f32>(((static_cast<f64>(fres_5) * static_cast<f64>(fparam_2)) +
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_6);
        const f32 fres_8 = botw::abi::call<f32>(0x04210d48u, static_cast<f32>(fparam_1));
        const f32 ftmp_9 =
            static_cast<f32>(((static_cast<f64>(fres_8) * static_cast<f64>(fparam_2)) +
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_9);
    }
    return;
}

u32 helper_ai_0290ad28(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10161618u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    u32 val_7 = 0u;
    if (!(ptr_val_5 == nullptr)) {
        u32 val_6 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_5, 0x9f4u))) >
              static_cast<f64>(1.1920929e-07f))) {
            val_6 = 1u;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

u32 helper_ai_024f9454(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x100cfee4u;
    const u32 res_1 = botw::abi::call<u32>(0x026737b8u, self, param_b);
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x0267366cu, self, local_buf.ptr(), param_b);
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
    return (val_4 & 0xffu);
}

u32 helper_ai_025813cc(u32 self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100e47d0u>("\346\212\234\345\210\200");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100e47d8u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 2u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        return val_3;
    } else {
        return 0u;
    }
}

u32 helper_ai_02669b94(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10104770u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02669c44(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010478cu;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02669ce4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10104798u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02694ee4(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u) {
        return 0u;
    } else {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const u32 res_2 = botw::abi::call<u32>(0x02c19940u);
        if (res_2 == 0u) {
            return 0u;
        } else {
            auto* ptr_res_3 = botw::abi::call<void*>(0x02c19904u, tmp_1, 0u);
            u32 val_7 = 0u;
            if (!(ptr_res_3 == nullptr)) {
                const u32 res_4 =
                    botw::abi::call<u32>(0x03396390u, (reinterpret_cast<u8*>(ptr_res_3) + 0x34u));
                u32 val_6 = 0u;
                if (!(res_4 == 0u)) {
                    u32 val_5 = 0u;
                    if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x18u)) & 0x1u) != 0u)) {
                        val_5 = 1u;
                    }
                    val_6 = val_5;
                }
                val_7 = val_6;
            }
            return (val_7 & 0xffu);
        }
    }
}

void helper_ai_0270f034(void* self) {
    botw::abi::call<void>(0x0270ccc4u, self);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011ae08u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                botw::abi::call<void>(0x0201975cu, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x98u));
            }
        }
    }
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x98u));
    return;
}

u32 helper_ai_0274a8ec(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10123600u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 1u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 1u;
        } else {
            if (ptr_val_3 != nullptr) {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) >> 1u) & 0x1u);
            } else {
                return 1u;
            }
        }
    }
}

void helper_ai_027ab930(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_7;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_10;
    const f32 fres_11 =
        botw::abi::call<f32>(0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                             (reinterpret_cast<u8*>(self) + 0x17cu));
    if (!(static_cast<f64>(fres_11) > static_cast<f64>(1.5f))) {
        botw::abi::call<void>(0x027a9708u, self, (reinterpret_cast<u8*>(self) + 0x168u), 0u);
        return;
    } else {
        botw::abi::call<void>(0x027ab67cu, self);
        return;
    }
}

u32 helper_ai_027f8144(u32 self, void* param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104865b4u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104865b4u>() = 1u;
        botw::global_at<be<u32>, 0x10486c48u>() = 0x10138cc8u;
    }
    if (param_b == nullptr) {
        return 0u;
    } else {
        const u32 res_1 = virtualCall<u32>(param_b, 0x0u, 0u);
        if (res_1 == 0u) {
            return 0u;
        } else {
            if (param_b != nullptr) {
                const u32 res_2 =
                    botw::abi::call<u32>(0x03396390u, (reinterpret_cast<u8*>(param_b) + 0x4u));
                return res_2;
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_0285db10(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x02e18de4u, 0u);
    const u32 res_2 = botw::abi::call<u32>(0x02e18df4u, 0u);
    const u32 res_3 = botw::abi::call<u32>(0x02e18e04u, 0u);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    fieldAt<be<u32>>(self, 0x24u) = tmp_4;
    if (res_3 == 0u) {
        u32 val_5 = 2u;
        if (!(res_2 != 0u)) {
            val_5 = res_1;
        }
        fieldAt<be<u32>>(self, 0x20u) = val_5;
    } else {
        fieldAt<be<u32>>(self, 0x20u) = 3u;
    }
    return;
}

u32 helper_ai_029131e4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10162d50u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02913284(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10162d58u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02914094(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101630d0u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02914134(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101630d8u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_029149f4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10163510u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02914a94(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10163518u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_029151a8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10163700u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_029178d4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101641f8u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02d356dc(void* self) {
    if (((~((static_cast<u32>(
                 fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u)), 0x110u)) &
             0x10000u) +
            0xffffffffu)) +
         (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u)), 0x110u)) &
          0x10000u) +
         ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x1298u)), 0x110u)) &
                             0x10000u)) +
           0xffffffffull) >>
          32)) != 0u) {
        return 0u;
    } else {
        if (((~((static_cast<u32>(fieldAt<be<u32>>(
                     (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) + 0x4u),
                     0x10cu)) &
                 0x40000u) +
                0xffffffffu)) +
             (static_cast<u32>(fieldAt<be<u32>>(
                  (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) + 0x4u),
                  0x10cu)) &
              0x40000u) +
             ((static_cast<u64>(
                   (static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) + 0x4u),
                        0x10cu)) &
                    0x40000u)) +
               0xffffffffull) >>
              32)) != 0u) {
            return 0u;
        } else {
            if (((~((static_cast<u32>(fieldAt<be<u32>>(
                         (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) + 0x4u),
                         0x10cu)) &
                     0x80000u) +
                    0xffffffffu)) +
                 (static_cast<u32>(fieldAt<be<u32>>(
                      (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) + 0x4u),
                      0x10cu)) &
                  0x80000u) +
                 ((static_cast<u64>(
                       (static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) +
                             0x4u),
                            0x10cu)) &
                        0x80000u)) +
                   0xffffffffull) >>
                  32)) != 0u) {
                return 0u;
            } else {
                const u32 res_1 = botw::abi::call<u32>(0x02d35458u, self);
                if (res_1 == 0u) {
                    const u32 res_2 = botw::abi::call<u32>(
                        0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(self, 0x1298u)));
                    return res_2;
                } else {
                    return 0u;
                }
            }
        }
    }
}

void helper_ai_024dc714(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100caf68u>("\345\276\205\346\251\237");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 34u);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    if (!((val_4 & 0xffu) == 0u)) {
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x0u)) ==
              0u)) {
            botw::abi::call<void>(0x024dc668u, self);
        }
    }
    return;
}

u32 helper_ai_024fc9f4(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100d01e4u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_7 = nullptr;
    if (ptr_val_4 == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_6 = ptr_val_4;
        if (!(res_5 != 0u)) {
            ptr_val_6 = nullptr;
        }
        ptr_val_7 = ptr_val_6;
    }
    u32 val_9 = 0u;
    if (!(ptr_val_7 == nullptr)) {
        u32 val_8 = 0u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0xa0cu)) >> 9u) & 0x1u) == 0u)) {
            val_8 = 1u;
        }
        val_9 = val_8;
    }
    return (val_9 & 0xffu);
}

u32 helper_ai_02526ac0(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return 1u;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return 1u;
        } else {
            if (ptr_val_2 == nullptr) {
                return 1u;
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x0249ebe0u, ptr_val_2);
                return res_4;
            }
        }
    }
}

u32 helper_ai_02526c18(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return 1u;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return 1u;
        } else {
            if (ptr_val_2 == nullptr) {
                return 1u;
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x0249ecb8u, ptr_val_2);
                return res_4;
            }
        }
    }
}

void helper_ai_025474c8(void* self, void* param_b, f32 fparam_1, f32 fparam_2) {
    if (!(param_b == nullptr)) {
        virtualCall<void>(self, 0xcu, 33u, param_b);
        const f32 fres_1 = botw::abi::call<f32>(0x04210514u, static_cast<f32>(fparam_1));
        const f32 ftmp_2 =
            static_cast<f32>(((static_cast<f64>(fres_1) * static_cast<f64>(fparam_2)) +
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_2);
        const f32 fres_4 = botw::abi::call<f32>(0x04210d48u, static_cast<f32>(fparam_1));
        const f32 ftmp_5 =
            static_cast<f32>(((static_cast<f64>(fres_4) * static_cast<f64>(fparam_2)) +
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_5);
    }
    return;
}

u32 helper_ai_025c4b7c(void* self, u32 param_b, u32 param_c) {
    const u32 res_1 = botw::abi::call<u32>(0x03180344u, (param_b + 0x4u), param_c);
    u32 val_5 = res_1;
    if (!(res_1 == 0u)) {
        u32 loop_val_2 = res_1;
        while (true) {
            const u32 res_3 =
                virtualCall<u32>(self, 0xcu, 44u, (loop_val_2 + 0x7cu), (loop_val_2 + 0x4u), 0u);
            if (res_3 == 0u) {
                break;
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x03180344u, (param_b + 0x4u), param_c);
                if (res_4 != 0u) {
                    loop_val_2 = res_4;
                    continue;
                } else {
                    loop_val_2 = res_4;
                    break;
                }
            }
        }
        val_5 = loop_val_2;
    }
    return val_5;
}

void helper_ai_025ebf30(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f18d8u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x0201975cu, ptr_val_2,
                                      (reinterpret_cast<u8*>(self) + 0x3cu));
            }
        }
    }
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
    return;
}

void helper_ai_02605b98(void* self, u32 param_b, u32 param_c) {
    if (param_b == 0u) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        botw::abi::call<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (param_c == 0u) {
            botw::abi::call<void>(0x0339bd38u, tmp_1);
            return;
        } else {
            botw::abi::call<void>(0x0339bd18u, tmp_1);
            return;
        }
    } else {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        botw::abi::call<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (param_c != 0u) {
            botw::abi::call<void>(0x0339bd18u, tmp_2);
            return;
        } else {
            botw::abi::call<void>(0x0339bd38u, tmp_2);
            return;
        }
    }
}

u32 helper_ai_0266b3d4(u32 self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10104e80u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10104e88u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return ((~(val_4 + 0xffffffffu)) + val_4 + ((static_cast<u64>(val_4) + 0xffffffffull) >> 32));
}

u32 helper_ai_0269d440(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (self == nullptr) {
        return 0u;
    } else {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x390u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
        u32 val_4 = 0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x390u)) == 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x1010bed4u;
            const u32 res_2 = botw::abi::call<u32>(0x0315ba44u, tmp_1, local_buf.ptr(),
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            u32 val_3 = 0u;
            if (!(res_2 == 0u)) {
                val_3 = 1u;
            }
            val_4 = val_3;
        }
        if (val_4 == 0u) {
            return 0u;
        } else {
            return static_cast<u32>(
                fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(local_buf.ptr(), 0x0u)), 0x0u));
        }
    }
}

void helper_ai_026d7bbc(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_4;
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_9;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(param_c, 0x4u) = static_cast<f32>(ftmp_11);
    auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_10;
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_14);
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x214u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_16);
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_21;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_20;
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_22);
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_24) - static_cast<f64>(ftmp_18)));
    fieldAt<be<f32>>(param_b, 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_25) - static_cast<f64>(ftmp_19)));
    const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_26;
    const f32 ftmp_31 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) -
        static_cast<f64>(ftmp_27));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_31);
    return;
}

void helper_ai_0270cf9c(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011ae08u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x0201975cu, ptr_val_2,
                                      (reinterpret_cast<u8*>(self) + 0x8cu));
            }
        }
    }
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x8cu));
    return;
}

void helper_ai_02897620(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 34u);
    fieldAt<u8>(self, 0x44u) = static_cast<u8>((((0u - res_1) & ~res_1) >> 31u));
    const u32 res_3 = virtualCall<u32>(self, 0xcu, 34u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_3 ^ 0x80000000u);
    const f32 ftmp_4 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_4);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10151118u>("\345\276\214\350\241\214\345\213\225"), nullptr);
    return;
}

void helper_ai_028f9b28(void* self, void* param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1015e41cu;
    }
    if (!(param_b == nullptr)) {
        const u32 res_3 = virtualCall<u32>(param_b, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(param_b == nullptr)) {
                const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0xa18u));
                fieldAt<be<u32>>(self, 0x6cu) = tmp_4;
                fieldAt<be<u32>>(param_b, 0xa18u) = 1u;
            }
        }
    }
    return;
}

u32 helper_ai_02939fe8(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_3 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x0344a464u, res_1);
        val_3 = ((res_2 == 0u) ? 1u : 0u);
    }
    u32 val_5 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) <
          static_cast<f64>(static_cast<f32>(
              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u))))) {
        u32 val_4 = 0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) != 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    u32 val_8 = 0u;
    if (!(val_3 == 0u)) {
        u32 val_7 = 0u;
        if ((val_5 & 0xffu) != 0u) {
            val_7 = 1u;
        } else {
            u32 val_6 = 0u;
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u))) != 3)) {
                val_6 = 1u;
            }
            val_7 = val_6;
        }
        val_8 = val_7;
    }
    return (val_8 & 0xffu);
}

u32 helper_ai_029468a4(void* self) {
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) >= 0) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const u32 res_2 =
            botw::abi::call<u32>(0x0294ee18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const u32 res_3 = botw::abi::call<u32>(0x0294e318u, tmp_1);
        u32 val_6 = 1u;
        if (!(res_3 == 0u)) {
            u32 val_5 = 0u;
            if (static_cast<s32>(res_2) == 2) {
                val_5 = 0u;
            } else {
                u32 val_4 = 1u;
                if (!(static_cast<s32>(res_2) != 5)) {
                    val_4 = 0u;
                }
                val_5 = val_4;
            }
            val_6 = val_5;
        }
        return (val_6 & 0xffu);
    } else {
        const u32 res_8 =
            botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        return ((res_8 ^ 0x1u) & 0xffu);
    }
}

void helper_ai_02949548(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1016cb18u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x0201975cu, ptr_val_2,
                                      (reinterpret_cast<u8*>(self) + 0x74u));
            }
        }
    }
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x74u));
    return;
}

u32 helper_ai_0296f18c(u32 self, void* param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486254u>() = 1u;
        botw::global_at<be<u32>, 0x10486510u>() = 0x101709acu;
    }
    if (param_b == nullptr) {
        return 0u;
    } else {
        const u32 res_1 = virtualCall<u32>(param_b, 0x1cu, 0u);
        if (res_1 == 0u) {
            return 0u;
        } else {
            if (param_b == nullptr) {
                return 0u;
            } else {
                return static_cast<u32>(fieldAt<be<u32>>(param_b, 0x70u));
            }
        }
    }
}

u32 helper_ai_029737cc(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x10171be0u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return 0u;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return 0u;
        } else {
            if (ptr_val_2 == nullptr) {
                return 0u;
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x0249f404u, ptr_val_2);
                return res_4;
            }
        }
    }
}

u32 helper_ai_02999590(u32 self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101761c4u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x101761b4u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return ((~(val_4 + 0xffffffffu)) + val_4 + ((static_cast<u64>(val_4) + 0xffffffffull) >> 32));
}

void helper_ai_02570388(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e2c70u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<be<f32>>(self, 0x224u) = static_cast<f32>(40.0f);
            }
        }
    }
    return;
}

u32 helper_ai_025c9618(u32 self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100edc1cu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100edc24u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_025cb134(u32 self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100edd60u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100edd58u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_025e984c(void* self, u32 param_b) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* ptr_res_2 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, param_b);
    if (!(ptr_res_2 == nullptr)) {
    }
    botw::abi::call<void>(0x02b68074u, tmp_1, param_b, 0u);
    return;
}

void helper_ai_02621020(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x025c9fdcu, self, param_b);
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)) != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f9130u;
        const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    if (!(val_3 == 0u)) {
        fieldAt<be<u32>>(param_b, 0x0u) = 3u;
    }
    return;
}

u32 helper_ai_0265f0ac(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (ptr_res_1 == nullptr) {
        return 0u;
    } else {
        const u32 res_2 = virtualCall<u32>(ptr_res_1, 0x1cu, 7u);
        u32 val_4 = 0u;
        if (!(static_cast<s32>(res_2) >= 22)) {
            u32 val_3 = 0u;
            if (!(!(static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x8cu)), 0x0u))) >
                    static_cast<f64>(0.0f)))) {
                val_3 = 1u;
            }
            val_4 = val_3;
        }
        return (val_4 & 0xffu);
    }
}

u32 helper_ai_02681a04(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) != 0u) {
        const u32 res_1 = botw::abi::call<u32>(0x026817f4u, self);
        const f32 fres_2 = botw::abi::call<f32>(0x0267f9c8u, self, res_1);
        u32 val_5 = 0u;
        if (!(!(static_cast<f64>(fres_2) == static_cast<f64>(1.0f)))) {
            const u32 res_3 = botw::abi::call<u32>(0x02597930u, self);
            u32 val_4 = 0u;
            if (!(res_3 == 0u)) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        return (val_5 & 0xffu);
    } else {
        return 0u;
    }
}

void helper_ai_0271dfc8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    botw::abi::call<void>(0x0271d688u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011d28cu;
    botw::abi::call<void>(0x030ec7dcu, param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1011d298u>("IsAttackPatternFixed");
    botw::abi::call<void>(0x030ec860u, param_b, static_cast<u32>(fieldAt<u8>(tmp_1, 0x0u)),
                          local_buf.ptr(), 0xffffffffu);
    return;
}

u32 helper_ai_0272a138(u32 self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011e948u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1011e950u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_02747830(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x026fafb4u, self, param_b);
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)) != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10122c80u;
        const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    if (!(val_3 == 0u)) {
        fieldAt<be<u32>>(param_b, 0x0u) = 3u;
    }
    return;
}

void helper_ai_027526b0(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        const u32 tmp_1 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
        auto* ptr_res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 130u);
        if (!(ptr_res_2 == nullptr)) {
            u32 val_3 = static_cast<u32>(fieldAt<u8>(ptr_res_2, 0xfu));
            if (!(static_cast<u32>(fieldAt<u8>(ptr_res_2, 0xfu)) != 0u)) {
                val_3 = static_cast<u32>(fieldAt<u8>(ptr_res_2, 0xdu));
            }
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = val_3;
            const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_4 ^ 0x80000000u);
            botw::abi::call<void>(0x03713060u, tmp_1, 0xau);
        }
    }
    return;
}

u32 helper_ai_027691c8(u32 self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10128a34u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10128a18u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_027dd7f4(u32 self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101346f0u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x101348a4u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_02944694(void* self, void* param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_1;
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_2;
    if (!(static_cast<f64>(fparam_1) == static_cast<f64>(0.0f))) {
        botw::abi::call<void>(0x037ce568u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              static_cast<f32>(fparam_1));
    }
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_5 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_11 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    const f32 ftmp_12 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
    const f32 ftmp_13 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u))) +
                         static_cast<f64>(ftmp_9));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_11);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_12);
    return;
}

void helper_ai_02bfb664(void* self, u32 param_b) {
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1049054cu>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x1049054cu>() = 1u;
            botw::global_at<be<u32>, 0x10490550u>() = 0x101bd74cu;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                botw::abi::call<void>(0x02c02d24u, ptr_val_4, param_b);
            }
        }
    }
    return;
}

u32 helper_ai_02d35928(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x03076dccu);
    if (res_1 != 0u) {
        return 0u;
    } else {
        if (((~((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u)), 0x110u)) &
                 0x10000u) +
                0xffffffffu)) +
             (static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u)), 0x110u)) &
              0x10000u) +
             ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x1298u)), 0x110u)) &
                                 0x10000u)) +
               0xffffffffull) >>
              32)) != 0u) {
            return 0u;
        } else {
            if (((~((static_cast<u32>(fieldAt<be<u32>>(
                         (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) + 0x4u),
                         0x10cu)) &
                     0x40000u) +
                    0xffffffffu)) +
                 (static_cast<u32>(fieldAt<be<u32>>(
                      (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) + 0x4u),
                      0x10cu)) &
                  0x40000u) +
                 ((static_cast<u64>(
                       (static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) +
                             0x4u),
                            0x10cu)) &
                        0x40000u)) +
                   0xffffffffull) >>
                  32)) != 0u) {
                return 0u;
            } else {
                if (((~((static_cast<u32>(fieldAt<be<u32>>(
                             (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) +
                              0x4u),
                             0x10cu)) &
                         0x80000u) +
                        0xffffffffu)) +
                     (static_cast<u32>(fieldAt<be<u32>>(
                          (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) +
                           0x4u),
                          0x10cu)) &
                      0x80000u) +
                     ((static_cast<u64>(
                           (static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x1298u))) +
                                 0x4u),
                                0x10cu)) &
                            0x80000u)) +
                       0xffffffffull) >>
                      32)) == 0u) {
                    const u32 res_2 = botw::abi::call<u32>(
                        0x02de42bcu, rawPtr(fieldAt<gptr<void>>(self, 0x1298u)));
                    return res_2;
                } else {
                    return 0u;
                }
            }
        }
    }
}

void helper_ai_025358e4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    virtualCall<void>(self, 0xcu, 37u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(150.0f);
    fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(150.0f);
    fieldAt<be<f32>>(self, 0x74u) = static_cast<f32>(-1.0f);
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<u8>(self, 0x9du) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x78u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x7cu) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x80u) = static_cast<f32>(-1.0f);
    return;
}

u32 helper_ai_026ff124(void* self) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x03799da8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_1 != nullptr) {
        u32 val_5 = 0u;
        if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u)) & 0x1u) == 0u)) {
            u32 val_4 = 0u;
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<u8>(ptr_res_1, 0x88u))) != 2)) {
                const u32 res_2 = botw::abi::call<u32>(0x026fcde0u, self);
                u32 val_3 = 0u;
                if (!(res_2 != 0u)) {
                    val_3 = 1u;
                }
                val_4 = val_3;
            }
            val_5 = val_4;
        }
        return (val_5 & 0xffu);
    } else {
        return 0u;
    }
}

void helper_ai_02752bac(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x260u))) > static_cast<f64>(0.0f)))) {
        const u32 res_1 =
            botw::abi::call<u32>(0x037966a8u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0344a890u, res_1);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
            botw::abi::call<void>(0x0344ae90u, res_1, local_buf.ptr());
        }
    }
    botw::abi::call<void>(0x025e8af8u, self);
    return;
}

void helper_ai_027e79d8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0339d744u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xffffffdfu);
    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
    const u32 tmp_4 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_4 ^ 0x80000000u);
    const f32 ftmp_5 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(-1.0f);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10136a5cu>("\350\220\275\344\270\213"), nullptr);
    return;
}

void helper_ai_028858bc(void* self) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<be<u32>>(self, 0x44u) = tmp_2;
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(self, 0x48u) = tmp_4;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(self, 0x4cu) = tmp_5;
    virtualCall<void>(tmp_3, 0xe8u, 92u, 2u, static_cast<f32>(0.0f));
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(-1.0f);
    return;
}

void helper_ai_028fa864(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1015e41cu;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu));
                fieldAt<be<u32>>(ptr_val_2, 0xa18u) = tmp_4;
            }
        }
    }
    return;
}

void helper_ai_0350eebc(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10493fe0u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10493fe0u>() = 1u;
        botw::global_at<be<u32>, 0x10493fe4u>() = 0x102d4070u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(
                    0x0355be50u,
                    static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(
                            rawPtr(botw::global_at<gptr<void>, 0x1047c390u>()), 0x1cu)),
                        0x10u)),
                    ptr_val_2);
            }
        }
    }
    return;
}

void helper_ai_0350ef90(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10493fe0u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10493fe0u>() = 1u;
        botw::global_at<be<u32>, 0x10493fe4u>() = 0x102d4070u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(
                    0x0355c300u,
                    static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(
                            rawPtr(botw::global_at<gptr<void>, 0x1047c390u>()), 0x1cu)),
                        0x10u)),
                    ptr_val_2);
            }
        }
    }
    return;
}

u32 helper_ai_024dfff0(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 res_1 =
        virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, param_b);
    if (res_1 == 0u) {
        return 0u;
    } else {
        botw::abi::call<void>(0x034677b0u, res_1, local_buf.ptr(),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), param_b);
        const u32 res_3 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
        botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
        return res_3;
    }
}

void helper_ai_02519718(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x02519660u, self);
    if (res_1 == 0u) {
        const u32 tmp_3 =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) ^
             0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
        const f32 ftmp_4 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x98u) = static_cast<f32>(ftmp_4);
        fieldAt<be<f32>>(self, 0x9cu) = static_cast<f32>(ftmp_4);
        fieldAt<be<f32>>(self, 0xa0u) = static_cast<f32>(-1.0f);
        return;
    } else {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x98u));
        return;
    }
}

void helper_ai_0253c890(void* self) {
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x140u)) == 0u)) {
        if (static_cast<u32>(fieldAt<u8>(self, 0x141u)) == 0u) {
            const u32 res_1 = botw::abi::call<u32>(0x0253c7dcu);
            if (!(res_1 == 0u)) {
                botw::abi::call<void>(0x0253c804u, self);
                fieldAt<u8>(self, 0x141u) = static_cast<u8>(1u);
            }
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x0253c67cu, self);
            if (res_2 == 0u) {
                if (!(static_cast<u32>(fieldAt<u8>(self, 0x141u)) != 0u)) {
                    const u32 res_3 = botw::abi::call<u32>(0x0253c7dcu);
                    if (!(res_3 == 0u)) {
                        botw::abi::call<void>(0x0253c804u, self);
                        fieldAt<u8>(self, 0x141u) = static_cast<u8>(1u);
                    }
                }
            } else {
                botw::abi::call<void>(0x0253c72cu, self);
                fieldAt<u8>(self, 0x141u) = static_cast<u8>(0u);
            }
        }
    }
    return;
}

void helper_ai_02548500(void* self, void* param_b) {
    if (!(param_b == nullptr)) {
        virtualCall<void>(self, 0xcu, 35u, param_b);
        const f32 fres_1 = botw::abi::call<f32>(
            0x04210d48u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x6cu))));
        const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
        const f32 ftmp_4 =
            static_cast<f32>(((static_cast<f64>(fres_1) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x64u)))) +
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_4);
        const f32 ftmp_6 =
            static_cast<f32>(static_cast<f64>(ftmp_2) +
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x78u))));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_6);
        const f32 fres_10 = botw::abi::call<f32>(
            0x04210514u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x70u))));
        const f32 ftmp_13 =
            static_cast<f32>(((static_cast<f64>(fres_10) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x68u)))) +
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_13);
    }
    return;
}

u32 helper_ai_025596a4(void* self) {
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu))) >
        static_cast<f64>(1.1920929e-07f)) {
        return 0u;
    } else {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x68u));
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x68u))) >
            static_cast<f64>(1.1920929e-07f)) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

void helper_ai_025b05e4(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4u)), 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100eb5a8u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) & 0xffffefffu);
                fieldAt<be<u32>>(ptr_val_3, 0xa0cu) = tmp_5;
            }
        }
    }
    return;
}

void helper_ai_025b2144(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4u)), 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100eb5a8u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) | 0x1000u);
                fieldAt<be<u32>>(ptr_val_3, 0xa0cu) = tmp_5;
            }
        }
    }
    return;
}

u32 helper_ai_026d5fd4(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x026d5e78u, self);
    if (res_1 == 0u) {
        return 0u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02957ee8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                 static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))));
        u32 val_5 = 0u;
        if (res_2 == 0u) {
            val_5 = 0u;
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x026d5eb4u);
            u32 val_4 = 1u;
            if (!(res_3 != 0u)) {
                val_4 = 0u;
            }
            val_5 = val_4;
        }
        return (val_5 & 0xffu);
    }
}

u32 helper_ai_02768edc(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10128aa4u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_4 = 0u;
        if (res_2 == 0u) {
            val_4 = 1u;
        } else {
            u32 val_3 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x1ccu)), 0x0u)) ==
                  0u)) {
                val_3 = 1u;
            }
            val_4 = val_3;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_027fc9d8(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    u32 val_6 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)) == 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x101399ecu>("\350\220\275\344\270\213");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_5 = 0u;
        if (!(res_3 != 0u)) {
            u32 val_4 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x149u)) == 0u)) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        val_6 = val_5;
    }
    return ((~(val_6 + 0xffffffffu)) + val_6 + ((static_cast<u64>(val_6) + 0xffffffffull) >> 32));
}
BOTW_EXPORT(0x02589f98, &helper_ai_02589f98);
BOTW_EXPORT(0x02591e4c, &helper_ai_02591e4c);
BOTW_EXPORT(0x02599210, &helper_ai_02599210);
BOTW_EXPORT(0x025db98c, &helper_ai_025db98c);
BOTW_EXPORT(0x025dbad4, &helper_ai_025dbad4);
BOTW_EXPORT(0x025e9c94, &helper_ai_025e9c94);
BOTW_EXPORT(0x0263abfc, &helper_ai_0263abfc);
BOTW_EXPORT(0x0269b34c, &helper_ai_0269b34c);
BOTW_EXPORT(0x026d6084, &helper_ai_026d6084);
BOTW_EXPORT(0x02709c74, &helper_ai_02709c74);
BOTW_EXPORT(0x0270c0b8, &helper_ai_0270c0b8);
BOTW_EXPORT(0x02713e68, &helper_ai_02713e68);
BOTW_EXPORT(0x0272f508, &helper_ai_0272f508);
BOTW_EXPORT(0x02760210, &helper_ai_02760210);
BOTW_EXPORT(0x0277fe54, &helper_ai_0277fe54);
BOTW_EXPORT(0x027840d4, &helper_ai_027840d4);
BOTW_EXPORT(0x0278421c, &helper_ai_0278421c);
BOTW_EXPORT(0x0278814c, &helper_ai_0278814c);
BOTW_EXPORT(0x027dd4e4, &helper_ai_027dd4e4);
BOTW_EXPORT(0x027df134, &helper_ai_027df134);
BOTW_EXPORT(0x027fca68, &helper_ai_027fca68);
BOTW_EXPORT(0x02858620, &helper_ai_02858620);
BOTW_EXPORT(0x02868398, &helper_ai_02868398);
BOTW_EXPORT(0x028a29b4, &helper_ai_028a29b4);
BOTW_EXPORT(0x028a48ec, &helper_ai_028a48ec);
BOTW_EXPORT(0x02912c48, &helper_ai_02912c48);
BOTW_EXPORT(0x02919ebc, &helper_ai_02919ebc);
BOTW_EXPORT(0x0292604c, &helper_ai_0292604c);
BOTW_EXPORT(0x02946e3c, &helper_ai_02946e3c);
BOTW_EXPORT(0x03271110, &helper_ai_03271110);
BOTW_EXPORT(0x03272e34, &helper_ai_03272e34);
BOTW_EXPORT(0x032730f8, &helper_ai_032730f8);
BOTW_EXPORT(0x02524d78, &helper_ai_02524d78);
BOTW_EXPORT(0x02527440, &helper_ai_02527440);
BOTW_EXPORT(0x02568524, &helper_ai_02568524);
BOTW_EXPORT(0x02665088, &helper_ai_02665088);
BOTW_EXPORT(0x02711fb8, &helper_ai_02711fb8);
BOTW_EXPORT(0x02732b2c, &helper_ai_02732b2c);
BOTW_EXPORT(0x027815a4, &helper_ai_027815a4);
BOTW_EXPORT(0x0286200c, &helper_ai_0286200c);
BOTW_EXPORT(0x028697c4, &helper_ai_028697c4);
BOTW_EXPORT(0x02884e60, &helper_ai_02884e60);
BOTW_EXPORT(0x028967ec, &helper_ai_028967ec);
BOTW_EXPORT(0x028f504c, &helper_ai_028f504c);
BOTW_EXPORT(0x02d32eac, &helper_ai_02d32eac);
BOTW_EXPORT(0x0251752c, &helper_ai_0251752c);
BOTW_EXPORT(0x0254e980, &helper_ai_0254e980);
BOTW_EXPORT(0x0265ee88, &helper_ai_0265ee88);
BOTW_EXPORT(0x0265ef3c, &helper_ai_0265ef3c);
BOTW_EXPORT(0x02794b74, &helper_ai_02794b74);
BOTW_EXPORT(0x028d073c, &helper_ai_028d073c);
BOTW_EXPORT(0x029323e8, &helper_ai_029323e8);
BOTW_EXPORT(0x029811a0, &helper_ai_029811a0);
BOTW_EXPORT(0x024d1fd8, &helper_ai_024d1fd8);
BOTW_EXPORT(0x025337dc, &helper_ai_025337dc);
BOTW_EXPORT(0x0253389c, &helper_ai_0253389c);
BOTW_EXPORT(0x0253c72c, &helper_ai_0253c72c);
BOTW_EXPORT(0x02695230, &helper_ai_02695230);
BOTW_EXPORT(0x0273f1d0, &helper_ai_0273f1d0);
BOTW_EXPORT(0x02749398, &helper_ai_02749398);
BOTW_EXPORT(0x02839840, &helper_ai_02839840);
BOTW_EXPORT(0x028ded10, &helper_ai_028ded10);
BOTW_EXPORT(0x028df40c, &helper_ai_028df40c);
BOTW_EXPORT(0x02910cc4, &helper_ai_02910cc4);
BOTW_EXPORT(0x02d38894, &helper_ai_02d38894);
BOTW_EXPORT(0x032d89f8, &helper_ai_032d89f8);
BOTW_EXPORT(0x025330a4, &helper_ai_025330a4);
BOTW_EXPORT(0x02596f00, &helper_ai_02596f00);
BOTW_EXPORT(0x025aa4c4, &helper_ai_025aa4c4);
BOTW_EXPORT(0x025d9ac8, &helper_ai_025d9ac8);
BOTW_EXPORT(0x025e8af8, &helper_ai_025e8af8);
BOTW_EXPORT(0x025e8c84, &helper_ai_025e8c84);
BOTW_EXPORT(0x02622268, &helper_ai_02622268);
BOTW_EXPORT(0x02622314, &helper_ai_02622314);
BOTW_EXPORT(0x02693d1c, &helper_ai_02693d1c);
BOTW_EXPORT(0x027db084, &helper_ai_027db084);
BOTW_EXPORT(0x0280599c, &helper_ai_0280599c);
BOTW_EXPORT(0x028759d4, &helper_ai_028759d4);
BOTW_EXPORT(0x028a3888, &helper_ai_028a3888);
BOTW_EXPORT(0x028bc618, &helper_ai_028bc618);
BOTW_EXPORT(0x028bf7f4, &helper_ai_028bf7f4);
BOTW_EXPORT(0x028de33c, &helper_ai_028de33c);
BOTW_EXPORT(0x02917974, &helper_ai_02917974);
BOTW_EXPORT(0x0294b0a4, &helper_ai_0294b0a4);
BOTW_EXPORT(0x0327bdf4, &helper_ai_0327bdf4);
BOTW_EXPORT(0x024dc13c, &helper_ai_024dc13c);
BOTW_EXPORT(0x02524b1c, &helper_ai_02524b1c);
BOTW_EXPORT(0x02524bc4, &helper_ai_02524bc4);
BOTW_EXPORT(0x0252e338, &helper_ai_0252e338);
BOTW_EXPORT(0x02570100, &helper_ai_02570100);
BOTW_EXPORT(0x025b209c, &helper_ai_025b209c);
BOTW_EXPORT(0x025cb1cc, &helper_ai_025cb1cc);
BOTW_EXPORT(0x02644254, &helper_ai_02644254);
BOTW_EXPORT(0x026442fc, &helper_ai_026442fc);
BOTW_EXPORT(0x0266b1c8, &helper_ai_0266b1c8);
BOTW_EXPORT(0x026a70fc, &helper_ai_026a70fc);
BOTW_EXPORT(0x026bce38, &helper_ai_026bce38);
BOTW_EXPORT(0x027a8730, &helper_ai_027a8730);
BOTW_EXPORT(0x027fd2d4, &helper_ai_027fd2d4);
BOTW_EXPORT(0x0287716c, &helper_ai_0287716c);
BOTW_EXPORT(0x0287ed34, &helper_ai_0287ed34);
BOTW_EXPORT(0x0287ee18, &helper_ai_0287ee18);
BOTW_EXPORT(0x02896744, &helper_ai_02896744);
BOTW_EXPORT(0x028f9edc, &helper_ai_028f9edc);
BOTW_EXPORT(0x028fcd40, &helper_ai_028fcd40);
BOTW_EXPORT(0x029756bc, &helper_ai_029756bc);
BOTW_EXPORT(0x0327bc14, &helper_ai_0327bc14);
BOTW_EXPORT(0x0252ebf0, &helper_ai_0252ebf0);
BOTW_EXPORT(0x0263b090, &helper_ai_0263b090);
BOTW_EXPORT(0x02713288, &helper_ai_02713288);
BOTW_EXPORT(0x02880a80, &helper_ai_02880a80);
BOTW_EXPORT(0x0290ad28, &helper_ai_0290ad28);
BOTW_EXPORT(0x024f9454, &helper_ai_024f9454);
BOTW_EXPORT(0x025813cc, &helper_ai_025813cc);
BOTW_EXPORT(0x02669b94, &helper_ai_02669b94);
BOTW_EXPORT(0x02669c44, &helper_ai_02669c44);
BOTW_EXPORT(0x02669ce4, &helper_ai_02669ce4);
BOTW_EXPORT(0x02694ee4, &helper_ai_02694ee4);
BOTW_EXPORT(0x0270f034, &helper_ai_0270f034);
BOTW_EXPORT(0x0274a8ec, &helper_ai_0274a8ec);
BOTW_EXPORT(0x027ab930, &helper_ai_027ab930);
BOTW_EXPORT(0x027f8144, &helper_ai_027f8144);
BOTW_EXPORT(0x0285db10, &helper_ai_0285db10);
BOTW_EXPORT(0x029131e4, &helper_ai_029131e4);
BOTW_EXPORT(0x02913284, &helper_ai_02913284);
BOTW_EXPORT(0x02914094, &helper_ai_02914094);
BOTW_EXPORT(0x02914134, &helper_ai_02914134);
BOTW_EXPORT(0x029149f4, &helper_ai_029149f4);
BOTW_EXPORT(0x02914a94, &helper_ai_02914a94);
BOTW_EXPORT(0x029151a8, &helper_ai_029151a8);
BOTW_EXPORT(0x029178d4, &helper_ai_029178d4);
BOTW_EXPORT(0x02d356dc, &helper_ai_02d356dc);
BOTW_EXPORT(0x024dc714, &helper_ai_024dc714);
BOTW_EXPORT(0x024fc9f4, &helper_ai_024fc9f4);
BOTW_EXPORT(0x02526ac0, &helper_ai_02526ac0);
BOTW_EXPORT(0x02526c18, &helper_ai_02526c18);
BOTW_EXPORT(0x025474c8, &helper_ai_025474c8);
BOTW_EXPORT(0x025c4b7c, &helper_ai_025c4b7c);
BOTW_EXPORT(0x025ebf30, &helper_ai_025ebf30);
BOTW_EXPORT(0x02605b98, &helper_ai_02605b98);
BOTW_EXPORT(0x0266b3d4, &helper_ai_0266b3d4);
BOTW_EXPORT(0x0269d440, &helper_ai_0269d440);
BOTW_EXPORT(0x026d7bbc, &helper_ai_026d7bbc);
BOTW_EXPORT(0x0270cf9c, &helper_ai_0270cf9c);
BOTW_EXPORT(0x02897620, &helper_ai_02897620);
BOTW_EXPORT(0x028f9b28, &helper_ai_028f9b28);
BOTW_EXPORT(0x02939fe8, &helper_ai_02939fe8);
BOTW_EXPORT(0x029468a4, &helper_ai_029468a4);
BOTW_EXPORT(0x02949548, &helper_ai_02949548);
BOTW_EXPORT(0x0296f18c, &helper_ai_0296f18c);
BOTW_EXPORT(0x029737cc, &helper_ai_029737cc);
BOTW_EXPORT(0x02999590, &helper_ai_02999590);
BOTW_EXPORT(0x02570388, &helper_ai_02570388);
BOTW_EXPORT(0x025c9618, &helper_ai_025c9618);
BOTW_EXPORT(0x025cb134, &helper_ai_025cb134);
BOTW_EXPORT(0x025e984c, &helper_ai_025e984c);
BOTW_EXPORT(0x02621020, &helper_ai_02621020);
BOTW_EXPORT(0x0265f0ac, &helper_ai_0265f0ac);
BOTW_EXPORT(0x02681a04, &helper_ai_02681a04);
BOTW_EXPORT(0x0271dfc8, &helper_ai_0271dfc8);
BOTW_EXPORT(0x0272a138, &helper_ai_0272a138);
BOTW_EXPORT(0x02747830, &helper_ai_02747830);
BOTW_EXPORT(0x027526b0, &helper_ai_027526b0);
BOTW_EXPORT(0x027691c8, &helper_ai_027691c8);
BOTW_EXPORT(0x027dd7f4, &helper_ai_027dd7f4);
BOTW_EXPORT(0x02944694, &helper_ai_02944694);
BOTW_EXPORT(0x02bfb664, &helper_ai_02bfb664);
BOTW_EXPORT(0x02d35928, &helper_ai_02d35928);
BOTW_EXPORT(0x025358e4, &helper_ai_025358e4);
BOTW_EXPORT(0x026ff124, &helper_ai_026ff124);
BOTW_EXPORT(0x02752bac, &helper_ai_02752bac);
BOTW_EXPORT(0x027e79d8, &helper_ai_027e79d8);
BOTW_EXPORT(0x028858bc, &helper_ai_028858bc);
BOTW_EXPORT(0x028fa864, &helper_ai_028fa864);
BOTW_EXPORT(0x0350eebc, &helper_ai_0350eebc);
BOTW_EXPORT(0x0350ef90, &helper_ai_0350ef90);
BOTW_EXPORT(0x024dfff0, &helper_ai_024dfff0);
BOTW_EXPORT(0x02519718, &helper_ai_02519718);
BOTW_EXPORT(0x0253c890, &helper_ai_0253c890);
BOTW_EXPORT(0x02548500, &helper_ai_02548500);
BOTW_EXPORT(0x025596a4, &helper_ai_025596a4);
BOTW_EXPORT(0x025b05e4, &helper_ai_025b05e4);
BOTW_EXPORT(0x025b2144, &helper_ai_025b2144);
BOTW_EXPORT(0x026d5fd4, &helper_ai_026d5fd4);
BOTW_EXPORT(0x02768edc, &helper_ai_02768edc);
BOTW_EXPORT(0x027fc9d8, &helper_ai_027fc9d8);

} // namespace uking::ai
