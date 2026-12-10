// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_ai_024f7034(u32 self) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    auto* ptr_res_1 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x2cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_6);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x24f7994u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100cf30cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100cf318u>(
            "\345\274\267\345\210\266\343\203\257\343\203\274\343\203\227\345\233\236\351\201\277"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x24f7a30u, 0u);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void helper_ai_02524288(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 res_4 = virtualCall<u32>(ptr_val_2, 0xe8u, 152u);
                if (res_4 == 0u) {
                    if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) == 0u)) {
                        botw::abi::call<void>(0x0383e968u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    }
                } else {
                    if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) != 0u)) {
                        botw::abi::call<void>(0x0383e968u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    }
                }
                fieldAt<u8>(self, 0x29u) = static_cast<u8>(res_4);
            }
        }
    }
    return;
}

void helper_ai_025701a8(void* self) {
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
                fieldAt<be<u32>>(self, 0x1f8u) = 2u;
                fieldAt<be<f32>>(self, 0x220u) = static_cast<f32>(900.0f);
                botw::abi::call<void>(0x0255438cu, self, (reinterpret_cast<u8*>(self) + 0x1b8u),
                                      0x10549db0u, static_cast<f32>(-1.0f));
                virtualCall<void>(self, 0xcu, 39u, static_cast<f32>(-1.0f));
            }
        }
    }
    return;
}

void helper_ai_02570298(void* self) {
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
                fieldAt<be<u32>>(self, 0x1f8u) = 3u;
                fieldAt<be<f32>>(self, 0x220u) = static_cast<f32>(1200.0f);
                botw::abi::call<void>(0x0255438cu, self, (reinterpret_cast<u8*>(self) + 0x1c8u),
                                      0x10549db0u, static_cast<f32>(-1.0f));
                virtualCall<void>(self, 0xcu, 39u, static_cast<f32>(-1.0f));
            }
        }
    }
    return;
}

void helper_ai_02595614(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 tmp_1 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) & 0xfffffffbu);
    fieldAt<be<u32>>(self, 0x7cu) = tmp_1;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2595fb0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e8080u;
    const u32 res_3 = botw::abi::call<u32>(0x0294e940u, tmp_2);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100e808cu>("TargetVel");
    const u32 res_5 = botw::abi::call<u32>(0x0294eb44u, tmp_4);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_5,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e8078u>("\351\200\237\346\224\273"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x259604cu, 0u);
    return;
}

void helper_ai_02616330(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    const f32 ftmp_1 = static_cast<f32>(botw::global_at<be<f32>, 0x10549ddcu>());
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_1);
    const f32 ftmp_3 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de0u>());
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de4u>());
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_5);
    const u32 tmp_7 = static_cast<u32>(botw::global_at<be<u32>, 0x10549de8u>());
    const u32 tmp_8 = static_cast<u32>(botw::global_at<be<u32>, 0x10549decu>());
    const u32 tmp_9 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df0u>());
    auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x5cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_9;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_8;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_7;
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
        static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_10, 0x0u))))));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
        static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_10, 0x0u))))));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
        static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_10, 0x0u))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_19);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_20);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_17);
    botw::abi::call<void>(0x020344ecu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          local_buf.ptr());
    const f32 ftmp_21 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u)))))));
    const f32 ftmp_27 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))))))))));
    const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_39 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))))))))));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_27);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_39);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(static_cast<f32>(
        ((static_cast<f64>(ftmp_33) * static_cast<f64>(ftmp_35)) + static_cast<f64>(ftmp_21))));
    return;
}

void helper_ai_0267e668(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x88u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_1 ^ 0x80000000u);
    const f32 ftmp_2 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0xe4u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0xe8u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0xecu) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2681ddcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10108320u;
    const u32 res_5 = botw::abi::call<u32>(0x0294e940u, tmp_4);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_5,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010832cu>("\346\227\213\345\233\236\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2681e78u, 0u);
    return;
}

void helper_ai_0268fb70(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0268fb0cu, self, 1u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1010ab48u>("ChanceWaitShader");
    botw::abi::call<void>(0x0370dcfcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)),
                          local_buf.ptr(), 0u, 0u, 1u, 1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x269293cu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010ab3cu;
    const u32 res_3 = botw::abi::call<u32>(0x0294e940u, tmp_2);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010ab34u>("\347\200\225\346\255\273"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26929d8u, 0u);
    return;
}

void helper_ai_02690e90(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0268fb0cu, self, 1u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1010ad58u>("ChanceWaitShader");
    botw::abi::call<void>(0x0370dcfcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)),
                          local_buf.ptr(), 0u, 0u, 1u, 1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x269293cu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010ad4cu;
    const u32 res_3 = botw::abi::call<u32>(0x0294e940u, tmp_2);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010ad6cu>("\343\203\201\343\203\243\343\203\263\343\202\271"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26929d8u, 0u);
    return;
}

void helper_ai_026adeec(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010e898u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1010e8a8u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    if (val_4 != 0u) {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    } else {
        const u32 res_5 = virtualCall<u32>(self, 0xcu, 51u, param_c);
        if (static_cast<s32>(res_5) != 2) {
            botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
            return;
        } else {
            if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2bcu)), 0x0u)) ==
                0u) {
                botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
                return;
            } else {
                fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                return;
            }
        }
    }
}

void helper_ai_02939ef8(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x03798754u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x03713060u, res_1, 0xau);
        const u32 res_2 =
            botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(res_2 == 0u)) {
            const u32 res_3 = botw::abi::call<u32>(0x0344a464u, res_2);
            if (static_cast<u32>(fieldAt<u8>(self, 0x5cu)) == 0u) {
                if ((((static_cast<u32>(std::countl_zero(res_3)) << 27u) |
                      (static_cast<u32>(std::countl_zero(res_3)) >> 5u)) &
                     0x7ffffffu) == 0u) {
                    botw::abi::call<void>(0x03713060u, res_1, 1u);
                } else {
                    botw::abi::call<void>(0x03713060u, res_1, 2u);
                    botw::abi::call<void>(0x03713060u, res_1, 1u);
                }
            } else {
                botw::abi::call<void>(0x03713060u, res_1, 1u);
            }
        }
    }
    return;
}

void helper_ai_02d38e98(void* self, u32 param_b) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (!(ptr_val_8 == nullptr)) {
        const u32 res_9 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (!(res_9 == 0u)) {
            if (!(ptr_val_8 == nullptr)) {
                botw::abi::call<void>(0x02d377bcu, ptr_val_8, param_b);
            }
        }
    }
    return;
}

u32 helper_ai_02502adc(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* ptr_res_2 = botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_4;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_10);
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_16 = static_cast<f32>(
        static_cast<f64>(ftmp_8) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(ftmp_9) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_16);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_18 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_14))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_14)))))));
    const u32 res_20 = botw::abi::call<u32>(0x025020e0u, self);
    u32 val_23 = 0u;
    if (!(res_20 != 0u)) {
        u32 val_22 = 0u;
        if (static_cast<f64>(ftmp_18) >
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) {
            val_22 = 1u;
        } else {
            u32 val_21 = 0u;
            if (!(!(static_cast<f64>(ftmp_18) <
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) *
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))))))) {
                val_21 = 1u;
            }
            val_22 = val_21;
        }
        val_23 = val_22;
    }
    return (val_23 & 0xffu);
}

void helper_ai_02581b1c(void* self, void* param_b) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486330u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486330u>() = 1u;
        botw::global_at<be<u32>, 0x10486334u>() = 0x100e4978u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                virtualCall<void>(ptr_val_3, 0xe8u, 97u);
                u32 loop_val_5 = 6u;
                u32 loop_val_6 = 0u;
                while (true) {
                    const u32 res_7 = botw::abi::call<u32>(
                        0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), loop_val_6);
                    if (!(res_7 == 0u)) {
                        const u32 res_8 = botw::abi::call<u32>(
                            0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            loop_val_6);
                        if (!(static_cast<s32>(res_8) == -1)) {
                            const u32 tmp_9 = (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)) |
                                               ((res_8 & 0x20u) ? 0u : (1u << (res_8 & 0x1fu))));
                            fieldAt<be<u32>>(param_b, 0x0u) = tmp_9;
                        }
                    }
                    if ((loop_val_5 + 0xffffffffu) != 0u) {
                        loop_val_5 = (loop_val_5 + 0xffffffffu);
                        loop_val_6 = (loop_val_6 + 0x1u);
                        continue;
                    } else {
                        loop_val_5 = (loop_val_5 + 0xffffffffu);
                        loop_val_6 = (loop_val_6 + 0x1u);
                        break;
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_025aa3d8(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const f32 fres_3 = botw::abi::call<f32>(
        0x02b6bce4u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) +
                         static_cast<f64>(fres_3));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(
        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0xcu));
    const f32 ftmp_10 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
    const f32 ftmp_14 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(
        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(
        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x2cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(
        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_20);
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(
        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x18u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_22);
    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(
        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_25;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_26);
    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_24;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_28;
    botw::abi::call<void>(0x02b66938u, res_1, local_buf.ptr(), static_cast<f32>(ftmp_6),
                          static_cast<f32>(ftmp_14), static_cast<f32>(ftmp_10),
                          static_cast<f32>(3.14159274f), static_cast<f32>(3.40282347e+38f),
                          static_cast<f32>(0.800000012f));
    return;
}

u32 helper_ai_025d3e44(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u) {
        return 0u;
    } else {
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0xc8u))) >
            static_cast<f64>(1.1920929e-07f)) {
            return 0u;
        } else {
            const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            const u32 res_2 = botw::abi::call<u32>(
                0x02b67054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
            if (res_2 == 0u) {
                return 0u;
            } else {
                const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0xacu));
                auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x58u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
                const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0xb4u));
                const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0xb0u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_6;
                const f32 ftmp_9 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u))));
                const f32 ftmp_10 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x4u))));
                const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_9);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_10);
                const f32 ftmp_15 = static_cast<f32>(
                    static_cast<f64>(ftmp_11) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_15);
                const f32 fres_17 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
                if (!(static_cast<f64>(fres_17) > static_cast<f64>(5.0f))) {
                    const u32 res_18 = botw::abi::call<u32>(
                        0x029569b0u, tmp_1,
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc0u)), 0x0u))),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc4u)), 0x0u))));
                    return res_18;
                } else {
                    return 0u;
                }
            }
        }
    }
}

u32 helper_ai_026211b8(void* self, void* param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x025ca994u, self, param_b);
    if (res_1 == 0u) {
        return 0u;
    } else {
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2acu))) >
              static_cast<f64>(0.0f))) {
            return 1u;
        } else {
            void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x100f9050u;
                ptr_val_7 = tmp_2;
            }
            if (ptr_val_7 == nullptr) {
                return 1u;
            } else {
                const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
                if (res_8 == 0u) {
                    return 1u;
                } else {
                    if (ptr_val_7 == nullptr) {
                        return 1u;
                    } else {
                        if (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)) == 0u) {
                            return 1u;
                        } else {
                            const u32 res_9 = botw::abi::call<u32>(
                                0x0378daccu, static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x83cu)),
                                static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)));
                            if (res_9 != 0u) {
                                return 0u;
                            } else {
                                return 1u;
                            }
                        }
                    }
                }
            }
        }
    }
}

void helper_ai_026b20c8(void* self, u32 param_b) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<u8>(self, 0x28u));
    fieldAt<be<u32>>(self, 0x30u) = param_b;
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(((tmp_1 | 0x50u) & 0xdfu));
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(0.0f);
    auto* ptr_res_3 = virtualCall<void*>(tmp_2, 0xe8u, 130u, param_b);
    if (!(ptr_res_3 == nullptr)) {
        botw::abi::call<void>(0x0331e314u, (reinterpret_cast<u8*>(ptr_res_3) + 0x100u));
        fieldAt<be<u32>>(ptr_res_3, 0x100u) = 0x200u;
    }
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048688cu>()) != 0u)) {
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x1048688cu>() = 1u;
        botw::global_at<be<u32>, 0x104868f0u>() = 0x1010f000u;
        ptr_val_5 = tmp_4;
    }
    void* ptr_val_8 = nullptr;
    if (ptr_val_5 == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
        void* ptr_val_7 = ptr_val_5;
        if (!(res_6 != 0u)) {
            ptr_val_7 = nullptr;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(ptr_val_8 == nullptr)) {
        botw::abi::call<void>(0x032e689cu, ptr_val_8, 1u);
    }
    return;
}

void helper_ai_0274b374(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_1 ^ 0x80000000u);
    const f32 ftmp_2 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x8cu) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x274cc10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10123674u>("TargetPos");
    const u32 res_5 = botw::abi::call<u32>(0x0294e940u, tmp_4);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_5,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012366cu>("\350\255\246\346\210\222"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x274ccacu, 0u);
    return;
}

void helper_ai_0274b460(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_1 ^ 0x80000000u);
    const f32 ftmp_2 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x8cu) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x274cc10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10123688u>("TargetPos");
    const u32 res_5 = botw::abi::call<u32>(0x0294e940u, tmp_4);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_5,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10123680u>("\350\246\263\345\257\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x274ccacu, 0u);
    return;
}

u32 helper_ai_027dacb8(u32 self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (param_c == nullptr) {
        return 0u;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(param_c, 0x60u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485e9cu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(param_c, 0x60u));
            botw::global_at<be<u32>, 0x10485e9cu>() = 1u;
            botw::global_at<be<u32>, 0x10486518u>() = 0x101342d8u;
            ptr_val_4 = tmp_2;
        }
        if (ptr_val_4 == nullptr) {
            return 0u;
        } else {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0x0u, 0u);
            if (res_5 == 0u) {
                return 0u;
            } else {
                if (ptr_val_4 == nullptr) {
                    return 0u;
                } else {
                    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                    botw::abi::call<void>(0x0312a6e4u, ptr_val_4, local_buf.ptr());
                    const u32 res_6 = botw::abi::call<u32>(0x03393850u, local_buf.ptr());
                    if (res_6 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        return 0u;
                    } else {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        return 1u;
                    }
                }
            }
        }
    }
}

void helper_ai_027eed00(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101387fcu>("CreateDamaged");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1013880cu>("DropTable");
    botw::abi::call<void>(0x030ec270u, (tmp_2 + 0xd4u), local_buf.ptr(),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x037a1f2cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* ptr_res_3 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 133u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486524u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486524u>() = 1u;
        botw::global_at<be<u32>, 0x10486528u>() = 0x101387e8u;
    }
    if (!(ptr_res_3 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_res_3, 0x4u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_res_3 == nullptr)) {
                const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u16>>(ptr_res_3, 0x8u)) | 0x200u);
                fieldAt<be<u16>>(ptr_res_3, 0x8u) = static_cast<u16>(tmp_6);
            }
        }
    }
    return;
}

u32 helper_ai_028d4ba8(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (param_b == nullptr) {
        return 0u;
    } else {
        if (rawPtr(fieldAt<gptr<void>>(param_b, 0x60u)) == nullptr) {
            return 0u;
        } else {
            void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(param_b, 0x60u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485e9cu>()) != 0u)) {
                auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(param_b, 0x60u));
                botw::global_at<be<u32>, 0x10485e9cu>() = 1u;
                botw::global_at<be<u32>, 0x10486518u>() = 0x10159ab8u;
                ptr_val_2 = tmp_1;
            }
            const u32 res_3 = virtualCall<u32>(ptr_val_2, 0x0u, 0u);
            if (res_3 == 0u) {
                return 0u;
            } else {
                if (ptr_val_2 == nullptr) {
                    return 0u;
                } else {
                    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                    botw::abi::call<void>(0x0312a6e4u, ptr_val_2, local_buf.ptr());
                    const u32 res_5 =
                        botw::abi::call<u32>(0x030e0790u, local_buf.ptr(), 0xf42c303u);
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return res_5;
                }
            }
        }
    }
}

