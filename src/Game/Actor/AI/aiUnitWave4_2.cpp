// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

u32 helper_ai_0296be54(void* self) {
    botw::GuestLocal<LocalStorage<0x6b0u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x296c258u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0u;
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(self, 0x40u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_4);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(self, 0x38u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    const f32 ftmp_12 =
        static_cast<f32>(static_cast<f64>(ftmp_6) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_10);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_12);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_8) - static_cast<f64>(ftmp_14)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_9) - static_cast<f64>(ftmp_15)));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_17;
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_16;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_18;
    const f32 fres_19 =
        botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    if (!(static_cast<f64>(fres_19) < static_cast<f64>(0.0500000007f))) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101703f8u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                              (reinterpret_cast<u8*>(self) + 0x38u), local_buf.ptr(), 0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        auto* tmp_21 = rawPtr(fieldAt<gptr<void>>(self, 0x4cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101703f0u;
        botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                              local_buf.ptr(), 0xffffffffu,
                              static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_21, 0x0u))));
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10170404u>("\346\260\264\344\275\215\346\210\273\343\201\227"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
        botw::abi::call<void>(0x0296d30cu, self);
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                              0x34u, 0x296c2f4u, 0u);
        return 1u;
    } else {
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                              0x34u, 0x296c2f4u, 0u);
        return 0u;
    }
}

void helper_ai_0252ea14(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    virtualCall<void>(self, 0xcu, 40u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x252f4f0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d7308u>("IgniteHandle");
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xau,
                          0xffffffffu);
    auto* ptr_res_1 = virtualCall<void*>(self, 0xcu, 34u);
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_4;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d72fcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    auto* ptr_res_5 = botw::abi::call<void*>(0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x4cu));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d71c8u;
    }
    void* ptr_val_10 = nullptr;
    if (ptr_res_5 == nullptr) {
        ptr_val_10 = nullptr;
    } else {
        const u32 res_8 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
        void* ptr_val_9 = ptr_res_5;
        if (!(res_8 != 0u)) {
            ptr_val_9 = nullptr;
        }
        ptr_val_10 = ptr_val_9;
    }
    botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(self) + 0x54u), ptr_val_10);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100d7318u>("\346\210\246\351\227\230\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x252f58cu, 0u);
    return;
}

u32 helper_ai_025eee24(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x50u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    if (static_cast<s32>(tmp_1) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)));
        auto* ptr_res_3 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u)));
        if (!(ptr_res_3 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f1bb8u;
            }
            const u32 res_5 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u);
            void* ptr_val_6 = ptr_res_3;
            if (!(res_5 != 0u)) {
                ptr_val_6 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_6);
        }
        if (res_2 == 0u) {
        } else {
            botw::abi::call<void>(0x030bb69cu, res_2);
        }
    }
    botw::abi::call<void>(0x03c6fe5cu,
                          (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    fieldAt<u8>(local_buf.ptr(), 0x48u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x4au) = static_cast<u8>(0u);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const f64 ftmp_12 =
        ((static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                  (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x274u),
                  0x4u))) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                  (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x274u),
                  0x0u)))) >= 0.0)
             ? static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                   (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x274u),
                   0x4u)))
             : static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                   (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x274u),
                   0x0u))));
    const f32 ftmp_14 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100f1c60u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_12) * static_cast<f64>(ftmp_14)));
    const u32 res_16 = botw::abi::call<u32>(0x030e7324u, local_buf.ptr(),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), tmp_9,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0u);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return res_16;
}

void helper_ai_0283087c(u32 self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0378de50u, param_c, 0u, 0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10140c6cu;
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
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10140ce4u;
    }
    if (ptr_val_5 == nullptr) {
        fieldAt<u8>(param_b, 0x6du) = static_cast<u8>(0u);
        return;
    } else {
        const u32 res_7 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
        if (res_7 == 0u) {
            fieldAt<u8>(param_b, 0x6du) = static_cast<u8>(0u);
            return;
        } else {
            if (ptr_val_5 == nullptr) {
                fieldAt<u8>(param_b, 0x6du) = static_cast<u8>(0u);
                return;
            } else {
                const u32 res_8 = virtualCall<u32>(ptr_val_5, 0xe8u, 135u);
                if (res_8 != 0u) {
                    auto* ptr_res_9 = virtualCall<void*>(ptr_val_5, 0xe8u, 135u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
                    const u32 tmp_13 =
                        ((~((static_cast<u32>(fieldAt<u8>(ptr_res_9, 0x30u)) & 0x2u) +
                            0xffffffffu)) +
                         (static_cast<u32>(fieldAt<u8>(ptr_res_9, 0x30u)) & 0x2u) +
                         ((static_cast<u64>(
                               (static_cast<u32>(fieldAt<u8>(ptr_res_9, 0x30u)) & 0x2u)) +
                           0xffffffffull) >>
                          32));
                    fieldAt<u8>(param_b, 0x6du) = static_cast<u8>(tmp_13);
                    auto* ptr_res_14 = virtualCall<void*>(ptr_val_5, 0xe8u, 135u);
                    const u32 tmp_15 = (static_cast<u32>(fieldAt<be<u32>>(param_b, 0xcu)) +
                                        static_cast<u32>(fieldAt<be<u32>>(ptr_res_14, 0x18u)));
                    fieldAt<be<u32>>(param_b, 0xcu) = tmp_15;
                    return;
                } else {
                    fieldAt<u8>(param_b, 0x6du) = static_cast<u8>(0u);
                    return;
                }
            }
        }
    }
}

void helper_ai_02858e80(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000085u;
            const u32 res_3 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
            botw::abi::call<void>(0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_3,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 1u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
            auto* ptr_res_5 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
            if (!(ptr_res_5 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                }
                const u32 res_7 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
                void* ptr_val_8 = ptr_res_5;
                if (!(res_7 != 0u)) {
                    ptr_val_8 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
            }
            if (res_4 == 0u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000085u;
                const u32 res_9 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_9,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 1u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_4);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000085u;
                const u32 res_10 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_10,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 1u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101477a8u>("\346\272\234\343\202\201"), nullptr);
    return;
}

void helper_ai_02883f5c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(param_b, 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(param_b, 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(param_b, 0x8u) = tmp_4;
    void* ptr_val_8 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488d50u>() = 1u;
        botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014d334u;
        ptr_val_8 = tmp_6;
    }
    if (!(ptr_val_8 == nullptr)) {
        const u32 res_9 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (!(res_9 == 0u)) {
            if (!(ptr_val_8 == nullptr)) {
                if (!(!(static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))) +
                            static_cast<f64>(5.0f))) >
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_8, 0xfa0u)))))) {
                    auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    const f32 ftmp_17 = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_17);
                    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(tmp_10, 0x214u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_20);
                    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(tmp_10, 0x224u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_19;
                    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_22);
                    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_24;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_27;
                    f32 fval_28 = 0.0f;
                    if (!(!(static_cast<f64>(static_cast<f32>(
                                ((static_cast<f64>(
                                      static_cast<f32>(static_cast<f64>(ftmp_25) -
                                                       static_cast<f64>(static_cast<f32>(
                                                           fieldAt<be<f32>>(ptr_val_8, 0xf9cu))))) *
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(ftmp_25) -
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(ptr_val_8, 0xf9cu)))))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_val_8, 0xfa4u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_val_8, 0xfa4u)))))))))) >
                            static_cast<f64>(0.0f)))) {
                        fval_28 = static_cast<f32>(
                            static_cast<f64>(static_cast<f32>((-(
                                (static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         (1.0 /
                                          std::sqrt(static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(ftmp_25) -
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(ptr_val_8, 0xf9cu))))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(ftmp_25) -
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(ptr_val_8, 0xf9cu)))))) +
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(
                                                           static_cast<f32>(fieldAt<be<f32>>(
                                                               local_buf.ptr(), 0x14u))) -
                                                       static_cast<f64>(static_cast<f32>(
                                                           fieldAt<be<f32>>(ptr_val_8, 0xfa4u))))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(
                                                           static_cast<f32>(fieldAt<be<f32>>(
                                                               local_buf.ptr(), 0x14u))) -
                                                       static_cast<f64>(
                                                           static_cast<f32>(fieldAt<be<f32>>(
                                                               ptr_val_8, 0xfa4u))))))))))))) *
                                     static_cast<f64>(
                                         (1.0 /
                                          std::sqrt(static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(ftmp_25) -
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(ptr_val_8, 0xf9cu))))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(ftmp_25) -
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(ptr_val_8, 0xf9cu)))))) +
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(
                                                           static_cast<f32>(fieldAt<be<f32>>(
                                                               local_buf.ptr(), 0x14u))) -
                                                       static_cast<f64>(static_cast<f32>(
                                                           fieldAt<be<f32>>(ptr_val_8, 0xfa4u))))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(
                                                           static_cast<f32>(fieldAt<be<f32>>(
                                                               local_buf.ptr(), 0x14u))) -
                                                       static_cast<f64>(
                                                           static_cast<f32>(fieldAt<be<f32>>(
                                                               ptr_val_8, 0xfa4u))))))))))))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_25) -
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(ptr_val_8, 0xf9cu))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_25) -
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(ptr_val_8, 0xf9cu)))))) +
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_val_8, 0xfa4u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_val_8, 0xfa4u))))))))))) -
                                static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(ftmp_25) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_val_8, 0xf9cu))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(ftmp_25) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_val_8, 0xf9cu)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_val_8, 0xfa4u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_val_8, 0xfa4u))))))))))))) *
                                static_cast<f64>(0.5f))));
                    }
                    if (!(!(static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(fval_28) *
                                static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_25) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_val_8, 0xf9cu))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_25) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_val_8, 0xf9cu)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_val_8, 0xfa4u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(ptr_val_8, 0xfa4u)))))))))))) >
                            static_cast<f64>(1.0f)))) {
                        const u32 tmp_29 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0xf9cu));
                        fieldAt<be<u32>>(param_b, 0x0u) = tmp_29;
                        const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0xfa0u));
                        fieldAt<be<u32>>(param_b, 0x4u) = tmp_32;
                        const u32 tmp_33 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0xfa4u));
                        fieldAt<be<u32>>(param_b, 0x8u) = tmp_33;
                    }
                }
            }
        }
    }
    return;
}

f32 helper_ai_024dd0f8(u32 self, void* param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x54u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
    const u32 res_1 = botw::abi::call<u32>(0x02b639bcu);
    if (res_1 != 0u) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(3.0f);
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
        const f32 ftmp_8 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) +
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
        const f32 ftmp_9 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) +
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(fparam_1);
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_6);
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_8);
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_9);
        const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_14;
        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_13;
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_12;
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_15) - static_cast<f64>(ftmp_10)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_11)));
        const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_17);
        const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
        const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_19;
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_21;
        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_20;
        const u32 res_22 =
            botw::abi::call<u32>(0x02b67984u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0u,
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u), 0u, 0u);
        f32 fval_23 = 0.0f;
        if (res_22 == 0u) {
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(-10000.0f);
            botw::abi::call<void>(0x02b636b4u);
            fval_23 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                static_cast<f64>(
                    ((static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) -
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(param_b, 0x4u)))) >= 0.0)
                         ? static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)))
                         : static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))))));
        } else {
            fval_23 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))));
        }
        return fval_23;
    } else {
        return 0.0f;
    }
}

void helper_ai_02610f78(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x6cu))) >
          static_cast<f64>(1.1920929e-07f))) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100f6b5cu;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_6 = 1u;
        if (!(res_3 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x100f6b70u>("\343\202\270\343\203\243\343\203\263\343\203\227");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_5 = 1u;
            if (!(res_4 != 0u)) {
                val_5 = 0u;
            }
            val_6 = val_5;
        }
        if (!(val_6 != 0u)) {
            const u32 res_7 = botw::abi::call<u32>(0x025354b8u, self);
            if (!(res_7 == 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f6b40u;
                const u32 res_8 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (!((res_8 ^ 0x1u) == 0u)) {
                    auto* tmp_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    const f32 ftmp_10 = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                    fieldAt<be<f32>>(self, 0xfcu) = static_cast<f32>(ftmp_10);
                    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x214u));
                    fieldAt<be<f32>>(self, 0x100u) = static_cast<f32>(ftmp_12);
                    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x224u));
                    fieldAt<be<f32>>(self, 0x104u) = static_cast<f32>(ftmp_14);
                }
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x2612c50u);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f6b50u;
                botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      (reinterpret_cast<u8*>(self) + 0x60u), local_buf.ptr(),
                                      0xffffffffu);
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x100f6b48u>("\351\200\203\350\265\260"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x2612cecu, 0u);
            }
        }
    }
    return;
}

void helper_ai_02694928(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 4u,
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xf0u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_1 ^ 0x80000000u);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0xe0u));
    const f32 ftmp_5 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x124u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(self, 0x128u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(self, 0x12cu) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x13cu) = static_cast<f32>(5.0f);
    fieldAt<be<f32>>(self, 0x140u) = static_cast<f32>(5.0f);
    fieldAt<be<f32>>(self, 0x144u) = static_cast<f32>(-1.0f);
    auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0xecu));
    const f32 ftmp_9 = std::fabs(
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) /
                         static_cast<f64>(60.0f)));
    fieldAt<be<f32>>(self, 0x174u) = static_cast<f32>(ftmp_9);
    fieldAt<be<f32>>(self, 0x170u) = static_cast<f32>(0.0f);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x204u));
    fieldAt<be<f32>>(self, 0x158u) = static_cast<f32>(ftmp_13);
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x214u));
    fieldAt<be<f32>>(self, 0x15cu) = static_cast<f32>(ftmp_15);
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x224u));
    fieldAt<be<f32>>(self, 0x160u) = static_cast<f32>(ftmp_17);
    const u32 tmp_20 = (static_cast<u32>(fieldAt<be<u32>>(tmp_8, 0x0u)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_20;
    const f32 ftmp_21 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x118u) = static_cast<f32>(ftmp_21);
    fieldAt<be<f32>>(self, 0x11cu) = static_cast<f32>(ftmp_21);
    fieldAt<be<f32>>(self, 0x120u) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2699820u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1010b54cu;
    const u32 res_28 = botw::abi::call<u32>(0x0294e940u, tmp_27);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_28,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010b558u>("\345\233\236\350\273\242\345\276\214\351\200\200"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x26998bcu, 0u);
    return;
}

u32 helper_ai_0273d70c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_1 == nullptr) {
        return 0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x03396390u, ptr_res_1);
        if (res_2 == 0u) {
            return 0u;
        } else {
            const u32 res_3 = botw::abi::call<u32>(
                0x0294d734u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 2u);
            if (res_3 == 0u) {
                return 0u;
            } else {
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u))) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                    const u32 res_4 = botw::abi::call<u32>(0x02d3da10u, local_buf.ptr());
                    if (res_4 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        return 0u;
                    } else {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        return 1u;
                    }
                } else {
                    const u32 res_6 = botw::abi::call<u32>(
                        0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
                    auto* ptr_res_7 = botw::abi::call<void*>(
                        0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                        static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u)));
                    if (!(ptr_res_7 == nullptr)) {
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101215c0u;
                        }
                        const u32 res_8 = virtualCall<u32>(ptr_res_7, 0xe8u, 0u);
                        void* ptr_val_9 = ptr_res_7;
                        if (!(res_8 != 0u)) {
                            ptr_val_9 = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_9);
                    }
                    if (res_6 == 0u) {
                        const u32 res_10 = botw::abi::call<u32>(0x02d3da10u, local_buf.ptr());
                        if (res_10 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            return 0u;
                        } else {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            return 1u;
                        }
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_6);
                        const u32 res_12 = botw::abi::call<u32>(0x02d3da10u, local_buf.ptr());
                        if (res_12 == 0u) {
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
}

u32 helper_ai_02790b68(void* self) {
    botw::GuestLocal<LocalStorage<0xe4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0xfu;
    botw::abi::call<void>(0x034cc1f8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu), 0u,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 8u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0xau;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 2u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>());
    const f32 ftmp_4 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>());
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_14 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_6;
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>((-(ftmp_2)));
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>((-(ftmp_9)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>((-(ftmp_14)));
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_16;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_17;
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_13;
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_19;
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_18;
    botw::abi::call<void>(0x034c9e7cu);
    const u32 res_20 =
        botw::abi::call<u32>(0x034cc2ccu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu));
    if (res_20 == 0u) {
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu), 2u);
        return 1u;
    } else {
        botw::abi::call<void>(0x034c9f68u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
        if (!(static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))))) >
              static_cast<f64>(2.0f))) {
            botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu),
                                  2u);
            return 0u;
        } else {
            botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu),
                                  2u);
            return 1u;
        }
    }
}

u32 helper_ai_027cd9e0(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x53cu)) ==
        0u) {
        return 0u;
    } else {
        const u32 res_1 = botw::abi::call<u32>(
            0x033a5e98u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x53cu)));
        if (res_1 == 0u) {
            return 0u;
        } else {
            auto* ptr_res_2 = botw::abi::call<void*>(
                0x0370eda4u, static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)));
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
            const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_6;
            const u32 res_7 = botw::abi::call<u32>(0x03798bfcu);
            f32 fval_26 = 0.0f;
            f32 fval_27 = 0.0f;
            if (res_7 != 0u) {
                const f32 ftmp_9 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x530u))));
                const f32 ftmp_15 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x530u))));
                const f32 ftmp_16 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x530u))));
                const f32 ftmp_17 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x530u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x530u))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_15);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
                const f32 ftmp_21 = static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(ftmp_17)));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
                f32 fval_24 = 0.0f;
                if (!(!(static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                             static_cast<f64>(ftmp_17)))) > static_cast<f64>(0.0f)))) {
                    fval_24 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                                 static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))))) *
                             static_cast<f64>(ftmp_21)) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                            static_cast<f64>(0.5f))));
                }
                fval_26 = ftmp_21;
                fval_27 = fval_24;
            } else {
                f32 fval_25 = 0.0f;
                if (static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 local_buf.ptr(), 0x8u)))))))) > static_cast<f64>(0.0f)) {
                    fval_25 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                   local_buf.ptr(), 0x8u))))))))))) *
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                   local_buf.ptr(), 0x8u))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x8u))))))))))) *
                            static_cast<f64>(0.5f))));
                } else {
                    fval_25 = 0.0f;
                }
                fval_26 = static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))));
                fval_27 = fval_25;
            }
            f32 fval_28 = static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(fval_26));
            if (!(!(static_cast<f64>(
                        static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(fval_26))) <
                    static_cast<f64>(1.1920929e-07f)))) {
                fval_28 = 0.0500000007f;
            }
            auto* tmp_29 = rawPtr(fieldAt<gptr<void>>(self, 0x54u));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(tmp_29, 0x53cu)), 0x44u, 3u, 0u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_28) *
                                                                static_cast<f64>(15.0f))));
            if (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu)) >> 4u) & 0x1u) != 0u) {
                return 1u;
            } else {
                if (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu)) >> 5u) & 0x1u) ==
                    0u) {
                    return 0u;
                } else {
                    return 1u;
                }
            }
        }
    }
}

void helper_ai_0290aa30(void* self) {
    botw::GuestLocal<LocalStorage<0x6a4u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_4);
    f32 fval_26 = 0.0f;
    f32 fval_27 = 0.0f;
    if (static_cast<f64>(static_cast<f32>(((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                           static_cast<f64>(ftmp_6)))) > static_cast<f64>(0.0f)) {
        const f32 ftmp_8 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))) *
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                             static_cast<f64>(ftmp_6))))) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                        static_cast<f64>(ftmp_6))))))) *
                        static_cast<f64>(0.100000001f))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_8);
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_12);
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
        fval_26 = static_cast<f32>(
            static_cast<f64>(ftmp_10) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))) *
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                             static_cast<f64>(ftmp_6))))) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                        static_cast<f64>(ftmp_6))))))) *
                        static_cast<f64>(0.100000001f))) *
                    static_cast<f64>(0.5f))))));
        fval_27 = ftmp_16;
    } else {
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_20);
        const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
        fval_26 = ftmp_22;
        fval_27 = ftmp_24;
    }
    auto* tmp_28 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    const f32 ftmp_31 = static_cast<f32>(
        static_cast<f64>(fval_27) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
    const f32 ftmp_35 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) +
        static_cast<f64>(fval_26));
    const f32 ftmp_36 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) +
        static_cast<f64>(1.0f));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_35);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_36);
    const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_31);
    const f32 ftmp_39 =
        static_cast<f32>(static_cast<f64>(ftmp_37) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_28, 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_39);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x290b694u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x1016167cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10161688u>("\346\200\245\344\270\212\346\230\207"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x290b730u, 0u);
    return;
}

void helper_ai_0290bb58(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    botw::abi::call<void>(0x03192054u, local_buf.ptr());
    const f32 ftmp_5 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                         local_buf.ptr(), 0x8u)))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_7 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))))) *
                        static_cast<f64>(ftmp_5)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))) *
                                     static_cast<f64>(0.5f))))));
        const f32 ftmp_8 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))))) *
                        static_cast<f64>(ftmp_5)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))) *
                                     static_cast<f64>(0.5f))))));
        const f32 ftmp_11 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))))) *
                        static_cast<f64>(ftmp_5)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_5)))) *
                                     static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_7);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
    }
    botw::abi::call<void>(0x03191eb0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_14;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    auto* tmp_17 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_15;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_16;
    auto* tmp_20 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(static_cast<f64>(ftmp_18) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_17, 0x0u))))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    const f32 ftmp_22 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(static_cast<f64>(ftmp_19) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_17, 0x0u))))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))));
    const f32 ftmp_23 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_17, 0x0u))));
    const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_21);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_22);
    const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_23);
    const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x0u));
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_31);
    fieldAt<be<f32>>(self, 0x44u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_23) + static_cast<f64>(ftmp_29)));
    fieldAt<be<f32>>(self, 0x40u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_33) + static_cast<f64>(ftmp_35)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x290c44cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x101618acu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(self) + 0x3cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101618a4u>("\344\270\212\346\230\207"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x290c4e8u, 0u);
    return;
}

u32 helper_ai_0295c5c4(void* self) {
    botw::GuestLocal<LocalStorage<0x7cu>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        fieldAt<u8>(local_buf.ptr(), 0x54u) = static_cast<u8>(0u);
        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(-1.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(0.0f);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x1016ddc0u>("");
        fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(0.0f);
        void* ptr_val_3 = tmp_1;
        f32 fval_4 = 0.0f;
        f32 fval_5 = 0.0f;
        f32 fval_6 = 0.0f;
        f32 fval_7 = 0.0f;
        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x1c4u)) == 0u)) {
            virtualCall<void>(
                rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(tmp_2) + 0x1c4u), 0x0u)), 0x38u,
                3u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fval_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
            fval_5 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
            fval_6 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
            fval_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
        }
        auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        const u32 tmp_9 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = tmp_9;
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(tmp_8, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = tmp_10;
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(tmp_8, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x74u) = tmp_11;
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_12);
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_18);
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_20);
        const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_23);
        const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x64u) = tmp_22;
        fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_25;
        fieldAt<be<u32>>(local_buf.ptr(), 0x68u) = tmp_26;
        const u32 res_27 = botw::abi::call<u32>(
            0x02b66938u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), local_buf.ptr(),
            static_cast<f32>(fval_4), static_cast<f32>(fval_5), static_cast<f32>(fval_6),
            static_cast<f32>(fval_7), static_cast<f32>(1.0f), static_cast<f32>(1.20000005f));
        return res_27;
    } else {
        return 0u;
    }
}

u32 helper_ai_027aa750(void* self) {
    botw::GuestLocal<LocalStorage<0x7cu>> local_buf;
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
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_7;
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_4;
    const u32 tmp_11 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df4u>());
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_12);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_15);
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_18);
    const u32 tmp_20 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df8u>());
    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_20;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_21;
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_17;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_14;
    const u32 tmp_22 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dfcu>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_11;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_22;
    botw::abi::call<void>(0x020225b4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u),
                          (reinterpret_cast<u8*>(self) + 0x188u));
    botw::abi::call<void>(0x03c6fe08u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    const f32 fres_23 =
        botw::abi::call<f32>(0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                             (reinterpret_cast<u8*>(self) + 0x17cu));
    if (!(static_cast<f64>(fres_23) < static_cast<f64>(1.0f))) {
        return 0u;
    } else {
        botw::abi::call<void>(0x03c6fc8cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
        botw::abi::call<void>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
        const f32 fres_26 = botw::abi::call<f32>(0x04210e90u);
        if (!(static_cast<f64>(fres_26) < static_cast<f64>(0.0872664601f))) {
            return 0u;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu)) == 0u) {
                return 0u;
            } else {
                return 1u;
            }
        }
    }
}

u32 helper_ai_02d3c0e0(void* self, u32 param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    void* ptr_val_10 = nullptr;
    if (ptr_val_7 == nullptr) {
        ptr_val_10 = nullptr;
    } else {
        const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        void* ptr_val_9 = ptr_val_7;
        if (!(res_8 != 0u)) {
            ptr_val_9 = nullptr;
        }
        ptr_val_10 = ptr_val_9;
    }
    if (ptr_val_10 == nullptr) {
        return 0u;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101e2e20u>("setRestartBuf");
        botw::abi::call<void>(0x030e3a98u);
        botw::abi::call<void>(0x02d35ad4u, ptr_val_10, param_b, static_cast<f32>(fparam_1));
        return 1u;
    }
}

void helper_ai_0268e74c(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x24u));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000004u;
            botw::abi::call<void>(0x030e0414u, local_buf.ptr());
            botw::abi::call<void>(0x030e9a28u, self);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
            auto* ptr_res_5 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
            if (!(ptr_res_5 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1010a688u;
                }
                const u32 res_7 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
                void* ptr_val_8 = ptr_res_5;
                if (!(res_7 != 0u)) {
                    ptr_val_8 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
            }
            if (res_4 == 0u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000004u;
                botw::abi::call<void>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x030e9a28u, self);
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_4);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000004u;
                botw::abi::call<void>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x030e9a28u, self);
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    return;
}

void helper_ai_027a9ce8(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x40u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x02b62a40u);
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(param_b, 0x0u));
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_8);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x224u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_10);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_14;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_15;
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_16;
    const f32 ftmp_23 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))));
    const f32 ftmp_24 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_23);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_24);
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17)));
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                       static_cast<f64>(ftmp_17)))))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))) *
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                                static_cast<f64>(ftmp_17))) *
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                                static_cast<f64>(ftmp_17))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_31 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))) *
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                                static_cast<f64>(ftmp_17))) *
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                                static_cast<f64>(ftmp_17))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_32 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))) *
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                                static_cast<f64>(ftmp_17))) *
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                                static_cast<f64>(ftmp_17))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_17))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_17))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_27);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_31);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_32);
    }
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(1.0f);
    botw::abi::call<void>(0x037cd9b8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), local_buf.ptr(),
                          0x10549de8u);
    const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
    const u32 tmp_38 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_36)));
    const u32 tmp_39 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
    const u32 tmp_40 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(self, 0x0u) = tmp_38;
    fieldAt<be<u32>>(self, 0x4u) = tmp_39;
    fieldAt<be<u32>>(self, 0x8u) = tmp_40;
    return;
}

void helper_ai_0290abb0(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_4);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                  static_cast<f64>(ftmp_6)))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_10 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))) *
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                             static_cast<f64>(ftmp_6))))) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                    static_cast<f64>(ftmp_6))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_12 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))) *
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                             static_cast<f64>(ftmp_6))))) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                    static_cast<f64>(ftmp_6))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_13 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))) *
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                            static_cast<f64>(ftmp_6))))))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                             static_cast<f64>(ftmp_6))))) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                    static_cast<f64>(ftmp_6))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_12);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_13);
    }
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    auto* tmp_16 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_15;
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_17;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_18;
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
        static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))))));
    const f32 ftmp_27 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
        static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))))));
    const f32 ftmp_28 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
        static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_21);
    const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_29);
    const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_31);
    const f32 ftmp_35 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    const f32 ftmp_39 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
        static_cast<f64>(ftmp_27));
    const f32 ftmp_40 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) -
        static_cast<f64>(ftmp_28));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_35);
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_39);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_40);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x290b694u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10161694u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101616a0u>("\344\270\212\346\230\207\345\244\261\346\225\227"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x290b730u, 0u);
    return;
}

void helper_ai_025954a0(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu))) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x98u));
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu)) -
                           static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)));
        const u32 res_3 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_3) * static_cast<u64>(tmp_2)) >> 32) + tmp_1) ^
             0x80000000u);
        const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) & 0xfffffffbu);
        const f32 ftmp_7 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<u32>>(self, 0x7cu) = tmp_4;
        fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_7);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2595fb0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    } else {
        const u32 tmp_11 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)) ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_11;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const u32 tmp_12 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) & 0xfffffffbu);
        const f32 ftmp_13 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<u32>>(self, 0x7cu) = tmp_12;
        fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_13);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2595fb0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    }
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x100e806cu>("TargetPos");
    const u32 res_18 = botw::abi::call<u32>(0x0294e940u, tmp_17);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_18,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e8064u>("\346\210\246\351\227\230"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x259604cu, 0u);
    return;
}

void helper_ai_025d940c(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    virtualCall<void>(self, 0xcu, 35u);
    botw::abi::call<void>(0x025d8af0u, self);
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x84u)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, 0x88u))) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x84u));
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)) -
                           static_cast<u32>(fieldAt<be<u32>>(self, 0x84u)));
        const u32 res_3 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_3) * static_cast<u64>(tmp_2)) >> 32) + tmp_1) ^
             0x80000000u);
        const f32 ftmp_6 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x80u) = static_cast<f32>(ftmp_6);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x25db4dcu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    } else {
        const u32 tmp_9 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x84u)) ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_9;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_12 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x80u) = static_cast<f32>(ftmp_12);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x25db4dcu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    }
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100efdf0u;
    const u32 res_15 = botw::abi::call<u32>(0x0294e940u, tmp_14);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_15,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100efdfcu>("\346\210\246\351\227\230\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x25db578u, 0u);
    return;
}

f32 helper_ai_02848e34(u32 self, u32 param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (param_b == 0u) {
        return 0.0f;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0314dae8u, param_b);
        if (static_cast<s32>(res_1) > 0) {
            const u32 res_2 = botw::abi::call<u32>(0x0314dbe4u, param_b);
            f64 fval_11 = 0.0;
            if (res_2 == 0u) {
                const u32 res_3 = botw::abi::call<u32>(0x0314dae8u, param_b);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_3 ^ 0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                f64 fval_5 = 0.0;
                if (!(static_cast<f64>(fparam_1) < static_cast<f64>(0.0f))) {
                    f64 fval_4 = fparam_1;
                    if (!(!(static_cast<f64>(fparam_1) >
                            static_cast<f64>(
                                ((static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          (static_cast<f64>(static_cast<f64>(
                                               fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                           static_cast<f64>(4503601774854144.0)))) -
                                      static_cast<f64>(1.0f)) >= 0.0)
                                     ? static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(static_cast<f64>(
                                                    fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                static_cast<f64>(4503601774854144.0)))) -
                                           static_cast<f64>(1.0f)))
                                     : static_cast<f64>(0.0f)))))) {
                        fval_4 =
                            ((static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                   (static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                    static_cast<f64>(4503601774854144.0)))) -
                                               static_cast<f64>(1.0f)) >= 0.0)
                                 ? static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           (static_cast<f64>(static_cast<f64>(
                                                fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                            static_cast<f64>(4503601774854144.0)))) -
                                       static_cast<f64>(1.0f)))
                                 : static_cast<f64>(0.0f));
                    }
                    fval_5 = fval_4;
                } else {
                    fval_5 = 0.0f;
                }
                fval_11 = fval_5;
            } else {
                const u32 res_6 = botw::abi::call<u32>(0x0314dae8u, param_b);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_6 ^ 0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                f32 fval_10 = 0.0f;
                if (!(static_cast<f64>(fparam_1) < static_cast<f64>(0.0f))) {
                    f32 fval_8 = fparam_1;
                    if (!(!(static_cast<f64>(fparam_1) >
                            static_cast<f64>(
                                ((static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          (static_cast<f64>(static_cast<f64>(
                                               fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                           static_cast<f64>(4503601774854144.0)))) -
                                      static_cast<f64>(1.1920929e-07f)) >= 0.0)
                                     ? static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(static_cast<f64>(
                                                    fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                static_cast<f64>(4503601774854144.0)))) -
                                           static_cast<f64>(1.1920929e-07f)))
                                     : static_cast<f64>(0.0f)))))) {
                        f32 loop_fval_7 = fparam_1;
                        while (true) {
                            if (static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(loop_fval_7) -
                                    static_cast<f64>(
                                        ((static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  (static_cast<f64>(static_cast<f64>(
                                                       fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                   static_cast<f64>(4503601774854144.0)))) -
                                              static_cast<f64>(1.1920929e-07f)) >= 0.0)
                                             ? static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       (static_cast<f64>(
                                                            static_cast<f64>(fieldAt<be<f64>>(
                                                                local_buf.ptr(), 0x0u))) -
                                                        static_cast<f64>(4503601774854144.0)))) -
                                                   static_cast<f64>(1.1920929e-07f)))
                                             : static_cast<f64>(0.0f))))) >
                                static_cast<f64>(
                                    ((static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              (static_cast<f64>(static_cast<f64>(
                                                   fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                               static_cast<f64>(4503601774854144.0)))) -
                                          static_cast<f64>(1.1920929e-07f)) >= 0.0)
                                         ? static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   (static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                    static_cast<f64>(4503601774854144.0)))) -
                                               static_cast<f64>(1.1920929e-07f)))
                                         : static_cast<f64>(0.0f)))) {
                                loop_fval_7 = static_cast<f32>(
                                    static_cast<f64>(loop_fval_7) -
                                    static_cast<f64>(
                                        ((static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  (static_cast<f64>(static_cast<f64>(
                                                       fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                   static_cast<f64>(4503601774854144.0)))) -
                                              static_cast<f64>(1.1920929e-07f)) >= 0.0)
                                             ? static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       (static_cast<f64>(
                                                            static_cast<f64>(fieldAt<be<f64>>(
                                                                local_buf.ptr(), 0x0u))) -
                                                        static_cast<f64>(4503601774854144.0)))) -
                                                   static_cast<f64>(1.1920929e-07f)))
                                             : static_cast<f64>(0.0f))));
                                continue;
                            } else {
                                loop_fval_7 = static_cast<f32>(
                                    static_cast<f64>(loop_fval_7) -
                                    static_cast<f64>(
                                        ((static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  (static_cast<f64>(static_cast<f64>(
                                                       fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                   static_cast<f64>(4503601774854144.0)))) -
                                              static_cast<f64>(1.1920929e-07f)) >= 0.0)
                                             ? static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       (static_cast<f64>(
                                                            static_cast<f64>(fieldAt<be<f64>>(
                                                                local_buf.ptr(), 0x0u))) -
                                                        static_cast<f64>(4503601774854144.0)))) -
                                                   static_cast<f64>(1.1920929e-07f)))
                                             : static_cast<f64>(0.0f))));
                                break;
                            }
                        }
                        fval_8 = loop_fval_7;
                    }
                    fval_10 = fval_8;
                } else {
                    f32 loop_fval_9 = fparam_1;
                    while (true) {
                        if (static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(loop_fval_9) +
                                static_cast<f64>(
                                    ((static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              (static_cast<f64>(static_cast<f64>(
                                                   fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                               static_cast<f64>(4503601774854144.0)))) -
                                          static_cast<f64>(1.1920929e-07f)) >= 0.0)
                                         ? static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   (static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                    static_cast<f64>(4503601774854144.0)))) -
                                               static_cast<f64>(1.1920929e-07f)))
                                         : static_cast<f64>(0.0f))))) < static_cast<f64>(0.0f)) {
                            loop_fval_9 = static_cast<f32>(
                                static_cast<f64>(loop_fval_9) +
                                static_cast<f64>(
                                    ((static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              (static_cast<f64>(static_cast<f64>(
                                                   fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                               static_cast<f64>(4503601774854144.0)))) -
                                          static_cast<f64>(1.1920929e-07f)) >= 0.0)
                                         ? static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   (static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                    static_cast<f64>(4503601774854144.0)))) -
                                               static_cast<f64>(1.1920929e-07f)))
                                         : static_cast<f64>(0.0f))));
                            continue;
                        } else {
                            loop_fval_9 = static_cast<f32>(
                                static_cast<f64>(loop_fval_9) +
                                static_cast<f64>(
                                    ((static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              (static_cast<f64>(static_cast<f64>(
                                                   fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                               static_cast<f64>(4503601774854144.0)))) -
                                          static_cast<f64>(1.1920929e-07f)) >= 0.0)
                                         ? static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   (static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                    static_cast<f64>(4503601774854144.0)))) -
                                               static_cast<f64>(1.1920929e-07f)))
                                         : static_cast<f64>(0.0f))));
                            break;
                        }
                    }
                    fval_10 = loop_fval_9;
                }
                fval_11 = fval_10;
            }
            return fval_11;
        } else {
            return 0.0f;
        }
    }
}

void helper_ai_028a4dec(void* self) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* ptr_res_2 = botw::abi::call<void*>(0x0378af6cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10153b6cu;
    }
    if (ptr_res_2 == nullptr) {
        if (static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x390u)), 0xacu))) != 2) {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x390u)), 0xacu))) == 5) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                        botw::abi::call<void>(0x03489294u,
                                              static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)), 0u);
                    }
                }
                botw::abi::call<void>(0x028a4ddcu);
                return;
            } else {
                if (0u == 0u) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                            botw::abi::call<void>(
                                0x03489294u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)), 0u);
                        }
                    }
                    botw::abi::call<void>(0x028a4ddcu);
                    return;
                } else {
                    const u32 res_5 = botw::abi::call<u32>(0x02951ac0u, tmp_1);
                    if (res_5 == 0u) {
                        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                                botw::abi::call<void>(
                                    0x03489294u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)),
                                    0u);
                            }
                        }
                        botw::abi::call<void>(0x028a4ddcu);
                        return;
                    } else {
                        const u32 tmp_6 =
                            (static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x364u)) | 0x40000000u);
                        fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_6;
                        botw::abi::call<void>(0x028a4d48u, self);
                        return;
                    }
                }
            }
        } else {
            botw::abi::call<void>(0x028a4dccu);
            return;
        }
    } else {
        const u32 res_7 = virtualCall<u32>(ptr_res_2, 0xe8u, 0u);
        if (res_7 != 0u) {
            if (ptr_res_2 == nullptr) {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(tmp_1, 0x390u)), 0xacu))) != 2) {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(tmp_1, 0x390u)), 0xacu))) == 5) {
                        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                                botw::abi::call<void>(
                                    0x03489294u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)),
                                    0u);
                            }
                        }
                        botw::abi::call<void>(0x028a4ddcu);
                        return;
                    } else {
                        if (ptr_res_2 == nullptr) {
                            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                                    botw::abi::call<void>(
                                        0x03489294u,
                                        static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)), 0u);
                                }
                            }
                            botw::abi::call<void>(0x028a4ddcu);
                            return;
                        } else {
                            const u32 res_8 = botw::abi::call<u32>(0x02951ac0u, tmp_1);
                            if (res_8 == 0u) {
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                                    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                                        botw::abi::call<void>(
                                            0x03489294u,
                                            static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)), 0u);
                                    }
                                }
                                botw::abi::call<void>(0x028a4ddcu);
                                return;
                            } else {
                                const u32 tmp_9 =
                                    (static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x364u)) |
                                     0x40000000u);
                                fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_9;
                                botw::abi::call<void>(0x028a4d48u, self);
                                return;
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x028a4dccu);
                    return;
                }
            } else {
                if (((static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x364u)) >> 30u) & 0x1u) != 0u) {
                    botw::abi::call<void>(0x028a4d48u, self);
                    return;
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(tmp_1, 0x390u)), 0xacu))) != 2) {
                        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(fieldAt<gptr<void>>(tmp_1, 0x390u)), 0xacu))) == 5) {
                            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                                    botw::abi::call<void>(
                                        0x03489294u,
                                        static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)), 0u);
                                }
                            }
                            botw::abi::call<void>(0x028a4ddcu);
                            return;
                        } else {
                            if (ptr_res_2 == nullptr) {
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                                    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                                        botw::abi::call<void>(
                                            0x03489294u,
                                            static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)), 0u);
                                    }
                                }
                                botw::abi::call<void>(0x028a4ddcu);
                                return;
                            } else {
                                const u32 res_10 = botw::abi::call<u32>(0x02951ac0u, tmp_1);
                                if (res_10 == 0u) {
                                    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) !=
                                          0u)) {
                                        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) ==
                                              0u)) {
                                            botw::abi::call<void>(
                                                0x03489294u,
                                                static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)),
                                                0u);
                                        }
                                    }
                                    botw::abi::call<void>(0x028a4ddcu);
                                    return;
                                } else {
                                    const u32 tmp_11 =
                                        (static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x364u)) |
                                         0x40000000u);
                                    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_11;
                                    botw::abi::call<void>(0x028a4d48u, self);
                                    return;
                                }
                            }
                        }
                    } else {
                        botw::abi::call<void>(0x028a4dccu);
                        return;
                    }
                }
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x390u)), 0xacu))) != 2) {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(tmp_1, 0x390u)), 0xacu))) == 5) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                            botw::abi::call<void>(
                                0x03489294u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)), 0u);
                        }
                    }
                    botw::abi::call<void>(0x028a4ddcu);
                    return;
                } else {
                    if (0u == 0u) {
                        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                                botw::abi::call<void>(
                                    0x03489294u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)),
                                    0u);
                            }
                        }
                        botw::abi::call<void>(0x028a4ddcu);
                        return;
                    } else {
                        const u32 res_12 = botw::abi::call<u32>(0x02951ac0u, tmp_1);
                        if (res_12 == 0u) {
                            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
                                    botw::abi::call<void>(
                                        0x03489294u,
                                        static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)), 0u);
                                }
                            }
                            botw::abi::call<void>(0x028a4ddcu);
                            return;
                        } else {
                            const u32 tmp_13 =
                                (static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x364u)) | 0x40000000u);
                            fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_13;
                            botw::abi::call<void>(0x028a4d48u, self);
                            return;
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x028a4dccu);
                return;
            }
        }
    }
}

void helper_ai_028de4d4(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015a5d0u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xea4u)) | 0x80u);
                fieldAt<be<u16>>(ptr_val_4, 0xea4u) = static_cast<u16>(tmp_6);
            }
        }
    }
    const u32 tmp_8 =
        (((static_cast<u32>(fieldAt<be<u16>>(self, 0x90u)) & 0xffdfu) | 0x40u) & 0xfdffu);
    fieldAt<be<u16>>(self, 0x90u) = static_cast<u16>(tmp_8);
    if (!((((((static_cast<u32>(fieldAt<be<u16>>(self, 0x90u)) & 0xffdfu) | 0x40u) & 0xfdffu) >>
            7u) &
           0x1u) == 0u)) {
        fieldAt<be<u32>>(self, 0x94u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x94u)) + 0x1u);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0c98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015a7e4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1015a7f0u>("IgniteBaseProcHandle");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xau, 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1015a7d4u>("\351\201\240\350\267\235\351\233\242\346\224\273\346\222\203"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0d34u, 0u);
    return;
}

void helper_ai_0290c890(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_6);
    auto* ptr_res_8 = botw::abi::call<void*>(0x0294e940u, tmp_1);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_11;
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_9;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_18 =
        static_cast<f32>(static_cast<f64>(ftmp_12) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_8, 0x0u))));
    const f32 ftmp_19 =
        static_cast<f32>(static_cast<f64>(ftmp_13) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_8, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
    const f32 ftmp_22 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))));
    const f32 ftmp_24 =
        static_cast<f32>(static_cast<f64>(ftmp_16) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_8, 0x8u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                  static_cast<f64>(ftmp_22)))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_28 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                         static_cast<f64>(ftmp_22))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                         static_cast<f64>(ftmp_22))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_22))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                    static_cast<f64>(ftmp_22))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                         static_cast<f64>(ftmp_22))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                         static_cast<f64>(ftmp_22))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_22))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                    static_cast<f64>(ftmp_22))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_31 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                         static_cast<f64>(ftmp_22))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                         static_cast<f64>(ftmp_22))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_22))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                    static_cast<f64>(ftmp_22))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_28);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_30);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_31);
    }
    const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_34);
    const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    const f32 ftmp_38 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_36);
    const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    const f32 ftmp_42 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u)))) +
        static_cast<f64>(static_cast<f32>(((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                           static_cast<f64>(ftmp_38))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_40);
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u)))) +
                 static_cast<f64>(
                     static_cast<f32>(((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(ftmp_38))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_44 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))))) *
                        static_cast<f64>(ftmp_42)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_45 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))))) *
                        static_cast<f64>(ftmp_42)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_46 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))))) *
                        static_cast<f64>(ftmp_42)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_42)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_46);
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_44);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_45);
    }
    botw::abi::call<void>(0x03c6fc8cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) <
          static_cast<f64>(0.0f))) {
    }
    return;
}

u32 helper_ai_024dfdf8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    auto* ptr_res_2 = botw::abi::call<void*>(0x0294bf4cu, tmp_1);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        return 0u;
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)));
        auto* ptr_res_4 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)));
        u32 val_10 = 0u;
        if (!(ptr_res_4 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100cba58u;
            }
            const u32 res_7 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
            void* ptr_val_8 = ptr_res_4;
            if (!(res_7 != 0u)) {
                ptr_val_8 = nullptr;
            }
            const u32 res_9 = botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
            val_10 = res_9;
        }
        if (res_3 == 0u) {
            if (val_10 == 0u) {
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 0u;
            } else {
                const u32 res_11 = botw::abi::call<u32>(0x02d3fd68u, local_buf.ptr());
                if (res_11 == 0u) {
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return 0u;
                } else {
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return 1u;
                }
            }
        } else {
            botw::abi::call<void>(0x030bb69cu, res_3);
            if (val_10 == 0u) {
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 0u;
            } else {
                const u32 res_13 = botw::abi::call<u32>(0x02d3fd68u, local_buf.ptr());
                if (res_13 == 0u) {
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

u32 helper_ai_0278ce58(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x48u)) == nullptr) {
        return 0u;
    } else {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x48u));
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            return 0u;
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
            auto* ptr_res_3 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                       static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)));
            u32 val_7 = 0u;
            if (!(ptr_res_3 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012d278u;
                }
                const u32 res_4 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u);
                void* ptr_val_5 = ptr_res_3;
                if (!(res_4 != 0u)) {
                    ptr_val_5 = nullptr;
                }
                const u32 res_6 = botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_5);
                val_7 = res_6;
            }
            if (res_2 == 0u) {
                if (val_7 == 0u) {
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return 0u;
                } else {
                    const u32 res_8 = botw::abi::call<u32>(0x030e7854u, local_buf.ptr());
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return ((res_8 | (res_8 + 0xffffffffu)) >> 31u);
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_2);
                if (val_7 == 0u) {
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return 0u;
                } else {
                    const u32 res_10 = botw::abi::call<u32>(0x030e7854u, local_buf.ptr());
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return ((res_10 | (res_10 + 0xffffffffu)) >> 31u);
                }
            }
        }
    }
}

u32 helper_ai_02961148(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 41u);
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016e800u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_5 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1016e810u>(
                "\345\276\214\343\201\232\343\201\225\343\202\212\345\233\236\351\201\277");
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_4 = 1u;
            if (!(res_3 != 0u)) {
                val_4 = 0u;
            }
            val_5 = val_4;
        }
        if (val_5 == 0u) {
            const u32 res_6 = botw::abi::call<u32>(0x0295fb40u, self);
            return res_6;
        } else {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4cu))) >
                static_cast<f64>(1.1920929e-07f)) {
                const u32 res_7 = botw::abi::call<u32>(0x0295fb40u, self);
                return res_7;
            } else {
                virtualCall<void>(self, 0xcu, 35u);
                return 1u;
            }
        }
    } else {
        const u32 tmp_9 =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)) ^
             0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_9;
        const f32 ftmp_11 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x10u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(ftmp_11);
        fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(ftmp_11);
        fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(-1.0f);
        return 1u;
    }
}

void helper_ai_0272ebd0(void* self) {
    botw::GuestLocal<LocalStorage<0x100u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10263a00u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    botw::abi::call<void>(0x0379864cu, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
    const u32 res_2 = botw::abi::call<u32>(0x0272eaf0u, self);
    const u32 res_3 = botw::abi::call<u32>(0x033a0380u, local_buf.ptr(), res_2,
                                           (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
    if (!(res_3 == 0u)) {
        const u32 res_4 = botw::abi::call<u32>(0x0272eb1cu, self);
        if (!(res_4 == 0u)) {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x50u)) != 0u) {
                const u32 res_5 =
                    botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x50u));
                if (!(res_5 == 0u)) {
                    botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x50u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xfcu) = rodataStr<0x1011f694u>("");
                    botw::abi::call<void>(0x031f9818u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
                    auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    const f32 ftmp_7 = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
                    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x214u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_10);
                    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x224u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_9;
                    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_12);
                    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_14;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_15;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x1011f6c0u;
                    botw::abi::call<void>(
                        0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0xcu, 4u);
                    virtualCall<void>(local_buf.ptr(), 0xcu, 2u);
                    botw::abi::call<void>(
                        0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                        static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                        (reinterpret_cast<u8*>(self) + 0x50u),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), 0u, 1u);
                }
            } else {
                if (static_cast<u32>(fieldAt<u8>(self, 0x54u)) == 0u) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xfcu) = rodataStr<0x1011f694u>("");
                    botw::abi::call<void>(0x031f9818u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
                    auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    const f32 ftmp_19 = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_19);
                    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(tmp_18, 0x214u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_22);
                    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(tmp_18, 0x224u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_21;
                    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_24);
                    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_26;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_27;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x1011f6c0u;
                    botw::abi::call<void>(
                        0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0xcu, 4u);
                    virtualCall<void>(local_buf.ptr(), 0xcu, 2u);
                    botw::abi::call<void>(
                        0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                        static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                        (reinterpret_cast<u8*>(self) + 0x50u),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), 0u, 1u);
                } else {
                    const u32 res_28 =
                        botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x50u));
                    if (!(res_28 == 0u)) {
                        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x50u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xfcu) =
                            rodataStr<0x1011f694u>("");
                        botw::abi::call<void>(0x031f9818u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
                        auto* tmp_29 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const f32 ftmp_30 = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_30);
                        const u32 tmp_32 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                        const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(tmp_29, 0x214u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_33);
                        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(tmp_29, 0x224u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_32;
                        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_35);
                        const u32 tmp_37 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                        const u32 tmp_38 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_37;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_38;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x1011f6c0u;
                        botw::abi::call<void>(
                            0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0xcu, 4u);
                        virtualCall<void>(local_buf.ptr(), 0xcu, 2u);
                        botw::abi::call<void>(
                            0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                            static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                            (reinterpret_cast<u8*>(self) + 0x50u),
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), 0u, 1u);
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_02748f24(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        const u32 res_2 =
            botw::abi::call<u32>(0x02498f18u, res_1, (reinterpret_cast<u8*>(self) + 0x34u), 2u, 0u);
        if (!(res_2 != 0u)) {
            botw::abi::call<void>(0x02498cccu, res_1, (reinterpret_cast<u8*>(self) + 0x34u), 2u);
        }
    }
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    if (static_cast<s32>(tmp_3) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        virtualCall<void>(self, 0xcu, 34u);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_4 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)));
        auto* ptr_res_5 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)));
        if (!(ptr_res_5 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x101231a8u;
            }
            const u32 res_6 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
            void* ptr_val_7 = ptr_res_5;
            if (!(res_6 != 0u)) {
                ptr_val_7 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
        }
        if (res_4 == 0u) {
            virtualCall<void>(self, 0xcu, 34u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_4);
            virtualCall<void>(self, 0xcu, 34u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_02540fb4(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u)) {
        auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_2 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!(!flag_2)) {
            auto* ptr_res_3 =
                botw::abi::call<void*>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100da434u;
            }
            void* ptr_val_8 = nullptr;
            if (ptr_res_3 == nullptr) {
                ptr_val_8 = nullptr;
            } else {
                const u32 res_6 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u);
                void* ptr_val_7 = ptr_res_3;
                if (!(res_6 != 0u)) {
                    ptr_val_7 = nullptr;
                }
                ptr_val_8 = ptr_val_7;
            }
            const u32 res_9 = virtualCall<u32>(self, 0xcu, 33u, ptr_val_8);
            if (res_9 == 0u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100da460u>("\351\235\236\346\210\220\347\253\213");
                const u32 res_10 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (!((res_10 ^ 0x1u) == 0u)) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x100da460u>("\351\235\236\346\210\220\347\253\213"),
                                     nullptr);
                }
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x100da458u>("\346\210\220\347\253\213");
                const u32 res_11 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (!((res_11 ^ 0x1u) == 0u)) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x100da458u>("\346\210\220\347\253\213"), nullptr);
                }
            }
        }
    }
    return;
}