void helper_ai_0290bfec(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    const f32 ftmp_12 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_10);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    const f32 ftmp_16 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u)))) +
         static_cast<f64>(static_cast<f32>(((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                            static_cast<f64>(ftmp_12))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u)))) +
                 static_cast<f64>(
                     static_cast<f32>(((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                       static_cast<f64>(ftmp_12))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_18 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))))) *
                        static_cast<f64>(ftmp_16)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_20 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))))) *
                        static_cast<f64>(ftmp_16)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_21 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))))) *
                        static_cast<f64>(ftmp_16)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_21);
    }
    auto* tmp_24 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_25;
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_26;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_27;
    const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x0u));
    const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    const f32 ftmp_38 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x0u))))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
    const f32 ftmp_39 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x0u))))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_38);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_39);
    const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_42 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_40);
    fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(static_cast<f32>(
        ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_28)) + static_cast<f64>(ftmp_36))));
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_42);
    return;
}

u32 helper_ai_02d36ebc(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (static_cast<s32>(param_b) != 1) {
        const u32 res_1 = botw::abi::call<u32>(0x033943e0u);
        return res_1;
    } else {
        u32 val_8 = 1u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(self, 0x8dcu)) >> 17u) & 0x1u) != 0u)) {
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x390u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101e2d54u>(
                "\347\233\276\343\202\265\343\203\274\343\203\225\343\202\243\343\203\263");
            const u32 res_5 = botw::abi::call<u32>(0x037b83f0u, tmp_2, local_buf.ptr());
            u32 val_7 = 1u;
            if (!(res_5 != 0u)) {
                u32 val_6 = 1u;
                if (!(((static_cast<u32>(fieldAt<be<u32>>(self, 0x8e0u)) >> 23u) & 0x1u) != 0u)) {
                    val_6 = 0u;
                }
                val_7 = val_6;
            }
            val_8 = val_7;
        }
        if (val_8 == 0u) {
            const u32 res_9 = botw::abi::call<u32>(0x033943e0u);
            return res_9;
        } else {
            void* ptr_val_10 = rawPtr(fieldAt<gptr<void>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x39cu)), 0x78u)),
                0x244u));
            if (!(static_cast<u32>(fieldAt<be<u32>>(
                      rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x39cu)), 0x78u)),
                      0x240u)) <= 0x17u)) {
                ptr_val_10 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                  rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x39cu)), 0x78u)),
                                  0x244u))) +
                              0x5cu);
            }
            return (static_cast<u32>(fieldAt<be<u32>>(ptr_val_10, 0x0u)) + 0x7cu);
        }
    }
}

void helper_ai_025b3fc4(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x184u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_1 ^ 0x80000000u);
    const f32 ftmp_2 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x170u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x174u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x178u) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x25b4bb4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ebb68u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          (reinterpret_cast<u8*>(self) + 0x164u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100ebb74u>("\351\232\240\343\202\214\343\202\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x25b4c50u, 0u);
    return;
}

u32 helper_ai_025cdd9c(void* self, void* param_b) {
    botw::abi::call<void>(0x0378da14u, param_b);
    fieldAt<u8>(param_b, 0x18u) = static_cast<u8>(0u);
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ee408u;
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
                const u32 res_5 =
                    botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(ptr_val_3) + 0x998u));
                if (res_5 == 0u) {
                    return 0u;
                } else {
                    botw::abi::call<void>(0x0378dc60u, param_b,
                                          (reinterpret_cast<u8*>(ptr_val_3) + 0x998u));
                    const u32 tmp_7 = (static_cast<u32>(fieldAt<u8>(param_b, 0x18u)) | 0x1u);
                    fieldAt<u8>(param_b, 0x18u) = static_cast<u8>(tmp_7);
                    return 1u;
                }
            }
        }
    }
}

void helper_ai_025dcc88(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ddb44u);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f0190u;
    const u32 res_2 = botw::abi::call<u32>(0x0294e940u, tmp_1);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f0188u>("RotDir");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f019cu>("\346\250\252\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ddbe0u, 0u);
    return;
}

void helper_ai_0261e6cc(void* self) {
    void* ptr_val_9 = nullptr;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x30u))) > 0) {
        fieldAt<be<u32>>(self, 0x30u) = 0u;
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100f8a44u;
            ptr_val_3 = tmp_2;
        }
        ptr_val_9 = ptr_val_3;
    } else {
        fieldAt<be<u32>>(self, 0x30u) =
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) + 0xffffffffu);
        void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100f8a44u;
            ptr_val_6 = tmp_5;
        }
        ptr_val_9 = ptr_val_6;
    }
    if (!(ptr_val_9 == nullptr)) {
        const u32 res_10 = virtualCall<u32>(ptr_val_9, 0xe8u, 0u);
        if (!(res_10 == 0u)) {
            if (!(ptr_val_9 == nullptr)) {
                fieldAt<be<f32>>(ptr_val_9, 0x9fcu) = static_cast<f32>(0.0f);
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f8a90u>("\343\203\201\343\203\243\343\203\263\343\202\271"),
                     nullptr);
    return;
}

void helper_ai_02632e88(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x02632dc8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26340a0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fbdbcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fbda4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100fbdacu>("\351\201\240\350\267\235\351\233\242\346\224\273\346\222\203"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    fieldAt<be<u32>>(self, 0x38u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) + 0x1u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x263413cu, 0u);
    return;
}

void helper_ai_02707a6c(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_1 ^ 0x80000000u);
    const f32 ftmp_2 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2708d9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011abb0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), tmp_4,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011aba8u>("\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2708e38u, 0u);
    return;
}

void helper_ai_02741070(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
    auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    const f32 ftmp_8 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
    const f32 ftmp_14 =
        static_cast<f32>(static_cast<f64>(ftmp_5) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))));
    const f32 ftmp_15 =
        static_cast<f32>(static_cast<f64>(ftmp_6) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_15);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
    f32 fval_44 = 0.0f;
    f32 fval_45 = 0.0f;
    f32 fval_46 = 0.0f;
    if (static_cast<u32>(fieldAt<u8>(tmp_7, 0x0u)) != 0u) {
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_19 = static_cast<f32>(
            ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                  static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(0.0f))))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        f32 fval_27 = 0.0f;
        f32 fval_28 = ftmp_17;
        f32 fval_29 = ftmp_8;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(0.0f) *
                                                            static_cast<f64>(0.0f))))))))) >
                static_cast<f64>(0.0f)))) {
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            const f32 ftmp_23 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))))) *
                            static_cast<f64>(ftmp_19)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_24 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))))) *
                            static_cast<f64>(ftmp_19)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_23);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_24);
            fval_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
            fval_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            fval_29 = static_cast<f32>(
                static_cast<f64>(ftmp_21) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))))) *
                            static_cast<f64>(ftmp_19)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))) *
                        static_cast<f64>(0.5f))))));
        }
        fval_44 = fval_28;
        fval_45 = fval_29;
        fval_46 = fval_27;
    } else {
        f32 fval_43 = ftmp_8;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  local_buf.ptr(), 0x4u))))))))))) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            const f32 ftmp_35 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_36 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_39 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_8) * static_cast<f64>(ftmp_8)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x4u)))))))))))))) *
                    static_cast<f64>(0.5f))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_35);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_36);
            fval_43 = static_cast<f32>(static_cast<f64>(ftmp_33) * static_cast<f64>(ftmp_39));
        }
        fval_44 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fval_45 = fval_43;
        fval_46 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    }
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(fval_46);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(fval_45);
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(fval_44);
    return;
}

void helper_ai_0276e2d4(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)) ^
         0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x68u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x276f170u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10129868u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), tmp_5,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10129858u>("\350\277\275\346\222\203\343\201\241\346\224\273\346\222\203"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x276f20cu, 0u);
    return;
}

f32 helper_ai_02784cdc(u32 self, void* param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    botw::abi::call<void>(0x02b639bcu);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_1;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_6;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_6;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_7) - static_cast<f64>(fparam_1)));
    const u32 res_9 =
        botw::abi::call<u32>(0x02b67984u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0u,
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0u, 0u);
    if (res_9 == 0u) {
        return std::bit_cast<f32>(0x7f800000u);
    } else {
        return static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    }
}

void helper_ai_02797450(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x40u>> local_buf;
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u, param_b);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048624cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048624cu>() = 1u;
        botw::global_at<be<u32>, 0x104864acu>() = 0x1012e308u;
    }
    if (!(ptr_res_1 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_res_1 == nullptr)) {
                virtualCall<void>(ptr_res_1, 0x1cu, 34u,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
                const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
                const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<u32>>(param_b, 0x0u) = tmp_8;
                fieldAt<be<u32>>(param_b, 0x8u) = tmp_11;
                fieldAt<be<u32>>(param_b, 0x4u) = tmp_12;
            }
        }
    }
    return;
}

void helper_ai_027c21b8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x44u)) == nullptr)) {
        if (static_cast<u32>(fieldAt<u8>(self, 0x4cu)) == 0u) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x44u));
            fieldAt<be<u32>>(tmp_1, 0xb7cu) = 1u;
            botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u);
        } else {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x44u));
            fieldAt<be<u32>>(tmp_3, 0xb7cu) = 0u;
            botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
        }
    }
    const u32 tmp_6 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10131660u;
    botw::abi::call<void>(0x0370ee34u, tmp_6, 0x3bu, local_buf.ptr());
    botw::abi::call<void>(0x02b41780u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0294c72cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
    const f32 ftmp_8 = static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) *
                                        static_cast<f64>(30.0f));
    fieldAt<be<f32>>(self, 0x88u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x80u) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(self, 0x84u) = static_cast<f32>(ftmp_8);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10131664u>("\347\253\213\343\201\241\344\270\212\343\201\214\343\202\213"),
        nullptr);
    return;
}

u32 helper_ai_027c8a28(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    const u32 res_1 =
        virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, param_b);
    u32 val_15 = 0u;
    u32 val_16 = 0u;
    if (!(res_1 == 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_4 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_9;
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_12;
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_6;
        botw::abi::call<void>(0x034677b0u, res_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        const u32 res_13 =
            botw::abi::call<u32>(0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        u32 val_14 = 0u;
        if (!(res_13 == 0u)) {
            val_14 = 1u;
        }
        val_15 = 1u;
        val_16 = val_14;
    }
    if (!(val_15 == 0u)) {
        botw::abi::call<void>(0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
    }
    return ((~(val_16 + 0xffffffffu)) + val_16 +
            ((static_cast<u64>(val_16) + 0xffffffffull) >> 32));
}

f32 helper_ai_0285b9d8(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0xb4u));
    if (res_1 == 0u) {
        return 0.0f;
    } else {
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10147b8cu;
        }
        void* ptr_val_6 = nullptr;
        if (ptr_res_2 == nullptr) {
            ptr_val_6 = nullptr;
        } else {
            const u32 res_4 = virtualCall<u32>(ptr_res_2, 0xe8u, 0u);
            void* ptr_val_5 = ptr_res_2;
            if (!(res_4 != 0u)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        if (ptr_val_6 == nullptr) {
            return 0.0f;
        } else {
            if (rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x394u)) == nullptr) {
                return 0.0f;
            } else {
                if (static_cast<s32>(
                        static_cast<u32>(static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(
                            rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x394u)), 0xcu))))) == -1) {
                    return 0.0f;
                } else {
                    if (static_cast<s32>(
                            static_cast<u32>(static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(
                                rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x394u)), 0xeu))))) == -1) {
                        return 0.0f;
                    } else {
                        auto* ptr_res_7 = botw::abi::call<void*>(
                            0x0370eda4u, rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x394u)));
                        return static_cast<f32>(fieldAt<be<f32>>(ptr_res_7, 0x8u));
                    }
                }
            }
        }
    }
}

u32 helper_ai_02908e30(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10161160u>("\350\241\235\347\252\201");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_14 = 0u;
    if (res_1 != 0u) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        u32 val_6 = 0u;
        if (flag_3) {
            val_6 = 1u;
        } else {
            const bool flag_4 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            u32 val_5 = 0u;
            if (!(!flag_4)) {
                val_5 = 1u;
            }
            val_6 = val_5;
        }
        val_14 = val_6;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10161168u;
        const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_13 = 0u;
        if (!(res_7 == 0u)) {
            auto* child_8 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_9 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
            u32 val_12 = 0u;
            if (flag_9) {
                val_12 = 1u;
            } else {
                const bool flag_10 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
                u32 val_11 = 0u;
                if (!(!flag_10)) {
                    val_11 = 1u;
                }
                val_12 = val_11;
            }
            val_13 = val_12;
        }
        val_14 = val_13;
    }
    return ((~(val_14 + 0xffffffffu)) + val_14 +
            ((static_cast<u64>(val_14) + 0xffffffffull) >> 32));
}

void helper_ai_02910ec0(u32 self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10162620u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_6 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x10162614u>("\350\246\213\345\244\261\343\201\204");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_5 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x1016260cu>("\350\253\246\343\202\201");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_4 = 1u;
            if (!(res_3 != 0u)) {
                val_4 = 0u;
            }
            val_5 = val_4;
        }
        val_6 = val_5;
    }
    if (val_6 == 0u) {
        botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    }
}

void helper_ai_032779a0(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    const u32 res_3 = botw::abi::call<u32>(0x03277778u, self);
    if (!(res_3 != 0u)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
              0u)) {
            const u32 tmp_4 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xfu;
            botw::abi::call<void>(0x03487618u, tmp_4, local_buf.ptr(),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0u)) {
            const u32 tmp_7 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1029dc5cu;
            auto* ptr_res_8 = botw::abi::call<void*>(0x034bcbbcu, tmp_7);
            if (!(ptr_res_8 == nullptr)) {
                u32 val_9 = 0u;
                if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_8, 0xcu)) == 0u)) {
                    val_9 = static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(ptr_res_8, 0x14u)), 0x0u));
                }
                if (!(val_9 == 0u)) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_1;
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0xfu;
                    botw::abi::call<void>(0x03487618u, val_9,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                }
            }
        }
    }
    return;
}

void helper_ai_02535120(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          nullptr)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(
                  rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                  0x1c8u)) == 0u)) {
            auto* tmp_1 =
                rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                                            0x1c8u),
                                           0x0u));
            fieldAt<be<u32>>(tmp_1, 0x2cu) = 0u;
        }
    }
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2535f70u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d8310u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100d82f4u>("\343\203\255\343\202\261\343\203\274\343\202\277\343\203\274\343"
                               "\202\217\343\201\215\345\207\272\343\201\227"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x253600cu, 0u);
    return;
}

void helper_ai_0257001c(void* self) {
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
                fieldAt<be<u32>>(self, 0x1f8u) = 1u;
                botw::abi::call<void>(0x0255438cu, self, (reinterpret_cast<u8*>(self) + 0x1a8u),
                                      0x10549db0u, static_cast<f32>(-1.0f));
                virtualCall<void>(self, 0xcu, 39u, static_cast<f32>(-1.0f));
            }
        }
    }
    return;
}

void helper_ai_027d2980(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x02b40030u);
    if (res_1 == 0u) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(
            (reinterpret_cast<u8*>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u))) +
             0xc0u),
            0xa0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
        botw::abi::call<void>(0x0370ee34u, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x394u)), 0x37u,
                              local_buf.ptr());
        botw::abi::call<void>(
            0x0370ee34u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x38u, local_buf.ptr());
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x81u)) == 0u) {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(
                (reinterpret_cast<u8*>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u))) +
                 0xc0u),
                0xa0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_5;
            botw::abi::call<void>(0x0370ee34u, static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x394u)),
                                  0x37u, local_buf.ptr());
            botw::abi::call<void>(
                0x0370ee34u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x38u, local_buf.ptr());
        } else {
            auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(
                (reinterpret_cast<u8*>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u))) +
                 0xc0u),
                0xa8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_7;
            botw::abi::call<void>(0x0370ee34u, static_cast<u32>(fieldAt<be<u32>>(tmp_6, 0x394u)),
                                  0x37u, local_buf.ptr());
            botw::abi::call<void>(
                0x0370ee34u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x38u, local_buf.ptr());
        }
    }
    return;
}