void helper_ai_0255b994(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x3cu));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x204u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x214u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_10);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x224u));
    const f32 ftmp_18 =
        static_cast<f32>(static_cast<f64>(ftmp_12) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x224u))));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(ftmp_8) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(ftmp_9) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_21);
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_24 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_14);
    void* ptr_val_32 = tmp_1;
    f32 fval_33 = ftmp_18;
    f32 fval_34 = ftmp_22;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)))))) >
            static_cast<f64>(0.0f)))) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))))) *
                        static_cast<f64>(ftmp_24)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_31 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))))) *
                        static_cast<f64>(ftmp_24)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_30);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_31);
        ptr_val_32 = rawPtr(fieldAt<gptr<void>>(self, 0x3cu));
        fval_33 = static_cast<f32>(
            static_cast<f64>(ftmp_26) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))))) *
                        static_cast<f64>(ftmp_24)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                    static_cast<f64>(0.5f))))));
        fval_34 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    }
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(fval_34);
    auto* tmp_35 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>((-(fval_33)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    const f32 ftmp_36 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_35, 0x0u))));
    const f32 ftmp_37 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_35, 0x0u))));
    const f32 ftmp_38 =
        static_cast<f32>(static_cast<f64>(fval_34) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_35, 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_38);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_36);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_37);
    const f32 ftmp_46 =
        static_cast<f32>(static_cast<f64>(ftmp_36) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_32, 0x0u))));
    const f32 ftmp_47 =
        static_cast<f32>(static_cast<f64>(ftmp_37) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_32, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_46);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_47);
    const f32 ftmp_48 =
        static_cast<f32>(static_cast<f64>(ftmp_38) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_32, 0x8u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_48);
    const u32 res_52 = botw::abi::call<u32>(0x02b680ecu, tmp_3, ptr_val_32, local_buf.ptr(),
                                            param_b, 0xffffffffu, static_cast<f32>(-1.0f));
    if (!(res_52 == 0u)) {
        const f32 ftmp_53 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_55 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_53);
        const f32 ftmp_57 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_55);
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_57);
    }
    return;
}

void helper_ai_0267d474(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x3cu));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            botw::abi::call<void>(0x030e0e24u, local_buf.ptr(),
                                  (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0u, 0u,
                                  0u, 0u, 0u, 0xffffffffu);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)));
            auto* ptr_res_4 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)));
            if (!(ptr_res_4 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x10107f68u;
                }
                const u32 res_6 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
                void* ptr_val_7 = ptr_res_4;
                if (!(res_6 != 0u)) {
                    ptr_val_7 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
            }
            if (res_3 == 0u) {
                botw::abi::call<void>(0x030e0e24u, local_buf.ptr(),
                                      (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0u,
                                      0u, 0u, 0u, 0u, 0xffffffffu);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_3);
                botw::abi::call<void>(0x030e0e24u, local_buf.ptr(),
                                      (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0u,
                                      0u, 0u, 0u, 0u, 0xffffffffu);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    return;
}

void helper_ai_0270ccc4(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x98u));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x80000c3u;
            botw::abi::call<void>(0x030e0414u, local_buf.ptr());
            botw::abi::call<void>(0x030e9a28u, self);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)));
            auto* ptr_res_5 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu)));
            if (!(ptr_res_5 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1011adb8u;
                }
                const u32 res_7 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
                void* ptr_val_8 = ptr_res_5;
                if (!(res_7 != 0u)) {
                    ptr_val_8 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
            }
            if (res_4 == 0u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x80000c3u;
                botw::abi::call<void>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x030e9a28u, self);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_4);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x80000c3u;
                botw::abi::call<void>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x030e9a28u, self);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    return;
}

void helper_ai_025e313c(void* self) {
    botw::GuestLocal<LocalStorage<0x6d4u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u), 0x20u,
                          0x34u, 0x25e41d0u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x6d0u) = 0u;
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_4);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_7);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_6;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_9;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_10;
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_11);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_14);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_17);
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_19;
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_16;
    fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_13;
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_26 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))) *
        static_cast<f64>(3.0f));
    const f32 ftmp_27 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) *
        static_cast<f64>(3.0f));
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_26);
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_27);
    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_20) * static_cast<f64>(3.0f)));
    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
    const u32 tmp_29 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_29;
    const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
    const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_28;
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_30;
    const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_22) + static_cast<f64>(ftmp_31)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 0x100f0d44u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_24) + static_cast<f64>(ftmp_33)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_25) + static_cast<f64>(ftmp_34)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f0d50u>("\345\276\230\345\276\212\346\216\242\347\264\242"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u), 0x20u,
                          0x34u, 0x25e426cu, 0u);
    return;
}

void helper_ai_0266b270(void* self) {
    botw::GuestLocal<LocalStorage<0x48u>> local_buf;
    botw::abi::call<void>(0x03077db4u, 0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x10104e68u;
    const u32 res_1 =
        botw::abi::call<u32>(0x02e1cc84u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    if (!(res_1 == 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_6);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_9);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_11;
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_8;
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_12);
        const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_18;
        const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_14);
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x10104e50u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) = rodataStr<0x10263910u>("");
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_19);
        const u32 res_21 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
        u32 val_24 = 1u;
        if (!(res_21 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 0x10104e48u;
            const u32 res_22 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
            u32 val_23 = 1u;
            if (!(res_22 != 0u)) {
                val_23 = 0u;
            }
            val_24 = val_23;
        }
        if (!(val_24 == 0u)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 1u;
        }
        botw::abi::call<void>(0x03077da4u, local_buf.ptr());
        botw::abi::call<void>(0x03077db4u, 1u);
    }
    return;
}

void helper_ai_02715de0(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011be50u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        auto* ptr_res_4 = botw::abi::call<void*>(0x02b62a40u);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x27163d0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_11 == 0u) {
            auto* ptr_res_12 = botw::abi::call<void*>(0x02b62a40u);
            const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x0u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
            const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_15);
            const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_17);
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x27163d0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                auto* ptr_res_19 = botw::abi::call<void*>(0x02b62a40u);
                const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
                const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x4u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
                const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x27163d0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
            } else {
                const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9b0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_26);
                const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9c0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_28);
                const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9d0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_30);
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x27163d0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
            }
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1011be68u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011be60u>("\347\231\272\350\246\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x271646cu, 0u);
    return;
}

void helper_ai_02715f44(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011be50u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        auto* ptr_res_4 = botw::abi::call<void*>(0x02b62a40u);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x27163d0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_11 == 0u) {
            auto* ptr_res_12 = botw::abi::call<void*>(0x02b62a40u);
            const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x0u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
            const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_15);
            const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_17);
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x27163d0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                auto* ptr_res_19 = botw::abi::call<void*>(0x02b62a40u);
                const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
                const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x4u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
                const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x27163d0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
            } else {
                const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9b0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_26);
                const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9c0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_28);
                const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9d0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_30);
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x27163d0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
            }
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1011be74u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011be80u>("\346\234\252\347\231\272\350\246\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x271646cu, 0u);
    return;
}

void helper_ai_0274800c(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10122f88u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        auto* ptr_res_4 = botw::abi::call<void*>(0x02b62a40u);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x2748a0cu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_11 == 0u) {
            auto* ptr_res_12 = botw::abi::call<void*>(0x02b62a40u);
            const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x0u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
            const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_15);
            const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_17);
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x2748a0cu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                auto* ptr_res_19 = botw::abi::call<void*>(0x02b62a40u);
                const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
                const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x4u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
                const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x2748a0cu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
            } else {
                const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9b0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_26);
                const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9c0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_28);
                const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9d0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_30);
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x2748a0cu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
            }
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10122fa4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10122f9cu>("\347\231\272\350\246\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2748aa8u, 0u);
    return;
}

void helper_ai_02830094() {
    botw::global_at<be<f32>, 0x104e87f0u>() = static_cast<f32>(std::bit_cast<f32>(0x7f800000u));
    botw::global_at<be<u32>, 0x104e8818u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8804u>() = 0x10140a80u;
    botw::global_at<be<u32>, 0x104e880cu>() = 0x10140ab0u;
    botw::global_at<be<u32>, 0x104e881cu>() = 0x10140aa0u;
    botw::global_at<be<u32>, 0x104e8810u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8814u>() = 0x10140a90u;
    botw::global_at<be<u32>, 0x104e87f8u>() = 0x8004efu;
    botw::global_at<be<u32>, 0x104e8808u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e87fcu>() = 0x10140a70u;
    botw::global_at<be<u32>, 0x104e8820u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8800u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e87ecu>() = 0u;
    botw::global_at<be<f32>, 0x104e87f4u>() = static_cast<f32>(3.40282347e+38f);
    botw::abi::call<void>(0x0420ce6cu, 0x1046331cu);
    botw::global_at<be<u32>, 0x104e8828u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8824u>() = 0x10140a68u;
    botw::global_at<be<u32>, 0x104e8830u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e882cu>() = 0x10140a68u;
    botw::global_at<be<u32>, 0x104e8838u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8834u>() = 0x10140a68u;
    botw::global_at<be<u32>, 0x104e8840u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e883cu>() = 0x10140a68u;
    botw::global_at<be<u32>, 0x104e8848u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8844u>() = 0x10140a68u;
    botw::abi::call<void>(0x0420ce6cu, 0x10463328u);
    botw::global_at<be<u32>, 0x104e8858u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8868u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e886cu>() = 0x10140a64u;
    botw::global_at<be<u32>, 0x104e8864u>() = 0x10140a64u;
    botw::global_at<be<u32>, 0x104e8854u>() = 0x10140a62u;
    botw::global_at<be<u32>, 0x104e885cu>() = 0x10140a64u;
    botw::global_at<be<u32>, 0x104e8870u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8850u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e8860u>() = 0x10263910u;
    botw::global_at<be<u32>, 0x104e884cu>() = 0x10140a60u;
    botw::abi::call<void>(0x0420ce6cu, 0x10463334u);
    return;
}

void helper_ai_02910fa8(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10162654u>("\346\224\273\346\222\203\345\217\215\345\277\234");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x10162630u>("\350\246\213\345\244\261\343\201\204");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    if (val_4 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1016263cu;
        const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        u32 val_8 = 1u;
        if (!(res_5 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                rodataStr<0x10162664u>("\351\237\263\346\260\227\343\201\245\343\201\215");
            const u32 res_6 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            u32 val_7 = 1u;
            if (!(res_6 != 0u)) {
                val_7 = 0u;
            }
            val_8 = val_7;
        }
        if (val_8 == 0u) {
            fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
            return;
        } else {
            botw::abi::call<void>(0x025c9fdcu, self, param_b);
            return;
        }
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 1u;
        return;
    }
}

void helper_ai_02546c10(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x30u>> local_buf;
    virtualCall<void>(self, 0xcu, 33u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_5 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_7);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_14;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_15;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_11;
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_3));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_4));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
    const f32 ftmp_24 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_9))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_9)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_9)));
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_9))) *
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_16) -
                                                       static_cast<f64>(ftmp_9)))))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_28 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))))) *
                        static_cast<f64>(ftmp_24)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_29 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))))) *
                        static_cast<f64>(ftmp_24)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_24)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_28);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_29);
    }
    const f32 fres_34 = botw::abi::call<f32>(0x04210e90u);
    fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(fres_34);
    if (!(param_b != 0u)) {
        botw::abi::call<void>(0x025467fcu, self, static_cast<f32>(fres_34));
    }
    botw::abi::call<void>(0x02546b58u, self);
    const f32 fres_36 = virtualCall<f32>(self, 0xcu, 36u);
    virtualCall<void>(self, 0xcu, 37u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                      static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))),
                      static_cast<f32>(fres_36));
    virtualCall<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    return;
}

u32 helper_ai_0256a01c(u32 self) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e1c4cu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_14 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x100e1c88u>(
            "\343\203\200\343\203\241\343\203\274\343\202\270\351\200\203\350\265\260");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_13 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100e1c64u>("\346\260\227\343\201\245\343\201\215");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_12 = 1u;
            if (!(res_3 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                    rodataStr<0x100e1c9cu>("\343\201\265\343\202\212\345\220\221\343\201\215");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                u32 val_11 = 1u;
                if (!(res_4 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x100e1cacu>(
                        "\350\210\210\345\221\263\345\257\276\350\261\241\347\231\272\350\246\213");
                    const u32 res_5 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    u32 val_10 = 1u;
                    if (!(res_5 != 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x100e1c70u>("\343\202\277\343\203\274\343\202\262\343\203"
                                                   "\203\343\203\210\351\200\232\347\237\245");
                        const u32 res_6 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        u32 val_9 = 1u;
                        if (!(res_6 != 0u)) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) =
                                rodataStr<0x100e1c54u>(
                                    "\346\234\200\345\276\214\343\201\256\346\211\213\346\256\265");
                            const u32 res_7 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                            u32 val_8 = 1u;
                            if (!(res_7 != 0u)) {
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
        val_14 = val_13;
    }
    return (val_14 & 0xffu);
}

void helper_ai_0261e56c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    void* ptr_val_17 = nullptr;
    if (param_b != 0u) {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100f8a44u;
            ptr_val_4 = tmp_2;
        }
        ptr_val_17 = ptr_val_4;
    } else {
        void* ptr_val_15 = nullptr;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x30u))) < 0) {
            fieldAt<be<u32>>(self, 0x30u) = 0u;
            void* ptr_val_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x100f8a44u;
                ptr_val_9 = tmp_7;
            }
            ptr_val_15 = ptr_val_9;
        } else {
            fieldAt<be<u32>>(self, 0x30u) =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) + 0x1u);
            void* ptr_val_13 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x100f8a44u;
                ptr_val_13 = tmp_11;
            }
            ptr_val_15 = ptr_val_13;
        }
        ptr_val_17 = ptr_val_15;
    }
    if (!(ptr_val_17 == nullptr)) {
        const u32 res_18 = virtualCall<u32>(ptr_val_17, 0xe8u, 0u);
        if (!(res_18 == 0u)) {
            if (!(ptr_val_17 == nullptr)) {
                fieldAt<be<f32>>(ptr_val_17, 0x9fcu) = static_cast<f32>(-1.0f);
            }
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x261f240u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f8a84u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_19,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f8a7cu>("\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x261f2dcu, 0u);
    return;
}

void helper_ai_028392e0(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_1;
    auto* ptr_res_2 = botw::abi::call<void*>(0x0282feb4u, self);
    if (ptr_res_2 == nullptr) {
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
        const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x64u)) & ~1u);
        fieldAt<be<u32>>(ptr_res_2, 0x64u) = tmp_3;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        if (!(((~((tmp_3 & 0x1u) + 0xffffffffu)) + (tmp_3 & 0x1u) +
               ((static_cast<u64>((tmp_3 & 0x1u)) + 0xffffffffull) >> 32)) != 0u)) {
            fieldAt<be<u32>>(ptr_res_2, 0x70u) = 0u;
            fieldAt<gptr<void>>(ptr_res_2, 0x74u) = (reinterpret_cast<u8*>(self) + 0xd4u);
            botw::abi::call<void>(0x02b4e58cu, (reinterpret_cast<u8*>(self) + 0x370u));
            fieldAt<be<u32>>(self, 0x4e8u) = 0u;
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x8acu));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 2u;
            fieldAt<be<u32>>(self, 0x8acu) = (tmp_6 | 0x4u);
            fieldAt<be<f32>>(self, 0xa8u) = static_cast<f32>(0.0f);
            const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x64u)) | 0x10000u);
            fieldAt<be<u32>>(ptr_res_2, 0x64u) = tmp_8;
        }
        if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u)) == 0u) {
            const u32 tmp_11 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x8acu)) & ~4u);
            const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(self, 0x4c8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 2u;
            fieldAt<be<u32>>(self, 0x8acu) = tmp_11;
            fieldAt<be<u32>>(self, 0x4c8u) = (tmp_12 & ~1u);
            return;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u)) == 2u) {
                fieldAt<be<u32>>(ptr_res_2, 0x70u) = 0u;
                fieldAt<be<u32>>(ptr_res_2, 0x74u) = 0u;
                return;
            } else {
                return;
            }
        }
    }
}

void helper_ai_028b5228(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x02c19904u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
    if (((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x18u)) >> 1u) & 0x1u) != 0u) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        auto* ptr_res_3 = botw::abi::call<void*>(0x02c1960cu);
        virtualCall<void>(ptr_res_3, 0x4u, 2u);
        const u32 res_4 = botw::abi::call<u32>(0x037a7f44u, tmp_2,
                                               static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x0u)),
                                               rodataStr<0x10155e70u>("AtkBody"));
        if (res_4 == 0u) {
            return;
        } else {
            botw::abi::call<void>(0x0348957cu, res_4);
            auto* ptr_res_5 = virtualCall<void*>(self, 0xcu, 44u);
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_6;
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_7;
            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_8;
            const f32 fres_9 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.5f);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(fres_9) * static_cast<f64>(-1.5f)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(fres_9) * static_cast<f64>(-1.5f)));
            virtualCall<void>(self, 0xcu, 45u, local_buf.ptr());
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.400000006f);
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.400000006f);
            virtualCall<void>(self, 0xcu, 48u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            return;
        }
    } else {
        if (((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x18u)) >> 3u) & 0x1u) == 0u) {
            botw::abi::call<void>(0x02641344u, self);
            return;
        } else {
            const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            auto* ptr_res_13 = botw::abi::call<void*>(0x02c1960cu);
            virtualCall<void>(ptr_res_13, 0x4u, 2u);
            const u32 res_14 = botw::abi::call<u32>(
                0x037a7f44u, tmp_12, static_cast<u32>(fieldAt<be<u32>>(ptr_res_13, 0x0u)),
                rodataStr<0x10155e70u>("AtkBody"));
            if (res_14 == 0u) {
                return;
            } else {
                botw::abi::call<void>(0x0348957cu, res_14);
                auto* ptr_res_15 = virtualCall<void*>(self, 0xcu, 44u);
                const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_15, 0x0u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_16;
                const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_15, 0x4u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_17;
                const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_15, 0x8u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_18;
                const f32 fres_19 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.5f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(fres_19) * static_cast<f64>(-1.5f)));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(fres_19) * static_cast<f64>(-1.5f)));
                virtualCall<void>(self, 0xcu, 45u, local_buf.ptr());
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.400000006f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.400000006f);
                virtualCall<void>(self, 0xcu, 48u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                return;
            }
        }
    }
}

void helper_ai_0250d84c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    auto* ptr_res_2 = virtualCall<void*>(self, 0xcu, 34u, param_b);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_3 = botw::abi::call<void*>(0x030e3fb0u, local_buf.ptr());
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x0u));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_4);
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x4u));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_6);
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x8u));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_8);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_10 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)));
        auto* ptr_res_11 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)));
        if (!(ptr_res_11 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d3768u;
            }
            const u32 res_13 = virtualCall<u32>(ptr_res_11, 0xe8u, 0u);
            void* ptr_val_14 = ptr_res_11;
            if (!(res_13 != 0u)) {
                ptr_val_14 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_14);
        }
        if (res_10 == 0u) {
            auto* ptr_res_15 = botw::abi::call<void*>(0x030e3fb0u, local_buf.ptr());
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x0u));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x4u));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_18);
            const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x8u));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_20);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_10);
            auto* ptr_res_22 = botw::abi::call<void*>(0x030e3fb0u, local_buf.ptr());
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0x0u));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_23);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0x4u));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_25);
            const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0x8u));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_27);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_0252e010(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    auto* ptr_res_2 = virtualCall<void*>(self, 0xcu, 33u, param_b);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_3 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0xcu));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_4);
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x1cu));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_6);
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x2cu));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_8);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_10 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)));
        auto* ptr_res_11 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)));
        if (!(ptr_res_11 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d71c8u;
            }
            const u32 res_13 = virtualCall<u32>(ptr_res_11, 0xe8u, 0u);
            void* ptr_val_14 = ptr_res_11;
            if (!(res_13 != 0u)) {
                ptr_val_14 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_14);
        }
        if (res_10 == 0u) {
            auto* ptr_res_15 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_18);
            const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_20);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_10);
            auto* ptr_res_22 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_23);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_25);
            const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_27);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_02591cf0(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu))) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x98u));
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu)) -
                           static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)));
        const u32 res_3 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_3) * static_cast<u64>(tmp_2)) >> 32) + tmp_1) ^
             0x80000000u);
        const f32 ftmp_4 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_4);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2595fb0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    } else {
        const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)) ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_8;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_10 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_10);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2595fb0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    }
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x100e7dccu>("TargetPos");
    const u32 res_15 = botw::abi::call<u32>(0x0294ef2cu, tmp_14);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_15,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e7dd8u>("\346\260\227\343\201\245\343\201\215"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x259604cu, 0u);
    return;
}

void helper_ai_02597450(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    auto* ptr_res_2 = virtualCall<void*>(self, 0xcu, 34u, param_b);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_3 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0xcu));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_4);
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x1cu));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_6);
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x2cu));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_8);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_10 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)));
        auto* ptr_res_11 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)));
        if (!(ptr_res_11 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100e82b0u;
            }
            const u32 res_13 = virtualCall<u32>(ptr_res_11, 0xe8u, 0u);
            void* ptr_val_14 = ptr_res_11;
            if (!(res_13 != 0u)) {
                ptr_val_14 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_14);
        }
        if (res_10 == 0u) {
            auto* ptr_res_15 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_18);
            const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_20);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_10);
            auto* ptr_res_22 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_23);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_25);
            const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_22, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_27);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_026ab8b4(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x48u));
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) -
                           static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)));
        const u32 res_3 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_3) * static_cast<u64>(tmp_2)) >> 32) + tmp_1) ^
             0x80000000u);
        const f32 ftmp_6 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(ftmp_6);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x26ac638u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    } else {
        const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_8;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_12 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(ftmp_12);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x26ac638u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    }
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1010e4f8u>("TargetPos");
    const u32 res_15 = botw::abi::call<u32>(0x0294e940u, tmp_14);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_15,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010e504u>("\350\277\221\343\201\245\343\201\215"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x26ac6d4u, 0u);
    return;
}

u32 helper_ai_026cbd58(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_1 != nullptr) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        u32 val_17 = 0u;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            u32 val_4 = 0u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                const u32 res_2 = botw::abi::call<u32>(0x030e67d0u, local_buf.ptr(), 0xffffffffu);
                u32 val_3 = 0u;
                if (!(static_cast<s32>(res_2) != 1)) {
                    val_3 = 1u;
                }
                val_4 = val_3;
            }
            val_17 = val_4;
        } else {
            const u32 res_5 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
            auto* ptr_res_6 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u)));
            if (!(ptr_res_6 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x10112b2cu;
                }
                const u32 res_8 = virtualCall<u32>(ptr_res_6, 0xe8u, 0u);
                void* ptr_val_9 = ptr_res_6;
                if (!(res_8 != 0u)) {
                    ptr_val_9 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_9);
            }
            u32 val_16 = 0u;
            if (res_5 == 0u) {
                u32 val_12 = 0u;
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                    const u32 res_10 =
                        botw::abi::call<u32>(0x030e67d0u, local_buf.ptr(), 0xffffffffu);
                    u32 val_11 = 0u;
                    if (!(static_cast<s32>(res_10) != 1)) {
                        val_11 = 1u;
                    }
                    val_12 = val_11;
                }
                val_16 = val_12;
            } else {
                botw::abi::call<void>(0x030bb69cu, res_5);
                u32 val_15 = 0u;
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                    const u32 res_13 =
                        botw::abi::call<u32>(0x030e67d0u, local_buf.ptr(), 0xffffffffu);
                    u32 val_14 = 0u;
                    if (!(static_cast<s32>(res_13) != 1)) {
                        val_14 = 1u;
                    }
                    val_15 = val_14;
                }
                val_16 = val_15;
            }
            val_17 = val_16;
        }
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        return (val_17 & 0xffu);
    } else {
        return 0u;
    }
}

u32 helper_ai_027d7aa0(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x031271f0u);
    const u32 res_2 = botw::abi::call<u32>(0x0378da88u, ptr_res_1);
    if (res_2 == 0u) {
        return 0u;
    } else {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            const u32 res_3 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
            if (res_3 == 0u) {
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 0u;
            } else {
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 1u;
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
            auto* ptr_res_6 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u)));
            if (!(ptr_res_6 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x10133c0cu;
                }
                const u32 res_8 = virtualCall<u32>(ptr_res_6, 0xe8u, 0u);
                void* ptr_val_9 = ptr_res_6;
                if (!(res_8 != 0u)) {
                    ptr_val_9 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_9);
            }
            if (res_5 == 0u) {
                const u32 res_10 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                if (res_10 == 0u) {
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return 0u;
                } else {
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return 1u;
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_5);
                const u32 res_12 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                if (res_12 == 0u) {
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

void helper_ai_02816bf0(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x48u));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)));
            auto* ptr_res_4 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)));
            u32 val_9 = 0u;
            if (!(ptr_res_4 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1013d270u;
                }
                const u32 res_6 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
                void* ptr_val_7 = ptr_res_4;
                if (!(res_6 != 0u)) {
                    ptr_val_7 = nullptr;
                }
                const u32 res_8 = botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
                val_9 = res_8;
            }
            if (res_3 == 0u) {
                if (!(val_9 == 0u)) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000039u;
                    botw::abi::call<void>(0x030e0414u, local_buf.ptr());
                    botw::abi::call<void>(0x03799f3cu,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_3);
                if (!(val_9 == 0u)) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000039u;
                    botw::abi::call<void>(0x030e0414u, local_buf.ptr());
                    botw::abi::call<void>(0x03799f3cu,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                }
            }
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

u32 helper_ai_0295dce0(void* self) {
    botw::GuestLocal<LocalStorage<0x54u>> local_buf;
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)),
                                                           0x0u))) == static_cast<f64>(-1.0f)) {
        return 0u;
    } else {
        botw::abi::call<void>(0x03191eb0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
        botw::abi::call<void>(0x03192054u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_2 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_9;
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_6;
        const f32 ftmp_16 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))));
        const f32 ftmp_17 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_16);
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_17);
        const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
        const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_18;
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_19;
        const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_22) - static_cast<f64>(ftmp_4)));
        const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_26;
        botw::abi::call<void>(0x03c6fc8cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
        botw::abi::call<void>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
        const f32 fres_31 = botw::abi::call<f32>(0x04210e90u);
        if (!(static_cast<f64>(fres_31) <
              static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                       rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) *
                                   static_cast<f64>(0.0174532924f))))) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_02d3b808(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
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
    void* ptr_val_13 = nullptr;
    if (ptr_val_8 == nullptr) {
        ptr_val_13 = nullptr;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        void* ptr_val_12 = ptr_val_8;
        if (!(res_11 != 0u)) {
            ptr_val_12 = nullptr;
        }
        ptr_val_13 = ptr_val_12;
    }
    if (ptr_val_13 == nullptr) {
        return 0u;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x101e2db4u>("getLastDamageAttacker");
        botw::abi::call<void>(0x030e3a98u);
        virtualCall<void>(param_b, 0x4u, 1u, (reinterpret_cast<u8*>(ptr_val_13) + 0x974u));
        return 1u;
    }
}

u32 helper_ai_02d3c25c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101e2e30u;
                botw::abi::call<void>(0x030e3a98u);
                u32 val_13 = 0u;
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x8e0u)) >> 23u) & 0x1u) ==
                      0u)) {
                    u32 val_12 = 0u;
                    if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x8dcu)) >> 17u) & 0x1u) !=
                          0u)) {
                        u32 val_11 = 0u;
                        if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x8ecu)) & 0x1u) ==
                              0u)) {
                            val_11 = 1u;
                        }
                        val_12 = val_11;
                    }
                    val_13 = val_12;
                }
                return (val_13 & 0xffu);
            }
        }
    }
}

u32 helper_ai_02593a7c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)),
                                                           0x0u))) < static_cast<f64>(0.0f)) {
        return 0u;
    } else {
        if (((static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) >> 3u) & 0x1u) == 0u) {
            const u32 res_1 = virtualCall<u32>(self, 0xcu, 35u, 0u);
            u32 val_15 = 0u;
            if (!(res_1 == 0u)) {
                auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_3 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
                const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
                const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
                const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_8;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_5;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_11;
                auto* ptr_res_12 = botw::abi::call<void*>(0x0294e940u, tmp_2);
                f32 fval_13 = 0.0f;
                if (!(!(static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x0u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x0u)))))) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x8u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         ptr_res_12, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
                    fval_13 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_12, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_12, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_12, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_12, 0x8u))))))))))))) *
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_12, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_12, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_12, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_12, 0x8u))))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x0u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(ptr_res_12, 0x0u)))))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_12, 0x8u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(ptr_res_12, 0x8u))))))))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(ptr_res_12, 0x0u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(ptr_res_12, 0x0u)))))) +
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_12, 0x8u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_12, 0x8u))))))))))))) *
                            static_cast<f64>(0.5f))));
                }
                u32 val_14 = 0u;
                if (!(!(static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(fval_13) *
                            static_cast<f64>(static_cast<f32>(
                                ((static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                      static_cast<f64>(
                                          static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x0u))))) *
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                      static_cast<f64>(
                                          static_cast<f32>(fieldAt<be<f32>>(ptr_res_12, 0x0u)))))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_12, 0x8u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_12, 0x8u)))))))))))) <
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u)))))) {
                    val_14 = 1u;
                }
                val_15 = val_14;
            }
            return (val_15 & 0xffu);
        } else {
            return 0u;
        }
    }
}

u32 helper_ai_025a5814(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x025a5574u, self);
    if (res_1 != 0u) {
        u32 val_20 = 0u;
        if (!((reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x38u))) - 0x10u) ==
              (reinterpret_cast<u8*>(self) + 0x24u))) {
            u32 loop_val_2 = 0u;
            u32 loop_val_3 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u));
            void* loop_ptr_4 =
                (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x38u))) - 0x10u);
            while (true) {
                if (static_cast<s32>(loop_val_3) >=
                    static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x14u)))) {
                    break;
                } else {
                    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x14u));
                    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_4, 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_6;
                    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_4, 0x4u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_7;
                    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_4, 0x8u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_8;
                    u32 val_19 = loop_val_3;
                    if (!(static_cast<s32>(loop_val_3) >= static_cast<s32>(tmp_5))) {
                        void* ptr_val_11 = rawPtr(fieldAt<gptr<void>>(param_b, 0xcu));
                        if (!(rawPtr(fieldAt<gptr<void>>(param_b, 0xcu)) == nullptr)) {
                            const u32 tmp_9 = static_cast<u32>(
                                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0xcu)), 0x0u));
                            auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(param_b, 0xcu));
                            fieldAt<be<u32>>(param_b, 0xcu) = tmp_9;
                            ptr_val_11 = tmp_10;
                        }
                        if (ptr_val_11 == nullptr) {
                            botw::abi::call<void>(0x0308e7e8u, param_b, 0xcu);
                            fieldAt<be<u32>>(param_b, 0x8u) =
                                (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u)) + 0x1u);
                        } else {
                            const u32 tmp_13 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                            const u32 tmp_14 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_13;
                            const u32 tmp_15 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_14;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_15;
                            fieldAt<be<u32>>(ptr_val_11, 0x0u) = tmp_13;
                            const u32 tmp_16 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                            fieldAt<be<u32>>(ptr_val_11, 0x4u) = tmp_16;
                            const u32 tmp_17 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                            fieldAt<be<u32>>(ptr_val_11, 0xcu) = 0u;
                            fieldAt<be<u32>>(ptr_val_11, 0x8u) = tmp_17;
                            fieldAt<be<u32>>(ptr_val_11, 0x10u) = 0u;
                            botw::abi::call<void>(0x0308e7e8u, param_b,
                                                  (reinterpret_cast<u8*>(ptr_val_11) + 0xcu));
                            fieldAt<be<u32>>(param_b, 0x8u) =
                                (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u)) + 0x1u);
                        }
                        val_19 = (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u)) + 0x1u);
                    }
                    if ((reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(loop_ptr_4, 0x14u))) -
                         0x10u) != (reinterpret_cast<u8*>(self) + 0x24u)) {
                        loop_val_2 = 1u;
                        loop_val_3 = val_19;
                        loop_ptr_4 =
                            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(loop_ptr_4, 0x14u))) -
                             0x10u);
                        continue;
                    } else {
                        loop_val_2 = 1u;
                        loop_val_3 = val_19;
                        loop_ptr_4 =
                            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(loop_ptr_4, 0x14u))) -
                             0x10u);
                        break;
                    }
                }
            }
            val_20 = loop_val_2;
        }
        return val_20;
    } else {
        return 0u;
    }
}

void helper_ai_026c9ef0(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u))));
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(ftmp_10) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(ftmp_11) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
    void* ptr_val_30 = tmp_1;
    f32 fval_31 = ftmp_22;
    f32 fval_32 = ftmp_14;
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                    static_cast<f64>(ftmp_14)))))) >
            static_cast<f64>(0.0f)))) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
        const f32 ftmp_24 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                              static_cast<f64>(ftmp_14))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                            static_cast<f64>(ftmp_14))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                static_cast<f64>(ftmp_14))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_25 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                              static_cast<f64>(ftmp_14))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                            static_cast<f64>(ftmp_14))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                static_cast<f64>(ftmp_14))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_24);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_25);
        ptr_val_30 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
        fval_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fval_32 = static_cast<f32>(
            static_cast<f64>(ftmp_28) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                              static_cast<f64>(ftmp_14))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                            static_cast<f64>(ftmp_14))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                static_cast<f64>(ftmp_14))))))))) *
                    static_cast<f64>(0.5f))))));
    }
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(fval_31);
    auto* tmp_33 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>((-(fval_32)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    const f32 ftmp_34 =
        static_cast<f32>(static_cast<f64>(fval_31) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_33, 0x0u))));
    const f32 ftmp_40 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_33, 0x0u))));
    const f32 ftmp_41 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_33, 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_40);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_41);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_34);
    const f32 ftmp_44 =
        static_cast<f32>(static_cast<f64>(ftmp_40) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_30, 0x0u))));
    const f32 ftmp_45 =
        static_cast<f32>(static_cast<f64>(ftmp_41) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_30, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_44);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_45);
    const f32 ftmp_46 =
        static_cast<f32>(static_cast<f64>(ftmp_34) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_30, 0x8u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_46);
    const u32 res_50 =
        botw::abi::call<u32>(0x02b67e64u, tmp_4, ptr_val_30, local_buf.ptr(), param_b);
    if (!(res_50 == 0u)) {
        const f32 ftmp_51 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_53 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_51);
        const f32 ftmp_55 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_53);
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_55);
    }
    return;
}

void helper_ai_0271866c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                          0x34u, 0x2719bd8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x698u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011c4c4u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011c368u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1011c4a8u>("Beam");
                const u32 res_4 = botw::abi::call<u32>(0x031271f0u);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1011c4b8u;
                botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      res_4, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0xffffffffu);
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011c4b0u>("\347\231\272\345\260\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                          0x34u, 0x2719c74u, 0u);
    return;
}

void helper_ai_0275c704(void* self, void* param_b, void* param_c, void* param_d) {
    botw::GuestLocal<LocalStorage<0x60u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x8u));
        const f32 ftmp_8 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x0u))));
        const f32 ftmp_9 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x4u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_8);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_11;
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
            static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_2) - static_cast<f64>(ftmp_6)));
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_10;
        fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_12;
        const f32 fres_13 =
            botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
        f32 fval_14 = fres_13;
        if (!(!(static_cast<f64>(fres_13) < static_cast<f64>(0.5f)))) {
            fval_14 = 0.5f;
        }
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_17);
        const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
        const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_15) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(1.0f) /
                                                                   static_cast<f64>(fval_14))) *
                                 static_cast<f64>(0.25f)))));
        const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
        const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
        const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_23;
        const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_27;
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_24) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(1.0f) /
                                                                   static_cast<f64>(fval_14))) *
                                 static_cast<f64>(0.25f)))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_25) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(1.0f) /
                                                                   static_cast<f64>(fval_14))) *
                                 static_cast<f64>(0.25f)))));
        const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_26;
        const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_30;
        const u32 tmp_33 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
        const u32 tmp_34 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_34;
        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
        const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_33;
        const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
        const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_31) + static_cast<f64>(ftmp_28)));
        const u32 tmp_39 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_39;
        const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_35) + static_cast<f64>(ftmp_37)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_36) + static_cast<f64>(ftmp_38)));
        const u32 tmp_42 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
        const u32 tmp_43 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_42;
        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_43;
        const f32 ftmp_44 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
        const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_46);
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_44);
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_40);
    }
    return;
}

void helper_ai_028bf9e0(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x10157534u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_50 = nullptr;
    if (ptr_val_4 == nullptr) {
        if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              nullptr)) {
            if (!(rawPtr(fieldAt<gptr<void>>(
                      rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                      0x7cu)) == nullptr)) {
                if (!((((static_cast<u32>(fieldAt<be<u32>>(
                             rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                                     0x7cu)),
                                 0x10u)),
                             0xcu)) >>
                         10u) &
                        0x1u) ^
                       0x1u) == 0u)) {
                    auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(
                        rawPtr(fieldAt<gptr<void>>(
                            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                       0x3a0u)),
                            0x7cu)),
                        0x10u));
                    fieldAt<be<f32>>(tmp_6, 0x28u) = static_cast<f32>(0.0f);
                }
                fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
            }
        }
        ptr_val_50 = nullptr;
    } else {
        const u32 res_18 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_48 = nullptr;
        if (res_18 != 0u) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_19 = (static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xea4u)) | 0x200u);
                fieldAt<be<u16>>(ptr_val_4, 0xea4u) = static_cast<u16>(tmp_19);
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xedcu))) == 2) {
                    if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) >> 9u) & 0x1u) ==
                          0u)) {
                        const u32 res_20 =
                            botw::abi::call<u32>(0x02b7a89cu, ptr_val_4, static_cast<f32>(0.5f));
                        if (!(res_20 == 0u)) {
                            const u32 tmp_21 =
                                (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) | 0x80000u);
                            fieldAt<be<u32>>(ptr_val_4, 0xf00u) = tmp_21;
                        }
                    }
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xedcu))) ==
                        6) {
                        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) >> 9u) &
                               0x1u) == 0u)) {
                            const u32 res_22 = botw::abi::call<u32>(0x02b7a89cu, ptr_val_4,
                                                                    static_cast<f32>(0.5f));
                            if (!(res_22 == 0u)) {
                                const u32 tmp_23 =
                                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) |
                                     0x80000u);
                                fieldAt<be<u32>>(ptr_val_4, 0xf00u) = tmp_23;
                            }
                        }
                    } else {
                        if (!(static_cast<s32>(
                                  static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xedcu))) != 10)) {
                            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) >> 9u) &
                                   0x1u) == 0u)) {
                                const u32 res_24 = botw::abi::call<u32>(0x02b7a89cu, ptr_val_4,
                                                                        static_cast<f32>(0.5f));
                                if (!(res_24 == 0u)) {
                                    const u32 tmp_25 =
                                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) |
                                         0x80000u);
                                    fieldAt<be<u32>>(ptr_val_4, 0xf00u) = tmp_25;
                                }
                            }
                        }
                    }
                }
            }
            if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
                  nullptr)) {
                if (!(rawPtr(
                          fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                                              0x7cu)) == nullptr)) {
                    if (!((((static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(
                                         rawPtr(fieldAt<gptr<void>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                                         0x7cu)),
                                     0x10u)),
                                 0xcu)) >>
                             10u) &
                            0x1u) ^
                           0x1u) == 0u)) {
                        auto* tmp_28 = rawPtr(fieldAt<gptr<void>>(
                            rawPtr(fieldAt<gptr<void>>(
                                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                           0x3a0u)),
                                0x7cu)),
                            0x10u));
                        fieldAt<be<f32>>(tmp_28, 0x28u) = static_cast<f32>(0.0f);
                    }
                    fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
                }
            }
            ptr_val_48 = ptr_val_4;
        } else {
            if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
                  nullptr)) {
                if (!(rawPtr(
                          fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                                              0x7cu)) == nullptr)) {
                    if (!((((static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(
                                         rawPtr(fieldAt<gptr<void>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                                         0x7cu)),
                                     0x10u)),
                                 0xcu)) >>
                             10u) &
                            0x1u) ^
                           0x1u) == 0u)) {
                        auto* tmp_39 = rawPtr(fieldAt<gptr<void>>(
                            rawPtr(fieldAt<gptr<void>>(
                                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                           0x3a0u)),
                                0x7cu)),
                            0x10u));
                        fieldAt<be<f32>>(tmp_39, 0x28u) = static_cast<f32>(0.0f);
                    }
                    fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
                }
            }
            ptr_val_48 = nullptr;
        }
        ptr_val_50 = ptr_val_48;
    }
    if (!(ptr_val_50 == nullptr)) {
        botw::abi::call<void>(0x024858f4u, ptr_val_50);
    }
    return;
}

void helper_ai_026f3884(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, 0x70u))) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu));
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)) -
                           static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)));
        const u32 res_3 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_3) * static_cast<u64>(tmp_2)) >> 32) + tmp_1) ^
             0x80000000u);
        const f32 ftmp_6 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x68u) = static_cast<f32>(ftmp_6);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x26f5ef0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    } else {
        const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_8;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_12 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x68u) = static_cast<f32>(ftmp_12);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x26f5ef0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10119488u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          (reinterpret_cast<u8*>(self) + 0x30u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10119480u>("\346\200\222\343\202\212"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x26f5f8cu, 0u);
    return;
}

void helper_ai_026f7924(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x108u));
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    if (static_cast<s32>(tmp_1) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        botw::abi::call<void>(0x030e48ecu, local_buf.ptr(),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_2);
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_4);
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_6);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_8 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x104u)));
        auto* ptr_res_9 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x104u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x108u)));
        if (!(ptr_res_9 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1011990cu;
            }
            const u32 res_12 = virtualCall<u32>(ptr_res_9, 0xe8u, 0u);
            void* ptr_val_13 = ptr_res_9;
            if (!(res_12 != 0u)) {
                ptr_val_13 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_13);
        }
        if (res_8 == 0u) {
            botw::abi::call<void>(0x030e48ecu, local_buf.ptr(),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_14);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_16);
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_18);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_8);
            botw::abi::call<void>(0x030e48ecu, local_buf.ptr(),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
            const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_20);
            const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_22);
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_24);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_0278026c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.0f);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 37u, local_buf.ptr());
    if (res_2 == 0u) {
        return;
    } else {
        botw::abi::call<void>(
            0x0347d69cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046fe50u>()),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
            static_cast<u32>(fieldAt<be<u32>>(self, 0x258u)),
            static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
        const u32 res_3 =
            botw::abi::call<u32>(0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        botw::abi::call<void>(0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 2u);
        u32 val_5 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x270u)), 0x0u))) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x258u)), 0x4u))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))) {
            u32 val_4 = 0u;
            if (!(!(static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x258u)), 0x4u))) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) <
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x26cu)), 0x0u)))))) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        if (res_3 == 0u) {
            if (!(param_b == nullptr)) {
                const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(self, 0x274u));
                fieldAt<be<u32>>(param_b, 0x0u) = tmp_8;
                const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(self, 0x278u));
                fieldAt<be<u32>>(param_b, 0x4u) = tmp_17;
                const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(self, 0x27cu));
                fieldAt<be<u32>>(param_b, 0x8u) = tmp_18;
            }
            return;
        } else {
            if ((val_5 & 0xffu) == 0u) {
                if (!(param_b == nullptr)) {
                    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(self, 0x274u));
                    fieldAt<be<u32>>(param_b, 0x0u) = tmp_21;
                    const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(self, 0x278u));
                    fieldAt<be<u32>>(param_b, 0x4u) = tmp_30;
                    const u32 tmp_31 = static_cast<u32>(fieldAt<be<u32>>(self, 0x27cu));
                    fieldAt<be<u32>>(param_b, 0x8u) = tmp_31;
                }
                return;
            } else {
                const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<f32>>(self, 0x274u) = static_cast<f32>(ftmp_38);
                fieldAt<be<f32>>(self, 0x278u) = static_cast<f32>(ftmp_36);
                fieldAt<be<f32>>(self, 0x27cu) = static_cast<f32>(ftmp_40);
                if (param_b == nullptr) {
                    return;
                } else {
                    const u32 tmp_42 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                    const u32 tmp_43 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    const u32 tmp_44 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    fieldAt<be<u32>>(param_b, 0x0u) = tmp_42;
                    fieldAt<be<u32>>(param_b, 0x8u) = tmp_43;
                    fieldAt<be<u32>>(param_b, 0x4u) = tmp_44;
                    return;
                }
            }
        }
    }
}

void helper_ai_028cfc98(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d2770u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10159308u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101592b8u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x101592f0u>("\345\276\205\346\251\237"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28d280cu, 0u);
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x101592f0u>("\345\276\205\346\251\237"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0x20u, 0x34u, 0x28d280cu, 0u);
        } else {
            if (ptr_val_2 == nullptr) {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x101592f0u>("\345\276\205\346\251\237"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                      0x20u, 0x34u, 0x28d280cu, 0u);
            } else {
                if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 13u) & 0x1u) == 0u) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x101592f0u>("\345\276\205\346\251\237"),
                                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                                          0x34u, 0x28d280cu, 0u);
                } else {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x101592f8u>(
                            "\346\247\215\345\243\212\343\202\214\345\276\205\346\251\237"),
                        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                                          0x34u, 0x28d280cu, 0u);
                }
            }
        }
    }
    return;
}

void helper_ai_02626d88(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f9ea8u;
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
    u32 val_12 = 0u;
    if (ptr_val_6 == nullptr) {
        const u32 res_7 =
            botw::abi::call<u32>(0x029534d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        u32 val_8 = 1u;
        if (!(res_7 != 0u)) {
            val_8 = 0u;
        }
        val_12 = val_8;
    } else {
        u32 val_11 = 1u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0xa0cu)) >> 8u) & 0x1u) != 0u)) {
            const u32 res_9 =
                botw::abi::call<u32>(0x029534d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            u32 val_10 = 1u;
            if (!(res_9 != 0u)) {
                val_10 = 0u;
            }
            val_11 = val_10;
        }
        val_12 = val_11;
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2627524u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f9f74u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (val_12 & 0xffu), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100f9f7cu>(
            "\343\203\252\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26275c0u, 0u);
    return;
}

u32 helper_ai_026dfa8c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x101b11d8u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<gptr<void>>(local_buf.ptr(), 0x14u) = tmp_1;
        if (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x1c8u)) == 0u) {
            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
            return 0u;
        } else {
            auto* ptr_res_4 = botw::abi::call<void*>(
                0x03180344u,
                static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_2) + 0x1c8u), 0x0u)),
                local_buf.ptr());
            if (ptr_res_4 == nullptr) {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                return 0u;
            } else {
                virtualCall<void>(param_b, 0x0u, 13u, ptr_res_4);
                botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(ptr_res_4) + 0x4cu),
                                      (reinterpret_cast<u8*>(param_b) + 0x4cu));
                const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x7cu));
                fieldAt<be<f32>>(param_b, 0x7cu) = static_cast<f32>(ftmp_8);
                const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x80u));
                fieldAt<be<f32>>(param_b, 0x80u) = static_cast<f32>(ftmp_10);
                const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x84u));
                fieldAt<be<f32>>(param_b, 0x84u) = static_cast<f32>(ftmp_12);
                const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x88u));
                fieldAt<be<f32>>(param_b, 0x88u) = static_cast<f32>(ftmp_14);
                const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x8cu));
                fieldAt<be<f32>>(param_b, 0x8cu) = static_cast<f32>(ftmp_16);
                const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x90u));
                fieldAt<be<f32>>(param_b, 0x90u) = static_cast<f32>(ftmp_18);
                const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x94u));
                fieldAt<be<u32>>(param_b, 0x94u) = tmp_20;
                const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x98u));
                fieldAt<be<f32>>(param_b, 0x98u) = static_cast<f32>(ftmp_21);
                const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x9cu));
                fieldAt<be<f32>>(param_b, 0x9cu) = static_cast<f32>(ftmp_23);
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                return 1u;
            }
        }
    } else {
        return 0u;
    }
}

void helper_ai_0279b250(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x0339c020u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x279ef78u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1012e6ccu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012e6c0u;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_3 ^ 0x80000000u);
    botw::abi::call<void>(
        0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr(), 0xffffffffu,
        static_cast<f32>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
             static_cast<f64>(4503601774854144.0)))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_4 = static_cast<u32>(fieldAt<u8>(self, 0x4eu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1012e6d8u>("IsBattleStart");
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), tmp_4,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1012e6e8u>("EnemyLink");
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          (reinterpret_cast<u8*>(self) + 0x9cu), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012e6b8u>("\346\210\246\351\227\230"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x279f014u, 0u);
    return;
}

void helper_ai_02984854(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x44u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u));
    fieldAt<be<u32>>(self, 0x50u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x74u));
    fieldAt<be<u32>>(self, 0x54u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(self, 0x58u) = tmp_5;
    if (!(tmp_4 != 0u)) {
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_7 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_9);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x224u));
        fieldAt<be<u32>>(self, 0x6cu) = tmp_11;
        const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_12);
        const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(self, 0x68u) = tmp_14;
        fieldAt<be<u32>>(self, 0x70u) = tmp_15;
    }
    botw::abi::call<void>(0x02983f60u, self);
    fieldAt<be<u32>>(self, 0x74u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x74u)) + 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x2985908u);
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(self, 0x50u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(self, 0x54u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(self, 0x60u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0u;
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(self, 0x64u));
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(self, 0x58u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_17) + static_cast<f64>(ftmp_19)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_18) + static_cast<f64>(ftmp_20)));
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_23) + static_cast<f64>(ftmp_21)));
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10174094u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_26;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_25;
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_27;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101740a0u>("\344\270\255\350\241\214\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x29859a4u, 0u);
    return;
}

u32 helper_ai_02d3969c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_8 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 358u);
                u32 val_13 = 0u;
                if (!(res_9 != 0u)) {
                    const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 178u);
                    u32 val_12 = 0u;
                    if (!(res_10 == 0u)) {
                        u32 val_11 = 0u;
                        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x83cu)) >> 30u) &
                               0x1u) != 0u)) {
                            val_11 = 1u;
                        }
                        val_12 = val_11;
                    }
                    val_13 = val_12;
                }
                return (val_13 & 0xffu);
            }
        }
    }
}

u32 helper_ai_02d3b964(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101e2dccu>("method");
                botw::abi::call<void>(0x030e3a98u);
                botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(ptr_val_7) + 0x898u));
                const u32 tmp_13 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8d4u)) | 0x8u);
                fieldAt<be<u32>>(ptr_val_7, 0x8d4u) = tmp_13;
                botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(ptr_val_7) + 0x898u));
                return 1u;
            }
        }
    }
}

u32 helper_ai_02d3bab4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101e2dd4u>("method");
                botw::abi::call<void>(0x030e3a98u);
                botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(ptr_val_7) + 0x898u));
                const u32 tmp_13 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8d4u)) | 0x20u);
                fieldAt<be<u32>>(ptr_val_7, 0x8d4u) = tmp_13;
                botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(ptr_val_7) + 0x898u));
                return 1u;
            }
        }
    }
}

void helper_ai_0327bee0(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(self, 0x78u) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x7au) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0339bd70u, tmp_1);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0u)) {
        const u32 tmp_3 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u));
        const u32 tmp_4 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1029dfa4u>("Body");
        const u32 res_5 = botw::abi::call<u32>(0x034bcbbcu, tmp_4);
        if (!(res_5 == 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1029dfa4u>("Body");
            const u32 res_6 = botw::abi::call<u32>(0x034a9a10u, res_5);
            if (!(res_6 == 0u)) {
                const u32 res_7 = botw::abi::call<u32>(0x03485c18u, res_6);
                if (!(res_7 == 0u)) {
                    botw::abi::call<void>(0x03485f68u, res_6);
                }
            }
        }
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x1029dfb8u>("Chemical");
        auto* ptr_res_8 = botw::abi::call<void*>(0x034bcbbcu, tmp_3);
        if (!(ptr_res_8 == nullptr)) {
            u32 val_9 = 0u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_8, 0xcu)) == 0u)) {
                val_9 = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(ptr_res_8, 0x14u)), 0x0u));
            }
            if (!(val_9 == 0u)) {
                const u32 res_10 = botw::abi::call<u32>(0x03485c18u, val_9);
                if (!(res_10 == 0u)) {
                    botw::abi::call<void>(0x03485f68u, val_9);
                }
            }
        }
    }
    virtualCall<void>(self, 0xcu, 38u);
    botw::abi::call<void>(0x0327ab0cu, self);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1029dfacu>("\345\210\272\343\201\225\343\202\213"), nullptr);
    return;
}