u32 helper_ai_027ddd04(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 != 0u) {
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        f32 fval_3 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u)))))))))) >
                static_cast<f64>(0.0f)))) {
            fval_3 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                  (static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                              0x224u))))))))))))) *
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                  (static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                              0x224u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((
                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                  (static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                              0x224u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        u32 val_5 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_3) *
                  static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u)))))))))))))) {
            u32 val_4 = 0u;
            if (!(!(static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(fval_3) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                          0x224u)))))))))))) <
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) +
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))))))) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        return (val_5 & 0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_02816d4c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2817228u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013d468u>("AimTargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013d45cu;
    const u32 res_1 = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_1,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1013d454u>("\347\205\247\346\272\226"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28172c4u, 0u);
    return;
}

void helper_ai_02818550(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28188c4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013d7f0u>("AimTargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013d7e4u;
    const u32 res_1 = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_1,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1013d7dcu>("\347\264\242\346\225\265"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2818960u, 0u);
    return;
}

void helper_ai_0284c0d4(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    const u32 res_8 =
        botw::abi::call<u32>(0x02511adcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    if (!(res_8 == 0u)) {
        botw::abi::call<void>(
            0x02510968u, self,
            static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    }
    const u32 res_9 = botw::abi::call<u32>(0x033a5e98u, (reinterpret_cast<u8*>(self) + 0x24u));
    if (res_9 != 0u) {
        const f32 fres_10 = botw::abi::call<f32>(
            0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr());
        if (!(static_cast<f64>(fres_10) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u))))) {
            botw::abi::call<void>(0x02511338u, self);
            return;
        } else {
            botw::abi::call<void>(0x0284bc78u, self,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  local_buf.ptr());
            return;
        }
    } else {
        botw::abi::call<void>(0x02511b88u, self);
        return;
    }
}

u32 helper_ai_028a8e8c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101543f4u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return 0u;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return 0u;
        } else {
            if (ptr_val_4 == nullptr) {
                return 0u;
            } else {
                const u32 res_6 =
                    botw::abi::call<u32>(0x024884e8u, ptr_val_4, static_cast<f32>(90.0f));
                if (res_6 == 0u) {
                    return 0u;
                } else {
                    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                    const u32 res_8 = botw::abi::call<u32>(0x02488150u, local_buf.ptr(), tmp_7,
                                                           static_cast<f32>(0.34906584f),
                                                           static_cast<f32>(1.20000005f));
                    return res_8;
                }
            }
        }
    }
}

void helper_ai_0327ae24(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0u)) {
        botw::abi::call<void>(
            0x0348cfa4u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            static_cast<f32>(1.0f));
    }
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029ded8u;
        ptr_val_5 = tmp_2;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                const u32 res_7 = virtualCall<u32>(ptr_val_5, 0xe8u, 220u);
                if (!(res_7 == 0u)) {
                    botw::abi::call<void>(0x0348cfa4u, res_7, static_cast<f32>(1.0f));
                }
            }
        }
    }
    return;
}

void helper_ai_024c029c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x40u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0xe8u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xe8u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_5) *
                                                       static_cast<f64>(ftmp_5))))))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_11 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(ftmp_5) *
                                                     static_cast<f64>(ftmp_5)))))))))))) *
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(ftmp_5) *
                                                     static_cast<f64>(ftmp_5)))))))))))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(ftmp_5) * static_cast<f64>(ftmp_5)))))))))) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                            static_cast<f64>(static_cast<f32>((
                                (static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_5) * static_cast<f64>(ftmp_5)))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_12 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(ftmp_5) *
                                                     static_cast<f64>(ftmp_5)))))))))))) *
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(ftmp_5) *
                                                     static_cast<f64>(ftmp_5)))))))))))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(ftmp_5) * static_cast<f64>(ftmp_5)))))))))) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                            static_cast<f64>(static_cast<f32>((
                                (static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_5) * static_cast<f64>(ftmp_5)))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_15 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(ftmp_5) *
                                                     static_cast<f64>(ftmp_5)))))))))))) *
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(ftmp_5) *
                                                     static_cast<f64>(ftmp_5)))))))))))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(ftmp_5) * static_cast<f64>(ftmp_5)))))))))) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                            static_cast<f64>(static_cast<f32>((
                                (static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_5) * static_cast<f64>(ftmp_5)))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_11);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_15);
    }
    botw::abi::call<void>(0x02017804u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    botw::abi::call<void>(0x03c6fe90u, param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(self) + 0xacu));
    return;
}

u32 helper_ai_0251ad0c(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100d57d0u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_9 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                u32 val_8 = 0u;
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_4, 0x9f4u))) >
                      static_cast<f64>(1.1920929e-07f))) {
                    val_8 = 1u;
                } else {
                    const u32 res_6 =
                        botw::abi::call<u32>(0x029569b0u, ptr_val_4, static_cast<f32>(999.0f),
                                             static_cast<f32>(1.74532926f));
                    u32 val_7 = 0u;
                    if (!(res_6 == 0u)) {
                        val_7 = 1u;
                    }
                    val_8 = val_7;
                }
                val_9 = val_8;
            }
            return (val_9 & 0xffu);
        }
    }
}

void helper_ai_0258cd88(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258d490u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100e71b4u>("IgniteHandle");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x44u), local_buf.ptr(), 0xau,
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e719cu;
    const u32 res_2 = botw::abi::call<u32>(0x0294e940u, tmp_1);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e71a8u>("\345\205\210\350\241\214\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258d52cu, 0u);
    return;
}

u32 helper_ai_02596abc(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100e82e0u;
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
    u32 val_11 = 0u;
    if (!(ptr_val_6 == nullptr)) {
        void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
            0x244u));
        if (!(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                       rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                                   0x240u)) <= 3u)) {
            ptr_val_7 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                             rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                             0x244u))) +
                         0xcu);
        }
        u32 val_10 = 0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x0u)) == 0u)) {
            void* ptr_val_8 = rawPtr(fieldAt<gptr<void>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                0x244u));
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                           rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                                       0x240u)) <= 3u)) {
                ptr_val_8 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                                 0x244u))) +
                             0xcu);
            }
            u32 val_9 = 0u;
            if (!((static_cast<u32>(
                       fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(ptr_val_8, 0x0u)), 0x7cu)) &
                   0xffu) == 0u)) {
                val_9 = 1u;
            }
            val_10 = val_9;
        }
        val_11 = val_10;
    }
    return (val_11 & 0xffu);
}

void helper_ai_025e8ba4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100f1678u>("\351\200\232\345\270\270");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 == 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x74u));
        fieldAt<u8>(tmp_2, 0x0u) = static_cast<u8>(1u);
    }
    void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f14a4u;
        ptr_val_6 = tmp_4;
    }
    if (!(ptr_val_6 == nullptr)) {
        const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u);
        if (!(res_7 == 0u)) {
            if (!(ptr_val_6 == nullptr)) {
                const u32 tmp_8 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0xa0cu)) & 0xffffdfffu);
                fieldAt<be<u32>>(ptr_val_6, 0xa0cu) = tmp_8;
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f1680u>("\346\260\264\344\270\255"), nullptr);
    return;
}

void helper_ai_02629f60(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x0339f404u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x262a68cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100faba4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fab98u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100fab88u>("\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x262a728u, 0u);
    return;
}

void helper_ai_02658854(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2658d3cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10101908u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    const u32 tmp_3 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10101914u;
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_3,
                          local_buf.ptr(), 0xau, 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10101900u>("\346\212\225\347\237\263"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2658dd8u, 0u);
    return;
}

void helper_ai_02664ac0(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10103c94u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                if (!(rawPtr(fieldAt<gptr<void>>(ptr_val_2, 0xbf4u)) ==
                      (reinterpret_cast<u8*>(ptr_val_2) + 0xbf0u))) {
                    void* loop_ptr_4 = rawPtr(fieldAt<gptr<void>>(ptr_val_2, 0xbf4u));
                    while (true) {
                        const u32 res_5 = botw::abi::call<u32>(
                            0x0378da88u,
                            (static_cast<u32>(fieldAt<be<u32>>(loop_ptr_4, 0x8u)) + 0x10u));
                        if (!(res_5 == 0u)) {
                            botw::abi::call<void>(
                                0x02b38a6cu, (reinterpret_cast<u8*>(self) + 0x64u),
                                (static_cast<u32>(fieldAt<be<u32>>(loop_ptr_4, 0x8u)) + 0x10u), 1u);
                        }
                        if (rawPtr(fieldAt<gptr<void>>(loop_ptr_4, 0x4u)) !=
                            (reinterpret_cast<u8*>(ptr_val_2) + 0xbf0u)) {
                            loop_ptr_4 = rawPtr(fieldAt<gptr<void>>(loop_ptr_4, 0x4u));
                            continue;
                        } else {
                            loop_ptr_4 = rawPtr(fieldAt<gptr<void>>(loop_ptr_4, 0x4u));
                            break;
                        }
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_026e72f4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xf7ffffffu);
    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101178acu>("Grab");
    botw::abi::call<void>(0x0339bd38u, tmp_3);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26e8d88u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101178bcu;
    const u32 res_4 = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_4,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101178b4u>("\346\200\222\343\202\212"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26e8e24u, 0u);
    return;
}

u32 helper_ai_026f8158(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011995cu;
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
    u32 val_11 = 0u;
    if (!(ptr_val_6 == nullptr)) {
        void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
            0x244u));
        if (!(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                       rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                                   0x240u)) <= 3u)) {
            ptr_val_7 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                             rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                             0x244u))) +
                         0xcu);
        }
        u32 val_10 = 0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x0u)) == 0u)) {
            void* ptr_val_8 = rawPtr(fieldAt<gptr<void>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                0x244u));
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                           rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                                       0x240u)) <= 3u)) {
                ptr_val_8 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(ptr_val_6, 0x39cu)), 0x78u)),
                                 0x244u))) +
                             0xcu);
            }
            u32 val_9 = 0u;
            if (!((static_cast<u32>(
                       fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(ptr_val_8, 0x0u)), 0x9cu)) &
                   0xffu) == 0u)) {
                val_9 = 1u;
            }
            val_10 = val_9;
        }
        val_11 = val_10;
    }
    return (val_11 & 0xffu);
}

void helper_ai_02756940(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2757694u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10124d48u>("IgniteHandle");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x68u), local_buf.ptr(), 0xau,
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124d3cu;
    const u32 res_2 = botw::abi::call<u32>(0x0294e940u, tmp_1);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10124d58u>("\351\255\224\346\263\225\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2757730u, 0u);
    return;
}

void helper_ai_02794c28(u32 self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x02794a68u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x279578cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012db88u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012db78u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012db94u>("\346\216\245\350\277\221\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2795828u, 0u);
    return;
}

void helper_ai_028242a0(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28243c0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013f46cu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013f478u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1013f488u>("\351\247\206\343\201\221\345\257\204\343\202\212"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x282445cu, 0u);
    return;
}

void helper_ai_028a7344(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28a92d4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10154418u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10154424u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10154410u>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28a9370u, 0u);
    return;
}

void helper_ai_028b7888(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b8680u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101562e4u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101562f0u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101562dcu>("\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b871cu, 0u);
    return;
}

void helper_ai_028c7c64(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ca364u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101584fcu>("IsResetEndTime");
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x88u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101584f0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101584e8u>("\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ca400u, 0u);
    return;
}

void helper_ai_028e5a5c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e6b18u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1015b788u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015b77cu;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1015b794u>("\345\274\276\347\231\272\345\260\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e6bb4u, 0u);
    return;
}

void helper_ai_0290433c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2904470u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101602a0u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10160290u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10160288u>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x290450cu, 0u);
    return;
}

void helper_ai_02982420(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29834f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10173db8u>("IgniteHandle");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x50u), local_buf.ptr(), 0xau,
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10173dacu;
    const u32 res_2 = botw::abi::call<u32>(0x0294e940u, tmp_1);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10173dc8u>("\345\217\254\345\226\232\351\255\224\346\263\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2983590u, 0u);
    return;
}

void helper_ai_02989714(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x298a41cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10174ac8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x02988ed0u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10174ad8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10174ad0u>("\350\251\240\345\224\261"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x298a4b8u, 0u);
    return;
}

void helper_ai_0255d854(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100df0b0u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                if (!(rawPtr(fieldAt<gptr<void>>(ptr_val_2, 0x970u)) == nullptr)) {
                    if (!(((static_cast<u32>(fieldAt<u8>(
                                rawPtr(fieldAt<gptr<void>>(ptr_val_2, 0x970u)), 0x10u)) >>
                            3u) &
                           0x1u) == 0u)) {
                        if (static_cast<u32>(botw::global_at<u8, 0x10463ec5u>()) != 0u) {
                            botw::abi::call<void>(
                                0x0383ea00u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                rodataStr<0x100df2fcu>("ChemSwordChargeLoop"), 1u, 0u);
                        } else {
                            const u32 res_4 = botw::abi::call<u32>(0x02a4fc7cu, 0u);
                            if (!(res_4 != 0u)) {
                                botw::abi::call<void>(
                                    0x0383ea00u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                    rodataStr<0x100df2fcu>("ChemSwordChargeLoop"), 1u, 0u);
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_025ab9f0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ac788u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100ead8cu>("ShootItem");
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ead98u;
    const u32 res_3 = botw::abi::call<u32>(0x0294e940u, tmp_2);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100ead7cu>("\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ac824u, 0u);
    return;
}

void helper_ai_025b71a4(u32 self, void* param_b, u32 param_c, u32 param_d, u32 param_e,
                        void* param_f, void* param_g) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) != -1) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486258u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486258u>() = 1u;
            botw::global_at<be<u32>, 0x10486b80u>() = 0x100ec0a8u;
        }
        if (!(param_g == nullptr)) {
            const u32 res_3 = virtualCall<u32>(param_g, 0x0u, 0u);
            if (!(res_3 == 0u)) {
                if (!(param_g == nullptr)) {
                    const u32 tmp_4 =
                        (static_cast<u32>(fieldAt<be<u32>>(param_g, 0x4u)) | 0x20000u);
                    fieldAt<be<u32>>(param_g, 0x4u) = tmp_4;
                }
            }
        }
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) != -1) {
            fieldAt<be<u32>>(param_f, 0x0u) = 0x16u;
        } else {
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u))) <= 0)) {
                fieldAt<be<u32>>(param_f, 0x0u) = 0x16u;
            }
        }
    } else {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u))) <= 0)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486258u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10486258u>() = 1u;
                botw::global_at<be<u32>, 0x10486b80u>() = 0x100ec0a8u;
            }
            if (!(param_g == nullptr)) {
                const u32 res_12 = virtualCall<u32>(param_g, 0x0u, 0u);
                if (!(res_12 == 0u)) {
                    if (!(param_g == nullptr)) {
                        const u32 tmp_13 =
                            (static_cast<u32>(fieldAt<be<u32>>(param_g, 0x4u)) | 0x20000u);
                        fieldAt<be<u32>>(param_g, 0x4u) = tmp_13;
                    }
                }
            }
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) != -1) {
                fieldAt<be<u32>>(param_f, 0x0u) = 0x16u;
            } else {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u))) <= 0)) {
                    fieldAt<be<u32>>(param_f, 0x0u) = 0x16u;
                }
            }
        }
    }
    return;
}

void helper_ai_0263c240(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 2u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263db9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fd830u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd828u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fd83cu>("\346\247\215\346\212\225\343\201\222"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263dc38u, 0u);
    return;
}