void helper_ai_02505cc0(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_2 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0xcu));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x1cu));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x2cu));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_7);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_9 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_10 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)));
        if (!(ptr_res_10 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d1f50u;
            }
            const u32 res_11 = virtualCall<u32>(ptr_res_10, 0xe8u, 0u);
            void* ptr_val_12 = ptr_res_10;
            if (!(res_11 != 0u)) {
                ptr_val_12 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_12);
        }
        if (res_9 == 0u) {
            auto* ptr_res_13 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_14);
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_18);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_9);
            auto* ptr_res_20 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_21);
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_23);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_25);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_026025ac(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4cu));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_2 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0xcu));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x1cu));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x2cu));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_7);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_9 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_10 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)));
        if (!(ptr_res_10 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f46b0u;
            }
            const u32 res_11 = virtualCall<u32>(ptr_res_10, 0xe8u, 0u);
            void* ptr_val_12 = ptr_res_10;
            if (!(res_11 != 0u)) {
                ptr_val_12 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_12);
        }
        if (res_9 == 0u) {
            auto* ptr_res_13 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_14);
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_18);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_9);
            auto* ptr_res_20 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_21);
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_23);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_25);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_02707d40(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011ab68u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                u32 val_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x83cu));
                if (!(static_cast<u32>(
                          fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) >=
                      static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x838u)))) {
                    val_6 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x83cu)) +
                         static_cast<u32>(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) *
                                          12));
                }
                const u32 tmp_7 = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                botw::abi::call<void>(0x0378da14u, val_6);
                const u32 tmp_8 = (static_cast<u32>(fieldAt<u8>(ptr_val_4, 0xa08u)) &
                                   ~((tmp_7 & 0x20u) ? 0u : (1u << (tmp_7 & 0x1fu))));
                fieldAt<u8>(ptr_val_4, 0xa08u) = static_cast<u8>(tmp_8);
            }
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2708d9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011abc4u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_9,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011abbcu>("\346\200\222\343\202\212"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2708e38u, 0u);
    return;
}

void helper_ai_0271c29c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271c930u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011cdc4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) == 0u)) {
        u32 val_2 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
              0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011cdd0u>("IsKeepDisableDraw");
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (val_3 & 0xffu), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011cdfcu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<u8>(tmp_4, 0x0u)), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1011cde4u>("IsPartsWarpEffectSync");
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<u8>(tmp_5, 0x0u)), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1011ce10u>(
            "\343\203\257\343\203\274\343\203\227\345\276\214\350\241\214\345\213\225"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271c9ccu, 0u);
    return;
}

void helper_ai_027e2770(void* self) {
    botw::GuestLocal<LocalStorage<0x6c0u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<u8>(tmp_1, 0x0u) = static_cast<u8>(0u);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x1fcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_9);
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x20cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x21cu));
    const f32 ftmp_15 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x21cu))) *
                         static_cast<f64>(5.0f));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
        static_cast<f64>(5.0f));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
        static_cast<f64>(5.0f));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_15);
    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_19);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_20);
    const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_21;
    const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_22;
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_23;
    const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_28) + static_cast<f64>(ftmp_26)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_29) + static_cast<f64>(ftmp_27)));
    const f32 ftmp_30 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(5.0f));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_7) + static_cast<f64>(ftmp_24)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_30);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0x20u,
                          0x34u, 0x27e2bccu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6b8u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x101355dcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101355e8u>("\350\247\243\345\207\215\345\276\214"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0x20u,
                          0x34u, 0x27e2c68u, 0u);
    return;
}

void helper_ai_02844b44(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_2 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0xcu));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x1cu));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x2cu));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_7);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_9 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_10 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)));
        if (!(ptr_res_10 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10143f70u;
            }
            const u32 res_11 = virtualCall<u32>(ptr_res_10, 0xe8u, 0u);
            void* ptr_val_12 = ptr_res_10;
            if (!(res_11 != 0u)) {
                ptr_val_12 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_12);
        }
        if (res_9 == 0u) {
            auto* ptr_res_13 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_14);
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_18);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_9);
            auto* ptr_res_20 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_21);
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_23);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_25);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_028c4478(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x218u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_2 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0xcu));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x1cu));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x2cu));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_7);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_9 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_10 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)));
        if (!(ptr_res_10 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10157d04u;
            }
            const u32 res_11 = virtualCall<u32>(ptr_res_10, 0xe8u, 0u);
            void* ptr_val_12 = ptr_res_10;
            if (!(res_11 != 0u)) {
                ptr_val_12 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_12);
        }
        if (res_9 == 0u) {
            auto* ptr_res_13 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_14);
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_18);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_9);
            auto* ptr_res_20 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0xcu));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_21);
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x1cu));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_23);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x2cu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_25);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_02910d74(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    const u32 res_1 = virtualCall<u32>(
        self, 0xcu, 51u, param_c, param_c,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x1a4u)));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x101625dcu>("\345\276\205\346\251\237");
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 1u;
    if (!(res_2 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x101625e4u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_4 = 1u;
        if (!(res_3 != 0u)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    if (val_5 != 0u) {
        fieldAt<be<u32>>(param_b, 0x0u) = res_1;
        return;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101625ecu;
        const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        if (res_6 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x101625fcu;
            const u32 res_7 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            if (res_7 == 0u) {
                botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
                return;
            } else {
                if (res_1 != 0u) {
                    fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                    return;
                } else {
                    fieldAt<be<u32>>(param_b, 0x0u) = res_1;
                    return;
                }
            }
        } else {
            if (static_cast<s32>(res_1) != 2) {
                fieldAt<be<u32>>(param_b, 0x0u) = res_1;
                return;
            } else {
                fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                return;
            }
        }
    }
}

u32 helper_ai_02d15edc(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x840u)) >>
          21u) &
         0x1u) != 0u) {
        return 0u;
    } else {
        auto* ptr_res_1 =
            botw::abi::call<void*>(0x037966a8u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        if (ptr_res_1 == nullptr) {
            if (static_cast<u32>(fieldAt<u8>(self, 0x109u)) == 0u) {
                const u32 res_2 = botw::abi::call<u32>(
                    0x02d955e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (res_2 == 0u) {
                    return 0u;
                } else {
                    const u32 res_3 = botw::abi::call<u32>(
                        0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                    if (res_3 == 0u) {
                        return 0u;
                    } else {
                        const u32 res_4 = botw::abi::call<u32>(
                            0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                        if (res_4 == 0u) {
                            return 0u;
                        } else {
                            botw::abi::call<void>(0x02d0a544u, self);
                            return 1u;
                        }
                    }
                }
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101e06f0u;
                const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_12 = 0u;
                if (!(res_7 == 0u)) {
                    const u32 res_8 = botw::abi::call<u32>(
                        0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                    u32 val_11 = 0u;
                    if (!(res_8 == 0u)) {
                        const u32 res_9 = botw::abi::call<u32>(
                            0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                        u32 val_10 = 0u;
                        if (!(res_9 == 0u)) {
                            val_10 = 1u;
                        }
                        val_11 = val_10;
                    }
                    val_12 = val_11;
                }
                if (val_12 != 0u) {
                    return 0u;
                } else {
                    fieldAt<u8>(self, 0x109u) = static_cast<u8>(0u);
                    const u32 res_13 = botw::abi::call<u32>(
                        0x02d955e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (res_13 == 0u) {
                        return 0u;
                    } else {
                        const u32 res_14 = botw::abi::call<u32>(
                            0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                        if (res_14 == 0u) {
                            return 0u;
                        } else {
                            const u32 res_15 = botw::abi::call<u32>(
                                0x02de4280u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                            if (res_15 == 0u) {
                                return 0u;
                            } else {
                                botw::abi::call<void>(0x02d0a544u, self);
                                return 1u;
                            }
                        }
                    }
                }
            }
        } else {
            if (((static_cast<u32>(fieldAt<be<u16>>(ptr_res_1, 0xe6u)) >> 4u) & 0x1u) != 0u) {
                return 0u;
            } else {
                if (static_cast<u32>(fieldAt<u8>(self, 0x109u)) == 0u) {
                    const u32 res_17 = botw::abi::call<u32>(
                        0x02d955e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (res_17 == 0u) {
                        return 0u;
                    } else {
                        const u32 res_18 = botw::abi::call<u32>(
                            0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                        if (res_18 == 0u) {
                            return 0u;
                        } else {
                            const u32 res_19 = botw::abi::call<u32>(
                                0x02de4280u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                            if (res_19 == 0u) {
                                return 0u;
                            } else {
                                botw::abi::call<void>(0x02d0a544u, self);
                                return 1u;
                            }
                        }
                    }
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101e06f0u;
                    const u32 res_23 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    u32 val_28 = 0u;
                    if (!(res_23 == 0u)) {
                        const u32 res_24 = botw::abi::call<u32>(
                            0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                        u32 val_27 = 0u;
                        if (!(res_24 == 0u)) {
                            const u32 res_25 = botw::abi::call<u32>(
                                0x02de4280u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                            u32 val_26 = 0u;
                            if (!(res_25 == 0u)) {
                                val_26 = 1u;
                            }
                            val_27 = val_26;
                        }
                        val_28 = val_27;
                    }
                    if (val_28 != 0u) {
                        return 0u;
                    } else {
                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(0u);
                        const u32 res_29 = botw::abi::call<u32>(
                            0x02d955e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        if (res_29 == 0u) {
                            return 0u;
                        } else {
                            const u32 res_30 = botw::abi::call<u32>(
                                0x02de4280u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                            if (res_30 == 0u) {
                                return 0u;
                            } else {
                                const u32 res_31 = botw::abi::call<u32>(
                                    0x02de4280u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1298u)));
                                if (res_31 == 0u) {
                                    return 0u;
                                } else {
                                    botw::abi::call<void>(0x02d0a544u, self);
                                    return 1u;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

u32 helper_ai_02d3b6bc(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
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
    void* ptr_val_13 = nullptr;
    if (ptr_val_8 == nullptr) {
        ptr_val_13 = nullptr;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        void* ptr_val_12 = ptr_val_8;
        if (!(res_11 != 0u)) {
            ptr_val_12 = nullptr;
        }
        ptr_val_13 = ptr_val_12;
    }
    if (ptr_val_13 == nullptr) {
        return 0u;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x101e2d9cu>("getAttachedTargetActor");
        botw::abi::call<void>(0x030e3a98u);
        const u32 res_15 = botw::abi::call<u32>(0x02d37c90u, ptr_val_13, param_b);
        return res_15;
    }
}

void helper_ai_0327929c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029da30u;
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
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 232u);
                if (res_5 == 0u) {
                    return;
                } else {
                    auto* ptr_res_6 = virtualCall<void*>(ptr_val_3, 0xe8u, 147u);
                    if (ptr_res_6 == nullptr) {
                        return;
                    } else {
                        if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x394u)) == 0u) {
                            const u32 res_7 = virtualCall<u32>(ptr_val_3, 0xe8u, 183u);
                            if (!(res_7 == 0u)) {
                                botw::abi::call<void>(0x032791f8u, self);
                            }
                            return;
                        } else {
                            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x394u));
                            const u32 tmp_9 =
                                static_cast<u32>(botw::global_at<be<u32>, 0x1029d980u>());
                            const u32 tmp_10 =
                                static_cast<u32>(botw::global_at<be<u32>, 0x1029d984u>());
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_9;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_10;
                            const u32 res_11 = botw::abi::call<u32>(0x0370f324u, tmp_8, 3u, 0u, 0u,
                                                                    0u, local_buf.ptr(), 1u);
                            if (res_11 == 0u) {
                                const u32 res_12 = virtualCall<u32>(ptr_val_3, 0xe8u, 183u);
                                if (!(res_12 == 0u)) {
                                    botw::abi::call<void>(0x032791f8u, self);
                                }
                                return;
                            } else {
                                botw::abi::call<void>(0x032790e4u, self);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}

u32 helper_ai_025f8d44(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_1 != nullptr) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        u32 val_12 = 0u;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            const u32 res_2 = botw::abi::call<u32>(0x030e7bf0u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_12 = res_2;
        } else {
            const u32 res_3 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
            auto* ptr_res_4 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u)));
            if (!(ptr_res_4 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f310cu;
                }
                const u32 res_7 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
                void* ptr_val_8 = ptr_res_4;
                if (!(res_7 != 0u)) {
                    ptr_val_8 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
            }
            u32 val_11 = 0u;
            if (res_3 == 0u) {
                const u32 res_9 = botw::abi::call<u32>(0x030e7bf0u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                val_11 = res_9;
            } else {
                botw::abi::call<void>(0x030bb69cu, res_3);
                const u32 res_10 = botw::abi::call<u32>(0x030e7bf0u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                val_11 = res_10;
            }
            val_12 = val_11;
        }
        return val_12;
    } else {
        return 0u;
    }
}

u32 helper_ai_02701ec8(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x110u));
    if (res_1 != 0u) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x114u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        u32 val_11 = 0u;
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            const u32 res_3 = botw::abi::call<u32>(0x024b3170u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_11 = res_3;
        } else {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x110u)));
            auto* ptr_res_5 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x110u)),
                static_cast<u32>(fieldAt<be<u32>>(self, 0x114u)));
            if (!(ptr_res_5 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1011a2a8u;
                }
                const u32 res_6 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
                void* ptr_val_7 = ptr_res_5;
                if (!(res_6 != 0u)) {
                    ptr_val_7 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
            }
            u32 val_10 = 0u;
            if (res_4 == 0u) {
                const u32 res_8 = botw::abi::call<u32>(0x024b3170u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                val_10 = res_8;
            } else {
                botw::abi::call<void>(0x030bb69cu, res_4);
                const u32 res_9 = botw::abi::call<u32>(0x024b3170u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                val_10 = res_9;
            }
            val_11 = val_10;
        }
        return val_11;
    } else {
        return 0u;
    }
}

void helper_ai_02816e40(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2817228u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013d49cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1013d2b0u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 res_4 = botw::abi::call<u32>(0x031271f0u);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x1013d490u>("IgniteActor");
                botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      res_4, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                      0xffffffffu);
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1013d488u>("\347\231\272\345\260\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x28172c4u, 0u);
    return;
}

void helper_ai_0281b01c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x02c1a484u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x281b3b4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x38u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013de7cu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013de88u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x88u), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013de98u>("AfterImage1Pos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x94u), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013dea8u>("MoveDstPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0xa0u), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(self, 0x40u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013deb4u>("CurrentFrame");
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(ftmp_2));
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1013dec4u>(
            "\343\202\271\343\203\255\343\203\274\346\231\202\347\247\273\345\213\225"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x281b450u, 0u);
    return;
}

void helper_ai_026425c0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 5u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26434f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fe2fcu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fe314u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fe308u>("\350\241\235\346\222\203\346\263\242"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fe2ecu;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xea4u)) | 0x2000u);
                fieldAt<be<u32>>(ptr_val_4, 0xea4u) = tmp_6;
            }
        }
    }
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2643590u, 0u);
    return;
}

void helper_ai_0269fdcc(u32 self, u32 param_b, u32 param_c, void* param_d, void* param_e,
                        void* param_f) {
    if (static_cast<s32>(param_b) != 2) {
        if (static_cast<s32>(param_b) != 1) {
            virtualCall<void>(param_d, 0x4u, 1u, (self + 0x50u));
            virtualCall<void>(param_e, 0x4u, 1u, (self + 0x58u));
            virtualCall<void>(param_f, 0x4u, 1u, (self + 0x60u));
        } else {
            if (static_cast<s32>(param_c) != 2) {
                virtualCall<void>(param_d, 0x4u, 1u, (self + 0x50u));
                virtualCall<void>(param_e, 0x4u, 1u, (self + 0x58u));
                virtualCall<void>(param_f, 0x4u, 1u, (self + 0x60u));
            } else {
                virtualCall<void>(param_d, 0x4u, 1u, (self + 0x58u),
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(param_d, 0x4u)), 0x14u)));
                virtualCall<void>(param_e, 0x4u, 1u, (self + 0x60u));
                virtualCall<void>(param_f, 0x4u, 1u, (self + 0x50u));
            }
        }
    } else {
        if (param_c != 0u) {
            virtualCall<void>(param_d, 0x4u, 1u, (self + 0x50u));
            virtualCall<void>(param_e, 0x4u, 1u, (self + 0x58u));
            virtualCall<void>(param_f, 0x4u, 1u, (self + 0x60u));
        } else {
            virtualCall<void>(param_d, 0x4u, 1u, (self + 0x60u));
            virtualCall<void>(param_e, 0x4u, 1u, (self + 0x50u));
            virtualCall<void>(param_f, 0x4u, 1u, (self + 0x58u));
        }
    }
    return;
}

u32 helper_ai_0273d934(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_1 != nullptr) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        u32 val_10 = 0u;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            const u32 res_2 = botw::abi::call<u32>(0x02d3ec34u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_10 = res_2;
        } else {
            const u32 res_3 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
            auto* ptr_res_4 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u)));
            if (!(ptr_res_4 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x101215c0u;
                }
                const u32 res_5 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
                void* ptr_val_6 = ptr_res_4;
                if (!(res_5 != 0u)) {
                    ptr_val_6 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_6);
            }
            u32 val_9 = 0u;
            if (res_3 == 0u) {
                const u32 res_7 = botw::abi::call<u32>(0x02d3ec34u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                val_9 = res_7;
            } else {
                botw::abi::call<void>(0x030bb69cu, res_3);
                const u32 res_8 = botw::abi::call<u32>(0x02d3ec34u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                val_9 = res_8;
            }
            val_10 = val_9;
        }
        return val_10;
    } else {
        return 0u;
    }
}

u32 helper_ai_027423e0(void* self, void* param_b, void* param_c, void* param_d) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_d, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_1;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(param_d, 0x8u));
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(param_d, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const f32 ftmp_8 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))));
    const f32 ftmp_15 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_15);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
    const u32 res_16 = botw::abi::call<u32>(0x02b680ecu, tmp_5, param_c, local_buf.ptr(),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                            0xffffffffu, static_cast<f32>(-1.0f));
    if (res_16 == 0u) {
        const f32 fres_17 = botw::abi::call<f32>(
            0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), param_c);
        if (!(static_cast<f64>(fres_17) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) {
            return 0u;
        } else {
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_21);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_23);
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_25);
            return 1u;
        }
    } else {
        const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_27);
        const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_29);
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_31);
        return 1u;
    }
}

u32 helper_ai_0287f72c(void* self) {
    botw::GuestLocal<LocalStorage<0x40u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_13;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_14);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_8;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_16;
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_17) - static_cast<f64>(ftmp_19)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_20)));
    const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_24;
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_21) - static_cast<f64>(ftmp_9)));
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_25;
    const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_23;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_26);
    const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_28);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_30);
    if (static_cast<f64>(
            static_cast<f32>(((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                                static_cast<f64>(ftmp_28)))))) >
        static_cast<f64>(0.0f)) {
        if (!(static_cast<f64>(std::fabs(static_cast<f32>((
                  (static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>((-(
                           (static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            ((static_cast<f64>(ftmp_26) *
                                                              static_cast<f64>(ftmp_26)) +
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(ftmp_28) *
                                                                 static_cast<f64>(ftmp_28))))))))) *
                                static_cast<f64>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(
                                         ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                          static_cast<f64>(
                                              static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                               static_cast<f64>(ftmp_28))))))))))) *
                            static_cast<f64>(static_cast<f32>(
                                ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                                   static_cast<f64>(ftmp_28))))))) -
                           static_cast<f64>(3.0f))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(
                               (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                                static_cast<f64>(ftmp_28))))))))) *
                           static_cast<f64>(0.5f))))) *
                   static_cast<f64>(static_cast<f32>(
                       ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                          static_cast<f64>(ftmp_28))))))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x50u))))))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))) {
            return 1u;
        } else {
            if (!(static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                (-((static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_26) *
                                                         static_cast<f64>(ftmp_26)) +
                                                        static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(ftmp_28) *
                                                            static_cast<f64>(ftmp_28))))))))) *
                                        static_cast<f64>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_26) *
                                                         static_cast<f64>(ftmp_26)) +
                                                        static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(ftmp_28) *
                                                            static_cast<f64>(ftmp_28))))))))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                              static_cast<f64>(ftmp_28))))))) -
                                   static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            ((static_cast<f64>(ftmp_26) *
                                                              static_cast<f64>(ftmp_26)) +
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(ftmp_28) *
                                                                 static_cast<f64>(ftmp_28))))))))) *
                                static_cast<f64>(0.5f))))) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                               static_cast<f64>(ftmp_28))))))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x50u)))))) <
                  static_cast<f64>(0.0f))) {
                return 2u;
            } else {
                return 0u;
            }
        }
    } else {
        if (!(static_cast<f64>(std::fabs(static_cast<f32>(
                  ((static_cast<f64>(0.0f) *
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                           static_cast<f64>(ftmp_28))))))) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x50u))))))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))) {
            return 1u;
        } else {
            if (!(static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(0.0f) *
                        static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_28) *
                                                               static_cast<f64>(ftmp_28))))))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x50u)))))) <
                  static_cast<f64>(0.0f))) {
                return 2u;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02908f18(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10161180u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const f32 fres_3 = virtualCall<f32>(tmp_1, 0xe8u, 138u);
        u32 val_4 = 0u;
        if (!(!(static_cast<f64>(fres_3) < static_cast<f64>(1.0f)))) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    if (val_5 == 0u) {
        const u32 res_6 = botw::abi::call<u32>(0x02908e30u, self);
        if (res_6 == 0u) {
            const u32 res_7 = botw::abi::call<u32>(0x027fcc30u, self);
            return res_7;
        } else {
            botw::abi::call<void>(0x027fcf04u, self, 8u, 1u);
            const u32 res_8 = botw::abi::call<u32>(
                0x0370f0d8u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x42u, 0xau);
            if (!(res_8 == 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10161178u>("Hang");
                botw::abi::call<void>(0x0339bd18u, tmp_1);
            }
            return 1u;
        }
    } else {
        return 0u;
    }
}

u32 helper_ai_02d39ddc(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x390u)) == 0u) {
                    return 0u;
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101e2a90u>("\346\256\265\345\267\256\347\231\273\343\202\212");
                    const u32 res_12 = botw::abi::call<u32>(
                        0x037b83f0u, static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x390u)),
                        local_buf.ptr());
                    return res_12;
                }
            }
        }
    }
}

u32 helper_ai_02d3b438(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101e2d7cu>("method");
                botw::abi::call<void>(0x030e3a98u);
                virtualCall<void>(ptr_val_8, 0xe8u, 306u);
                return 1u;
            }
        }
    }
}

u32 helper_ai_02d3d8cc(void* self) {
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_8, 0xe8u, 181u);
                u32 val_13 = 0u;
                if (!(res_10 == 0u)) {
                    const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 212u);
                    u32 val_12 = 0u;
                    if (!(res_11 == 0u)) {
                        val_12 = 1u;
                    }
                    val_13 = val_12;
                }
                return (val_13 & 0xffu);
            }
        }
    }
}

u32 helper_ai_02d40894(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x390u)) == 0u) {
                    return 0u;
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101e2a48u>("\343\202\210\343\201\230\347\231\273\343\202\212"
                                               "\351\243\233\343\201\263\343\201\244\343\201\215");
                    const u32 res_12 = botw::abi::call<u32>(
                        0x037b83f0u, static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x390u)),
                        local_buf.ptr());
                    return res_12;
                }
            }
        }
    }
}

u32 helper_ai_02d40adc(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x390u)) == 0u) {
                    return 0u;
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101e2a68u>(
                        "\343\201\266\343\202\211\344\270\213\343\201\214\343\202\212\343\201\213"
                        "\343\202\211\343\201\256\343\202\210\343\201\230\347\231\273\343\202\212");
                    const u32 res_12 = botw::abi::call<u32>(
                        0x037b83f0u, static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x390u)),
                        local_buf.ptr());
                    return res_12;
                }
            }
        }
    }
}

u32 helper_ai_02d40c20(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x390u)) == 0u) {
                    return 0u;
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101e298cu>(
                        "\345\260\217\346\256\265\345\267\256\343\202\210\343\201\230\347\231\273"
                        "\343\202\212\345\243\201\343\201\244\343\201\213\343\201\277");
                    const u32 res_12 = botw::abi::call<u32>(
                        0x037b83f0u, static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x390u)),
                        local_buf.ptr());
                    return res_12;
                }
            }
        }
    }
}

void helper_ai_025909e4(void* self) {
    botw::GuestLocal<LocalStorage<0x6dcu>> local_buf;
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 tmp_3 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xffffffffu;
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = 0xffffffffu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = 0u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(1.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 2u;
    fieldAt<u8>(local_buf.ptr(), 0x40u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(1.0f);
    botw::abi::call<void>(0x0294caa0u, tmp_2, tmp_3,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    const u32 tmp_5 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_5;
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_6;
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_7;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 0x20u,
                          0x34u, 0x259134cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6d4u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7b54u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e7b4cu>("\346\272\226\345\202\231"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 0x20u,
                          0x34u, 0x25913e8u, 0u);
    return;
}

void helper_ai_02634754(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0344f5c4u);
    }
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fbfd0u;
        ptr_val_5 = tmp_3;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                const u32 tmp_7 =
                    ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xea4u)) & 0xffffdfffu) &
                     0xfffffff7u);
                fieldAt<be<u32>>(ptr_val_5, 0xea4u) = tmp_7;
            }
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2635384u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fbfe4u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fbfe0u>("\345\243\201"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2635420u, 0u);
    return;
}

void helper_ai_0267cef4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x3cu));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)));
            auto* ptr_res_4 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)));
            if (!(ptr_res_4 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x10107f68u;
                }
                const u32 res_6 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
                void* ptr_val_7 = ptr_res_4;
                if (!(res_6 != 0u)) {
                    ptr_val_7 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
            }
            if (res_3 == 0u) {
                botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_3);
                botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    return;
}

void helper_ai_026d83bc(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10114bdcu>("\346\260\264\344\270\255");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x10114be4u>("\346\260\264\344\270\212");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_2 == 0u) {
            f32 fval_3 = 0.0f;
            if (!(((~(static_cast<u32>(
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                      0xffffffffu)) +
                   static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                   ((static_cast<u64>(static_cast<u32>(
                         fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
                     0xffffffffull) >>
                    32)) == 0u)) {
                fval_3 = static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))));
            }
            const char* child_name_4 = rodataStr<0x10114bdcu>("\346\260\264\344\270\255");
            if (!(static_cast<f64>(fval_3) >
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
                child_name_4 = rodataStr<0x10114be4u>("\346\260\264\344\270\212");
            }
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_4,
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_b));
        } else {
            f32 fval_5 = 0.0f;
            if (!(((~(static_cast<u32>(
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                      0xffffffffu)) +
                   static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                   ((static_cast<u64>(static_cast<u32>(
                         fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
                     0xffffffffull) >>
                    32)) == 0u)) {
                fval_5 = static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))));
            }
            if (!(!(static_cast<f64>(fval_5) >
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))))) {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x10114bdcu>("\346\260\264\344\270\255"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_b));
            }
        }
    } else {
        f32 fval_6 = 0.0f;
        if (!(((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                  0xffffffffu)) +
               static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
               ((static_cast<u64>(static_cast<u32>(
                     fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
                 0xffffffffull) >>
                32)) == 0u)) {
            fval_6 = static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))));
        }
        if (!(static_cast<f64>(fval_6) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x10114be4u>("\346\260\264\344\270\212"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_b));
        }
    }
    return;
}

void helper_ai_0273a568(void* self) {
    botw::GuestLocal<LocalStorage<0x6a4u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, 0x60u))) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu));
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)) -
                           static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)));
        const u32 res_3 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_3) * static_cast<u64>(tmp_2)) >> 32) + tmp_1) ^
             0x80000000u);
        const f32 ftmp_6 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x58u) = static_cast<f32>(ftmp_6);
    } else {
        const u32 tmp_10 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_10;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_13 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x58u) = static_cast<f32>(ftmp_13);
    }
    botw::abi::call<void>(0x0273a46cu, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x273b790u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x101211c8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101211d4u>("\350\277\221\343\201\245\343\201\215"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x273b82cu, 0u);
    return;
}

u32 helper_ai_027ba144(void* self, void* param_b, u32 param_c) {
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u, param_b, param_c);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048624cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048624cu>() = 1u;
        botw::global_at<be<u32>, 0x104864acu>() = 0x10130d5cu;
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
                const u32 res_5 = virtualCall<u32>(ptr_res_1, 0x1cu, 6u);
                if (res_5 > 3u) {
                    return 0u;
                } else {
                    const u32 res_6 = virtualCall<u32>(ptr_res_1, 0x1cu, 35u);
                    botw::abi::call<void>(0x0378dc60u, param_c, res_6);
                    if (rawPtr(fieldAt<gptr<void>>(self, 0x38u)) == nullptr) {
                        return 0u;
                    } else {
                        auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
                        const f32 ftmp_8 = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0xa18u));
                        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_8);
                        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0xa28u));
                        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_10);
                        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0xa38u));
                        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_12);
                        return 1u;
                    }
                }
            }
        }
    }
}

u32 helper_ai_0285c088(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048d710u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048d710u>() = 1u;
        botw::global_at<be<u32>, 0x1048d714u>() = 0x10147b9cu;
    }
    if (param_b != 0x1048d714u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048d610u>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048d610u>() = 1u;
            botw::global_at<be<u32>, 0x1048d614u>() = 0x10147b7cu;
        }
        u32 val_3 = 0u;
        if (param_b != 0x1048d614u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048a240u>()) != 0u)) {
                botw::global_at<be<u32>, 0x1048a240u>() = 1u;
                botw::global_at<be<u32>, 0x1048b98cu>() = 0x10147b6cu;
            }
            u32 val_2 = 0u;
            if (param_b != 0x1048b98cu) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
                    botw::global_at<be<u32>, 0x10486e88u>() = 0x10147b5cu;
                }
                u32 val_1 = 0u;
                if (param_b != 0x10486e88u) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                        botw::global_at<be<u32>, 0x10486d38u>() = 0x10147b4cu;
                    }
                    val_1 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                              (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                             0xffu);
                } else {
                    val_1 = 1u;
                }
                val_2 = val_1;
            } else {
                val_2 = 1u;
            }
            val_3 = (val_2 & 0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_028aa474(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10154a10u>("\345\274\223\350\243\205\345\202\231");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 != 0u)) {
        void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
            botw::global_at<be<u32>, 0x10487aa0u>() = 0x10154998u;
            ptr_val_5 = tmp_3;
        }
        if (!(ptr_val_5 == nullptr)) {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
            if (!(res_6 == 0u)) {
                if (!(ptr_val_5 == nullptr)) {
                    const u32 tmp_7 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_5, 0xea4u)) & 0xfffffffdu);
                    fieldAt<be<u16>>(ptr_val_5, 0xea4u) = static_cast<u16>(tmp_7);
                }
            }
        }
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28ab284u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10154a1cu>("IsAttackPatternFixed");
        botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10154a10u>("\345\274\223\350\243\205\345\202\231"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28ab320u, 0u);
    }
    return;
}

void helper_ai_028aaa4c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10154a34u>("\345\260\217\345\211\243\350\243\205\345\202\231");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 != 0u)) {
        void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
            botw::global_at<be<u32>, 0x10487aa0u>() = 0x10154998u;
            ptr_val_5 = tmp_3;
        }
        if (!(ptr_val_5 == nullptr)) {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
            if (!(res_6 == 0u)) {
                if (!(ptr_val_5 == nullptr)) {
                    const u32 tmp_7 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_5, 0xea4u)) | 0x2u);
                    fieldAt<be<u16>>(ptr_val_5, 0xea4u) = static_cast<u16>(tmp_7);
                }
            }
        }
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28ab284u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10154a44u>("IsAttackPatternFixed");
        botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10154a34u>("\345\260\217\345\211\243\350\243\205\345\202\231"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28ab320u, 0u);
    }
    return;
}

void helper_ai_028aab8c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10154a5cu>("\345\244\247\345\211\243\350\243\205\345\202\231");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 != 0u)) {
        void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
            botw::global_at<be<u32>, 0x10487aa0u>() = 0x10154998u;
            ptr_val_5 = tmp_3;
        }
        if (!(ptr_val_5 == nullptr)) {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
            if (!(res_6 == 0u)) {
                if (!(ptr_val_5 == nullptr)) {
                    const u32 tmp_7 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_5, 0xea4u)) & 0xfffffffdu);
                    fieldAt<be<u16>>(ptr_val_5, 0xea4u) = static_cast<u16>(tmp_7);
                }
            }
        }
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28ab284u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10154a6cu>("IsAttackPatternFixed");
        botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10154a5cu>("\345\244\247\345\211\243\350\243\205\345\202\231"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28ab320u, 0u);
    }
    return;
}

void helper_ai_028aaccc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10154a84u>("\346\247\215\350\243\205\345\202\231");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 != 0u)) {
        void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
            botw::global_at<be<u32>, 0x10487aa0u>() = 0x10154998u;
            ptr_val_5 = tmp_3;
        }
        if (!(ptr_val_5 == nullptr)) {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
            if (!(res_6 == 0u)) {
                if (!(ptr_val_5 == nullptr)) {
                    const u32 tmp_7 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_val_5, 0xea4u)) & 0xfffffffdu);
                    fieldAt<be<u16>>(ptr_val_5, 0xea4u) = static_cast<u16>(tmp_7);
                }
            }
        }
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28ab284u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10154a90u>("IsAttackPatternFixed");
        botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10154a84u>("\346\247\215\350\243\205\345\202\231"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28ab320u, 0u);
    }
    return;
}

void helper_ai_028bf8a0(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x10157534u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x10157548u>("WearFlame");
                const u32 res_4 = botw::abi::call<u32>(0x02488de4u, ptr_val_2, local_buf.ptr());
                u32 val_7 = 1u;
                if (!(res_4 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x10157554u>("DrawingFlame");
                    const u32 res_5 = botw::abi::call<u32>(
                        0x02488de4u, ptr_val_2, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    u32 val_6 = 1u;
                    if (!(res_5 != 0u)) {
                        val_6 = 0u;
                    }
                    val_7 = val_6;
                }
                if (!(val_7 == 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                    fieldAt<u8>(self, 0x43u) = static_cast<u8>(1u);
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                        rodataStr<0x10157548u>("WearFlame");
                    botw::abi::call<void>(0x02488b20u, ptr_val_2,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    botw::abi::call<void>(0x02488680u, ptr_val_2,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) & 0x1u) == 0u)) {
                        botw::abi::call<void>(0x0248730cu, ptr_val_2, 1u, 0u, 0u);
                    }
                    const u32 tmp_9 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) | 0x80000u);
                    fieldAt<be<u32>>(ptr_val_2, 0xf00u) = tmp_9;
                }
            }
        }
    }
    return;
}

u32 helper_ai_02d3b57c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101e2d8cu;
                botw::abi::call<void>(0x030e3a98u);
                return (((~((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x854u)) & 0x200u) +
                            0xffffffffu)) +
                         (static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x854u)) & 0x200u) +
                         ((static_cast<u64>(
                               (static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x854u)) & 0x200u)) +
                           0xffffffffull) >>
                          32)) &
                        0xffu);
            }
        }
    }
}

u32 helper_ai_02d3be6c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101e2e00u>("isGroundForEvent");
                botw::abi::call<void>(0x030e3a98u);
                const u32 res_13 = virtualCall<u32>(ptr_val_8, 0xe8u, 261u);
                return res_13;
            }
        }
    }
}

u32 helper_ai_02d4315c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (param_b != 0x10486324u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486330u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486330u>() = 1u;
            botw::global_at<be<u32>, 0x10486334u>() = 0x101e2924u;
        }
        u32 val_3 = 0u;
        if (param_b != 0x10486334u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
                botw::global_at<be<u32>, 0x10485ce4u>() = 0x101e28e4u;
            }
            u32 val_2 = 0u;
            if (param_b != 0x10485ce4u) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
                }
                u32 val_1 = 0u;
                if (param_b != 0x10485cdcu) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd0u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd0u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cd4u>() = 0x101e27e4u;
                    }
                    val_1 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10485cd4u))) << 27u) |
                              (static_cast<u32>(std::countl_zero((param_b ^ 0x10485cd4u))) >> 5u)) &
                             0xffu);
                } else {
                    val_1 = 1u;
                }
                val_2 = val_1;
            } else {
                val_2 = 1u;
            }
            val_3 = (val_2 & 0xffu);
        } else {
            val_3 = 1u;
        }
        return (val_3 & 0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_0271c160(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271c930u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011cd84u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011cdb0u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<u8>(tmp_2, 0x0u)), local_buf.ptr(), 0xffffffffu);
    u32 val_4 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) == 0u)) {
        u32 val_3 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
              0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011cd90u>("IsKeepDisableDraw");
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (val_4 & 0xffu), local_buf.ptr(), 0xffffffffu);
    virtualCall<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011cda4u>("\343\203\257\343\203\274\343\203\227"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271c9ccu, 0u);
    return;
}

u32 helper_ai_02746618(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, param_b);
    if (ptr_res_1 == nullptr) {
        return 0u;
    } else {
        botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(ptr_res_1) + 0x198u));
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x1fcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x200u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x204u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_4;
        botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(ptr_res_1) + 0x198u));
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_7);
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_5);
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_9);
        auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_12 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_12);
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_11, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
        const f32 ftmp_18 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(ftmp_14))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(ftmp_15))));
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(tmp_11, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_20);
        const f32 fres_26 = botw::abi::call<f32>(0x04210d48u, static_cast<f32>(0.785398185f));
        if (static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_5)) +
                                  static_cast<f64>(ftmp_18)))) < static_cast<f64>(fres_26)) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

void helper_ai_0282818c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    if (static_cast<s32>(tmp_2) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
            botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0u);
        }
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)));
        auto* ptr_res_4 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)));
        if (!(ptr_res_4 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1013fa68u;
            }
            const u32 res_7 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
            void* ptr_val_8 = ptr_res_4;
            if (!(res_7 != 0u)) {
                ptr_val_8 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
        }
        if (res_3 == 0u) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0u);
            }
        } else {
            botw::abi::call<void>(0x030bb69cu, res_3);
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0u);
            }
        }
    }
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void helper_ai_02875898(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x74u));
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    if (static_cast<s32>(tmp_1) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        botw::abi::call<void>(0x026a8834u, self);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)));
        auto* ptr_res_3 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x74u)));
        u32 val_7 = 0u;
        if (!(ptr_res_3 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014b384u;
            }
            const u32 res_4 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u);
            void* ptr_val_5 = ptr_res_3;
            if (!(res_4 != 0u)) {
                ptr_val_5 = nullptr;
            }
            const u32 res_6 = botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_5);
            val_7 = res_6;
        }
        if (res_2 == 0u) {
            if (!(val_7 == 0u)) {
                botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0u);
            }
        } else {
            botw::abi::call<void>(0x030bb69cu, res_2);
            if (!(val_7 == 0u)) {
                botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0u);
            }
        }
        botw::abi::call<void>(0x026a8834u, self);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    }
    return;
}

void helper_ai_02909870(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10161210u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_8 = 0u;
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10161208u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_8 = val_3;
    } else {
        const u32 res_4 = virtualCall<u32>(self, 0xcu, 33u);
        u32 val_7 = 1u;
        if (!(res_4 == 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10161208u;
            const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_6 = 1u;
            if (!(res_5 != 0u)) {
                val_6 = 0u;
            }
            val_7 = val_6;
        }
        val_8 = val_7;
    }
    if (val_8 == 0u) {
        const u32 res_9 = virtualCall<u32>(self, 0xcu, 37u);
        if (!(res_9 == 0u)) {
            botw::abi::call<void>(0x0290959cu, self);
        }
        return;
    } else {
        const u32 res_10 = botw::abi::call<u32>(
            0x0370f0d8u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x42u, 0xau);
        if (res_10 != 0u) {
            botw::abi::call<void>(0x027fc0f0u, self);
            return;
        } else {
            botw::abi::call<void>(0x02909178u, self);
            return;
        }
    }
}

u32 helper_ai_025672c8(u32 self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e1688u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_12 = 0u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x100e1698u>(
            "\350\210\210\345\221\263\345\257\276\350\261\241\347\231\272\350\246\213");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_11 = 0u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100e1678u>("\345\270\260\351\202\204");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_10 = 0u;
            if (!(res_3 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                    rodataStr<0x100e16acu>("\343\201\265\343\202\212\345\220\221\343\201\215");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                u32 val_9 = 0u;
                if (!(res_4 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x100e1680u>("\351\200\203\350\265\260");
                    const u32 res_5 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    u32 val_8 = 0u;
                    if (!(res_5 != 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x100e16bcu>("\343\203\200\343\203\241\343\203\274\343\202"
                                                   "\270\351\200\203\350\265\260");
                        const u32 res_6 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        u32 val_7 = 0u;
                        if (!(res_6 != 0u)) {
                            val_7 = 1u;
                        }
                        val_8 = val_7;
                    }
                    val_9 = val_8;
                }
                val_10 = val_9;
            }
            val_11 = val_10;
        }
        val_12 = val_11;
    }
    return (val_12 & 0xffu);
}

u32 helper_ai_025c5808(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == nullptr) {
        return 0u;
    } else {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
        fieldAt<gptr<void>>(local_buf.ptr(), 0x14u) = tmp_1;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x101b1314u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        if (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x1d0u)) == 0u) {
            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
            return 0u;
        } else {
            const u32 res_3 = botw::abi::call<u32>(
                0x03180344u,
                static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_2) + 0x1d0u), 0x0u)),
                local_buf.ptr());
            if (res_3 == 0u) {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                return 0u;
            } else {
                const u32 res_4 =
                    virtualCall<u32>(self, 0xcu, 44u, (res_3 + 0x7cu), (res_3 + 0x4u), 0u);
                if (res_4 == 0u) {
                    botw::abi::call<void>(0x025c5248u, param_b, res_3);
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                    return 1u;
                } else {
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                    return 0u;
                }
            }
        }
    }
}

void helper_ai_0282c4b8(void* self) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x282cbb8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    botw::abi::call<void>(0x0282bedcu, local_buf.ptr(), self);
    const u32 tmp_1 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(self, 0x54u) = tmp_1;
    const u32 tmp_6 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(self, 0x58u) = tmp_6;
    const u32 tmp_9 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_2);
    fieldAt<be<u32>>(self, 0x5cu) = tmp_9;
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_7);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_4);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x101402d0u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0xffffffffu);
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) +
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x101402dcu;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_17);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_11);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101402c8u>("\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x282cc54u, 0u);
    return;
}

void helper_ai_02852e70(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_7);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_9;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x4u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_10;
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x8u));
    const f32 ftmp_16 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_11));
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_12));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_16);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_13;
    const f32 ftmp_24 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(ftmp_7));
    const f32 ftmp_26 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
              static_cast<f64>(ftmp_7))) *
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
              static_cast<f64>(ftmp_7)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
              static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18))))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
    f32 fval_34 = ftmp_24;
    f32 fval_35 = ftmp_11;
    f32 fval_36 = ftmp_26;
    f32 fval_37 = ftmp_16;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                      static_cast<f64>(ftmp_7))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                      static_cast<f64>(ftmp_7)))) +
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) *
                                                       static_cast<f64>(ftmp_18))))))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))))) *
                        static_cast<f64>(ftmp_26)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_32 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))))) *
                        static_cast<f64>(ftmp_26)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_32);
        fval_34 = ftmp_32;
        fval_35 = ftmp_28;
        fval_36 = static_cast<f32>(
            static_cast<f64>(ftmp_26) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))))) *
                        static_cast<f64>(ftmp_26)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_26)))) *
                    static_cast<f64>(0.5f))))));
        fval_37 = ftmp_30;
    }
    f32 fval_40 = static_cast<f32>(static_cast<f64>(fval_36) *
                                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                       rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) < static_cast<f64>(0.0f))) {
        f32 fval_39 = 0.0f;
        if (!(static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_36) -
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(fval_36) *
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) {
            f32 fval_38 =
                static_cast<f32>(static_cast<f64>(fval_36) -
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(fval_36) *
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))));
            if (!(!(static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(fval_36) -
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(fval_36) *
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))))) >
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))))) {
                fval_38 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
            }
            fval_39 = static_cast<f32>(static_cast<f64>(fval_36) - static_cast<f64>(fval_38));
        } else {
            fval_39 = static_cast<f32>(static_cast<f64>(fval_36) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        }
        fval_40 = fval_39;
    }
    f32 fval_41 = fval_40;
    if (!(!(static_cast<f64>(fval_40) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) {
        fval_41 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    }
    const f32 ftmp_48 = static_cast<f32>(static_cast<f64>(fval_37) * static_cast<f64>(fval_41) +
                                         static_cast<f64>(fval_35));
    const f32 ftmp_49 = static_cast<f32>(static_cast<f64>(1.0f) * static_cast<f64>(fval_41) +
                                         static_cast<f64>(1.0f));
    const f32 ftmp_50 = static_cast<f32>(
        ((static_cast<f64>(fval_41) * static_cast<f64>(fval_34)) +
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_48);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_49);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_50);
    return;
}

f32 helper_ai_02d3d370(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 1.0f;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 1.0f;
        } else {
            if (ptr_val_7 == nullptr) {
                return 1.0f;
            } else {
                const u32 res_10 = botw::abi::call<u32>(0x02d33cbcu);
                if (res_10 == 0u) {
                    return 1.0f;
                } else {
                    if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e4u)) >> 17u) & 0x1u) ==
                        0u) {
                        return 1.0f;
                    } else {
                        void* ptr_val_11 = rawPtr(fieldAt<gptr<void>>(
                            rawPtr(fieldAt<gptr<void>>(
                                rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                            0x244u));
                        if (!(static_cast<u32>(fieldAt<be<u32>>(
                                  rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                  0x240u)) <= 0x15u)) {
                            ptr_val_11 =
                                (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(
                                         rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                     0x244u))) +
                                 0x54u);
                        }
                        return static_cast<f32>(fieldAt<be<f32>>(
                            rawPtr(fieldAt<gptr<void>>(ptr_val_11, 0x0u)), 0x28cu));
                    }
                }
            }
        }
    }
}

void helper_ai_024c922c(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    if (!(((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) >> 2u) & 0x1u) != 0u)) {
        const u32 res_1 = botw::abi::call<u32>(0x024c89f4u);
        if (!(res_1 != 0u)) {
            const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10463190u>());
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_2;
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (!((res_3 ^ 0x1u) != 0u)) {
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x24c9bacu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
                botw::abi::call<void>(0x024c6b10u, self);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100c8808u;
                const u32 res_4 = botw::abi::call<u32>(0x02b62ba8u);
                botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      res_4, local_buf.ptr(), 0xffffffffu);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x100c8814u>("ForceNotice");
                botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      1u, local_buf.ptr(), 0xffffffffu);
                botw::abi::call<void>(0x037b8284u, self,
                                      static_cast<u32>(botw::global_at<be<u32>, 0x10463198u>()),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) | 0x320u);
                fieldAt<be<u32>>(self, 0x1acu) = tmp_6;
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x24c9c48u, 0u);
            }
        }
    }
    return;
}

void helper_ai_028dde60(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015a5d0u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_7 =
                    ((static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xea4u)) & 0xff7fu) | 0x800u);
                fieldAt<be<u16>>(ptr_val_4, 0xea4u) = static_cast<u16>(tmp_7);
            }
        }
    }
    const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u16>>(self, 0x90u)) | 0x1u);
    fieldAt<be<u16>>(self, 0x90u) = static_cast<u16>(tmp_8);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0c98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1015a71cu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1015a728u>("\350\220\275\351\233\267\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0d34u, 0u);
    return;
}

void helper_ai_0296b2b0(void* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0u)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0u)) {
            const u32 tmp_1 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u));
            const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
            const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_4;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_3;
            const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_5;
            botw::abi::call<void>(0x0398749cu, tmp_1,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_7;
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
            auto* tmp_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_8;
            const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
            const f32 ftmp_14 = static_cast<f32>(
                static_cast<f64>(3.0f) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x274u))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.0f);
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
            const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(static_cast<f32>(
                static_cast<f64>(ftmp_16) -
                static_cast<f64>((
                    (static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_14)) >= 0.0)
                        ? static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_14)))
                        : static_cast<f64>(0.0f)))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(static_cast<f32>(
                static_cast<f64>((
                    (static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_14)) >= 0.0)
                        ? static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_14)))
                        : static_cast<f64>(0.0f))) +
                static_cast<f64>((
                    (static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_14)) >= 0.0)
                        ? static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                            static_cast<f64>(ftmp_14)))
                        : static_cast<f64>(0.0f)))));
            botw::abi::call<void>(0x03be18b8u, tmp_18);
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x8u, 8u, local_buf.ptr());
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x8u, 6u,
                              static_cast<f32>(ftmp_14));
        }
    }
    return;
}

void helper_ai_02d39568(void* self, void* param_b) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
        return;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
            return;
        } else {
            if (ptr_val_7 == nullptr) {
                virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
                return;
            } else {
                virtualCall<void>(ptr_val_7, 0xe8u, 285u, param_b);
                return;
            }
        }
    }
}

void helper_ai_02d3a418(void* self, void* param_b) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
        return;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
            return;
        } else {
            if (ptr_val_7 == nullptr) {
                virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
                return;
            } else {
                virtualCall<void>(ptr_val_7, 0xe8u, 281u, param_b);
                return;
            }
        }
    }
}

void helper_ai_02d3a54c(void* self, void* param_b) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
        return;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
            return;
        } else {
            if (ptr_val_7 == nullptr) {
                virtualCall<void>(param_b, 0x4u, 3u, 0x10549fecu);
                return;
            } else {
                virtualCall<void>(ptr_val_7, 0xe8u, 282u, param_b);
                return;
            }
        }
    }
}

u32 helper_ai_02d3bc04(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101e2ddcu>("isBgCrossFoot");
                botw::abi::call<void>(0x030e3a98u);
                return (static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x8ecu)) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3bd38(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101e2decu>("isBgCrossSlideFoot");
                botw::abi::call<void>(0x030e3a98u);
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x8ecu)) >> 2u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3bfac(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101e2e14u>("isHitRoof");
                botw::abi::call<void>(0x030e3a98u);
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x8ecu)) >> 7u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3c4f8(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101e2e60u>("isOnRaft");
                botw::abi::call<void>(0x030e3a98u);
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x894u)) >> 9u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3c62c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101e2e6cu>("isOnIceMakerBlock");
                botw::abi::call<void>(0x030e3a98u);
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x894u)) >> 10u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3c8a0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101e2e98u>("isInWater");
                botw::abi::call<void>(0x030e3a98u);
                const u32 res_13 = botw::abi::call<u32>(0x02d33b04u);
                return res_13;
            }
        }
    }
}

u32 helper_ai_02d3cb08(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101e2ebcu>("isSlowStartInterval");
                botw::abi::call<void>(0x030e3a98u);
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x848u)) >> 15u) & 0x1u);
            }
        }
    }
}

void helper_ai_024e15ac(void* self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
    const f32 ftmp_8 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))));
    const f32 ftmp_9 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x4u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_13 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                         static_cast<f64>(ftmp_6));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_15;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_10;
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_21 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_16) * static_cast<f64>(ftmp_16)))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_18;
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    f32 fval_31 = ftmp_19;
    f32 fval_32 = ftmp_16;
    if (!(!(static_cast<f64>(ftmp_21) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_25 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))))) *
                        static_cast<f64>(ftmp_21)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_26 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))))) *
                        static_cast<f64>(ftmp_21)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))))) *
                        static_cast<f64>(ftmp_21)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_25);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_26);
        const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_27);
        fval_31 = ftmp_29;
        fval_32 = ftmp_27;
    }
    if (!(!(static_cast<f64>(fval_31) == static_cast<f64>(0.0f)))) {
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) ==
                static_cast<f64>(0.0f)))) {
            if (!(!(static_cast<f64>(fval_32) == static_cast<f64>(0.0f)))) {
                const u32 tmp_33 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df8u>());
                const u32 tmp_34 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df4u>());
                const u32 tmp_35 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dfcu>());
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_34;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_35;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_33;
            }
        }
    }
    botw::abi::call<void>(0x037d02b4u, param_b, local_buf.ptr(), 0x10549de8u, param_c);
    return;
}

void helper_ai_0264b008(void* self) {
    botw::abi::call<void>(0x02648e0cu, self);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ff410u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                botw::abi::call<void>(0x0264ac84u, self, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x58u), 1u);
                botw::abi::call<void>(0x0264ac84u, self, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x60u), 1u);
                botw::abi::call<void>(0x0264ac84u, self, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x68u), 1u);
                botw::abi::call<void>(0x0264ac84u, self, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x70u), 1u);
                botw::abi::call<void>(0x0264ac84u, self, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x78u), 1u);
                botw::abi::call<void>(0x0264ac84u, self, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x80u), 1u);
                botw::abi::call<void>(0x0264ac84u, self, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x88u), 1u);
                botw::abi::call<void>(0x0264ac84u, self, ptr_val_4,
                                      (reinterpret_cast<u8*>(self) + 0x90u), 1u);
            }
        }
    }
    return;
}

void helper_ai_026e7c80(void* self) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x26e8d88u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10117990u>("Power");
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(1.0f));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_7);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_4;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_9;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101179b0u>("TargetDir");
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_10;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101179a0u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10117998u>("\350\220\275\344\270\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x26e8e24u, 0u);
    return;
}