void helper_ai_0263c31c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 3u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263db9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fd858u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd848u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fd850u>("\347\201\253\347\220\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263dc38u, 0u);
    return;
}

void helper_ai_0263c4e0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 4u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263db9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fd890u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd880u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fd888u>("\347\253\234\345\267\273"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263dc38u, 0u);
    return;
}

void helper_ai_0263c5bc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 6u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263db9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fd8acu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd89cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fd8a4u>("\346\260\267\346\237\261"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263dc38u, 0u);
    return;
}

void helper_ai_02642704(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 1u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26434f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fe320u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fe32cu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fe338u>("\345\244\247\345\211\243\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2643590u, 0u);
    return;
}

void helper_ai_026427e0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 3u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26434f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fe358u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fe364u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100fe348u>("\345\244\247\345\211\243\346\250\252\346\224\273\346\222\203"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2643590u, 0u);
    return;
}

void helper_ai_026428bc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 2u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26434f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fe370u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fe37cu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fe388u>("\345\260\217\345\211\243\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2643590u, 0u);
    return;
}

void helper_ai_026f7b54(u32 self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x026f7924u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26fa748u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101199b4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101199a8u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (self + 0x104u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101199c0u>("\346\255\246\345\231\250\343\202\261\343\203\237\343"
                                            "\202\253\343\203\253\344\273\230\344\270\216"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26fa7e4u, 0u);
    return;
}

void helper_ai_02701858(void* self, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x25cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x260u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x264u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
    const u32 res_5 = botw::abi::call<u32>(0x02c1b6c0u, tmp_1, 0u);
    if (res_5 != 0u) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
    } else {
        const u32 res_6 = botw::abi::call<u32>(0x026ff1b8u, self);
        if (res_6 != 0u) {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
        } else {
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) ==
                  static_cast<f64>(0.0f))) {
                fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(fparam_1);
                fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(fparam_1);
                fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(-1.0f);
                botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
            } else {
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) ==
                      static_cast<f64>(0.0f))) {
                    fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(fparam_1);
                    fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(fparam_1);
                    fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(-1.0f);
                    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
                } else {
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              local_buf.ptr(), 0x8u))) == static_cast<f64>(0.0f))) {
                        fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(fparam_1);
                        fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(fparam_1);
                        fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(-1.0f);
                        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
                    } else {
                        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
                        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_0271282c(void* self, u32 param_b) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2e4u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c48u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2e4u)), 0x0u));
        botw::global_at<be<u32>, 0x10487c48u>() = 1u;
        botw::global_at<be<u32>, 0x10487c4cu>() = 0x1011b350u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0x0u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 res_5 = botw::abi::call<u32>(
                    0x0378daccu, (reinterpret_cast<u8*>(ptr_val_3) + 0x4u), param_b);
                if (!(res_5 != 0u)) {
                    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(ptr_val_3) + 0x4u),
                                          param_b);
                    const u32 res_6 = botw::abi::call<u32>(
                        0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (!(res_6 == 0u)) {
                        botw::abi::call<void>(0x02498cccu, res_6, param_b, 0x10u);
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_027687c4(void* self, u32 param_b, u32 param_c) {
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
        botw::global_at<be<u32>, 0x10488914u>() = 1u;
        botw::global_at<be<u32>, 0x10488918u>() = 0x10128820u;
        ptr_val_5 = tmp_3;
    }
    u32 val_17 = 0u;
    if (ptr_val_5 == nullptr) {
        u32 val_8 = param_c;
        if (!(static_cast<s32>(param_c) >= 22)) {
            const u32 res_6 = botw::abi::call<u32>(0x02b328b8u, 0u);
            u32 val_7 = param_c;
            if (!(res_6 == 0u)) {
                val_7 = 0x16u;
            }
            val_8 = val_7;
        }
        val_17 = val_8;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_5, 0x0u, 0u);
        u32 val_16 = 0u;
        if (res_9 == 0u) {
            u32 val_12 = param_c;
            if (!(static_cast<s32>(param_c) >= 22)) {
                const u32 res_10 = botw::abi::call<u32>(0x02b328b8u, 0u);
                u32 val_11 = param_c;
                if (!(res_10 == 0u)) {
                    val_11 = 0x16u;
                }
                val_12 = val_11;
            }
            val_16 = val_12;
        } else {
            u32 val_15 = param_c;
            if (!(static_cast<s32>(param_c) >= 22)) {
                const u32 res_13 = botw::abi::call<u32>(0x02b328b8u, ptr_val_5);
                u32 val_14 = param_c;
                if (!(res_13 == 0u)) {
                    val_14 = 0x16u;
                }
                val_15 = val_14;
            }
            val_16 = val_15;
        }
        val_17 = val_16;
    }
    botw::abi::call<void>(0x025a0e1cu, self, param_b, val_17);
    return;
}

void helper_ai_02770404(void* self, u32 param_b, void* param_c, void* param_d) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    if (param_d == nullptr) {
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u)) & 0xffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
        if (((~(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) + 0xffffffffu)) +
             static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) +
             ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) +
               0xffffffffull) >>
              32)) != 0u) {
            const u32 res_3 = botw::abi::call<u32>(0x0209c230u, param_b);
            if (res_3 != 0u) {
                botw::abi::call<void>(0x0294e104u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      1u, 0u,
                                      static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))));
            } else {
                botw::abi::call<void>(0x0294e104u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      1u, 0u,
                                      static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))));
            }
        } else {
            botw::abi::call<void>(0x0294e104u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u,
                                  0u,
                                  static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))));
        }
    } else {
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x20u))) >
            static_cast<f64>(0.0f)) {
            const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u)) & 0xffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_5;
            if (((~(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) + 0xffffffffu)) +
                 static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) +
                 ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) +
                   0xffffffffull) >>
                  32)) != 0u) {
                const u32 res_8 = botw::abi::call<u32>(0x0209c230u, param_b);
                if (res_8 != 0u) {
                    botw::abi::call<void>(0x0294e104u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u, 0u,
                                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))));
                } else {
                    botw::abi::call<void>(0x0294e104u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u, 0u,
                                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))));
                }
            } else {
                botw::abi::call<void>(0x0294e104u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      1u, 0u,
                                      static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))));
            }
        } else {
            botw::abi::call<void>(0x0294e104u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u,
                                  0u,
                                  static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))));
        }
    }
    return;
}

void helper_ai_0281ff88(void* self, u32 param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x0281f6f0u, self);
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x0281f804u, self, res_1);
        if (res_2 == 0u) {
            if (static_cast<s32>(param_b) != 3) {
                const u32 res_3 = botw::abi::call<u32>(0x0281f8fcu, self, res_1);
                if (!(res_3 == 0u)) {
                    fieldAt<be<u32>>(self, 0x14u) = 6u;
                }
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x0281fe5cu, self, res_1);
                if (res_4 == 0u) {
                    fieldAt<be<u32>>(self, 0x14u) = 4u;
                } else {
                    fieldAt<be<u32>>(self, 0x14u) = 5u;
                }
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(0x0281f8fcu, self, res_1);
            if (res_5 == 0u) {
                const u32 res_6 = botw::abi::call<u32>(0x0281fc50u, self, res_1);
                fieldAt<be<u32>>(self, 0x14u) = (res_6 ^ 0x1u);
            } else {
                const u32 res_7 = botw::abi::call<u32>(0x0281fb08u, self, res_1);
                if (res_7 == 0u) {
                    fieldAt<be<u32>>(self, 0x14u) = 2u;
                } else {
                    fieldAt<be<u32>>(self, 0x14u) = 3u;
                }
            }
        }
    }
    return;
}

u32 helper_ai_0296e0e0(u32 self) {
    auto* ptr_res_1 = botw::abi::call<void*>(0x0378de50u, (self + 0x34u), 0u, 0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1017095cu;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_4 = ptr_res_1;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    u32 val_11 = 0u;
    if (!(ptr_val_5 == nullptr)) {
        auto* ptr_res_6 = virtualCall<void*>(ptr_val_5, 0xe8u, 86u);
        u32 val_10 = 0u;
        if (ptr_res_6 == nullptr) {
            u32 val_7 = 0u;
            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0x364u)) >> 26u) & 0x1u) == 0u)) {
                val_7 = 1u;
            }
            val_10 = val_7;
        } else {
            u32 val_9 = 0u;
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x0u))) <= 0) {
                val_9 = 1u;
            } else {
                u32 val_8 = 0u;
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0x364u)) >> 26u) & 0x1u) ==
                      0u)) {
                    val_8 = 1u;
                }
                val_9 = val_8;
            }
            val_10 = val_9;
        }
        val_11 = val_10;
    }
    return (val_11 & 0xffu);
}

void helper_ai_0297583c(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x029756bcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x29763e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172418u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172424u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10172410u>("\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2976484u, 0u);
    return;
}

u32 helper_ai_025277a0(u32 self, void* param_b) {
    if (param_b == nullptr) {
        return 0u;
    } else {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104864c8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x104864c8u>() = 1u;
            botw::global_at<be<u32>, 0x104864ccu>() = 0x100d6b50u;
        }
        const u32 res_2 = virtualCall<u32>(param_b, 0xe8u, 0u);
        if (res_2 == 0u) {
            return 0u;
        } else {
            if (param_b == nullptr) {
                return 0u;
            } else {
                if (((static_cast<u32>(fieldAt<be<u16>>(param_b, 0x90cu)) >> 1u) & 0x1u) == 0u) {
                    auto* ptr_res_3 = virtualCall<void*>(param_b, 0xe8u, 96u);
                    u32 val_5 = 0u;
                    if (!(ptr_res_3 == nullptr)) {
                        u32 val_4 = 0u;
                        if (!(((static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(ptr_res_3, 0x14u)), 0x19cu)) >>
                                4u) &
                               0x1u) == 0u)) {
                            val_4 = 1u;
                        }
                        val_5 = val_4;
                    }
                    return (val_5 & 0xffu);
                } else {
                    return 0u;
                }
            }
        }
    }
}

void helper_ai_0254cc08(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_2 ^ 0x80000000u);
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(ftmp_3);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x254d6dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100dc788u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          (reinterpret_cast<u8*>(self) + 0x3cu), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100dc794u>("\351\237\263\346\260\227\343\201\245\343\201\215"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x254d778u, 0u);
    return;
}

void helper_ai_0263e624(void* self, u32 param_b) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fdb10u;
    }
    void* ptr_val_4 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_4 = nullptr;
    } else {
        const u32 res_2 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_3 = ptr_res_1;
        if (!(res_2 != 0u)) {
            ptr_val_3 = nullptr;
        }
        ptr_val_4 = ptr_val_3;
    }
    if (!(ptr_val_4 == nullptr)) {
        if (!(param_b == 0u)) {
            const u32 res_5 =
                botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0xecu));
            if (!(res_5 != 0u)) {
                botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(self) + 0xecu),
                                      ptr_val_4);
            }
        }
        botw::abi::call<void>(0x0378b1f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    return;
}

void helper_ai_02653e70(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x02653560u, self);
    const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (!(ptr_res_1 == nullptr)) {
        if (!(res_2 == 0u)) {
            const u32 res_3 =
                botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (!(res_3 == 0u)) {
                const u32 res_4 = botw::abi::call<u32>(
                    0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                botw::abi::call<void>(0x034677b0u, res_2, local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), res_4);
                const u32 res_5 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
                botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
                if (!(res_5 == 0u)) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)) == 0u)) {
                        botw::abi::call<void>(0x034676b4u,
                                              static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                        fieldAt<be<u32>>(ptr_res_1, 0x4u) = 0u;
                    }
                }
            }
        }
    }
    return;
}

f32 helper_ai_026ae85c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) < static_cast<f64>(0.0f))) {
        return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    } else {
        if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
            nullptr) {
            return 0.0f;
        } else {
            auto* tmp_1 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010eb70u;
            if (static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_1) + 0x1d0u), 0x0u)) ==
                0u) {
                return 0.0f;
            } else {
                const u32 res_4 = virtualCall<u32>(
                    rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(tmp_1) + 0x1d0u), 0x0u)),
                    0x38u, 3u, local_buf.ptr());
                if (res_4 == 0u) {
                    return 0.0f;
                } else {
                    return static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                }
            }
        }
    }
}

u32 helper_ai_02731984(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x20u))) ==
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x20u))))) {
        return 0u;
    } else {
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) ==
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))))) {
            return 0u;
        } else {
            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))) ==
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u)))) {
                auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_8 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
                const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(self, 0x28u));
                const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
                const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
                const f32 ftmp_16 = static_cast<f32>(
                    static_cast<f64>(ftmp_10) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))));
                const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(self, 0x20u));
                const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(self, 0x24u));
                const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_16);
                const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_20)));
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_19) - static_cast<f64>(ftmp_21)));
                const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_23;
                const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_24;
                fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_22;
                u32 val_30 = 0u;
                if (!(static_cast<f64>(-0.00999999978f) > static_cast<f64>(ftmp_25))) {
                    u32 val_29 = 0u;
                    if (!(static_cast<f64>(ftmp_25) > static_cast<f64>(0.00999999978f))) {
                        u32 val_28 = 0u;
                        if (!(static_cast<f64>(-0.00999999978f) >
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))))) {
                            u32 val_27 = 0u;
                            if (!(static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) >
                                  static_cast<f64>(0.00999999978f))) {
                                val_27 = 1u;
                            }
                            val_28 = val_27;
                        }
                        val_29 = val_28;
                    }
                    val_30 = val_29;
                }
                return (((val_30 & 0xffu) == 0u) ? 1u : 0u);
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_0278fe6c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27903a4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x34u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1012d57cu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012d588u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x10549dd0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012d594u>("\346\214\257\343\202\212\345\220\221\343\201\217"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2790440u, 0u);
    return;
}

f32 helper_ai_027dde48(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) < static_cast<f64>(0.0f))) {
        return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    } else {
        if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
            nullptr) {
            return 0.0f;
        } else {
            auto* tmp_1 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10134bacu;
            if (static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_1) + 0x1d0u), 0x0u)) ==
                0u) {
                return 0.0f;
            } else {
                const u32 res_4 = virtualCall<u32>(
                    rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(tmp_1) + 0x1d0u), 0x0u)),
                    0x38u, 3u, local_buf.ptr());
                if (res_4 == 0u) {
                    return 0.0f;
                } else {
                    return static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                }
            }
        }
    }
}

u32 helper_ai_027fc900(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_1 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 130u);
    if (res_1 == 0u) {
        return 0u;
    } else {
        auto* ptr_res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 130u);
        const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x100u)) & 0xffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_4;
        u32 val_10 = 0u;
        if (!(((~(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) + 0xffffffffu)) +
               static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) +
               ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) +
                 0xffffffffull) >>
                32)) == 0u)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10263910u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                rodataStr<0x101399e0u>("\351\250\216\344\271\227\344\270\255");
            const u32 res_8 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            u32 val_9 = 0u;
            if (!(res_8 != 0u)) {
                val_9 = 1u;
            }
            val_10 = val_9;
        }
        return (val_10 & 0xffu);
    }
}

void helper_ai_028a35f4(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<be<u32>>(param_b, 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(param_b, 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(param_b, 0x8u) = tmp_4;
    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_6 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_8;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_11;
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_12);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_16;
    const f32 ftmp_19 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                         static_cast<f64>(ftmp_14));
    const f32 ftmp_20 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) -
                         static_cast<f64>(ftmp_15));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(ftmp_17) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_19);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_20);
    const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_21);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(0.0f);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                                    static_cast<f64>(ftmp_21)))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_29 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                              static_cast<f64>(ftmp_21))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                            static_cast<f64>(ftmp_21))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                                static_cast<f64>(ftmp_21))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                              static_cast<f64>(ftmp_21))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                            static_cast<f64>(ftmp_21))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                                static_cast<f64>(ftmp_21))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_33 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                              static_cast<f64>(ftmp_21))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                            static_cast<f64>(ftmp_21))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                                static_cast<f64>(ftmp_21))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_33);
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_29);
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_30);
    }
    return;
}