void helper_ai_026fae84(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 51u, param_c, param_c);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10119ee0u>("\345\215\261\351\231\272\345\233\236\351\201\277");
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_2 != 0u) {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10119ef0u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_3 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10119ed0u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (res_4 == 0u) {
                botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
                return;
            } else {
                if (res_1 < 4u) {
                    if (static_cast<s32>(res_1) != 2) {
                        botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
                        return;
                    } else {
                        const u32 tmp_6 =
                            (static_cast<u32>(fieldAt<be<u16>>(param_b, 0x8u)) | 0xfu);
                        fieldAt<be<u16>>(param_b, 0x8u) = static_cast<u16>(tmp_6);
                        return;
                    }
                } else {
                    if (res_1 <= 7u) {
                        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                        return;
                    } else {
                        if (res_1 != 0xau) {
                            if (static_cast<s32>(res_1) != 2) {
                                botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
                                return;
                            } else {
                                const u32 tmp_8 =
                                    (static_cast<u32>(fieldAt<be<u16>>(param_b, 0x8u)) | 0xfu);
                                fieldAt<be<u16>>(param_b, 0x8u) = static_cast<u16>(tmp_8);
                                return;
                            }
                        } else {
                            fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                            return;
                        }
                    }
                }
            }
        } else {
            if (static_cast<s32>(res_1) == 9) {
                fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                return;
            } else {
                botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
                return;
            }
        }
    }
}

void helper_ai_027b4eb4(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x02b40030u);
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(
            (reinterpret_cast<u8*>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u))) +
             0xc0u),
            0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_4;
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x27b5814u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(
            (reinterpret_cast<u8*>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u))) +
             0xc0u),
            0x18u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_7;
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x27b5814u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1013052cu>("DynASName");
    virtualCall<void>(local_buf.ptr(), 0xcu, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u, 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10130524u>("\345\210\260\347\235\200"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27b58b0u, 0u);
    return;
}

u32 helper_ai_0254a300(void* self) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) != 0u) {
        virtualCall<void>(self, 0xcu, 33u, local_buf.ptr());
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549decu>());
        const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10549de8u>());
        const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df0u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
        const f32 ftmp_8 =
            static_cast<f32>(static_cast<f64>(ftmp_6) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
        const f32 ftmp_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
        const f32 ftmp_15 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_8);
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_14);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_15);
        botw::abi::call<void>(0x020344ecu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        auto* tmp_17 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
        const f32 ftmp_18 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))));
        const f32 ftmp_20 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                      static_cast<f64>(
                          static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))))))));
        const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
        const f32 ftmp_34 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                      static_cast<f64>(
                          static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_34);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_20);
        const u32 tmp_36 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(static_cast<f32>(
            ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_22)) + static_cast<f64>(ftmp_18))));
        const u32 res_37 = botw::abi::call<u32>(
            0x02b6882cu, tmp_36, local_buf.ptr(), 0u, 0u, 0u,
            static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_17, 0x0u))));
        return res_37;
    } else {
        return 0u;
    }
}

u32 helper_ai_02596710(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    auto* ptr_res_2 = virtualCall<void*>(self, 0xcu, 34u);
    u32 val_11 = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        const u32 res_3 = botw::abi::call<u32>(0x02d3ec34u, local_buf.ptr());
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        val_11 = res_3;
    } else {
        const u32 res_4 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)));
        auto* ptr_res_5 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)));
        if (!(ptr_res_5 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100e82b0u;
            }
            const u32 res_6 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
            void* ptr_val_7 = ptr_res_5;
            if (!(res_6 != 0u)) {
                ptr_val_7 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
        }
        u32 val_10 = 0u;
        if (res_4 == 0u) {
            const u32 res_8 = botw::abi::call<u32>(0x02d3ec34u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_10 = res_8;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_4);
            const u32 res_9 = botw::abi::call<u32>(0x02d3ec34u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_10 = res_9;
        }
        val_11 = val_10;
    }
    return val_11;
}

u32 helper_ai_02605300(u32 self, u32 param_b) {
    auto* ptr_res_1 = botw::abi::call<void*>(0x0378de50u, param_b, 0u, 0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f5044u;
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
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100f5084u;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_6 == 0u) {
            return (0u & 0xffu);
        } else {
            u32 val_9 = 0u;
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_7 = virtualCall<u32>(ptr_val_4, 0xe8u, 230u);
                u32 val_8 = 0u;
                if (!(res_7 == 0u)) {
                    val_8 = 1u;
                }
                val_9 = val_8;
            }
            return (val_9 & 0xffu);
        }
    }
}

void helper_ai_026f67d4(void* self) {
    botw::GuestLocal<LocalStorage<0x6bcu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0x20u,
                          0x34u, 0x26f6d08u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x6b8u) = 0u;
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_8);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_10);
    const f32 ftmp_12 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
        static_cast<f64>(2.0f));
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
        static_cast<f64>(2.0f));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_12);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_13);
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_18;
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_19;
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_16) + static_cast<f64>(ftmp_16)));
    const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_16);
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_22;
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_23) + static_cast<f64>(ftmp_20)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_24) + static_cast<f64>(ftmp_21)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10119760u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_6) + static_cast<f64>(ftmp_25)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011976cu>("\346\215\250\343\201\246\343\202\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0x20u,
                          0x34u, 0x26f6da4u, 0u);
    return;
}

u32 helper_ai_02715330(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x02b62a40u);
    f32 fval_2 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_2 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 /
                          std::sqrt(static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                            0x224u))))))))))))) *
                     static_cast<f64>(
                         (1.0 /
                          std::sqrt(static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                            0x224u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>((
                    1.0 /
                    std::sqrt(static_cast<f64>(static_cast<f32>((
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    const f32 ftmp_4 = static_cast<f32>(
        static_cast<f64>(fval_2) *
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u)))))))))));
    const f32 fres_6 = virtualCall<f32>(self, 0xcu, 40u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011bc64u;
    const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    f32 fval_8 = fres_6;
    if (!(res_7 == 0u)) {
        fval_8 = static_cast<f32>(static_cast<f64>(fres_6) +
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))));
    }
    u32 val_10 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) > static_cast<f64>(ftmp_4))) {
        u32 val_9 = 0u;
        if (!(static_cast<f64>(ftmp_4) > static_cast<f64>(fval_8))) {
            val_9 = 1u;
        }
        val_10 = val_9;
    }
    fieldAt<u8>(self, 0x2du) = static_cast<u8>((val_10 & 0xffu));
    return (val_10 & 0xffu);
}

void helper_ai_0274df9c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10123bd8u>("\347\247\273\345\213\225");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!((res_1 ^ 0x1u) == 0u)) {
        const u32 tmp_2 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
        const u32 tmp_3 =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) -
             static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
        const u32 res_4 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
            ((static_cast<u32>((static_cast<u64>(res_4) * static_cast<u64>(tmp_3)) >> 32) + tmp_2) ^
             0x80000000u);
        const f32 ftmp_5 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x8cu) = static_cast<f32>(ftmp_5);
        fieldAt<be<f32>>(self, 0x90u) = static_cast<f32>(ftmp_5);
        fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(-1.0f);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2750534u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10123be0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10123bd8u>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27505d0u, 0u);
    return;
}

u32 helper_ai_0281fe5c(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0xc0u));
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    u32 val_10 = 0u;
    if (static_cast<s32>(tmp_1) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        const u32 res_2 = botw::abi::call<u32>(0x030e0790u, local_buf.ptr(), 0x5e27ef10u);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        val_10 = res_2;
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0xbcu)));
        auto* ptr_res_4 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0xbcu)),
                                   static_cast<u32>(fieldAt<be<u32>>(param_b, 0xc0u)));
        if (!(ptr_res_4 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1013e77cu;
            }
            const u32 res_5 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
            void* ptr_val_6 = ptr_res_4;
            if (!(res_5 != 0u)) {
                ptr_val_6 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_6);
        }
        u32 val_9 = 0u;
        if (res_3 == 0u) {
            const u32 res_7 = botw::abi::call<u32>(0x030e0790u, local_buf.ptr(), 0x5e27ef10u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_9 = res_7;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_3);
            const u32 res_8 = botw::abi::call<u32>(0x030e0790u, local_buf.ptr(), 0x5e27ef10u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_9 = res_8;
        }
        val_10 = val_9;
    }
    return val_10;
}

void helper_ai_028cc5f8(void* self, u32 param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    if (!(param_b == 0u)) {
        virtualCall<void>(self, 0xcu, 38u);
    }
    const f32 ftmp_1 = static_cast<f32>(botw::global_at<be<f32>, 0x104633d4u>());
    fieldAt<be<f32>>(self, 0xe4u) = static_cast<f32>(ftmp_1);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28cea14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    virtualCall<void>(self, 0xcu, 44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10158e1cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<f32>>(self, 0x98u) = static_cast<f32>(fparam_1);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x60u));
    fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(fparam_1);
    fieldAt<be<f32>>(self, 0x9cu) = static_cast<f32>(-1.0f);
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u));
    fieldAt<be<f32>>(self, 0xa8u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0xa0u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(self, 0xa4u) = static_cast<f32>(ftmp_5);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10158e14u>("\346\272\234\343\202\201"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28ceab0u, 0u);
    return;
}

void helper_ai_0290ca04(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df4u>());
    const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dfcu>());
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_3;
    const u32 tmp_6 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_2;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_6;
    botw::abi::call<void>(0x037ce568u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          static_cast<f32>(ftmp_4));
    const f32 ftmp_10 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))));
    const f32 ftmp_11 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x4u))));
    const f32 ftmp_12 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_10);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_11);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(self, 0x38u));
    const f32 ftmp_18 =
        static_cast<f32>(((static_cast<f64>(ftmp_12) * static_cast<f64>(ftmp_14)) +
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u)))));
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_18);
    const f32 ftmp_24 = static_cast<f32>(botw::global_at<be<f32>, 0x10463400u>());
    const f32 ftmp_26 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10463404u>())) +
        static_cast<f64>(2.0f));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_16;
    const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 2u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_17;
    const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_28) + static_cast<f64>(ftmp_26)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_30;
    const u32 res_31 =
        botw::abi::call<u32>(0x02b833dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr(),
                             static_cast<f32>(ftmp_24));
    if (!(res_31 == 0u)) {
        const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const u32 tmp_33 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_34 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) +
            static_cast<f64>(ftmp_26));
        fieldAt<be<u32>>(self, 0x38u) = tmp_32;
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_34);
        const u32 tmp_36 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(self, 0x40u) = tmp_33;
        fieldAt<be<u32>>(self, 0x3cu) = tmp_36;
    }
    return;
}

void helper_ai_02d08ffc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2d09d34u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfb54u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfb60u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfb6cu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfb78u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u))));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101dfb4cu>("\347\233\264\351\200\262"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2d09dd0u, 0u);
    return;
}

void helper_ai_02d091a8(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2d09d34u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfb84u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfb90u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfb9cu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfba8u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u))));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101dfbb4u>("\351\201\251\345\275\223\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2d09dd0u, 0u);
    return;
}

void helper_ai_02d09420(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2d09d34u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfbd0u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfbdcu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfbe8u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101dfbf4u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u))));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101dfbc8u>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2d09dd0u, 0u);
    return;
}

u32 helper_ai_02d3a680(void* self, u32 param_b, u32 param_c) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 284u, param_b, param_c);
                return res_10;
            }
        }
    }
}

void helper_ai_024dc354(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) == 0u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485d38u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485d38u>() = 1u;
            botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
        }
        const f32 ftmp_4 = static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>());
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_4);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x24dc8b0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    } else {
        virtualCall<void>(self, 0xcu, 39u, local_buf.ptr());
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x24dc8b0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100caf54u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100caf4cu>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x24dc94cu, 0u);
    return;
}

void helper_ai_0260e144(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::abi::call<void>(0x0379864cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                              local_buf.ptr());
        if (((~(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) + 0xffffffffu)) +
             static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) +
             ((static_cast<u64>(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u))) + 0xffffffffull) >>
              32)) != 0u) {
            if (!(!(static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x474u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u))))) >
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa0u)), 0x0u)))))) {
                f32 fval_2 = 0.0f;
                if (!(((~(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) + 0xffffffffu)) +
                       static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) +
                       ((static_cast<u64>(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u))) +
                         0xffffffffull) >>
                        32)) == 0u)) {
                    fval_2 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x474u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u))));
                }
                const f32 ftmp_7 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
                    static_cast<f64>(std::fabs(
                        static_cast<f32>(static_cast<f64>(fval_2) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0xa0u)), 0x0u)))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
            }
        } else {
            if (!(!(static_cast<f64>(0.0f) >
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa0u)), 0x0u)))))) {
                f32 fval_11 = 0.0f;
                if (!(((~(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) + 0xffffffffu)) +
                       static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) +
                       ((static_cast<u64>(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u))) +
                         0xffffffffull) >>
                        32)) == 0u)) {
                    fval_11 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x474u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u))));
                }
                const f32 ftmp_16 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
                    static_cast<f64>(std::fabs(
                        static_cast<f32>(static_cast<f64>(fval_11) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0xa0u)), 0x0u)))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
            }
        }
    } else {
        auto* tmp_20 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_21 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu));
        const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)), 0x38u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_22;
        const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(tmp_21, 0x3cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_23;
        const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(tmp_21, 0x40u));
        const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_24;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_25;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_24;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_23;
        if (((~(static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u)) + 0xffffffffu)) +
             static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u)) +
             ((static_cast<u64>(static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u))) + 0xffffffffull) >>
              32)) != 0u) {
            if (!(!(static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x474u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x214u))))) >
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa0u)), 0x0u)))))) {
                f32 fval_26 = 0.0f;
                if (!(((~(static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u)) + 0xffffffffu)) +
                       static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u)) +
                       ((static_cast<u64>(static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u))) +
                         0xffffffffull) >>
                        32)) == 0u)) {
                    fval_26 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x474u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x214u))));
                }
                const f32 ftmp_31 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
                    static_cast<f64>(std::fabs(
                        static_cast<f32>(static_cast<f64>(fval_26) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0xa0u)), 0x0u)))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_31);
            }
        } else {
            if (!(!(static_cast<f64>(0.0f) >
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa0u)), 0x0u)))))) {
                f32 fval_35 = 0.0f;
                if (!(((~(static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u)) + 0xffffffffu)) +
                       static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u)) +
                       ((static_cast<u64>(static_cast<u32>(fieldAt<u8>(tmp_20, 0x437u))) +
                         0xffffffffull) >>
                        32)) == 0u)) {
                    fval_35 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x474u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x214u))));
                }
                const f32 ftmp_40 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
                    static_cast<f64>(std::fabs(
                        static_cast<f32>(static_cast<f64>(fval_35) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0xa0u)), 0x0u)))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_40);
            }
        }
    }
    const u32 tmp_44 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_45 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(self, 0x10cu) = tmp_45;
    fieldAt<be<u32>>(self, 0x108u) = tmp_44;
    const u32 tmp_46 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<u8>(self, 0x136u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(self, 0x110u) = tmp_46;
    fieldAt<u8>(self, 0x135u) = static_cast<u8>(0u);
    return;
}

void helper_ai_02616420(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x4cu>> local_buf;
    const f32 ftmp_5 = (-(static_cast<f32>(botw::global_at<be<f32>, 0x10549ddcu>())));
    const f32 ftmp_7 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de4u>());
    const f32 ftmp_9 = (-(static_cast<f32>(botw::global_at<be<f32>, 0x10549de0u>())));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_5);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>((-(ftmp_7)));
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_11;
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_12;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_13;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_16);
    const u32 tmp_20 = static_cast<u32>(botw::global_at<be<u32>, 0x10549decu>());
    const u32 tmp_21 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df0u>());
    const u32 tmp_22 = static_cast<u32>(botw::global_at<be<u32>, 0x10549de8u>());
    auto* tmp_23 = rawPtr(fieldAt<gptr<void>>(self, 0x5cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_21;
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_20;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_22;
    const f32 ftmp_26 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_23, 0x0u))));
    const f32 ftmp_27 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_23, 0x0u))));
    const f32 ftmp_28 =
        static_cast<f32>(static_cast<f64>(ftmp_24) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_23, 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_28);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_26);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_27);
    botw::abi::call<void>(0x020344ecu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          local_buf.ptr());
    const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
    const f32 ftmp_36 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))))))))));
    const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_42 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))))))))));
    const f32 ftmp_48 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u)))))));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_42);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_36);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(static_cast<f32>(
        ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_40)) + static_cast<f64>(ftmp_48))));
    return;
}

void helper_ai_0261b41c(void* self, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_5);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_7;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_4;
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x261c924u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f8220u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f822cu>("TargetHeight");
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_1));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f8218u>("\344\270\213\351\231\215"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x261c9c0u, 0u);
    return;
}

void helper_ai_026349f4(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fbfd0u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xea4u)) | 0x8u);
                fieldAt<be<u32>>(ptr_val_2, 0xea4u) = tmp_4;
            }
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2635384u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fc010u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fc01cu>("\347\212\266\346\205\213\351\201\267\347\247\273"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2635420u, 0u);
    return;
}

void helper_ai_0267d5dc(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x3cu));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)));
            auto* ptr_res_4 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)));
            if (!(ptr_res_4 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x10107f68u;
                }
                const u32 res_5 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
                void* ptr_val_6 = ptr_res_4;
                if (!(res_5 != 0u)) {
                    ptr_val_6 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_6);
            }
            if (res_3 == 0u) {
                botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_3);
                botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    return;
}

u32 helper_ai_02848d0c(u32 self, u32 param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (param_b == 0u) {
        return 0u;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0314dbe4u, param_b);
        if (res_1 == 0u) {
            const u32 res_2 = botw::abi::call<u32>(0x0314dae8u, param_b);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = ((res_2 + 0xffffffffu) ^ 0x80000000u);
            if (static_cast<f64>(fparam_1) < static_cast<f64>(0.0f)) {
                return 0u;
            } else {
                if (static_cast<f64>(fparam_1) >
                    static_cast<f64>(
                        ((static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                            static_cast<f64>(4503601774854144.0))) >= 0.0)
                             ? static_cast<f64>(
                                   static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                         fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                     static_cast<f64>(4503601774854144.0))))
                             : static_cast<f64>(0.0f)))) {
                    return 0u;
                } else {
                    return 1u;
                }
            }
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x0314dae8u, param_b);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_3 ^ 0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            if (!(static_cast<f64>(fparam_1) < static_cast<f64>(0.0f))) {
                if (static_cast<f64>(fparam_1) >
                    static_cast<f64>(
                        ((static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(static_cast<f64>(
                                                    fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                static_cast<f64>(4503601774854144.0)))) -
                                           static_cast<f64>(1.1920929e-07f)) >= 0.0)
                             ? static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(static_cast<f32>(
                                       (static_cast<f64>(static_cast<f64>(
                                            fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                        static_cast<f64>(4503601774854144.0)))) -
                                   static_cast<f64>(1.1920929e-07f)))
                             : static_cast<f64>(0.0f)))) {
                    return 0u;
                } else {
                    return 1u;
                }
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02d40464(void* self) {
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
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                const u32 res_12 = virtualCall<u32>(ptr_val_8, 0xe8u, 270u);
                const u32 res_13 = virtualCall<u32>(ptr_val_8, 0xe8u, 297u, res_12);
                return res_13;
            }
        }
    }
}

void helper_ai_026d48fc(void* self) {
    botw::GuestLocal<LocalStorage<0x50u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10113ed8u;
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    if (!(res_1 == 0u)) {
        const u32 res_2 =
            botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(res_2 == 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_4 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1fcu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x20cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
            const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
            const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x21cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
            const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_9;
            fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_6;
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_12;
            const f32 fres_13 = botw::abi::call<f32>(0x0344b76cu, res_2);
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
            const f32 ftmp_16 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
                static_cast<f64>(fres_13));
            const f32 ftmp_17 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
                static_cast<f64>(fres_13));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_16);
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_17);
            const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
            const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_18;
            fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_19;
            const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(fres_13)));
            const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_22;
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_20) * static_cast<f64>(7.0f)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(7.0f)));
            const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
            const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_26;
            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_23) * static_cast<f64>(7.0f)));
            const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_25;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_27;
            botw::abi::call<void>(0x0344b794u, res_2,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
        }
    }
    botw::abi::call<void>(0x02535768u, self);
    return;
}

void helper_ai_0271aaa4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271afd0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011c9e4u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x10549dd0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011c9f0u>("IsKeepDisableDraw");
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011ca1cu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<u8>(tmp_1, 0x0u)), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011ca04u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011ca30u>("\343\203\257\343\203\274\343\203\227\345\276\214"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271b06cu, 0u);
    return;
}

void helper_ai_0256ba40(void* self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0256b9f4u, self);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x034c4118u, static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100e2104u>("Open");
    botw::abi::call<void>(0x0339bd38u, tmp_1);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x50u));
    fieldAt<u8>(tmp_2, 0x0u) = static_cast<u8>(1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x256c9f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e210cu;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e2118u;
    virtualCall<void>(param_c, 0x4u, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u)), local_buf.ptr(), 0u,
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), rodataStr<0x100e2104u>("Open"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x256ca8cu, 0u);
    return;
}

u32 helper_ai_025d9080(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x0u)) != 0u) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_4 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_4);
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_7);
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_10);
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_9;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_6;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_12;
        auto* ptr_res_13 = botw::abi::call<void*>(0x0294e940u, tmp_1);
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_20 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x0u))));
        const f32 ftmp_21 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x4u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_21);
        const f32 ftmp_24 = static_cast<f32>(
            static_cast<f64>(ftmp_18) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x8u))));
        const f32 ftmp_30 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
        if (!(!(static_cast<f64>(
                    static_cast<f32>(((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                      static_cast<f64>(ftmp_30)))) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_34 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_30))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_30))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                              static_cast<f64>(ftmp_30))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                        static_cast<f64>(ftmp_30))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_36 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_30))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_30))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                              static_cast<f64>(ftmp_30))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                        static_cast<f64>(ftmp_30))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_37 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_30))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                           static_cast<f64>(ftmp_30))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                              static_cast<f64>(ftmp_30))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_24) * static_cast<f64>(ftmp_24)) +
                                        static_cast<f64>(ftmp_30))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_34);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_36);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_37);
        }
        const u32 res_39 =
            botw::abi::call<u32>(0x02b6882cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 local_buf.ptr(), 0u, 0u, 0u, static_cast<f32>(3.0f));
        return res_39;
    } else {
        return 0u;
    }
}

u32 helper_ai_026d5eb4() {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    auto* ptr_res_1 = botw::abi::call<void*>(0x02b62ba8u);
    u32 val_12 = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        const u32 res_2 = botw::abi::call<u32>(0x02d40064u, local_buf.ptr());
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        val_12 = res_2;
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
        auto* ptr_res_4 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u)));
        if (!(ptr_res_4 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x101143d0u;
            }
            const u32 res_7 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
            void* ptr_val_8 = ptr_res_4;
            if (!(res_7 != 0u)) {
                ptr_val_8 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
        }
        u32 val_11 = 0u;
        if (res_3 == 0u) {
            const u32 res_9 = botw::abi::call<u32>(0x02d40064u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_11 = res_9;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_3);
            const u32 res_10 = botw::abi::call<u32>(0x02d40064u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_11 = res_10;
        }
        val_12 = val_11;
    }
    return val_12;
}

void helper_ai_0277a888(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x38u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549db0u>());
    const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549db4u>());
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_10);
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_16);
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_20 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dbcu>());
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_4);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_20;
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_12)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_19) - static_cast<f64>(ftmp_13)));
    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_21;
    const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_23 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))));
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_22;
    const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_27);
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_25);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                  static_cast<f64>(ftmp_23)))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_29 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                         static_cast<f64>(ftmp_23))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                         static_cast<f64>(ftmp_23))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                           static_cast<f64>(ftmp_23))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                    static_cast<f64>(ftmp_23))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                         static_cast<f64>(ftmp_23))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                         static_cast<f64>(ftmp_23))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                           static_cast<f64>(ftmp_23))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_27) * static_cast<f64>(ftmp_27)) +
                                    static_cast<f64>(ftmp_23))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_29);
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_30);
    }
    botw::abi::call<void>(0x030c4a04u);
    return;
}

void helper_ai_02794d08(void* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    botw::abi::call<void>(0x02794a68u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0u);
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ^
         0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x279578cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1012dbc4u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012dbb4u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012dbd0u>("\350\246\213\345\244\261\343\201\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x2795828u, 0u);
    return;
}

u32 helper_ai_029aa224(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xccu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0xfu;
    botw::abi::call<void>(0x034cc1f8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 2u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 8u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 9u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0xau;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0xfu;
    botw::abi::call<void>(0x034c9d94u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_8 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_11);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_13;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_16;
    botw::abi::call<void>(0x034c9df4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x84u) = 0u;
    const u32 res_18 =
        botw::abi::call<u32>(0x034cc2ccu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
    botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 2u);
    return ((res_18 ^ 0x1u) & 0xffu);
}

f32 helper_ai_024cc138(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0339a630u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                               (reinterpret_cast<u8*>(self) + 0x40u), 0x10549fecu, 0u);
    if (ptr_res_1 != nullptr) {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u) {
            const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x38u));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x3cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_5;
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x40u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_7;
            const f32 fres_8 = botw::abi::call<f32>(
                0x03c6fd44u, tmp_6, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            return fres_8;
        } else {
            const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x38u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_11;
            const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x3cu));
            const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_12;
            const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x40u));
            auto* tmp_16 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_15;
            f32 fval_17 = 0.0f;
            if (!(!(static_cast<f64>(static_cast<f32>((
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                             static_cast<f64>(ftmp_13))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                             static_cast<f64>(ftmp_13)))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    local_buf.ptr(), 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
                fval_17 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                                            static_cast<f64>(ftmp_13))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                                            static_cast<f64>(ftmp_13)))) +
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                               static_cast<f64>(static_cast<f32>(
                                                   fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                   local_buf.ptr(), 0x8u))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                                            static_cast<f64>(ftmp_13))) *
                                        static_cast<f64>(
                                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                                 fieldAt<be<f32>>(tmp_16, 0x0u))) -
                                                             static_cast<f64>(ftmp_13)))) +
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                               static_cast<f64>(static_cast<f32>(
                                                   fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                   local_buf.ptr(), 0x8u))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                                   static_cast<f64>(ftmp_13))) *
                               static_cast<f64>(
                                   static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(tmp_16, 0x0u))) -
                                                    static_cast<f64>(ftmp_13)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(
                                          static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(
                                          static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(
                                                 static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                                             static_cast<f64>(ftmp_13))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(
                                                 static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                                             static_cast<f64>(ftmp_13)))) +
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(tmp_16, 0x8u))) -
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x8u))))))))))))) *
                        static_cast<f64>(0.5f))));
            }
            return static_cast<f32>(
                static_cast<f64>(fval_17) *
                static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                          static_cast<f64>(ftmp_13))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) -
                          static_cast<f64>(ftmp_13)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x8u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x8u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))))))));
        }
    } else {
        return -1.0f;
    }
}