void helper_ai_02921580(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x64u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_6);
    botw::abi::call<void>(0x037985e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_10);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_12;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_13;
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(3.0f)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_15) * static_cast<f64>(3.0f)));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_18;
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    const f32 ftmp_23 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
        static_cast<f64>(3.0f));
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_23);
    const u32 tmp_29 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_29;
    const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_20;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_19;
    const f32 ftmp_34 = static_cast<f32>(
        static_cast<f64>(ftmp_21) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
    const f32 ftmp_35 = static_cast<f32>(
        static_cast<f64>(ftmp_22) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
    fieldAt<be<f32>>(param_b, 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_25) + static_cast<f64>(ftmp_30)));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_34);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_35);
    return;
}

u32 helper_ai_02975764(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    botw::abi::call<void>(0x029756bcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    const f32 ftmp_14 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
              static_cast<f64>(ftmp_2))) *
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
              static_cast<f64>(ftmp_2)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_6) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_6) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u)))))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
    f32 fval_16 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                     static_cast<f64>(ftmp_2))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                     static_cast<f64>(ftmp_2)))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(ftmp_6) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(ftmp_6) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_16 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_14)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_14)))))) *
                    static_cast<f64>(ftmp_14)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_14)))) *
                                 static_cast<f64>(0.5f))));
    }
    u32 val_18 = 0u;
    if (!(!(static_cast<f64>(
                static_cast<f32>(static_cast<f64>(fval_16) * static_cast<f64>(ftmp_14))) <
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) {
        u32 val_17 = 0u;
        if (!(!(static_cast<f64>(std::fabs(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
                    static_cast<f64>(
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)))))) <
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) {
            val_17 = 1u;
        }
        val_18 = val_17;
    }
    return (val_18 & 0xffu);
}

void helper_ai_029980f4(f32 fparam_1, f32 fparam_2, f32 fparam_3, f32 fparam_4) {
    if (!(static_cast<f64>(fparam_1) < static_cast<f64>(fparam_2))) {
        f32 fval_1 = fparam_1;
        if (!(!(static_cast<f64>(fparam_1) > static_cast<f64>(fparam_3)))) {
            fval_1 = fparam_3;
        }
        const f32 fres_2 = botw::abi::call<f32>(0x0421067cu);
        if (!(static_cast<f64>(static_cast<f32>(
                  (-((static_cast<f64>(fparam_4) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_1) -
                                                            static_cast<f64>(fparam_2))) /
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(fparam_3) -
                                                            static_cast<f64>(fparam_2)))))) -
                     static_cast<f64>(fres_2))))) < static_cast<f64>(0.0f))) {
            if (!(!(static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(fparam_4) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_1) -
                                                                  static_cast<f64>(fparam_2))) /
                                static_cast<f64>(static_cast<f32>(static_cast<f64>(fparam_3) -
                                                                  static_cast<f64>(fparam_2)))))) -
                           static_cast<f64>(fres_2))))) > static_cast<f64>(1.0f)))) {
            }
        } else {
        }
    } else {
        const f32 fres_3 = botw::abi::call<f32>(0x0421067cu);
        if (static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(fparam_4) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(static_cast<f64>(fparam_2) -
                                                          static_cast<f64>(fparam_2))) /
                        static_cast<f64>(static_cast<f32>(static_cast<f64>(fparam_3) -
                                                          static_cast<f64>(fparam_2)))))) -
                   static_cast<f64>(fres_3))))) < static_cast<f64>(0.0f)) {
        } else {
            if (!(!(static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(fparam_4) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(static_cast<f64>(fparam_2) -
                                                                  static_cast<f64>(fparam_2))) /
                                static_cast<f64>(static_cast<f32>(static_cast<f64>(fparam_3) -
                                                                  static_cast<f64>(fparam_2)))))) -
                           static_cast<f64>(fres_3))))) > static_cast<f64>(1.0f)))) {
            }
        }
    }
    return;
}

void helper_ai_024c6a3c(void* self, u32 param_b) {
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u, param_b);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486254u>() = 1u;
        botw::global_at<be<u32>, 0x10486510u>() = 0x100c864cu;
    }
    if (ptr_res_1 == nullptr) {
        return;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        if (res_3 == 0u) {
            return;
        } else {
            if (ptr_res_1 == nullptr) {
                return;
            } else {
                if (param_b == 0u) {
                    const u32 tmp_5 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_res_1, 0x18eu)) & 0xfffffff7u);
                    fieldAt<be<u16>>(ptr_res_1, 0x18eu) = static_cast<u16>(tmp_5);
                    return;
                } else {
                    const u32 tmp_6 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_res_1, 0x18eu)) | 0x8u);
                    fieldAt<be<u16>>(ptr_res_1, 0x18eu) = static_cast<u16>(tmp_6);
                    return;
                }
            }
        }
    }
}

void helper_ai_025cc93c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cd580u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100ee1f8u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ee1ecu;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100ee204u>("\346\260\227\343\201\245\343\201\215"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cd61cu, 0u);
    return;
}

void helper_ai_025ccad4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cd580u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100ee22cu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ee220u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100ee218u>("\350\241\214\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cd61cu, 0u);
    return;
}

void helper_ai_0260ed88(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2612c50u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f68ecu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (self + 0x108u), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f68dcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (self + 0xfcu), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f68d4u>("\345\270\260\351\202\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2612cecu, 0u);
    return;
}

void helper_ai_02613460(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2614558u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f6d90u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (self + 0x34u), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f6d80u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (self + 0x34u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f6d78u>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26145f4u, 0u);
    return;
}

void helper_ai_02694664(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xe8u)), 0x0u)) != 0u) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u)) {
            u32 loop_val_1 = 3u;
            u32 loop_val_2 = 0u;
            while (true) {
                const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x1010b520u>("Left");
                botw::abi::call<void>(0x0294d048u, tmp_5, loop_val_2, 0x102u,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u, 1u, 1u,
                                      0u, static_cast<f32>(1.0f), static_cast<f32>(1.0f));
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
    } else {
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x130u))) >
              static_cast<f64>(1.1920929e-07f))) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u)) {
                u32 loop_val_6 = 3u;
                u32 loop_val_7 = 0u;
                while (true) {
                    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                        rodataStr<0x1010b520u>("Left");
                    botw::abi::call<void>(0x0294d048u, tmp_10, loop_val_7, 0x102u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u, 1u,
                                          1u, 0u, static_cast<f32>(1.0f), static_cast<f32>(1.0f));
                    if ((loop_val_6 + 0xffffffffu) != 0u) {
                        loop_val_6 = (loop_val_6 + 0xffffffffu);
                        loop_val_7 = (loop_val_7 + 0x1u);
                        continue;
                    } else {
                        loop_val_6 = (loop_val_6 + 0xffffffffu);
                        loop_val_7 = (loop_val_7 + 0x1u);
                        break;
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_0272a3a8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1011e960u>("\345\276\205\346\251\237");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 != 0u)) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x272acf0u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011e968u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1011e960u>("\345\276\205\346\251\237"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x272ad8cu, 0u);
    }
    return;
}

void helper_ai_027437fc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27442f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101225a0u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101225acu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10122598u>("\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2744390u, 0u);
    return;
}

void helper_ai_027438d0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27442f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101225c0u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101225ccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101225b8u>("\346\272\226\345\202\231"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2744390u, 0u);
    return;
}

void helper_ai_027688a0(void* self, u32 param_b, u32 param_c, u32 param_d, u32 param_e) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
        botw::global_at<be<u32>, 0x10488914u>() = 1u;
        botw::global_at<be<u32>, 0x10488918u>() = 0x10128820u;
        ptr_val_4 = tmp_2;
    }
    u32 val_16 = 0u;
    if (ptr_val_4 == nullptr) {
        u32 val_7 = param_c;
        if (!(static_cast<s32>(param_c) >= 22)) {
            const u32 res_5 = botw::abi::call<u32>(0x02b328b8u, 0u);
            u32 val_6 = param_c;
            if (!(res_5 == 0u)) {
                val_6 = 0x16u;
            }
            val_7 = val_6;
        }
        val_16 = val_7;
    } else {
        const u32 res_8 = virtualCall<u32>(ptr_val_4, 0x0u, 0u);
        u32 val_15 = 0u;
        if (res_8 == 0u) {
            u32 val_11 = param_c;
            if (!(static_cast<s32>(param_c) >= 22)) {
                const u32 res_9 = botw::abi::call<u32>(0x02b328b8u, 0u);
                u32 val_10 = param_c;
                if (!(res_9 == 0u)) {
                    val_10 = 0x16u;
                }
                val_11 = val_10;
            }
            val_15 = val_11;
        } else {
            u32 val_14 = param_c;
            if (!(static_cast<s32>(param_c) >= 22)) {
                const u32 res_12 = botw::abi::call<u32>(0x02b328b8u, ptr_val_4);
                u32 val_13 = param_c;
                if (!(res_12 == 0u)) {
                    val_13 = 0x16u;
                }
                val_14 = val_13;
            }
            val_15 = val_14;
        }
        val_16 = val_15;
    }
    botw::abi::call<void>(0x025a176cu, self, param_b, val_16, param_d, param_e);
    return;
}

void helper_ai_0276aa8c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101292c8u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 res_5 =
                    botw::abi::call<u32>(0x02001e54u, (reinterpret_cast<u8*>(ptr_val_3) + 0xa84u),
                                         static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_5 ^ 0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                const f32 ftmp_6 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)));
                fieldAt<be<f32>>(ptr_val_3, 0x9f4u) = static_cast<f32>(ftmp_6);
                fieldAt<be<f32>>(ptr_val_3, 0x9f8u) = static_cast<f32>(ftmp_6);
                fieldAt<be<f32>>(ptr_val_3, 0x9fcu) = static_cast<f32>(-1.0f);
            }
        }
    }
    return;
}

u32 helper_ai_02777dac(u32 self, void* param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x028496ccu, self, param_b);
    if (res_1 == 0u) {
        return 0u;
    } else {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048a244u>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048a244u>() = 1u;
            botw::global_at<be<u32>, 0x1048ccfcu>() = 0x1012a6c8u;
        }
        if (param_b == nullptr) {
            return 0u;
        } else {
            const u32 res_3 = virtualCall<u32>(param_b, 0xcu, 0u);
            if (res_3 == 0u) {
                return 0u;
            } else {
                if (param_b == nullptr) {
                    return 0u;
                } else {
                    botw::abi::call<void>(0x027776fcu, self);
                    botw::abi::call<void>(0x027778f4u, self);
                    botw::abi::call<void>(0x02777b4cu, self);
                    return 1u;
                }
            }
        }
    }
}

u32 helper_ai_027e1450(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10135380u;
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
    u32 val_11 = 0u;
    if (!(ptr_val_7 == nullptr)) {
        u32 val_10 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_7, 0x9f4u))) >
              static_cast<f64>(1.1920929e-07f))) {
            const u32 res_8 = virtualCall<u32>(self, 0xcu, 33u);
            u32 val_9 = 0u;
            if (!(res_8 == 0u)) {
                val_9 = 1u;
            }
            val_10 = val_9;
        }
        val_11 = val_10;
    }
    return (val_11 & 0xffu);
}

void helper_ai_02818f14(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28199e4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013da00u>("AimTargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013d9e8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1013d9f4u>("\351\201\240\350\267\235\351\233\242"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2819a80u, 0u);
    return;
}

void helper_ai_02893d20(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2894518u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10150428u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (self + 0x2cu), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10150434u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (self + 0x38u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10150440u>("\344\270\255\350\241\214\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28945b4u, 0u);
    return;
}

void helper_ai_028a79b0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28a92d4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1015445cu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10154480u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x1c4u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10154468u>(
            "\351\201\240\350\267\235\351\233\242\346\224\273\346\222\203\347\247\273\345\213\225"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28a9370u, 0u);
    return;
}

void helper_ai_028bd018(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28bdf64u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10156ee8u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156ef4u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10156ee0u>("\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28be000u, 0u);
    return;
}

u32 helper_ai_028dee80(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x030e9a80u, self, 1u);
    u32 val_14 = 0u;
    if (!(res_1 == 0u)) {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
            botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015a5d0u;
            ptr_val_4 = tmp_2;
        }
        u32 val_13 = 0u;
        if (!(ptr_val_4 == nullptr)) {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
            u32 val_12 = 0u;
            if (!(res_5 == 0u)) {
                u32 val_11 = 0u;
                if (!(ptr_val_4 == nullptr)) {
                    const u32 tmp_6 =
                        ((((static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xea4u)) >> 3u) & 0x1u) ^
                          0x1u) &
                         0xffu);
                    const u32 tmp_8 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xea4u)) & 0xfffffff7u);
                    const u32 tmp_9 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) & 0xfffffffbu);
                    const u32 tmp_10 =
                        ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) >> 2u) & 0x1u);
                    fieldAt<be<u16>>(ptr_val_4, 0xea4u) = static_cast<u16>(tmp_8);
                    fieldAt<be<u32>>(ptr_val_4, 0xf00u) = tmp_9;
                    val_11 = (tmp_6 & tmp_10);
                }
                val_12 = val_11;
            }
            val_13 = val_12;
        }
        val_14 = val_13;
    }
    return val_14;
}

u32 helper_ai_029150d4(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x101636e8u>("\343\202\252\343\203\263");
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_9 = 0u;
    if (res_2 != 0u) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x101636f0u;
        const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_8 = 0u;
        if (!(res_5 == 0u)) {
            const bool flag_6 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            u32 val_7 = 0u;
            if (!(!flag_6)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    return (val_9 & 0xffu);
}

void helper_ai_0291f1e0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291fa64u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10165a50u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10165a40u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10165a38u>("\345\206\205\345\201\264"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291fb00u, 0u);
    return;
}

void helper_ai_0291f2b4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291fa64u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10165a74u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10165a64u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10165a5cu>("\345\244\226\345\201\264"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291fb00u, 0u);
    return;
}

void helper_ai_0298b8dc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298c098u);
    const u32 tmp_1 = static_cast<u32>(fieldAt<u8>(self, 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10174ddcu>("SpawnFlags");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10174dd0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10174dc8u>("\347\231\273\351\214\262"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298c134u, 0u);
    return;
}

u32 helper_ai_02997434(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (ptr_res_1 == nullptr) {
        return 1u;
    } else {
        const f32 ftmp_2 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
        const f32 fres_4 =
            botw::abi::call<f32>(0x03c6fcc8u, (reinterpret_cast<u8*>(ptr_res_1) + 0x15cu),
                                 (reinterpret_cast<u8*>(self) + 0xecu));
        if (!(static_cast<f64>(fres_4) >
              static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2))))) {
            botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(ptr_res_1) + 0x198u));
            const u32 tmp_6 = static_cast<u32>(fieldAt<u8>(ptr_res_1, 0x248u));
            botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(ptr_res_1) + 0x198u));
            return (((tmp_6 ^ 0x3u) == 0u) ? 1u : 0u);
        } else {
            return 1u;
        }
    }
}

void helper_ai_032c22b4(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x32c2854u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x102a7560u>("BasePos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (self + 0x34u), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x102a7570u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (self + 0x34u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x102a7568u>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x32c28f0u, 0u);
    return;
}

void helper_ai_024ec9a4(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100cdab0u>("\345\276\214\351\200\200\347\247\273\345\213\225");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x24ed528u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100cdaa4u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), tmp_2,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x100cdac0u>(
                "\345\276\214\351\200\200\347\247\273\345\213\225\345\256\214\344\272\206"),
            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x24ed5c4u, 0u);
    }
    return;
}

u32 helper_ai_025435e0(void* self) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x0294bb94u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    if (res_2 == 0u) {
        return 0u;
    } else {
        auto* ptr_res_3 = virtualCall<void*>(tmp_1, 0xe8u, 126u);
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486254u>() = 1u;
            botw::global_at<be<u32>, 0x10486510u>() = 0x100dac84u;
        }
        if (ptr_res_3 == nullptr) {
            return 1u;
        } else {
            const u32 res_4 = virtualCall<u32>(ptr_res_3, 0x1cu, 0u);
            if (res_4 == 0u) {
                return 1u;
            } else {
                if (ptr_res_3 == nullptr) {
                    return 1u;
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x40u))) ==
                        9) {
                        return 0u;
                    } else {
                        return 1u;
                    }
                }
            }
        }
    }
}

void helper_ai_0255d108(void* self, u32 param_b) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100df0b0u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x394u)) == 0u)) {
                    const u32 res_7 = botw::abi::call<u32>(0x0370d704u);
                    if (!(res_7 == 0u)) {
                        botw::abi::call<void>(0x0370dcf8u);
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_0267dcdc(void* self, u32 param_b, void* param_c, u32 param_d, void* param_e,
                        void* param_f) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    u32 val_7 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x14u)) == 0u)) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x14u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10108098u>("\346\210\246\351\227\230\346\224\273\346\222\203");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, tmp_1, local_buf.ptr());
        u32 val_6 = 0u;
        if (res_2 != 0u) {
            val_6 = 1u;
        } else {
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x14u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x101080a8u>(
                "\346\210\246\351\227\230\346\224\273\346\222\203\347\265\202\344\272\206");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, tmp_3,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_5 = 0u;
            if (!(res_4 == 0u)) {
                val_5 = 1u;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    if (!(val_7 != 0u)) {
        if (!((static_cast<u32>(fieldAt<be<u32>>(param_e, 0x0u)) + 0xfffffff7u) > 2u)) {
            fieldAt<be<u32>>(param_c, 0x0u) = 0u;
            fieldAt<be<u32>>(param_e, 0x0u) = 0xffffffffu;
            fieldAt<be<u32>>(param_f, 0x0u) = 1u;
        }
    }
    return;
}

void helper_ai_0268add4(void* self, u32 param_b, u32 param_c, u32 param_d, u32 param_e,
                        void* param_f) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) == -1)) {
        u32 val_7 = 0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x14u)) == 0u)) {
            const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x14u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10109be0u>(
                "\346\210\246\351\227\230\344\272\210\345\205\206\347\202\271\346\273\205");
            const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, tmp_1, local_buf.ptr());
            u32 val_6 = 0u;
            if (res_2 != 0u) {
                val_6 = 1u;
            } else {
                const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x14u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x10109bf4u>("\346\210\246\351\227\230\346\224\273\346\222\203");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, tmp_3, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_5 = 0u;
                if (!(res_4 == 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            val_7 = val_6;
        }
        u32 val_8 = 2u;
        if (!(val_7 == 0u)) {
            val_8 = 1u;
        }
        fieldAt<be<u32>>(param_f, 0x0u) = val_8;
    }
    return;
}

void helper_ai_02693b34(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0u)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0u)) {
                const u32 tmp_1 = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
                auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x1010b2e4u>());
                const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x1010b2e0u>());
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_4;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
                botw::abi::call<void>(0x0370e720u, tmp_1, 1u, 0u, local_buf.ptr());
                const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x1010b2e8u>());
                const u32 tmp_6 = static_cast<u32>(botw::global_at<be<u32>, 0x1010b2ecu>());
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_6;
                botw::abi::call<void>(0x0370e720u,
                                      static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x394u)), 1u, 0u,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                botw::abi::call<void>(0x0370e02cu,
                                      static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x394u)));
                botw::abi::call<void>(0x0370de48u,
                                      static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x394u)), 1u);
            }
        }
    }
    return;
}

u32 helper_ai_0275feac(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x101269f0u;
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
    u32 val_11 = 0u;
    if (!(ptr_val_6 == nullptr)) {
        const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 184u);
        u32 val_10 = 0u;
        if (!(res_7 == 0u)) {
            const u32 res_8 = virtualCall<u32>(ptr_val_6, 0xe8u, 186u);
            u32 val_9 = 0u;
            if (!(res_8 == 0u)) {
                val_9 = 1u;
            }
            val_10 = val_9;
        }
        val_11 = val_10;
    }
    return (val_11 & 0xffu);
}

void helper_ai_028f8df0(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1015e144u;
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
        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xa0cu)) >> 8u) & 0x1u) == 0u)) {
            val_6 = 1u;
        }
        val_7 = val_6;
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015e25cu;
    botw::abi::call<void>(0x030ec860u, param_b, (val_7 & 0xffu), local_buf.ptr(), 0xffffffffu);
    return;
}

u32 helper_ai_02524378(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x100d6670u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return 0u;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return 0u;
        } else {
            if (ptr_val_2 != nullptr) {
                const u32 res_4 =
                    botw::abi::call<u32>(0x03396390u, (reinterpret_cast<u8*>(ptr_val_2) + 0x610u));
                u32 val_6 = 1u;
                if (!(res_4 != 0u)) {
                    u32 val_5 = 1u;
                    if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x364u)) >> 9u) & 0x1u) !=
                          0u)) {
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

void helper_ai_027a4150(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27a42ccu);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0xa8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_1 ^ 0x80000000u);
    const f64 ftmp_2 = static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1012f128u>("GearSpeed");
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(
                              (static_cast<f64>(ftmp_2) - static_cast<f64>(4503601774854144.0)))));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012f120u>("\344\271\227\343\202\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27a4368u, 0u);
    return;
}

void helper_ai_02842120(void* self) {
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
    auto* ptr_res_11 = botw::abi::call<void*>(0x02b62a40u);
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             ptr_res_11, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
    }
    botw::abi::call<void>(
        0x03713060u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0x10u);
    return;
}

u32 helper_ai_0287f870(void* self, u32 param_b, u32 param_c, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_1 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, param_b,
                                       param_c, static_cast<f32>(fparam_1));
    if (res_1 == 0u) {
        return 0u;
    } else {
        botw::abi::call<void>(0x034677b0u, res_1, local_buf.ptr(), param_c, param_b);
        const u32 res_2 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
        botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
        if (res_2 == 0u) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_02885f78(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (static_cast<u32>(botw::global_at<be<u32>, 0x10463578u>()) == 0u) {
        const u32 res_1 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        if (res_1 == 0u) {
            return 1u;
        } else {
            botw::abi::call<void>(0x034677b0u, res_1, local_buf.ptr(),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), param_b);
            const u32 res_2 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
            botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
            if (res_2 == 0u) {
                return 1u;
            } else {
                return 0u;
            }
        }
    } else {
        const u32 res_3 = botw::abi::call<u32>(
            0x029fc3b4u, static_cast<u32>(botw::global_at<be<u32>, 0x10463578u>()), param_b, 1u);
        if (res_3 != 0u) {
            return 1u;
        } else {
            const u32 res_4 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
            if (res_4 == 0u) {
                return 1u;
            } else {
                botw::abi::call<void>(0x034677b0u, res_4, local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), param_b);
                const u32 res_5 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
                botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
                if (res_5 == 0u) {
                    return 1u;
                } else {
                    return 0u;
                }
            }
        }
    }
}

u32 helper_ai_028e8fd4(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x029534d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 != 0u) {
        return 1u;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x1015bfc4u;
            ptr_val_4 = tmp_2;
        }
        if (ptr_val_4 == nullptr) {
            return 0u;
        } else {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
            if (res_5 == 0u) {
                return 0u;
            } else {
                if (ptr_val_4 == nullptr) {
                    return 0u;
                } else {
                    if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xa0cu)) >> 8u) & 0x1u) ==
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

void helper_ai_024c83b8(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486254u>() = 1u;
        botw::global_at<be<u32>, 0x10486510u>() = 0x100c864cu;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        void* ptr_val_4 = ptr_res_1;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x1cu, 7u);
        if (!(static_cast<s32>(res_6) != 34)) {
            botw::abi::call<void>(0x024c7c68u, self);
        }
    }
    return;
}

u32 helper_ai_0253e4ec(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d9c70u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 212u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

u32 helper_ai_0255d1d8(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100df0b0u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 212u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

f32 helper_ai_0258de50(u32 self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x03bb1508u);
    if (res_1 == 0u) {
        return 3.40282347e+38f;
    } else {
        auto* ptr_res_2 = botw::abi::call<void*>(0x03bc5be0u, res_1);
        if (ptr_res_2 != nullptr) {
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u));
            const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x10cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
            const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x11cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
            const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x12cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
            const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_3;
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_11;
            const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
            const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_12;
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_13;
            const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_14;
            const f32 fres_15 = botw::abi::call<f32>(0x030c4a0cu);
            return fres_15;
        } else {
            return 3.40282347e+38f;
        }
    }
}

void helper_ai_0272fa60(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    u32 val_3 = 0u;
    if (!(param_b == 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x1011f8b0u>("\343\202\252\343\203\225");
        const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    if (val_3 != 0u) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1011f8b8u>("\343\202\252\343\203\263"), nullptr);
    } else {
        u32 val_6 = 0u;
        if (!(param_b != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x1011f8b8u>("\343\202\252\343\203\263");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_5 = 0u;
            if (!(res_4 == 0u)) {
                val_5 = 1u;
            }
            val_6 = val_5;
        }
        if (!(val_6 == 0u)) {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x1011f8b0u>("\343\202\252\343\203\225"), nullptr);
        }
    }
    return;
}

u32 helper_ai_02760148(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x101269f0u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 189u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

void helper_ai_02881354(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_8;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_11;
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_5;
    f32 fval_14 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                        static_cast<f64>(ftmp_12))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                        static_cast<f64>(ftmp_12)))))))) > static_cast<f64>(0.0f)))) {
        fval_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(
                                                 static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                                             static_cast<f64>(ftmp_12))) *
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                                  fieldAt<be<f32>>(tmp_2, 0x8u))) -
                                                              static_cast<f64>(ftmp_12))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(
                                                 static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                                             static_cast<f64>(ftmp_12))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(
                                                 static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                                             static_cast<f64>(ftmp_12))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                              static_cast<f64>(ftmp_12))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                              static_cast<f64>(ftmp_12))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>((
                         (static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                                 static_cast<f64>(ftmp_12))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                                 static_cast<f64>(ftmp_12))))))))))) *
                static_cast<f64>(0.5f))));
    }
    if (!(static_cast<f64>(static_cast<f32>(
              static_cast<f64>(fval_14) *
              static_cast<f64>(static_cast<f32>(
                  ((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                           static_cast<f64>(ftmp_12))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                           static_cast<f64>(ftmp_12)))))))))) <
          static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) *
                                            static_cast<f64>(0.5f))))) {
        f32 fval_15 = static_cast<f32>(
            static_cast<f64>(fval_14) *
            static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                        static_cast<f64>(ftmp_12))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                        static_cast<f64>(ftmp_12)))))))));
        if (!(!(static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(fval_14) *
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                                 static_cast<f64>(ftmp_12))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                                 static_cast<f64>(ftmp_12)))))))))) >
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))))) {
            fval_15 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
        }
        fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(fval_15);
    } else {
        const f32 ftmp_26 = static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) *
                                             static_cast<f64>(0.5f));
        fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(ftmp_26);
    }
    return;
}

u32 helper_ai_028a6984(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_2 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
        const u32 res_8 = botw::abi::call<u32>(0x0294e940u, tmp_1);
        const u32 res_9 = botw::abi::call<u32>(0x02b67e64u, tmp_1, local_buf.ptr(), res_8, 0u);
        u32 val_12 = 1u;
        if (!(res_9 != 0u)) {
            const u32 res_10 = virtualCall<u32>(self, 0xcu, 34u);
            u32 val_11 = 1u;
            if (!(res_10 != 0u)) {
                val_11 = 0u;
            }
            val_12 = val_11;
        }
        return (val_12 & 0xffu);
    } else {
        return 0u;
    }
}

u32 helper_ai_02984be0(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (!flag_2) {
        return 1u;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x74u))) != 1) {
            return 1u;
        } else {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_5 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
            const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
            const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
            const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_7;
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_13;
            const f32 fres_14 =
                botw::abi::call<f32>(0x03c6fd44u, (reinterpret_cast<u8*>(self) + 0x68u),
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            if (!(static_cast<f64>(fres_14) < static_cast<f64>(2.0f))) {
                return 1u;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_029998d4(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_1;
    const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0u);
    u32 val_13 = 1u;
    if (!(res_2 != 0u)) {
        u32 val_12 = 1u;
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x124u))) == 2)) {
            u32 val_11 = 1u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) ==
                  static_cast<u32>(fieldAt<be<u32>>(self, 0x11cu)))) {
                u32 val_10 = 0u;
                if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >= 5u) {
                    u32 val_6 = 1u;
                    if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) <= 6u)) {
                        u32 val_5 = 1u;
                        if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) == 8u)) {
                            u32 val_4 = 0u;
                            if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xcu) {
                                val_4 = 0u;
                            } else {
                                u32 val_3 = 1u;
                                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) <=
                                      0xfu)) {
                                    val_3 = 0u;
                                }
                                val_4 = val_3;
                            }
                            val_5 = val_4;
                        }
                        val_6 = val_5;
                    }
                    val_10 = val_6;
                } else {
                    u32 val_9 = 1u;
                    if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) == 1u)) {
                        u32 val_8 = 0u;
                        if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) == 4u) {
                            u32 val_7 = 1u;
                            if (!(static_cast<u32>(fieldAt<u8>(self, 0xe4u)) == 0u)) {
                                val_7 = 0u;
                            }
                            val_8 = val_7;
                        } else {
                            val_8 = 0u;
                        }
                        val_9 = val_8;
                    }
                    val_10 = val_9;
                }
                val_11 = val_10;
            }
            val_12 = val_11;
        }
        val_13 = val_12;
    }
    return (val_13 & 0xffu);
}

u32 helper_ai_032776b0(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029da30u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 152u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

u32 helper_ai_03277778(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029da30u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 212u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

u32 helper_ai_03277f04(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029da30u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 194u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

u32 helper_ai_03278e34(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029da30u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 193u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

u32 helper_ai_03278fa0(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029da30u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 217u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

u32 helper_ai_0327de88(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029ded8u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 212u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

u32 helper_ai_0327e268(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029ded8u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 182u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            return (val_8 & 0xffu);
        }
    }
}

u32 helper_ai_0327e330(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029ded8u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (1u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return (1u & 0xffu);
        } else {
            u32 val_8 = 0u;
            if (ptr_val_4 != nullptr) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 182u);
                u32 val_7 = 1u;
                if (!(res_6 == 0u)) {
                    val_7 = 0u;
                }
                val_8 = val_7;
            } else {
                val_8 = 1u;
            }
            return (val_8 & 0xffu);
        }
    }
}

void helper_ai_024d7420(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* ptr_res_2 = botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_7);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_9;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_10;
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_11;
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(ftmp_7));
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_12));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_13));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                    static_cast<f64>(ftmp_14)))))) >
            static_cast<f64>(0.0f)))) {
    }
    return;
}

void helper_ai_02527de0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<u8>(ptr_val_2, 0x98cu) = static_cast<u8>(1u);
            }
        }
    }
    botw::abi::call<void>(0x02527ac4u, self, 0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d6cb4u;
    botw::abi::call<void>(0x0252680cu, self, local_buf.ptr());
    return;
}

void helper_ai_0253e3e4(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d9c70u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 213u);
                u32 val_8 = 0u;
                if (res_6 != 0u) {
                    val_8 = 1u;
                } else {
                    u32 val_7 = 0u;
                    if (!(static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u)) {
                        val_7 = 1u;
                    }
                    val_8 = val_7;
                }
                botw::abi::call<void>(0x0253e374u, self, val_8);
            }
        }
    }
    return;
}