u32 helper_ai_025274f8(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x02526a04u, self);
    u32 val_10 = 0u;
    void* ptr_val_11 = nullptr;
    if (res_1 == 0u) {
        const u32 res_2 = botw::abi::call<u32>(0x02526b5cu, self);
        u32 val_4 = 0u;
        if (!(res_2 == 0u)) {
            const u32 res_3 = botw::abi::call<u32>(0x02526c18u, self);
            val_4 = res_3;
        }
        void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
            auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10486440u>() = 1u;
            botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
            ptr_val_6 = tmp_5;
        }
        val_10 = val_4;
        ptr_val_11 = ptr_val_6;
    } else {
        const u32 res_7 = botw::abi::call<u32>(0x02526ac0u, self);
        void* ptr_val_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
            auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10486440u>() = 1u;
            botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
            ptr_val_9 = tmp_8;
        }
        val_10 = res_7;
        ptr_val_11 = ptr_val_9;
    }
    if (ptr_val_11 == nullptr) {
        return 0u;
    } else {
        const u32 res_12 = virtualCall<u32>(ptr_val_11, 0xe8u, 0u);
        if (res_12 == 0u) {
            return 0u;
        } else {
            if (ptr_val_11 != nullptr) {
                virtualCall<void>(ptr_val_11, 0xe8u, 156u);
                u32 val_13 = val_10;
                if (!(static_cast<s32>(val_10) <= 10)) {
                    val_13 = 0xau;
                }
                return val_13;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_0254c9f4(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b175cu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        if (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x1c4u)) == 0u) {
            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
            return 0u;
        } else {
            const u32 res_4 = botw::abi::call<u32>(
                0x03180344u,
                static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_2) + 0x1c4u), 0x0u)),
                local_buf.ptr());
            if (res_4 == 0u) {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                return 0u;
            } else {
                const u32 res_6 = botw::abi::call<u32>(
                    0x02b7a968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), (res_4 + 0x4u));
                if (res_6 == 0u) {
                    botw::abi::call<void>(0x0294e1d0u, tmp_1, (res_4 + 0x4u), (res_4 + 0x4cu), 0u);
                    botw::abi::call<void>(0x0254c944u, self);
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                    return 1u;
                } else {
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                    return 0u;
                }
            }
        }
    } else {
        return 0u;
    }
}

void helper_ai_0258b228(void* self, f32 fparam_1, f32 fparam_2) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<u8>(self, 0x30u) = static_cast<u8>(1u);
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258b9f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e6b34u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_1));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e6b28u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_2));
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100e6b18u>("\345\217\215\346\231\202\350\250\210\345\233\236\343\202\212"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258ba8cu, 0u);
    return;
}

u32 helper_ai_02599c4c(void* self, void* param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    if (param_b != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 res_2 =
            botw::abi::call<u32>(0x02b74cf0u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)), param_b);
        u32 val_23 = 1u;
        if (!(res_2 != 0u)) {
            const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x204u));
            const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
            const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
            const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_10;
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_11;
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_7;
            const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_12);
            const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
            const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_15);
            const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_18);
            const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_17;
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_14;
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_20;
            const f32 fres_21 =
                botw::abi::call<f32>(0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
            u32 val_22 = 1u;
            if (!(static_cast<f64>(fres_21) < static_cast<f64>(fparam_1))) {
                val_22 = 0u;
            }
            val_23 = val_22;
        }
        return (val_23 & 0xffu);
    } else {
        return 0u;
    }
}

void helper_ai_025c3030(void* self) {
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) <
          static_cast<f64>(0.0f))) {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x250u),
                              static_cast<f32>(-1.0f));
    }
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (ptr_res_1 == nullptr) {
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24cu))) >
                static_cast<f64>(0.0f)))) {
            botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x24cu),
                                  static_cast<f32>(-1.0f));
        }
    } else {
        const u32 res_2 = virtualCall<u32>(ptr_res_1, 0x1cu, 7u);
        u32 val_5 = 1u;
        if (!(static_cast<s32>(res_2) == 2)) {
            u32 val_4 = 1u;
            if (!(static_cast<s32>(res_2) == 5)) {
                u32 val_3 = 1u;
                if (!(static_cast<s32>(res_2) == 1)) {
                    val_3 = 0u;
                }
                val_4 = val_3;
            }
            val_5 = val_4;
        }
        if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
            if (!((val_5 & 0xffu) == 0u)) {
                fieldAt<u8>(self, 0xa8u) = static_cast<u8>(1u);
            }
            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24cu))) >
                    static_cast<f64>(0.0f)))) {
                botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x24cu),
                                      static_cast<f32>(-1.0f));
            }
        } else {
            botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x9cu),
                                  static_cast<f32>(-1.0f));
            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24cu))) >
                    static_cast<f64>(0.0f)))) {
                botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x24cu),
                                      static_cast<f32>(-1.0f));
            }
        }
    }
    return;
}

u32 helper_ai_025ff30c(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    u32 val_12 = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        const u32 res_2 = botw::abi::call<u32>(0x02af6e64u, local_buf.ptr());
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        val_12 = res_2;
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_4 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)));
        if (!(ptr_res_4 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f42f0u;
            }
            const u32 res_7 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u);
            void* ptr_val_8 = ptr_res_4;
            if (!(res_7 != 0u)) {
                ptr_val_8 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
        }
        u32 val_11 = 0u;
        if (res_3 == 0u) {
            const u32 res_9 = botw::abi::call<u32>(0x02af6e64u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_11 = res_9;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_3);
            const u32 res_10 = botw::abi::call<u32>(0x02af6e64u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            val_11 = res_10;
        }
        val_12 = val_11;
    }
    return val_12;
}

void helper_ai_0267dbc0(void* self, u32 param_b, u32 param_c, u32 param_d, void* param_e,
                        void* param_f) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    u32 val_9 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x14u)) == 0u)) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x14u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10108074u>("\346\210\246\351\227\230\346\224\273\346\222\203");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, tmp_1, local_buf.ptr());
        u32 val_7 = 0u;
        if (res_2 != 0u) {
            val_7 = 1u;
        } else {
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x14u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10108084u>(
                "\346\210\246\351\227\230\346\224\273\346\222\203\347\265\202\344\272\206");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, tmp_3,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_5 = 0u;
            if (!(res_4 == 0u)) {
                val_5 = 1u;
            }
            val_7 = val_5;
        }
        val_9 = val_7;
    }
    if (val_9 == 0u) {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) == -1)) {
            fieldAt<be<u32>>(param_f, 0x0u) = 1u;
        }
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_e, 0x0u))) == -1)) {
            fieldAt<be<u32>>(param_e, 0x0u) = 0xffffffffu;
        }
        return;
    } else {
        if (!((static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u)) + 0xffffffecu) > 2u)) {
            auto* tmp_13 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x14u)), 0x2cu));
            fieldAt<be<u32>>(tmp_13, 0x0u) = 1u;
        }
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) != 15) {
            return;
        } else {
            const u32 res_14 = botw::abi::call<u32>(0x02b62774u);
            if (res_14 != 0u) {
                return;
            } else {
                fieldAt<be<u32>>(param_f, 0x0u) = 2u;
                return;
            }
        }
    }
}

u32 helper_ai_02837720(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0378dca0u, local_buf.ptr());
    botw::abi::call<void>(0x030e005cu, param_b, local_buf.ptr());
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, local_buf.ptr());
    if (res_1 == 0u) {
        botw::abi::call<void>(0x0378da14u, local_buf.ptr());
        return 0u;
    } else {
        auto* ptr_res_3 = botw::abi::call<void*>(0x0378de50u, local_buf.ptr(), 0u, 0u);
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10141ef8u;
        }
        if (ptr_res_3 == nullptr) {
            botw::abi::call<void>(0x0378da14u, local_buf.ptr());
            return 0u;
        } else {
            const u32 res_7 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u);
            if (res_7 == 0u) {
                botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                return 0u;
            } else {
                if (ptr_res_3 == nullptr) {
                    botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                    return 0u;
                } else {
                    auto* ptr_res_10 = virtualCall<void*>(ptr_res_3, 0xe8u, 126u);
                    if (ptr_res_10 != nullptr) {
                        const u32 res_11 = virtualCall<u32>(ptr_res_10, 0x1cu, 3u);
                        botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                        return (((0u - res_11) & ~res_11) >> 31u);
                    } else {
                        botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                        return 0u;
                    }
                }
            }
        }
    }
}

void helper_ai_02d38944(void* self, f32 fparam_1, f32 fparam_2) {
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
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (!(res_11 == 0u)) {
            if (!(ptr_val_8 == nullptr)) {
                botw::abi::call<void>(0x02d37e78u, ptr_val_8, static_cast<f32>(fparam_1),
                                      static_cast<f32>(fparam_2));
            }
        }
    }
    return;
}

f32 helper_ai_02d3add4(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0.0f;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0.0f;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0.0f;
            } else {
                void* ptr_val_10 = rawPtr(
                    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                        0x244u));
                if (!(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)),
                                                     0x78u)),
                          0x240u)) <= 0x15u)) {
                    ptr_val_10 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(
                                          rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                      0x244u))) +
                                  0x54u);
                }
                return static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(ptr_val_10, 0x0u)), 0x6cu));
            }
        }
    }
}

f32 helper_ai_02d3de38(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 1.0f;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 1.0f;
        } else {
            if (ptr_val_7 == nullptr) {
                return 1.0f;
            } else {
                void* ptr_val_10 = rawPtr(
                    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                        0x244u));
                if (!(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)),
                                                     0x78u)),
                          0x240u)) <= 0x15u)) {
                    ptr_val_10 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(
                                          rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                      0x244u))) +
                                  0x54u);
                }
                return static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(ptr_val_10, 0x0u)), 0x64cu));
            }
        }
    }
}

void helper_ai_0327ab0c(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            const u32 tmp_3 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x1029def8u>("ChangeColor");
            const u32 res_4 = botw::abi::call<u32>(0x0370d704u);
            if (!(res_4 == 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x1029def8u>("ChangeColor");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                botw::abi::call<void>(0x0370dcf8u);
                const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x1029de80u>());
                const u32 tmp_6 = static_cast<u32>(botw::global_at<be<u32>, 0x1029de84u>());
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_5;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
                botw::abi::call<void>(0x0370e720u, tmp_3, 0u, 1u,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                const u32 tmp_7 = static_cast<u32>(botw::global_at<be<u32>, 0x1029de88u>());
                const u32 tmp_8 = static_cast<u32>(botw::global_at<be<u32>, 0x1029de8cu>());
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_7;
                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_8;
                botw::abi::call<void>(0x0370e720u, tmp_3, 0u, 1u,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            }
        }
    }
    return;
}

void helper_ai_0258b110(void* self, f32 fparam_1, f32 fparam_2) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<u8>(self, 0x30u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258b9f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e6af4u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_1));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e6ae8u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_2));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e6b08u>("\346\231\202\350\250\210\345\233\236\343\202\212"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258ba8cu, 0u);
    return;
}

u32 helper_ai_02784fc0(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        botw::abi::call<void>(0x0347d69cu,
                              static_cast<u32>(botw::global_at<be<u32>, 0x1046fe50u>()),
                              local_buf.ptr(), 0u, param_b,
                              static_cast<f32>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) +
                                  static_cast<f64>(0.5f))));
        const u32 res_1 = botw::abi::call<u32>(0x03473414u, local_buf.ptr());
        if (res_1 == 0u) {
            botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
            return 0u;
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x03473bc0u, local_buf.ptr());
            if (static_cast<s32>(res_3) == 7) {
                const u32 res_4 = botw::abi::call<u32>(0x02784e70u, self, param_b);
                botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
                return ((res_4 ^ 0x1u) & 0xffu);
            } else {
                botw::abi::call<void>(0x0347339cu, local_buf.ptr(), 2u);
                return 1u;
            }
        }
    } else {
        return 0u;
    }
}
BOTW_EXPORT(0x0296be54, &helper_ai_0296be54);
BOTW_EXPORT(0x0252ea14, &helper_ai_0252ea14);
BOTW_EXPORT(0x025eee24, &helper_ai_025eee24);
BOTW_EXPORT(0x0283087c, &helper_ai_0283087c);
BOTW_EXPORT(0x02858e80, &helper_ai_02858e80);
BOTW_EXPORT(0x02883f5c, &helper_ai_02883f5c);
BOTW_EXPORT(0x024dd0f8, &helper_ai_024dd0f8);
BOTW_EXPORT(0x02610f78, &helper_ai_02610f78);
BOTW_EXPORT(0x02694928, &helper_ai_02694928);
BOTW_EXPORT(0x0273d70c, &helper_ai_0273d70c);
BOTW_EXPORT(0x02790b68, &helper_ai_02790b68);
BOTW_EXPORT(0x027cd9e0, &helper_ai_027cd9e0);
BOTW_EXPORT(0x0290aa30, &helper_ai_0290aa30);
BOTW_EXPORT(0x0290bb58, &helper_ai_0290bb58);
BOTW_EXPORT(0x0295c5c4, &helper_ai_0295c5c4);
BOTW_EXPORT(0x027aa750, &helper_ai_027aa750);
BOTW_EXPORT(0x02d3c0e0, &helper_ai_02d3c0e0);
BOTW_EXPORT(0x0268e74c, &helper_ai_0268e74c);
BOTW_EXPORT(0x027a9ce8, &helper_ai_027a9ce8);
BOTW_EXPORT(0x0290abb0, &helper_ai_0290abb0);
BOTW_EXPORT(0x025954a0, &helper_ai_025954a0);
BOTW_EXPORT(0x025d940c, &helper_ai_025d940c);
BOTW_EXPORT(0x02848e34, &helper_ai_02848e34);
BOTW_EXPORT(0x028a4dec, &helper_ai_028a4dec);
BOTW_EXPORT(0x028de4d4, &helper_ai_028de4d4);
BOTW_EXPORT(0x0290c890, &helper_ai_0290c890);
BOTW_EXPORT(0x024dfdf8, &helper_ai_024dfdf8);
BOTW_EXPORT(0x0278ce58, &helper_ai_0278ce58);
BOTW_EXPORT(0x02961148, &helper_ai_02961148);
BOTW_EXPORT(0x0272ebd0, &helper_ai_0272ebd0);
BOTW_EXPORT(0x02748f24, &helper_ai_02748f24);
BOTW_EXPORT(0x02540fb4, &helper_ai_02540fb4);
BOTW_EXPORT(0x0255b994, &helper_ai_0255b994);
BOTW_EXPORT(0x0267d474, &helper_ai_0267d474);
BOTW_EXPORT(0x0270ccc4, &helper_ai_0270ccc4);
BOTW_EXPORT(0x025e313c, &helper_ai_025e313c);
BOTW_EXPORT(0x0266b270, &helper_ai_0266b270);
BOTW_EXPORT(0x02715de0, &helper_ai_02715de0);
BOTW_EXPORT(0x02715f44, &helper_ai_02715f44);
BOTW_EXPORT(0x0274800c, &helper_ai_0274800c);
BOTW_EXPORT(0x02830094, &helper_ai_02830094);
BOTW_EXPORT(0x02910fa8, &helper_ai_02910fa8);
BOTW_EXPORT(0x02546c10, &helper_ai_02546c10);
BOTW_EXPORT(0x0256a01c, &helper_ai_0256a01c);
BOTW_EXPORT(0x0261e56c, &helper_ai_0261e56c);
BOTW_EXPORT(0x028392e0, &helper_ai_028392e0);
BOTW_EXPORT(0x028b5228, &helper_ai_028b5228);
BOTW_EXPORT(0x0250d84c, &helper_ai_0250d84c);
BOTW_EXPORT(0x0252e010, &helper_ai_0252e010);
BOTW_EXPORT(0x02591cf0, &helper_ai_02591cf0);
BOTW_EXPORT(0x02597450, &helper_ai_02597450);
BOTW_EXPORT(0x026ab8b4, &helper_ai_026ab8b4);
BOTW_EXPORT(0x026cbd58, &helper_ai_026cbd58);
BOTW_EXPORT(0x027d7aa0, &helper_ai_027d7aa0);
BOTW_EXPORT(0x02816bf0, &helper_ai_02816bf0);
BOTW_EXPORT(0x0295dce0, &helper_ai_0295dce0);
BOTW_EXPORT(0x02d3b808, &helper_ai_02d3b808);
BOTW_EXPORT(0x02d3c25c, &helper_ai_02d3c25c);
BOTW_EXPORT(0x02593a7c, &helper_ai_02593a7c);
BOTW_EXPORT(0x025a5814, &helper_ai_025a5814);
BOTW_EXPORT(0x026c9ef0, &helper_ai_026c9ef0);
BOTW_EXPORT(0x0271866c, &helper_ai_0271866c);
BOTW_EXPORT(0x0275c704, &helper_ai_0275c704);
BOTW_EXPORT(0x028bf9e0, &helper_ai_028bf9e0);
BOTW_EXPORT(0x026f3884, &helper_ai_026f3884);
BOTW_EXPORT(0x026f7924, &helper_ai_026f7924);
BOTW_EXPORT(0x0278026c, &helper_ai_0278026c);
BOTW_EXPORT(0x028cfc98, &helper_ai_028cfc98);
BOTW_EXPORT(0x02626d88, &helper_ai_02626d88);
BOTW_EXPORT(0x026dfa8c, &helper_ai_026dfa8c);
BOTW_EXPORT(0x0279b250, &helper_ai_0279b250);
BOTW_EXPORT(0x02984854, &helper_ai_02984854);
BOTW_EXPORT(0x02d3969c, &helper_ai_02d3969c);
BOTW_EXPORT(0x02d3b964, &helper_ai_02d3b964);
BOTW_EXPORT(0x02d3bab4, &helper_ai_02d3bab4);
BOTW_EXPORT(0x0327bee0, &helper_ai_0327bee0);
BOTW_EXPORT(0x02505cc0, &helper_ai_02505cc0);
BOTW_EXPORT(0x026025ac, &helper_ai_026025ac);
BOTW_EXPORT(0x02707d40, &helper_ai_02707d40);
BOTW_EXPORT(0x0271c29c, &helper_ai_0271c29c);
BOTW_EXPORT(0x027e2770, &helper_ai_027e2770);
BOTW_EXPORT(0x02844b44, &helper_ai_02844b44);
BOTW_EXPORT(0x028c4478, &helper_ai_028c4478);
BOTW_EXPORT(0x02910d74, &helper_ai_02910d74);
BOTW_EXPORT(0x02d15edc, &helper_ai_02d15edc);
BOTW_EXPORT(0x02d3b6bc, &helper_ai_02d3b6bc);
BOTW_EXPORT(0x0327929c, &helper_ai_0327929c);
BOTW_EXPORT(0x025f8d44, &helper_ai_025f8d44);
BOTW_EXPORT(0x02701ec8, &helper_ai_02701ec8);
BOTW_EXPORT(0x02816e40, &helper_ai_02816e40);
BOTW_EXPORT(0x0281b01c, &helper_ai_0281b01c);
BOTW_EXPORT(0x026425c0, &helper_ai_026425c0);
BOTW_EXPORT(0x0269fdcc, &helper_ai_0269fdcc);
BOTW_EXPORT(0x0273d934, &helper_ai_0273d934);
BOTW_EXPORT(0x027423e0, &helper_ai_027423e0);
BOTW_EXPORT(0x0287f72c, &helper_ai_0287f72c);
BOTW_EXPORT(0x02908f18, &helper_ai_02908f18);
BOTW_EXPORT(0x02d39ddc, &helper_ai_02d39ddc);
BOTW_EXPORT(0x02d3b438, &helper_ai_02d3b438);
BOTW_EXPORT(0x02d3d8cc, &helper_ai_02d3d8cc);
BOTW_EXPORT(0x02d40894, &helper_ai_02d40894);
BOTW_EXPORT(0x02d40adc, &helper_ai_02d40adc);
BOTW_EXPORT(0x02d40c20, &helper_ai_02d40c20);
BOTW_EXPORT(0x025909e4, &helper_ai_025909e4);
BOTW_EXPORT(0x02634754, &helper_ai_02634754);
BOTW_EXPORT(0x0267cef4, &helper_ai_0267cef4);
BOTW_EXPORT(0x026d83bc, &helper_ai_026d83bc);
BOTW_EXPORT(0x0273a568, &helper_ai_0273a568);
BOTW_EXPORT(0x027ba144, &helper_ai_027ba144);
BOTW_EXPORT(0x0285c088, &helper_ai_0285c088);
BOTW_EXPORT(0x028aa474, &helper_ai_028aa474);
BOTW_EXPORT(0x028aaa4c, &helper_ai_028aaa4c);
BOTW_EXPORT(0x028aab8c, &helper_ai_028aab8c);
BOTW_EXPORT(0x028aaccc, &helper_ai_028aaccc);
BOTW_EXPORT(0x028bf8a0, &helper_ai_028bf8a0);
BOTW_EXPORT(0x02d3b57c, &helper_ai_02d3b57c);
BOTW_EXPORT(0x02d3be6c, &helper_ai_02d3be6c);
BOTW_EXPORT(0x02d4315c, &helper_ai_02d4315c);
BOTW_EXPORT(0x0271c160, &helper_ai_0271c160);
BOTW_EXPORT(0x02746618, &helper_ai_02746618);
BOTW_EXPORT(0x0282818c, &helper_ai_0282818c);
BOTW_EXPORT(0x02875898, &helper_ai_02875898);
BOTW_EXPORT(0x02909870, &helper_ai_02909870);
BOTW_EXPORT(0x025672c8, &helper_ai_025672c8);
BOTW_EXPORT(0x025c5808, &helper_ai_025c5808);
BOTW_EXPORT(0x0282c4b8, &helper_ai_0282c4b8);
BOTW_EXPORT(0x02852e70, &helper_ai_02852e70);
BOTW_EXPORT(0x02d3d370, &helper_ai_02d3d370);
BOTW_EXPORT(0x024c922c, &helper_ai_024c922c);
BOTW_EXPORT(0x028dde60, &helper_ai_028dde60);
BOTW_EXPORT(0x0296b2b0, &helper_ai_0296b2b0);
BOTW_EXPORT(0x02d39568, &helper_ai_02d39568);
BOTW_EXPORT(0x02d3a418, &helper_ai_02d3a418);
BOTW_EXPORT(0x02d3a54c, &helper_ai_02d3a54c);
BOTW_EXPORT(0x02d3bc04, &helper_ai_02d3bc04);
BOTW_EXPORT(0x02d3bd38, &helper_ai_02d3bd38);
BOTW_EXPORT(0x02d3bfac, &helper_ai_02d3bfac);
BOTW_EXPORT(0x02d3c4f8, &helper_ai_02d3c4f8);
BOTW_EXPORT(0x02d3c62c, &helper_ai_02d3c62c);
BOTW_EXPORT(0x02d3c8a0, &helper_ai_02d3c8a0);
BOTW_EXPORT(0x02d3cb08, &helper_ai_02d3cb08);
BOTW_EXPORT(0x024e15ac, &helper_ai_024e15ac);
BOTW_EXPORT(0x0264b008, &helper_ai_0264b008);
BOTW_EXPORT(0x026e7c80, &helper_ai_026e7c80);
BOTW_EXPORT(0x026fae84, &helper_ai_026fae84);
BOTW_EXPORT(0x027b4eb4, &helper_ai_027b4eb4);
BOTW_EXPORT(0x0254a300, &helper_ai_0254a300);
BOTW_EXPORT(0x02596710, &helper_ai_02596710);
BOTW_EXPORT(0x02605300, &helper_ai_02605300);
BOTW_EXPORT(0x026f67d4, &helper_ai_026f67d4);
BOTW_EXPORT(0x02715330, &helper_ai_02715330);
BOTW_EXPORT(0x0274df9c, &helper_ai_0274df9c);
BOTW_EXPORT(0x0281fe5c, &helper_ai_0281fe5c);
BOTW_EXPORT(0x028cc5f8, &helper_ai_028cc5f8);
BOTW_EXPORT(0x0290ca04, &helper_ai_0290ca04);
BOTW_EXPORT(0x02d08ffc, &helper_ai_02d08ffc);
BOTW_EXPORT(0x02d091a8, &helper_ai_02d091a8);
BOTW_EXPORT(0x02d09420, &helper_ai_02d09420);
BOTW_EXPORT(0x02d3a680, &helper_ai_02d3a680);
BOTW_EXPORT(0x024dc354, &helper_ai_024dc354);
BOTW_EXPORT(0x0260e144, &helper_ai_0260e144);
BOTW_EXPORT(0x02616420, &helper_ai_02616420);
BOTW_EXPORT(0x0261b41c, &helper_ai_0261b41c);
BOTW_EXPORT(0x026349f4, &helper_ai_026349f4);
BOTW_EXPORT(0x0267d5dc, &helper_ai_0267d5dc);
BOTW_EXPORT(0x02848d0c, &helper_ai_02848d0c);
BOTW_EXPORT(0x02d40464, &helper_ai_02d40464);
BOTW_EXPORT(0x026d48fc, &helper_ai_026d48fc);
BOTW_EXPORT(0x0271aaa4, &helper_ai_0271aaa4);
BOTW_EXPORT(0x0256ba40, &helper_ai_0256ba40);
BOTW_EXPORT(0x025d9080, &helper_ai_025d9080);
BOTW_EXPORT(0x026d5eb4, &helper_ai_026d5eb4);
BOTW_EXPORT(0x0277a888, &helper_ai_0277a888);
BOTW_EXPORT(0x02794d08, &helper_ai_02794d08);
BOTW_EXPORT(0x029aa224, &helper_ai_029aa224);
BOTW_EXPORT(0x024cc138, &helper_ai_024cc138);
BOTW_EXPORT(0x025274f8, &helper_ai_025274f8);
BOTW_EXPORT(0x0254c9f4, &helper_ai_0254c9f4);
BOTW_EXPORT(0x0258b228, &helper_ai_0258b228);
BOTW_EXPORT(0x02599c4c, &helper_ai_02599c4c);
BOTW_EXPORT(0x025c3030, &helper_ai_025c3030);
BOTW_EXPORT(0x025ff30c, &helper_ai_025ff30c);
BOTW_EXPORT(0x0267dbc0, &helper_ai_0267dbc0);
BOTW_EXPORT(0x02837720, &helper_ai_02837720);
BOTW_EXPORT(0x02d38944, &helper_ai_02d38944);
BOTW_EXPORT(0x02d3add4, &helper_ai_02d3add4);
BOTW_EXPORT(0x02d3de38, &helper_ai_02d3de38);
BOTW_EXPORT(0x0327ab0c, &helper_ai_0327ab0c);
BOTW_EXPORT(0x0258b110, &helper_ai_0258b110);
BOTW_EXPORT(0x02784fc0, &helper_ai_02784fc0);

} // namespace uking::ai