void helper_ai_02547f54(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0u) {
        const f32 fres_1 = botw::abi::call<f32>(
            0x03143a18u, (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4u),
            static_cast<f32>(1.0f));
        auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_12 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(
                      ((static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))) >=
                        0.0)
                           ? static_cast<f64>(static_cast<f32>(
                                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))
                           : static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(fres_1) + static_cast<f64>(10.0f)))))) *
            static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(
                      ((static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))) >=
                        0.0)
                           ? static_cast<f64>(static_cast<f32>(
                                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))
                           : static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(fres_1) + static_cast<f64>(10.0f)))))));
        fieldAt<be<f32>>(tmp_5, 0x284u) = static_cast<f32>(ftmp_12);
    } else {
        const f32 fres_16 = botw::abi::call<f32>(
            0x037c692cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c318u>()),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
        auto* tmp_20 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(
                      ((static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))) >=
                        0.0)
                           ? static_cast<f64>(static_cast<f32>(
                                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))
                           : static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))) +
                 static_cast<f64>(fres_16)))) *
            static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(
                      ((static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))) >=
                        0.0)
                           ? static_cast<f64>(static_cast<f32>(
                                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))
                           : static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))) +
                 static_cast<f64>(fres_16)))));
        fieldAt<be<f32>>(tmp_20, 0x284u) = static_cast<f32>(ftmp_27);
    }
    return;
}

u32 helper_ai_02568c74(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x100e194cu>(
        "\350\210\210\345\221\263\345\257\276\350\261\241\347\231\272\350\246\213");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    if (res_1 == 0u) {
        const u32 res_2 = botw::abi::call<u32>(0x027f802cu);
        return res_2;
    } else {
        auto* child_3 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_4 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
        if (!flag_4) {
            const u32 res_5 = botw::abi::call<u32>(0x027f802cu);
            return res_5;
        } else {
            botw::abi::call<void>(0x02568a2cu, self);
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u16>>(self, 0x31cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 4u;
            if (((~((tmp_6 & 0x10u) + 0xffffffffu)) + (tmp_6 & 0x10u) +
                 ((static_cast<u64>((tmp_6 & 0x10u)) + 0xffffffffull) >> 32)) == 0u) {
                const u32 res_7 = botw::abi::call<u32>(0x027f802cu);
                return res_7;
            } else {
                return 1u;
            }
        }
    }
}

u32 helper_ai_0257d554(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e3fd8u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return 0u;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return 0u;
        } else {
            if (ptr_val_4 == nullptr) {
                return 0u;
            } else {
                if (((static_cast<u32>(fieldAt<be<u16>>(self, 0x158u)) >> 7u) & 0x1u) == 0u) {
                    return 0u;
                } else {
                    if ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x1804u)) >> 31u) != 0u) {
                        return 0u;
                    } else {
                        return 1u;
                    }
                }
            }
        }
    }
}

void helper_ai_025835dc(u32 self, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258394cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e50fcu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_1));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e50f4u>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25839e8u, 0u);
    return;
}

void helper_ai_02583e44(u32 self, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2584240u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e52a4u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_1));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e529cu>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25842dcu, 0u);
    return;
}

u32 helper_ai_025a2c7c(void* self) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xc0u)), 0x0u)) != 0u) {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100e9c7cu;
            ptr_val_4 = tmp_3;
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
            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0xa0cu)) >> 9u) & 0x1u) != 0u)) {
                val_8 = 1u;
            }
            val_9 = val_8;
        }
        return (val_9 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_026acc1c(void* self) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1010e720u;
    }
    if (ptr_res_1 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        if (res_3 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_6 = 0u;
            if (!(ptr_res_1 == nullptr)) {
                const u32 res_4 = botw::abi::call<u32>(0x02c19808u);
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

u32 helper_ai_0271f6f4(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x1011d4d0u;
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
                const u32 res_4 =
                    botw::abi::call<u32>(0x0247619cu, ptr_val_2,
                                         static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))));
                return res_4;
            }
        }
    }
}

void helper_ai_02735c44(void* self) {
    botw::abi::call<void>(0x02c1b484u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x3cu));
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (!(ptr_res_1 == nullptr)) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486254u>() = 1u;
            botw::global_at<be<u32>, 0x10486510u>() = 0x101207ecu;
        }
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_res_1 == nullptr)) {
                virtualCall<void>(ptr_res_1, 0x1cu, 10u, 4u, (reinterpret_cast<u8*>(self) + 0x24u));
            }
        }
    }
    return;
}

u32 helper_ai_028c5c14(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015800cu;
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
                const u32 res_4 =
                    botw::abi::call<u32>(0x02487be0u, ptr_val_2,
                                         static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))));
                return res_4;
            }
        }
    }
}

u32 helper_ai_0296927c(void* self) {
    botw::GuestLocal<LocalStorage<0x4cu>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u) {
        return 1u;
    } else {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df0u>());
        const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10549de8u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x10549decu>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_3;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_5;
        botw::abi::call<void>(0x037985e0u, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_10);
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
        const f32 fres_24 = botw::abi::call<f32>(0x04211114u);
        if (static_cast<f64>(fres_24) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))) {
            return 1u;
        } else {
            return 0u;
        }
    }
}

u32 helper_ai_0250eabc(u32 self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d3cecu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_6 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x100d3cdcu>("\350\253\246\343\202\201");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_5 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100d3ce4u>("\346\200\222\343\202\212");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_4 = 1u;
            if (!(res_3 != 0u)) {
                val_4 = 0u;
            }
            val_5 = val_4;
        }
        val_6 = val_5;
    }
    return (val_6 & 0xffu);
}

void helper_ai_025ebfcc(void* self, u32 param_b) {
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
                botw::abi::call<void>(0x020194ecu, ptr_val_2, param_b);
            }
        }
    }
    botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(self) + 0x3cu), param_b);
    return;
}

void helper_ai_02641284(void* self) {
    botw::abi::call<void>(0x0263edb4u, self);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    auto* ptr_res_2 = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(ptr_res_2, 0x4u, 2u);
    const u32 res_3 = botw::abi::call<u32>(0x037a7f44u, tmp_1,
                                           static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                                           rodataStr<0x100fddd8u>("AtkBody"));
    if (!(res_3 == 0u)) {
        botw::abi::call<void>(0x03489708u, res_3, 0x10549dd0u, static_cast<f32>(1.1920929e-07f));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0u)) {
        botw::abi::call<void>(
            0x03489708u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            0x10549dd0u, static_cast<f32>(1.1920929e-07f));
    }
    return;
}

void helper_ai_02670d08(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (!(ptr_res_1 == nullptr)) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486254u>() = 1u;
            botw::global_at<be<u32>, 0x10486510u>() = 0x10105864u;
        }
        const u32 res_2 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        if (!(res_2 == 0u)) {
            if (!(ptr_res_1 == nullptr)) {
                virtualCall<void>(ptr_res_1, 0x1cu, 10u, 4u, (reinterpret_cast<u8*>(self) + 0x24u));
                fieldAt<u8>(self, 0x3cu) = static_cast<u8>(1u);
            }
        }
    }
    return;
}

void helper_ai_02675ad0(void* self) {
    const u32 res_1 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x03197c64u, res_1);
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0u)) {
        botw::abi::call<void>(0x03489708u, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                              0x10549dd0u, static_cast<f32>(1.1920929e-07f));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0u)) {
        botw::abi::call<void>(0x03485f68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
        botw::abi::call<void>(0x03489708u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)),
                              0x10549dd0u, static_cast<f32>(1.1920929e-07f));
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010674cu>("\347\210\206\347\231\272"), nullptr);
    return;
}

void helper_ai_02695460(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u)) {
        u32 loop_val_1 = 0u;
        u32 loop_val_2 = 3u;
        while (true) {
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1010b5d8u>("Left");
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0xf8u));
            fieldAt<u8>(local_buf.ptr(), 0x4u) = static_cast<u8>(4u);
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
            botw::abi::call<void>(0x0294d048u, tmp_3, loop_val_1, 0x1102u,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 1u, tmp_5, 0u,
                                  static_cast<f32>(1.0f), static_cast<f32>(1.0f));
            if ((loop_val_2 + 0xffffffffu) != 0u) {
                loop_val_1 = (loop_val_1 + 0x1u);
                loop_val_2 = (loop_val_2 + 0xffffffffu);
                continue;
            } else {
                loop_val_1 = (loop_val_1 + 0x1u);
                loop_val_2 = (loop_val_2 + 0xffffffffu);
                break;
            }
        }
    }
    return;
}

void helper_ai_026fcd20(void* self, u32 param_b) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104864c8u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104864c8u>() = 1u;
        botw::global_at<be<u32>, 0x104864ccu>() = 0x1011a300u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            return;
        } else {
            if (ptr_val_4 == nullptr) {
                return;
            } else {
                if (param_b == 0u) {
                    const u32 tmp_6 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0x90cu)) & 0xffffff7fu);
                    fieldAt<be<u16>>(ptr_val_4, 0x90cu) = static_cast<u16>(tmp_6);
                    return;
                } else {
                    const u32 tmp_8 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0x90cu)) | 0x80u);
                    fieldAt<be<u16>>(ptr_val_4, 0x90cu) = static_cast<u16>(tmp_8);
                    return;
                }
            }
        }
    }
}

void helper_ai_0270f0d4(void* self, u32 param_b) {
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
                botw::abi::call<void>(0x020194ecu, ptr_val_2, param_b);
            }
        }
    }
    botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(self) + 0x8cu), param_b);
    return;
}

u32 helper_ai_028023ac(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
    const f32 fres_5 = botw::abi::call<f32>(0x03c6fcc8u, local_buf.ptr(), param_b);
    const f32 fres_6 = botw::abi::call<f32>(0x03c6fcc8u, local_buf.ptr(), param_c);
    if (static_cast<f64>(fres_5) < static_cast<f64>(fres_6)) {
        return param_c;
    } else {
        return param_b;
    }
}

u32 helper_ai_02883894(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488d50u>() = 1u;
        botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014d168u;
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
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0xf28u))) <
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))) {
                    return 0u;
                } else {
                    return 1u;
                }
            }
        }
    }
}

void helper_ai_028c24ec(void* self, u32 param_b) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101579b4u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return;
        } else {
            if (ptr_val_3 == nullptr) {
                return;
            } else {
                if (param_b == 0u) {
                    const u32 tmp_6 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_3, 0xea4u)) & 0xffffffbfu);
                    fieldAt<be<u16>>(ptr_val_3, 0xea4u) = static_cast<u16>(tmp_6);
                    return;
                } else {
                    const u32 tmp_7 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_3, 0xea4u)) | 0x40u);
                    fieldAt<be<u16>>(ptr_val_3, 0xea4u) = static_cast<u16>(tmp_7);
                    return;
                }
            }
        }
    }
}

void helper_ai_028ddbe4(void* self, u32 param_b) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015a5d0u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return;
        } else {
            if (ptr_val_3 == nullptr) {
                return;
            } else {
                if (param_b == 0u) {
                    const u32 tmp_6 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_3, 0xea4u)) & 0xffffffbfu);
                    fieldAt<be<u16>>(ptr_val_3, 0xea4u) = static_cast<u16>(tmp_6);
                    return;
                } else {
                    const u32 tmp_7 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_3, 0xea4u)) | 0x40u);
                    fieldAt<be<u16>>(ptr_val_3, 0xea4u) = static_cast<u16>(tmp_7);
                    return;
                }
            }
        }
    }
}

void helper_ai_029495e4(void* self, u32 param_b) {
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
                botw::abi::call<void>(0x020194ecu, ptr_val_2, param_b);
            }
        }
    }
    botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(self) + 0x74u), param_b);
    return;
}

u32 helper_ai_02d33ce4(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(self, 0xe8u, 126u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10490214u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10490214u>() = 1u;
        botw::global_at<be<u32>, 0x10490518u>() = 0x101e2964u;
    }
    if (ptr_res_1 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_res_1 == nullptr) {
                return 0u;
            } else {
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x19cu))) >
                      static_cast<f64>(0.0f))) {
                    return 0u;
                } else {
                    return 1u;
                }
            }
        }
    }
}

u32 helper_ai_024c2f44(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b194u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b194u>() = 1u;
        botw::global_at<be<u32>, 0x1048b198u>() = 0x100c7968u;
    }
    if (param_b != 0x1048b198u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x100c7958u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x100c7948u;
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

void helper_ai_024f3a30(void* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1bcu));
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1d4u));
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048624cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048624cu>() = 1u;
        botw::global_at<be<u32>, 0x104864acu>() = 0x100cecc8u;
    }
    if (!(ptr_res_1 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_res_1 == nullptr)) {
                const u32 tmp_5 = (static_cast<u32>(fieldAt<u8>(ptr_res_1, 0x48u)) & 0xf0u);
                fieldAt<u8>(ptr_res_1, 0x48u) = static_cast<u8>(tmp_5);
            }
        }
    }
    return;
}

u32 helper_ai_0250d500(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b5b0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b5b0u>() = 1u;
        botw::global_at<be<u32>, 0x1048b5b4u>() = 0x100d35d8u;
    }
    if (param_b != 0x1048b5b4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10487c50u>() = 1u;
            botw::global_at<be<u32>, 0x10487c54u>() = 0x100d35a8u;
        }
        u32 val_2 = 0u;
        if (param_b != 0x10487c54u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485eccu>() = 1u;
                botw::global_at<be<u32>, 0x10487120u>() = 0x100d3538u;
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

u32 helper_ai_02526a04(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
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
                const u32 res_4 = botw::abi::call<u32>(0x0249eb8cu, ptr_val_2);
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

u32 helper_ai_02526b5c(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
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
                const u32 res_4 = botw::abi::call<u32>(0x0249ec70u, ptr_val_2);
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

void helper_ai_0253e2b8(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d9c70u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                if (!(rawPtr(fieldAt<gptr<void>>(ptr_val_2, 0x970u)) == nullptr)) {
                    if (!(((static_cast<u32>(fieldAt<u8>(
                                rawPtr(fieldAt<gptr<void>>(ptr_val_2, 0x970u)), 0x10u)) >>
                            3u) &
                           0x1u) == 0u)) {
                        botw::abi::call<void>(
                            0x0383ea00u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            rodataStr<0x100d9cccu>("ChemSwordChargeLoop"), 1u, 0u);
                    }
                }
            }
        }
    }
    return;
}

u32 helper_ai_0254790c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b854u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b854u>() = 1u;
        botw::global_at<be<u32>, 0x1048b850u>() = 0x100db544u;
    }
    if (param_b != 0x1048b850u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
            botw::global_at<be<u32>, 0x10486e88u>() = 0x100db534u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486e88u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                botw::global_at<be<u32>, 0x10486d38u>() = 0x100db524u;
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

void helper_ai_02577614(void* self, void* param_b, void* param_c, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x48u>> local_buf;
    const f32 ftmp_1 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    const f32 ftmp_5 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))));
    const f32 ftmp_9 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))));
    const f32 ftmp_10 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_5);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_9);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_10);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_11;
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_12;
    fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_13;
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
        static_cast<f64>(fparam_1));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) *
        static_cast<f64>(fparam_1));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_19);
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_20;
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_21;
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(fparam_1)));
    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_3) + static_cast<f64>(ftmp_22)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_4) + static_cast<f64>(ftmp_23)));
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_24;
    const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_25;
    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_29);
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_1) + static_cast<f64>(ftmp_26)));
    const u32 tmp_31 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_28;
    const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_31;
    const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_32);
    fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_34);
    return;
}

void helper_ai_0257f2d8(void* self, void* param_b, void* param_c, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x48u>> local_buf;
    const f32 ftmp_1 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    const f32 ftmp_5 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))));
    const f32 ftmp_9 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))));
    const f32 ftmp_10 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_5);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_9);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_10);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_11;
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_12;
    fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_13;
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
        static_cast<f64>(fparam_1));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) *
        static_cast<f64>(fparam_1));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_19);
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_20;
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_21;
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(fparam_1)));
    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_3) + static_cast<f64>(ftmp_22)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_4) + static_cast<f64>(ftmp_23)));
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_24;
    const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_25;
    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_29);
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_1) + static_cast<f64>(ftmp_26)));
    const u32 tmp_31 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_28;
    const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_31;
    const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_32);
    fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_34);
    return;
}
BOTW_EXPORT(0x024f7034, &helper_ai_024f7034);
BOTW_EXPORT(0x02524288, &helper_ai_02524288);
BOTW_EXPORT(0x025701a8, &helper_ai_025701a8);
BOTW_EXPORT(0x02570298, &helper_ai_02570298);
BOTW_EXPORT(0x02595614, &helper_ai_02595614);
BOTW_EXPORT(0x02616330, &helper_ai_02616330);
BOTW_EXPORT(0x0267e668, &helper_ai_0267e668);
BOTW_EXPORT(0x0268fb70, &helper_ai_0268fb70);
BOTW_EXPORT(0x02690e90, &helper_ai_02690e90);
BOTW_EXPORT(0x026adeec, &helper_ai_026adeec);
BOTW_EXPORT(0x02939ef8, &helper_ai_02939ef8);
BOTW_EXPORT(0x02d38e98, &helper_ai_02d38e98);
BOTW_EXPORT(0x02502adc, &helper_ai_02502adc);
BOTW_EXPORT(0x02581b1c, &helper_ai_02581b1c);
BOTW_EXPORT(0x025aa3d8, &helper_ai_025aa3d8);
BOTW_EXPORT(0x025d3e44, &helper_ai_025d3e44);
BOTW_EXPORT(0x026211b8, &helper_ai_026211b8);
BOTW_EXPORT(0x026b20c8, &helper_ai_026b20c8);
BOTW_EXPORT(0x0274b374, &helper_ai_0274b374);
BOTW_EXPORT(0x0274b460, &helper_ai_0274b460);
BOTW_EXPORT(0x027dacb8, &helper_ai_027dacb8);
BOTW_EXPORT(0x027eed00, &helper_ai_027eed00);
BOTW_EXPORT(0x028d4ba8, &helper_ai_028d4ba8);
BOTW_EXPORT(0x0290bfec, &helper_ai_0290bfec);
BOTW_EXPORT(0x02d36ebc, &helper_ai_02d36ebc);
BOTW_EXPORT(0x025b3fc4, &helper_ai_025b3fc4);
BOTW_EXPORT(0x025cdd9c, &helper_ai_025cdd9c);
BOTW_EXPORT(0x025dcc88, &helper_ai_025dcc88);
BOTW_EXPORT(0x0261e6cc, &helper_ai_0261e6cc);
BOTW_EXPORT(0x02632e88, &helper_ai_02632e88);
BOTW_EXPORT(0x02707a6c, &helper_ai_02707a6c);
BOTW_EXPORT(0x02741070, &helper_ai_02741070);
BOTW_EXPORT(0x0276e2d4, &helper_ai_0276e2d4);
BOTW_EXPORT(0x02784cdc, &helper_ai_02784cdc);
BOTW_EXPORT(0x02797450, &helper_ai_02797450);
BOTW_EXPORT(0x027c21b8, &helper_ai_027c21b8);
BOTW_EXPORT(0x027c8a28, &helper_ai_027c8a28);
BOTW_EXPORT(0x0285b9d8, &helper_ai_0285b9d8);
BOTW_EXPORT(0x02908e30, &helper_ai_02908e30);
BOTW_EXPORT(0x02910ec0, &helper_ai_02910ec0);
BOTW_EXPORT(0x032779a0, &helper_ai_032779a0);
BOTW_EXPORT(0x02535120, &helper_ai_02535120);
BOTW_EXPORT(0x0257001c, &helper_ai_0257001c);
BOTW_EXPORT(0x027d2980, &helper_ai_027d2980);
BOTW_EXPORT(0x027ddd04, &helper_ai_027ddd04);
BOTW_EXPORT(0x02816d4c, &helper_ai_02816d4c);
BOTW_EXPORT(0x02818550, &helper_ai_02818550);
BOTW_EXPORT(0x0284c0d4, &helper_ai_0284c0d4);
BOTW_EXPORT(0x028a8e8c, &helper_ai_028a8e8c);
BOTW_EXPORT(0x0327ae24, &helper_ai_0327ae24);
BOTW_EXPORT(0x024c029c, &helper_ai_024c029c);
BOTW_EXPORT(0x0251ad0c, &helper_ai_0251ad0c);
BOTW_EXPORT(0x0258cd88, &helper_ai_0258cd88);
BOTW_EXPORT(0x02596abc, &helper_ai_02596abc);
BOTW_EXPORT(0x025e8ba4, &helper_ai_025e8ba4);
BOTW_EXPORT(0x02629f60, &helper_ai_02629f60);
BOTW_EXPORT(0x02658854, &helper_ai_02658854);
BOTW_EXPORT(0x02664ac0, &helper_ai_02664ac0);
BOTW_EXPORT(0x026e72f4, &helper_ai_026e72f4);
BOTW_EXPORT(0x026f8158, &helper_ai_026f8158);
BOTW_EXPORT(0x02756940, &helper_ai_02756940);
BOTW_EXPORT(0x02794c28, &helper_ai_02794c28);
BOTW_EXPORT(0x028242a0, &helper_ai_028242a0);
BOTW_EXPORT(0x028a7344, &helper_ai_028a7344);
BOTW_EXPORT(0x028b7888, &helper_ai_028b7888);
BOTW_EXPORT(0x028c7c64, &helper_ai_028c7c64);
BOTW_EXPORT(0x028e5a5c, &helper_ai_028e5a5c);
BOTW_EXPORT(0x0290433c, &helper_ai_0290433c);
BOTW_EXPORT(0x02982420, &helper_ai_02982420);
BOTW_EXPORT(0x02989714, &helper_ai_02989714);
BOTW_EXPORT(0x0255d854, &helper_ai_0255d854);
BOTW_EXPORT(0x025ab9f0, &helper_ai_025ab9f0);
BOTW_EXPORT(0x025b71a4, &helper_ai_025b71a4);
BOTW_EXPORT(0x0263c240, &helper_ai_0263c240);
BOTW_EXPORT(0x0263c31c, &helper_ai_0263c31c);
BOTW_EXPORT(0x0263c4e0, &helper_ai_0263c4e0);
BOTW_EXPORT(0x0263c5bc, &helper_ai_0263c5bc);
BOTW_EXPORT(0x02642704, &helper_ai_02642704);
BOTW_EXPORT(0x026427e0, &helper_ai_026427e0);
BOTW_EXPORT(0x026428bc, &helper_ai_026428bc);
BOTW_EXPORT(0x026f7b54, &helper_ai_026f7b54);
BOTW_EXPORT(0x02701858, &helper_ai_02701858);
BOTW_EXPORT(0x0271282c, &helper_ai_0271282c);
BOTW_EXPORT(0x027687c4, &helper_ai_027687c4);
BOTW_EXPORT(0x02770404, &helper_ai_02770404);
BOTW_EXPORT(0x0281ff88, &helper_ai_0281ff88);
BOTW_EXPORT(0x0296e0e0, &helper_ai_0296e0e0);
BOTW_EXPORT(0x0297583c, &helper_ai_0297583c);
BOTW_EXPORT(0x025277a0, &helper_ai_025277a0);
BOTW_EXPORT(0x0254cc08, &helper_ai_0254cc08);
BOTW_EXPORT(0x0263e624, &helper_ai_0263e624);
BOTW_EXPORT(0x02653e70, &helper_ai_02653e70);
BOTW_EXPORT(0x026ae85c, &helper_ai_026ae85c);
BOTW_EXPORT(0x02731984, &helper_ai_02731984);
BOTW_EXPORT(0x0278fe6c, &helper_ai_0278fe6c);
BOTW_EXPORT(0x027dde48, &helper_ai_027dde48);
BOTW_EXPORT(0x027fc900, &helper_ai_027fc900);
BOTW_EXPORT(0x028a35f4, &helper_ai_028a35f4);
BOTW_EXPORT(0x02921580, &helper_ai_02921580);
BOTW_EXPORT(0x02975764, &helper_ai_02975764);
BOTW_EXPORT(0x029980f4, &helper_ai_029980f4);
BOTW_EXPORT(0x024c6a3c, &helper_ai_024c6a3c);
BOTW_EXPORT(0x025cc93c, &helper_ai_025cc93c);
BOTW_EXPORT(0x025ccad4, &helper_ai_025ccad4);
BOTW_EXPORT(0x0260ed88, &helper_ai_0260ed88);
BOTW_EXPORT(0x02613460, &helper_ai_02613460);
BOTW_EXPORT(0x02694664, &helper_ai_02694664);
BOTW_EXPORT(0x0272a3a8, &helper_ai_0272a3a8);
BOTW_EXPORT(0x027437fc, &helper_ai_027437fc);
BOTW_EXPORT(0x027438d0, &helper_ai_027438d0);
BOTW_EXPORT(0x027688a0, &helper_ai_027688a0);
BOTW_EXPORT(0x0276aa8c, &helper_ai_0276aa8c);
BOTW_EXPORT(0x02777dac, &helper_ai_02777dac);
BOTW_EXPORT(0x027e1450, &helper_ai_027e1450);
BOTW_EXPORT(0x02818f14, &helper_ai_02818f14);
BOTW_EXPORT(0x02893d20, &helper_ai_02893d20);
BOTW_EXPORT(0x028a79b0, &helper_ai_028a79b0);
BOTW_EXPORT(0x028bd018, &helper_ai_028bd018);
BOTW_EXPORT(0x028dee80, &helper_ai_028dee80);
BOTW_EXPORT(0x029150d4, &helper_ai_029150d4);
BOTW_EXPORT(0x0291f1e0, &helper_ai_0291f1e0);
BOTW_EXPORT(0x0291f2b4, &helper_ai_0291f2b4);
BOTW_EXPORT(0x0298b8dc, &helper_ai_0298b8dc);
BOTW_EXPORT(0x02997434, &helper_ai_02997434);
BOTW_EXPORT(0x032c22b4, &helper_ai_032c22b4);
BOTW_EXPORT(0x024ec9a4, &helper_ai_024ec9a4);
BOTW_EXPORT(0x025435e0, &helper_ai_025435e0);
BOTW_EXPORT(0x0255d108, &helper_ai_0255d108);
BOTW_EXPORT(0x0267dcdc, &helper_ai_0267dcdc);
BOTW_EXPORT(0x0268add4, &helper_ai_0268add4);
BOTW_EXPORT(0x02693b34, &helper_ai_02693b34);
BOTW_EXPORT(0x0275feac, &helper_ai_0275feac);
BOTW_EXPORT(0x028f8df0, &helper_ai_028f8df0);
BOTW_EXPORT(0x02524378, &helper_ai_02524378);
BOTW_EXPORT(0x027a4150, &helper_ai_027a4150);
BOTW_EXPORT(0x02842120, &helper_ai_02842120);
BOTW_EXPORT(0x0287f870, &helper_ai_0287f870);
BOTW_EXPORT(0x02885f78, &helper_ai_02885f78);
BOTW_EXPORT(0x028e8fd4, &helper_ai_028e8fd4);
BOTW_EXPORT(0x024c83b8, &helper_ai_024c83b8);
BOTW_EXPORT(0x0253e4ec, &helper_ai_0253e4ec);
BOTW_EXPORT(0x0255d1d8, &helper_ai_0255d1d8);
BOTW_EXPORT(0x0258de50, &helper_ai_0258de50);
BOTW_EXPORT(0x0272fa60, &helper_ai_0272fa60);
BOTW_EXPORT(0x02760148, &helper_ai_02760148);
BOTW_EXPORT(0x02881354, &helper_ai_02881354);
BOTW_EXPORT(0x028a6984, &helper_ai_028a6984);
BOTW_EXPORT(0x02984be0, &helper_ai_02984be0);
BOTW_EXPORT(0x029998d4, &helper_ai_029998d4);
BOTW_EXPORT(0x032776b0, &helper_ai_032776b0);
BOTW_EXPORT(0x03277778, &helper_ai_03277778);
BOTW_EXPORT(0x03277f04, &helper_ai_03277f04);
BOTW_EXPORT(0x03278e34, &helper_ai_03278e34);
BOTW_EXPORT(0x03278fa0, &helper_ai_03278fa0);
BOTW_EXPORT(0x0327de88, &helper_ai_0327de88);
BOTW_EXPORT(0x0327e268, &helper_ai_0327e268);
BOTW_EXPORT(0x0327e330, &helper_ai_0327e330);
BOTW_EXPORT(0x024d7420, &helper_ai_024d7420);
BOTW_EXPORT(0x02527de0, &helper_ai_02527de0);
BOTW_EXPORT(0x0253e3e4, &helper_ai_0253e3e4);
BOTW_EXPORT(0x02547f54, &helper_ai_02547f54);
BOTW_EXPORT(0x02568c74, &helper_ai_02568c74);
BOTW_EXPORT(0x0257d554, &helper_ai_0257d554);
BOTW_EXPORT(0x025835dc, &helper_ai_025835dc);
BOTW_EXPORT(0x02583e44, &helper_ai_02583e44);
BOTW_EXPORT(0x025a2c7c, &helper_ai_025a2c7c);
BOTW_EXPORT(0x026acc1c, &helper_ai_026acc1c);
BOTW_EXPORT(0x0271f6f4, &helper_ai_0271f6f4);
BOTW_EXPORT(0x02735c44, &helper_ai_02735c44);
BOTW_EXPORT(0x028c5c14, &helper_ai_028c5c14);
BOTW_EXPORT(0x0296927c, &helper_ai_0296927c);
BOTW_EXPORT(0x0250eabc, &helper_ai_0250eabc);
BOTW_EXPORT(0x025ebfcc, &helper_ai_025ebfcc);
BOTW_EXPORT(0x02641284, &helper_ai_02641284);
BOTW_EXPORT(0x02670d08, &helper_ai_02670d08);
BOTW_EXPORT(0x02675ad0, &helper_ai_02675ad0);
BOTW_EXPORT(0x02695460, &helper_ai_02695460);
BOTW_EXPORT(0x026fcd20, &helper_ai_026fcd20);
BOTW_EXPORT(0x0270f0d4, &helper_ai_0270f0d4);
BOTW_EXPORT(0x028023ac, &helper_ai_028023ac);
BOTW_EXPORT(0x02883894, &helper_ai_02883894);
BOTW_EXPORT(0x028c24ec, &helper_ai_028c24ec);
BOTW_EXPORT(0x028ddbe4, &helper_ai_028ddbe4);
BOTW_EXPORT(0x029495e4, &helper_ai_029495e4);
BOTW_EXPORT(0x02d33ce4, &helper_ai_02d33ce4);
BOTW_EXPORT(0x024c2f44, &helper_ai_024c2f44);
BOTW_EXPORT(0x024f3a30, &helper_ai_024f3a30);
BOTW_EXPORT(0x0250d500, &helper_ai_0250d500);
BOTW_EXPORT(0x02526a04, &helper_ai_02526a04);
BOTW_EXPORT(0x02526b5c, &helper_ai_02526b5c);
BOTW_EXPORT(0x0253e2b8, &helper_ai_0253e2b8);
BOTW_EXPORT(0x0254790c, &helper_ai_0254790c);
BOTW_EXPORT(0x02577614, &helper_ai_02577614);
BOTW_EXPORT(0x0257f2d8, &helper_ai_0257f2d8);

} // namespace uking::ai
