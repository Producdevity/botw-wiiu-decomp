// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_ai_02830f1c(u32 self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0282feb4u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 5u;
    if (!(((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x20u) + 0xffffffffu)) +
           (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x20u) +
           ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x20u)) +
             0xffffffffull) >>
            32)) != 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0xffffffffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0xffffffffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0u;
        const u32 res_3 = botw::abi::call<u32>(0x02830d64u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        if (!(res_3 == 0u)) {
            botw::abi::call<void>(0x02b47ff0u, ptr_res_1,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        }
    }
    return;
}

void helper_ai_02861d20(void* self, u32 param_b) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488eb8u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488eb8u>() = 1u;
        botw::global_at<be<u32>, 0x10488eb4u>() = 0x10148988u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<u8>(ptr_val_4, 0x7e0u) = static_cast<u8>(param_b);
            }
        }
    }
    return;
}

void helper_ai_0287c64c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_11 = static_cast<f32>(static_cast<f64>(ftmp_6) *
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
    const f32 ftmp_13 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) *
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
    const f32 ftmp_14 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) *
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_11);
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_17);
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_20);
    const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_23);
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_19;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_25;
    const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_22;
    const f32 ftmp_28 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    const f32 ftmp_29 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
    fieldAt<be<f32>>(param_b, 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_11) + static_cast<f64>(ftmp_26)));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_28);
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_29);
    return;
}

f32 helper_ai_02921c6c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          local_buf.ptr());
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 /
                          std::sqrt(static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                            0x224u))))))))))))) *
                     static_cast<f64>(
                         (1.0 /
                          std::sqrt(static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                            0x224u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return static_cast<f32>(
        static_cast<f64>(fval_1) *
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u)))))))))));
}

u32 helper_ai_02994bc0(void* self) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x11cu))) == 13) {
        return 0u;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x11cu))) == 14) {
            return 0u;
        } else {
            const f32 ftmp_1 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
            const f32 fres_3 =
                botw::abi::call<f32>(0x03c6fcc8u, (reinterpret_cast<u8*>(self) + 0x110u),
                                     (reinterpret_cast<u8*>(self) + 0x104u));
            if (!(static_cast<f64>(fres_3) >
                  static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(ftmp_1) * static_cast<f64>(ftmp_1))))) {
                return 0u;
            } else {
                return 1u;
            }
        }
    }
}

void helper_ai_024ce5bc(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100c9618u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<be<f32>>(ptr_val_2, 0x9fcu) = static_cast<f32>(-1.0f);
            }
        }
    }
    return;
}

void helper_ai_024cef4c(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100c9618u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<be<f32>>(ptr_val_2, 0x9fcu) = static_cast<f32>(0.0f);
            }
        }
    }
    return;
}

u32 helper_ai_024f46f8(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    const u32 res_2 = virtualCall<u32>(ptr_res_1, 0x1cu, 7u);
    const u32 res_3 = botw::abi::call<u32>(0x025e8af0u, self);
    u32 val_7 = 0u;
    if (!(res_3 == 0u)) {
        u32 val_6 = 0u;
        if (!(static_cast<s32>(res_2) == 12)) {
            u32 val_5 = 0u;
            if (!(static_cast<s32>(res_2) == 13)) {
                u32 val_4 = 0u;
                if (!(static_cast<s32>(res_2) == 11)) {
                    val_4 = 1u;
                }
                val_5 = val_4;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

u32 helper_ai_025f22ec(void* self) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_7 = 1u;
    if (!(res_2 == 0u)) {
        const u32 res_3 = botw::abi::call<u32>(0x0378da88u, res_2);
        u32 val_6 = 1u;
        if (!(res_3 == 0u)) {
            const u32 res_4 =
                botw::abi::call<u32>(0x02b68d54u, tmp_1, res_2,
                                     static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))));
            u32 val_5 = 1u;
            if (!(res_4 == 0u)) {
                val_5 = 0u;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

void helper_ai_0274b08c(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10123600u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) | 0x2u);
                fieldAt<be<u32>>(ptr_val_3, 0xa0cu) = tmp_5;
            }
        }
    }
    return;
}

void helper_ai_02750bc0(void* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 130u);
    if (!(ptr_res_1 == nullptr)) {
        const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x100u)) & 0xffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
        if (!(((~(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) + 0xffffffffu)) +
               static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) +
               ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) +
                 0xffffffffull) >>
                32)) == 0u)) {
            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x100u)) >> 10u) & 0x1u) == 0u)) {
                const u32 res_4 = botw::abi::call<u32>(0x02750b10u, self);
                if (!(res_4 == 0u)) {
                    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                    fieldAt<be<u32>>(tmp_5, 0x0u) =
                        (static_cast<u32>(
                             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                         0x1u);
                }
            }
        }
    }
    return;
}

void helper_ai_027f0e6c(void* self, u32 param_b, u32 param_c, u32 param_d) {
    if (param_b == 0u) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 tmp_2 =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0xf7ffffffu);
        fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
        if (param_c == 0u) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                               0xfdffffffu);
            fieldAt<be<u32>>(tmp_3, 0x364u) = tmp_4;
            if (param_d == 0u) {
                auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(
                                       rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                                   0xfeffffffu);
                fieldAt<be<u32>>(tmp_5, 0x364u) = tmp_6;
                return;
            } else {
                auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(
                                       rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                                   0x1000000u);
                fieldAt<be<u32>>(tmp_7, 0x364u) = tmp_8;
                return;
            }
        } else {
            auto* tmp_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const u32 tmp_10 = (static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                                0x2000000u);
            fieldAt<be<u32>>(tmp_9, 0x364u) = tmp_10;
            if (param_d != 0u) {
                auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_12 = (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                                    0x1000000u);
                fieldAt<be<u32>>(tmp_11, 0x364u) = tmp_12;
                return;
            } else {
                auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_14 = (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                                    0xfeffffffu);
                fieldAt<be<u32>>(tmp_13, 0x364u) = tmp_14;
                return;
            }
        }
    } else {
        auto* tmp_15 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 tmp_16 =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
             0x8000000u);
        fieldAt<be<u32>>(tmp_15, 0x364u) = tmp_16;
        if (param_c != 0u) {
            auto* tmp_17 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const u32 tmp_18 = (static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                                0x2000000u);
            fieldAt<be<u32>>(tmp_17, 0x364u) = tmp_18;
            if (param_d != 0u) {
                auto* tmp_19 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_20 = (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                                    0x1000000u);
                fieldAt<be<u32>>(tmp_19, 0x364u) = tmp_20;
                return;
            } else {
                auto* tmp_21 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_22 = (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                                    0xfeffffffu);
                fieldAt<be<u32>>(tmp_21, 0x364u) = tmp_22;
                return;
            }
        } else {
            auto* tmp_23 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const u32 tmp_24 = (static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                                0xfdffffffu);
            fieldAt<be<u32>>(tmp_23, 0x364u) = tmp_24;
            if (param_d == 0u) {
                auto* tmp_25 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_26 = (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                                    0xfeffffffu);
                fieldAt<be<u32>>(tmp_25, 0x364u) = tmp_26;
                return;
            } else {
                auto* tmp_27 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_28 = (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                                    0x1000000u);
                fieldAt<be<u32>>(tmp_27, 0x364u) = tmp_28;
                return;
            }
        }
    }
}

u32 helper_ai_027f7f44(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (ptr_res_1 == nullptr) {
        return 0u;
    } else {
        if (((~(((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x258u)) & 0xffffu) ^ 0x17u) +
                0xffffffffu)) +
             ((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x258u)) & 0xffffu) ^ 0x17u) +
             ((static_cast<u64>(
                   ((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x258u)) & 0xffffu) ^ 0x17u)) +
               0xffffffffull) >>
              32)) == 0u) {
            return 0u;
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x027f7ddcu, self, (reinterpret_cast<u8*>(self) + 0x74u));
            if (res_2 == 0u) {
                return 0u;
            } else {
                return 1u;
            }
        }
    }
}

void helper_ai_0281780c(void* self) {
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x9cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486fbcu>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x9cu)), 0x0u));
        botw::global_at<be<u32>, 0x10486fbcu>() = 1u;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x1013d680u;
        ptr_val_5 = tmp_3;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x0u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                fieldAt<u8>(ptr_val_5, 0x354u) = static_cast<u8>(1u);
            }
        }
    }
    return;
}

void helper_ai_028d2d80(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015978cu;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_6 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xf00u)) & 0xfffffff3u);
                fieldAt<be<u32>>(ptr_val_3, 0xf00u) = tmp_6;
            }
        }
    }
    return;
}

u32 helper_ai_0297428c(void* self) {
    u32 val_11 = 0u;
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u) {
        u32 val_4 = 0u;
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u) {
            val_4 = 0u;
        } else {
            const u32 res_2 = botw::abi::call<u32>(
                0x02a2a58cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()));
            u32 val_3 = 1u;
            if (!(res_2 != 0u)) {
                val_3 = 0u;
            }
            val_4 = val_3;
        }
        val_11 = val_4;
    } else {
        const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>());
        const u32 res_6 = botw::abi::call<u32>(
            0x02a2a540u, static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()));
        u32 val_10 = 1u;
        if (!(res_6 != 0u)) {
            u32 val_9 = 0u;
            if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) ==
                0u) {
                val_9 = 0u;
            } else {
                const u32 res_7 = botw::abi::call<u32>(0x02a2a58cu, tmp_5);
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
    return (val_11 & 0xffu);
}

void helper_ai_029ac94c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x029ac918u, self, local_buf.ptr());
    botw::abi::call<void>(0x0339e31cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0344ae90u, res_1, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res_1, 0x10549dd0u);
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10178520u>("\343\201\247\343\201\246\343\201\217\343\202\213"),
                     nullptr);
    return;
}

void helper_ai_02d38034(void* self, u32 param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
    const f32 ftmp_5 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x40u) = static_cast<f32>(fparam_1);
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x3cu) = static_cast<f32>(ftmp_5);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d380c0(void* self, u32 param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    const f32 ftmp_5 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x44u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x48u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d3814c(void* self, u32 param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    const f32 ftmp_5 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x4cu) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x50u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_0327513c(void* self, void* param_b, u32 param_c) {
    void* ptr_val_16 = nullptr;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >= 8u) {
        fieldAt<gptr<void>>((reinterpret_cast<u8*>(self) + 0x8cu), 0x0u) = self;
        void* ptr_val_7 = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >= 8u) {
            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x8cu), 0x4u) = param_c;
            void* ptr_val_3 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >= 8u) {
                ptr_val_3 = (reinterpret_cast<u8*>(self) + 0x8cu);
            } else {
                ptr_val_3 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x8cu)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) << 3u) |
                               (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >> 29u)) &
                              0xfffffff8u));
            }
            ptr_val_7 = ptr_val_3;
        } else {
            auto* tmp_5 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x8cu)) +
                           (((static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) << 3u) |
                             (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >> 29u)) &
                            0xfffffff8u));
            fieldAt<be<u32>>(tmp_5, 0x4u) = param_c;
            void* ptr_val_6 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) < 8u) {
                ptr_val_6 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x8cu)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) << 3u) |
                               (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >> 29u)) &
                              0xfffffff8u));
            } else {
                ptr_val_6 = (reinterpret_cast<u8*>(self) + 0x8cu);
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_16 = ptr_val_7;
    } else {
        const u32 tmp_9 = (((static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) << 3u) |
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >> 29u)) &
                           0xfffffff8u);
        fieldAt<gptr<void>>((reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x8cu)) + tmp_9),
                            0x0u) = self;
        void* ptr_val_15 = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) < 8u) {
            auto* tmp_11 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x8cu)) +
                            (((static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) << 3u) |
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >> 29u)) &
                             0xfffffff8u));
            fieldAt<be<u32>>(tmp_11, 0x4u) = param_c;
            void* ptr_val_12 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) < 8u) {
                ptr_val_12 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x8cu)) +
                              (((static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) << 3u) |
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >> 29u)) &
                               0xfffffff8u));
            } else {
                ptr_val_12 = (reinterpret_cast<u8*>(self) + 0x8cu);
            }
            ptr_val_15 = ptr_val_12;
        } else {
            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x8cu), 0x4u) = param_c;
            void* ptr_val_14 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >= 8u) {
                ptr_val_14 = (reinterpret_cast<u8*>(self) + 0x8cu);
            } else {
                ptr_val_14 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x8cu)) +
                              (((static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) << 3u) |
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) >> 29u)) &
                               0xfffffff8u));
            }
            ptr_val_15 = ptr_val_14;
        }
        ptr_val_16 = ptr_val_15;
    }
    fieldAt<gptr<void>>(param_b, 0x4u) = ptr_val_16;
    fieldAt<be<u32>>(param_b, 0x0u) = 0x3276494u;
    fieldAt<be<u32>>(self, 0xccu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) + 0x1u);
    return;
}

void helper_ai_03275298(void* self, void* param_b, u32 param_c) {
    void* ptr_val_16 = nullptr;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >= 0x20u) {
        fieldAt<gptr<void>>((reinterpret_cast<u8*>(self) + 0xd0u), 0x0u) = self;
        void* ptr_val_7 = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >= 0x20u) {
            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xd0u), 0x4u) = param_c;
            void* ptr_val_3 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >= 0x20u) {
                ptr_val_3 = (reinterpret_cast<u8*>(self) + 0xd0u);
            } else {
                ptr_val_3 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xd0u)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) << 3u) |
                               (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >> 29u)) &
                              0xfffffff8u));
            }
            ptr_val_7 = ptr_val_3;
        } else {
            auto* tmp_5 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xd0u)) +
                           (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) << 3u) |
                             (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >> 29u)) &
                            0xfffffff8u));
            fieldAt<be<u32>>(tmp_5, 0x4u) = param_c;
            void* ptr_val_6 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) < 0x20u) {
                ptr_val_6 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xd0u)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) << 3u) |
                               (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >> 29u)) &
                              0xfffffff8u));
            } else {
                ptr_val_6 = (reinterpret_cast<u8*>(self) + 0xd0u);
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_16 = ptr_val_7;
    } else {
        const u32 tmp_9 = (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) << 3u) |
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >> 29u)) &
                           0xfffffff8u);
        fieldAt<gptr<void>>((reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xd0u)) + tmp_9),
                            0x0u) = self;
        void* ptr_val_15 = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) < 0x20u) {
            auto* tmp_11 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xd0u)) +
                            (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) << 3u) |
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >> 29u)) &
                             0xfffffff8u));
            fieldAt<be<u32>>(tmp_11, 0x4u) = param_c;
            void* ptr_val_12 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) < 0x20u) {
                ptr_val_12 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xd0u)) +
                              (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) << 3u) |
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >> 29u)) &
                               0xfffffff8u));
            } else {
                ptr_val_12 = (reinterpret_cast<u8*>(self) + 0xd0u);
            }
            ptr_val_15 = ptr_val_12;
        } else {
            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xd0u), 0x4u) = param_c;
            void* ptr_val_14 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >= 0x20u) {
                ptr_val_14 = (reinterpret_cast<u8*>(self) + 0xd0u);
            } else {
                ptr_val_14 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xd0u)) +
                              (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) << 3u) |
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) >> 29u)) &
                               0xfffffff8u));
            }
            ptr_val_15 = ptr_val_14;
        }
        ptr_val_16 = ptr_val_15;
    }
    fieldAt<gptr<void>>(param_b, 0x4u) = ptr_val_16;
    fieldAt<be<u32>>(param_b, 0x0u) = 0x327657cu;
    fieldAt<be<u32>>(self, 0x1d0u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x1d0u)) + 0x1u);
    return;
}

u32 helper_ai_0253d468(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (ptr_res_1 != nullptr) {
        u32 val_3 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) != 0u)) {
            u32 val_2 = 0u;
            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x180u))) >
                    static_cast<f64>(0.0f)))) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        return (val_3 & 0xffu);
    } else {
        return 0u;
    }
}

u32 helper_ai_0253d50c(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (ptr_res_1 != nullptr) {
        u32 val_3 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
            u32 val_2 = 0u;
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x180u))) >
                  static_cast<f64>(0.0f))) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        return (val_3 & 0xffu);
    } else {
        return 0u;
    }
}

void helper_ai_026207dc(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f9050u;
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
    return;
}

void helper_ai_02620864(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f9050u;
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
    return;
}

void helper_ai_0265b5c0(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101025c0u;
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
    return;
}

void helper_ai_0265b648(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101025c0u;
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
    return;
}

void helper_ai_027973c8(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x1012e318u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_2, 0xb94u) = 0u;
            }
        }
    }
    return;
}

u32 helper_ai_027fc878(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 33u);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101399d0u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_0285cc1c(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488eb8u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488eb8u>() = 1u;
        botw::global_at<be<u32>, 0x10488eb4u>() = 0x101480b0u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                fieldAt<u8>(ptr_val_3, 0x7e1u) = static_cast<u8>(1u);
            }
        }
    }
    return;
}

void helper_ai_028d18d0(void* self) {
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
                fieldAt<be<u32>>(ptr_val_3, 0xec4u) = 0u;
            }
        }
    }
    return;
}

void helper_ai_028fec9c(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1015ef5cu;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_3, 0xa18u) = 3u;
            }
        }
    }
    return;
}

u32 helper_ai_0296bb90(void* self) {
    u32 val_10 = 0u;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) < 1u) {
        const u32 res_2 = botw::abi::call<u32>(0x0339a0d0u);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_10 = val_3;
    } else {
        u32 val_9 = 0u;
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) ==
            1u) {
            const u32 res_5 = botw::abi::call<u32>(0x0339a1b8u);
            u32 val_8 = 0u;
            if (res_5 != 0u) {
                val_8 = 1u;
            } else {
                const u32 res_6 = botw::abi::call<u32>(0x0339a214u);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        } else {
            val_9 = 0u;
        }
        val_10 = val_9;
    }
    return val_10;
}

u32 helper_ai_0296bc18(void* self) {
    u32 val_10 = 0u;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) < 1u) {
        const u32 res_2 = botw::abi::call<u32>(0x0339a0e0u);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_10 = val_3;
    } else {
        u32 val_9 = 0u;
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) ==
            1u) {
            const u32 res_5 = botw::abi::call<u32>(0x0339a1c0u);
            u32 val_8 = 0u;
            if (res_5 != 0u) {
                val_8 = 1u;
            } else {
                const u32 res_6 = botw::abi::call<u32>(0x0339a21cu);
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        } else {
            val_9 = 0u;
        }
        val_10 = val_9;
    }
    return val_10;
}

u32 helper_ai_02502bc8(void* self) {
    const u32 res_1 = botw::abi::call<u32>(
        0x0294d674u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    if (res_1 != 0u) {
        u32 val_3 = 0u;
        if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
            u32 val_2 = 0u;
            if (!(static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x9f4u))) >
                  static_cast<f64>(1.1920929e-07f))) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        return (val_3 & 0xffu);
    } else {
        return 0u;
    }
}

u32 helper_ai_02592f60(void* self) {
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) < 0) {
        u32 val_3 = 0u;
        if (!(static_cast<s32>(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) > 0)) {
            const u32 res_1 =
                botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            u32 val_2 = 0u;
            if (!(res_1 != 0u)) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        return (val_3 & 0xffu);
    } else {
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x94u))) >
            static_cast<f64>(0.0f)) {
            u32 val_6 = 0u;
            if (!(static_cast<s32>(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) > 0)) {
                const u32 res_4 = botw::abi::call<u32>(
                    0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                u32 val_5 = 0u;
                if (!(res_4 != 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            return (val_6 & 0xffu);
        } else {
            return 1u;
        }
    }
}

void helper_ai_0269ba74(void* self, u32 param_b) {
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<u8>(self, 0x149u) = static_cast<u8>(1u);
            u32 loop_val_2 = 0u;
            u32 loop_val_3 = 3u;
            while (true) {
                botw::abi::call<void>(0x0269b54cu, tmp_1, param_b, loop_val_2);
                if ((loop_val_3 + 0xffffffffu) != 0u) {
                    loop_val_2 = (loop_val_2 + 0x1u);
                    loop_val_3 = (loop_val_3 + 0xffffffffu);
                    continue;
                } else {
                    loop_val_2 = (loop_val_2 + 0x1u);
                    loop_val_3 = (loop_val_3 + 0xffffffffu);
                    break;
                }
            }
        }
    }
    return;
}

void helper_ai_02725024(void* self) {
    botw::abi::call<void>(0x0294c588u);
    botw::abi::call<void>(0x02950aa0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                          static_cast<f32>(0.0f));
    botw::abi::call<void>(0x02950ad8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                          static_cast<f32>(0.0f));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011df1cu>("\347\265\202\344\272\206"), nullptr);
    return;
}

void helper_ai_0273e69c(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u))) > static_cast<f64>(0.0f)))) {
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                    rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u))) < static_cast<f64>(1.0f)))) {
            const u32 tmp_1 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) ^ 0x80000000u);
            const f32 ftmp_2 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_1;
            if (!(static_cast<f64>(
                      static_cast<f32>((-((static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(static_cast<f64>(
                                                    fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                static_cast<f64>(4503601774854144.0)))) *
                                           static_cast<f64>(0.100000001f)) -
                                          static_cast<f64>(ftmp_2))))) < static_cast<f64>(0.0f))) {
                if (!(!(static_cast<f64>(static_cast<f32>(
                            (-((static_cast<f64>(static_cast<f32>(
                                    (static_cast<f64>(static_cast<f64>(
                                         fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                     static_cast<f64>(4503601774854144.0)))) *
                                static_cast<f64>(0.100000001f)) -
                               static_cast<f64>(ftmp_2))))) > static_cast<f64>(1.0f)))) {
                }
            } else {
            }
        }
    }
    return;
}

void helper_ai_0273e86c(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) > static_cast<f64>(0.0f)))) {
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                    rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) < static_cast<f64>(1.0f)))) {
            const u32 tmp_1 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) ^ 0x80000000u);
            const f32 ftmp_2 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_1;
            if (!(static_cast<f64>(
                      static_cast<f32>((-((static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(static_cast<f64>(
                                                    fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                static_cast<f64>(4503601774854144.0)))) *
                                           static_cast<f64>(0.100000001f)) -
                                          static_cast<f64>(ftmp_2))))) < static_cast<f64>(0.0f))) {
                if (!(!(static_cast<f64>(static_cast<f32>(
                            (-((static_cast<f64>(static_cast<f32>(
                                    (static_cast<f64>(static_cast<f64>(
                                         fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                     static_cast<f64>(4503601774854144.0)))) *
                                static_cast<f64>(0.100000001f)) -
                               static_cast<f64>(ftmp_2))))) > static_cast<f64>(1.0f)))) {
                }
            } else {
            }
        }
    }
    return;
}

void helper_ai_0281e854(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0281e7a0u, self, param_b);
    if (static_cast<s32>(res_1) == 8) {
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_1;
        if (param_c == 0u) {
            const u32 tmp_3 =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x18u)) &
                 ~((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) & 0x20u)
                       ? 0u
                       : (1u << (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                 0x1fu))));
            fieldAt<be<u32>>(self, 0x18u) = tmp_3;
            return;
        } else {
            const u32 tmp_6 =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x18u)) |
                 ((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) & 0x20u)
                      ? 0u
                      : (1u << (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                0x1fu))));
            fieldAt<be<u32>>(self, 0x18u) = tmp_6;
            return;
        }
    }
}

void helper_ai_02834700(void* self) {
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 37u);
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    auto* ptr_res_4 = botw::abi::call<void*>(0x0282feb4u, self);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x24u));
    fieldAt<be<u32>>(ptr_res_4, 0x28u) = res_1;
    fieldAt<be<f32>>(ptr_res_4, 0x2cu) = static_cast<f32>(ftmp_2);
    if (!(static_cast<s32>(tmp_5) != 4)) {
        fieldAt<be<u32>>(ptr_res_4, 0x24u) = res_1;
    }
    return;
}

f32 helper_ai_028a3104(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_11);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_13;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_16;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_10;
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_19);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_20);
    return static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_8) - static_cast<f64>(ftmp_17))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_8) - static_cast<f64>(ftmp_17)))))));
}

u32 helper_ai_024c9dbc(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100c85b4u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_024f1754(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ce3d8u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_024f596c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ceb88u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_024f7d64(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cf078u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_024ff02c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d0858u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02501480(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d1134u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02503e20(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d186cu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_025106d8(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d4190u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0253cc7c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d9568u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_025458e4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100daff0u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02551e2c(void* self) {
    u32 val_4 = 1u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u)) {
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        const u32 res_2 = botw::abi::call<u32>(0x02b83600u);
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return val_4;
}

u32 helper_ai_025e954c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f13ecu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_025f71a0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    u32 val_8 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        const u32 tmp_1 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x100f2c04u>());
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x100f2c00u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_5;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
        const u32 res_6 = botw::abi::call<u32>(0x0370f324u, tmp_1, 3u, 0u,
                                               static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x0u)), 0u,
                                               local_buf.ptr(), 1u);
        u32 val_7 = 0u;
        if (!(res_6 == 0u)) {
            val_7 = 1u;
        }
        val_8 = val_7;
    }
    return (val_8 & 0xffu);
}

u32 helper_ai_025f729c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    u32 val_8 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        const u32 tmp_1 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x100f2c0cu>());
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x100f2c08u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_5;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
        const u32 res_6 = botw::abi::call<u32>(0x0370f324u, tmp_1, 3u, 0u,
                                               static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x0u)), 0u,
                                               local_buf.ptr(), 1u);
        u32 val_7 = 0u;
        if (!(res_6 == 0u)) {
            val_7 = 1u;
        }
        val_8 = val_7;
    }
    return (val_8 & 0xffu);
}

u32 helper_ai_0262779c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f9d50u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02661e18(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10103290u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02664238(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10103620u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0269e78c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010bba0u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_026ce888(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0u)) {
        botw::abi::call<void>(
            0x0348cfa4u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            static_cast<f32>(1.0f));
    }
    botw::abi::call<void>(0x026ce6f0u, self);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10112f24u>("\351\200\232\345\270\270"), nullptr);
    return;
}

void helper_ai_02752380(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x037966a8u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    if (!(res_2 == 0u)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
            const u32 res_4 = botw::abi::call<u32>(0x0344a538u, res_2);
            if (!(res_4 != 0u)) {
                const f32 ftmp_5 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>());
                const f32 ftmp_7 = static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>());
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
                const f32 ftmp_9 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
            }
            botw::abi::call<void>(0x0370f004u);
        }
    }
    return;
}

u32 helper_ai_02752fac(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124078u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02762010(void* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_5 = 1u;
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 1u;
        if (!(flag_3)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_027dd634(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101346e8u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02800ab4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013a260u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

f32 helper_ai_028057e4(u32 self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x027fe888u, self);
    if (res_1 == 0u) {
        return 1.0f;
    } else {
        auto* ptr_res_2 = botw::abi::call<void*>(0x027fe888u, self);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xbu;
        if (((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x64u)) & 0x800u) + 0xffffffffu)) +
             (static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x64u)) & 0x800u) +
             ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x64u)) & 0x800u)) +
               0xffffffffull) >>
              32)) == 0u) {
            return 0.00999999978f;
        } else {
            return 1.0f;
        }
    }
}

u32 helper_ai_028209cc(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013e744u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0283c534(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10142a68u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02871684(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014a608u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0288a500(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014e0a8u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0288c50c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014e430u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0289f85c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10152918u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 45u);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_028a6c04(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0294ee18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 = botw::abi::call<u32>(0x0259572cu, self);
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 41u, res_1);
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_028fbdd0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015e810u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0290e71c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10161e64u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0295bd94(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016d9bcu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02988c00(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10174764u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 val_3 = 0u;
        if (!(res_2 != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_024f9ec4(u32 self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x025c9618u, self);
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cfc00u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_024fdd40(u32 self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x025c9618u, self);
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d0240u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02530108(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    u32 val_7 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        const u32 tmp_1 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x100d74f0u>());
        const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x100d74f4u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
        const u32 res_5 =
            botw::abi::call<u32>(0x0370f324u, tmp_1, 0x47u, 0u, 0u, 0u, local_buf.ptr(), 1u);
        u32 val_6 = 0u;
        if (!(res_5 == 0u)) {
            val_6 = 1u;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

void helper_ai_02548d14(void* self, f32 fparam_1, f32 fparam_2, f32 fparam_3) {
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                 static_cast<f64>(841.0f)))) > static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                                     static_cast<f64>(841.0f))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                                     static_cast<f64>(841.0f))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                      static_cast<f64>(841.0f))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               ((static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                                static_cast<f64>(841.0f))))))) *
                static_cast<f64>(0.5f))));
    }
    const f32 ftmp_6 = static_cast<f32>(
        static_cast<f64>(
            ((static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(fval_1) *
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                           static_cast<f64>(841.0f)))))) -
                  static_cast<f64>(fparam_2)) >= 0.0)
                 ? static_cast<f64>(fparam_2)
                 : static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(fval_1) *
                       static_cast<f64>(static_cast<f32>(
                           ((static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                            static_cast<f64>(841.0f)))))))) *
        static_cast<f64>(fparam_3));
    const f32 ftmp_10 = static_cast<f32>(
        static_cast<f64>(
            ((static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(fval_1) *
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                           static_cast<f64>(841.0f)))))) -
                  static_cast<f64>(fparam_1)) >= 0.0)
                 ? static_cast<f64>(fparam_1)
                 : static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(fval_1) *
                       static_cast<f64>(static_cast<f32>(
                           ((static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) +
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)))))) +
                            static_cast<f64>(841.0f)))))))) *
        static_cast<f64>(fparam_3));
    fieldAt<be<f32>>(self, 0x68u) = static_cast<f32>(ftmp_6);
    fieldAt<be<f32>>(self, 0x64u) = static_cast<f32>(ftmp_10);
    return;
}

void helper_ai_025c8094(void* self) {
    if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        botw::abi::call<void>(0x0317f94cu, rawPtr(fieldAt<gptr<void>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x1c4u)) == 0u)) {
            auto* ptr_res_2 = virtualCall<void*>(
                rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(tmp_1) + 0x1c4u), 0x0u)), 0x38u,
                15u);
            if (!(ptr_res_2 == nullptr)) {
                const u32 tmp_3 = (static_cast<u32>(fieldAt<u8>(ptr_res_2, 0x0u)) & 0xfffffffeu);
                fieldAt<u8>(ptr_res_2, 0x0u) = static_cast<u8>(tmp_3);
            }
        }
    }
    return;
}

void helper_ai_02625498(void* self, void* param_b, u32 param_c) {
    void* ptr_val_1 = (reinterpret_cast<u8*>(self) + 0x134u);
    if (!(param_c >= 4u)) {
        ptr_val_1 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x134u)) +
                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u));
    }
    botw::abi::call<void>(0x026252fcu, self, param_b, ptr_val_1);
    const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x364u)) | 0x4000u);
    fieldAt<be<u32>>(param_b, 0x364u) = tmp_2;
    botw::abi::call<void>(0x02b749d8u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02b74a50u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return;
}

u32 helper_ai_02669ad0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10104758u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_3 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x98u)) == 0u)) {
            u32 val_2 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x99u)) == 0u)) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

f32 helper_ai_02801b90(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_1;
    const f32 fres_2 = botw::abi::call<f32>(0x028019b0u, self, local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_1;
    const f32 fres_3 =
        botw::abi::call<f32>(0x02801b24u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    return static_cast<f32>(
        static_cast<f64>(static_cast<f32>(static_cast<f64>(fres_2) + static_cast<f64>(fres_3))) *
        static_cast<f64>(0.5f));
}

u32 helper_ai_028662c0(void* self, u32 param_b) {
    u32 val_10 = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x210u))) >= 0) {
        u32 val_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x210u));
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x210u))) <= 3)) {
            val_1 = 3u;
        }
        u32 val_5 = 0u;
        if (param_b < 1u) {
            void* ptr_val_2 = (reinterpret_cast<u8*>(self) + 0x70u);
            if (!(val_1 >= 4u)) {
                ptr_val_2 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x70u)) +
                             (((val_1 << 2u) | (val_1 >> 30u)) & 0xfffffffcu));
            }
            val_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x0u));
        } else {
            u32 val_4 = 0u;
            if (param_b == 1u) {
                void* ptr_val_3 = (reinterpret_cast<u8*>(self) + 0x80u);
                if (!(val_1 >= 4u)) {
                    ptr_val_3 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x80u)) +
                                 (((val_1 << 2u) | (val_1 >> 30u)) & 0xfffffffcu));
                }
                val_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x0u));
            } else {
                val_4 = 0u;
            }
            val_5 = val_4;
        }
        val_10 = val_5;
    } else {
        u32 val_9 = 0u;
        if (param_b < 1u) {
            void* ptr_val_6 = (reinterpret_cast<u8*>(self) + 0x70u);
            if (!(0u >= 4u)) {
                ptr_val_6 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x70u)) +
                             (((0u << 2u) | (0u >> 30u)) & 0xfffffffcu));
            }
            val_9 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0x0u));
        } else {
            u32 val_8 = 0u;
            if (param_b == 1u) {
                void* ptr_val_7 = (reinterpret_cast<u8*>(self) + 0x80u);
                if (!(0u >= 4u)) {
                    ptr_val_7 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x80u)) +
                                 (((0u << 2u) | (0u >> 30u)) & 0xfffffffcu));
                }
                val_8 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x0u));
            } else {
                val_8 = 0u;
            }
            val_9 = val_8;
        }
        val_10 = val_9;
    }
    return val_10;
}

void helper_ai_028d7dd4(void* self) {
    const f32 fres_1 = botw::abi::call<f32>(0x0208dcd4u, self);
    if (!(!(static_cast<f64>(fres_1) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_4 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))))) *
                        static_cast<f64>(fres_1)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))) *
                                     static_cast<f64>(0.5f))))));
        const f32 ftmp_5 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0xcu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))))) *
                        static_cast<f64>(fres_1)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))) *
                                     static_cast<f64>(0.5f))))));
        const f32 ftmp_8 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))))) *
                        static_cast<f64>(fres_1)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))) *
                                     static_cast<f64>(0.5f))))));
        const f32 ftmp_9 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))))) *
                        static_cast<f64>(fres_1)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(fres_1)))) *
                                     static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_8);
        fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_9);
        fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_4);
        fieldAt<be<f32>>(self, 0xcu) = static_cast<f32>(ftmp_5);
    }
    return;
}

void helper_ai_028f76b4(void* self, void* param_b, u32 param_c) {
    void* ptr_val_1 = (reinterpret_cast<u8*>(self) + 0x224u);
    if (!(param_c >= 4u)) {
        ptr_val_1 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x224u)) +
                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u));
    }
    botw::abi::call<void>(0x028f75a8u, self, param_b, ptr_val_1);
    const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x364u)) | 0x4000u);
    fieldAt<be<u32>>(param_b, 0x364u) = tmp_2;
    botw::abi::call<void>(0x02b749d8u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02b74a50u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return;
}

u32 helper_ai_02913f9c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101630b0u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_3 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
            u32 val_2 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) == 0u)) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02914018(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101630c0u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_3 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
            u32 val_2 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) == 0u)) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_024c6554(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104872dcu>()) != 0u)) {
        botw::global_at<be<u32>, 0x104872dcu>() = 1u;
        botw::global_at<be<u32>, 0x104872f0u>() = 0x100c844cu;
    }
    if (param_b != 0x104872f0u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x100c83dcu;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_024d6574(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ca460u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_3 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_2 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))) >
              static_cast<f64>(0.0f))) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

void helper_ai_024eaa98(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 res_2 = botw::abi::call<u32>(
            0x02001e54u, (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0xa84u),
            static_cast<f32>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_2 ^ 0x80000000u);
        const f32 ftmp_3 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(tmp_1, 0x9f4u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(tmp_1, 0x9f8u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(tmp_1, 0x9fcu) = static_cast<f32>(-1.0f);
    }
    return;
}

u32 helper_ai_024f8190(u32 self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cf780u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x024f80a4u, self);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return ((~(val_4 + 0xffffffffu)) + val_4 + ((static_cast<u64>(val_4) + 0xffffffffull) >> 32));
}

u32 helper_ai_0250d488(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c50u>() = 1u;
        botw::global_at<be<u32>, 0x10487c54u>() = 0x100d35a8u;
    }
    if (param_b != 0x10487c54u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x100d3538u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02523530() {
    botw::global_at<be<u32>, 0x104cf148u>() = 0u;
    botw::global_at<be<u32>, 0x104cf158u>() = 0u;
    botw::global_at<be<u32>, 0x104cf154u>() = 0x8004efu;
    botw::global_at<be<u32>, 0x104cf15cu>() = 0u;
    botw::global_at<be<f32>, 0x104cf14cu>() = static_cast<f32>(std::bit_cast<f32>(0x7f800000u));
    botw::global_at<be<f32>, 0x104cf150u>() = static_cast<f32>(3.40282347e+38f);
    botw::global_at<be<u32>, 0x104cf160u>() = 0u;
    botw::global_at<be<u32>, 0x104cf164u>() = 0u;
    const u32 res_1 = botw::abi::call<u32>(0x0420cbd8u, 0x104cf168u, 3u, 0xcu, 0x25235a8u);
    return res_1;
}

u32 helper_ai_0252dd00(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486588u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486588u>() = 1u;
        botw::global_at<be<u32>, 0x1048b6dcu>() = 0x100d6eccu;
    }
    if (param_b != 0x1048b6dcu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048657cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048657cu>() = 1u;
            botw::global_at<be<u32>, 0x104896f0u>() = 0x100d6e84u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x104896f0u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x104896f0u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0252dd78(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048658cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048658cu>() = 1u;
        botw::global_at<be<u32>, 0x104896f4u>() = 0x100d6eccu;
    }
    if (param_b != 0x104896f4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048657cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048657cu>() = 1u;
            botw::global_at<be<u32>, 0x104896f0u>() = 0x100d6e84u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x104896f0u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x104896f0u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_0252e220(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 res_2 = botw::abi::call<u32>(
            0x02001e54u, (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0xa84u),
            static_cast<f32>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_2 ^ 0x80000000u);
        const f32 ftmp_3 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(tmp_1, 0x9f4u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(tmp_1, 0x9f8u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(tmp_1, 0x9fcu) = static_cast<f32>(-1.0f);
    }
    return;
}

u32 helper_ai_02557704(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487e14u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487e14u>() = 1u;
        botw::global_at<be<u32>, 0x10487e10u>() = 0x100ddafcu;
    }
    if (param_b != 0x10487e10u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x100dda14u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02563658(u32 self, u32 param_b) {
    u32 val_12 = 0u;
    if (param_b >= 0x11u) {
        u32 val_6 = 1u;
        if (!(param_b == 0x11u)) {
            u32 val_5 = 0u;
            if (param_b < 0x14u) {
                val_5 = 0u;
            } else {
                u32 val_4 = 1u;
                if (!(param_b <= 0x16u)) {
                    u32 val_3 = 1u;
                    if (!(param_b == 0x1bu)) {
                        u32 val_2 = 0u;
                        if (param_b < 0x1eu) {
                            val_2 = 0u;
                        } else {
                            u32 val_1 = 1u;
                            if (!(param_b <= 0x1fu)) {
                                val_1 = 0u;
                            }
                            val_2 = val_1;
                        }
                        val_3 = val_2;
                    }
                    val_4 = val_3;
                }
                val_5 = val_4;
            }
            val_6 = val_5;
        }
        val_12 = val_6;
    } else {
        u32 val_11 = 0u;
        if (param_b < 1u) {
            val_11 = 0u;
        } else {
            u32 val_10 = 1u;
            if (!(param_b <= 2u)) {
                u32 val_9 = 1u;
                if (!(param_b == 5u)) {
                    u32 val_8 = 0u;
                    if (param_b < 9u) {
                        val_8 = 0u;
                    } else {
                        u32 val_7 = 1u;
                        if (!(param_b <= 0xfu)) {
                            val_7 = 0u;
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

u32 helper_ai_02566330(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c5cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486c5cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ba3cu>() = 0x100e1200u;
    }
    if (param_b != 0x1048ba3cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x100e11b0u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_025663a8(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ba40u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ba40u>() = 1u;
        botw::global_at<be<u32>, 0x1048ba44u>() = 0x100e1200u;
    }
    if (param_b != 0x1048ba44u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x100e11b0u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02566420(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ba48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ba48u>() = 1u;
        botw::global_at<be<u32>, 0x1048ba4cu>() = 0x100e1200u;
    }
    if (param_b != 0x1048ba4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x100e11b0u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_02596b9c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 res_2 = botw::abi::call<u32>(
            0x02001e54u, (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0xa84u),
            static_cast<f32>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_2 ^ 0x80000000u);
        const f32 ftmp_3 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(tmp_1, 0x9f4u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(tmp_1, 0x9f8u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(tmp_1, 0x9fcu) = static_cast<f32>(-1.0f);
    }
    return;
}

u32 helper_ai_025ae148(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488178u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10488178u>() = 1u;
        botw::global_at<be<u32>, 0x1048817cu>() = 0x100eb1a0u;
    }
    if (param_b != 0x1048817cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x100eb150u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_025db914(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104877e0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104877e0u>() = 1u;
        botw::global_at<be<u32>, 0x104877dcu>() = 0x100efca8u;
    }
    if (param_b != 0x104877dcu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x100efc68u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_025dba5c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b3e0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b3e0u>() = 1u;
        botw::global_at<be<u32>, 0x1048b3e4u>() = 0x100efca8u;
    }
    if (param_b != 0x1048b3e4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x100efc68u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02602ffc(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c5cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486c5cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ba3cu>() = 0x100f4700u;
    }
    if (param_b != 0x1048ba3cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x100f4680u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_026068ec(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c50u>() = 1u;
        botw::global_at<be<u32>, 0x10487c54u>() = 0x100f52f8u;
    }
    if (param_b != 0x10487c54u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x100f5258u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0260eca8(void* self, void* param_b) {
    if (((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
            0xffffffffu)) +
         static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
         ((static_cast<u64>(
               static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
           0xffffffffull) >>
          32)) != 0u) {
        if (((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                0xffffffffu)) +
             static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
             ((static_cast<u64>(
                   static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
               0xffffffffull) >>
              32)) == 0u) {
            return 0u;
        } else {
            if (!(static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))) <
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u))))) {
                return 0u;
            } else {
                if (!(param_b == nullptr)) {
                    const f32 ftmp_5 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))) -
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u))) -
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))))));
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_5);
                }
                return 1u;
            }
        }
    } else {
        if (((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                0xffffffffu)) +
             static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
             ((static_cast<u64>(
                   static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
               0xffffffffull) >>
              32)) != 0u) {
            if (!(static_cast<f64>(0.0f) <
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u))))) {
                return 0u;
            } else {
                if (!(param_b == nullptr)) {
                    const f32 ftmp_17 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))) -
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u))) -
                            static_cast<f64>(0.0f))));
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_17);
                }
                return 1u;
            }
        } else {
            return 0u;
        }
    }
}

u32 helper_ai_0263ab84(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488988u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10488988u>() = 1u;
        botw::global_at<be<u32>, 0x1048898cu>() = 0x100fd080u;
    }
    if (param_b != 0x1048898cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x100fd040u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_0263afa8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 res_2 = botw::abi::call<u32>(
            0x02001e54u, (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0xa84u),
            static_cast<f32>(1.0f));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_2 ^ 0x80000000u);
        const f32 ftmp_3 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(tmp_1, 0x9f4u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(tmp_1, 0x9f8u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(tmp_1, 0x9fcu) = static_cast<f32>(-1.0f);
    }
    return;
}

u32 helper_ai_02678ad4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cc0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cc0u>() = 1u;
        botw::global_at<be<u32>, 0x10485cc4u>() = 0x101068f0u;
    }
    if (param_b != 0x10485cc4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ce8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cecu>() = 0x101068b0u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10485cecu))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10485cecu))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_026ac7d8(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ba48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ba48u>() = 1u;
        botw::global_at<be<u32>, 0x1048ba4cu>() = 0x1010e4d8u;
    }
    if (param_b != 0x1048ba4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x1010e488u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_026af414(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ba48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ba48u>() = 1u;
        botw::global_at<be<u32>, 0x1048ba4cu>() = 0x1010eb90u;
    }
    if (param_b != 0x1048ba4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x1010eb40u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02713df0(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c50u>() = 1u;
        botw::global_at<be<u32>, 0x10487c54u>() = 0x1011b3a0u;
    }
    if (param_b != 0x10487c54u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1011b2c0u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0272f490(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c50u>() = 1u;
        botw::global_at<be<u32>, 0x10487c54u>() = 0x1011f6a4u;
    }
    if (param_b != 0x10487c54u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1011f614u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02734484(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104865c0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104865c0u>() = 1u;
        botw::global_at<be<u32>, 0x1048706cu>() = 0x101202e0u;
    }
    if (param_b != 0x1048706cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485e98u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485e98u>() = 1u;
            botw::global_at<be<u32>, 0x1048652cu>() = 0x10120298u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048652cu))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048652cu))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0274cefc(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c5cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486c5cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ba3cu>() = 0x101235d0u;
    }
    if (param_b != 0x1048ba3cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x10123508u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02752e4c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048cb54u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048cb54u>() = 1u;
        botw::global_at<be<u32>, 0x1048cb58u>() = 0x10124108u;
    }
    if (param_b != 0x1048cb58u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x10124080u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02760a70(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488270u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10488270u>() = 1u;
        botw::global_at<be<u32>, 0x1048826cu>() = 0x101269a0u;
    }
    if (param_b != 0x1048826cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x10126950u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0278405c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104877e0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104877e0u>() = 1u;
        botw::global_at<be<u32>, 0x104877dcu>() = 0x1012b97cu;
    }
    if (param_b != 0x104877dcu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1012b93cu;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027841a4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b3e0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b3e0u>() = 1u;
        botw::global_at<be<u32>, 0x1048b3e4u>() = 0x1012b97cu;
    }
    if (param_b != 0x1048b3e4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1012b93cu;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027a45a4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487678u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487678u>() = 1u;
        botw::global_at<be<u32>, 0x1048767cu>() = 0x1012efbcu;
    }
    if (param_b != 0x1048767cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1012ef3cu;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027dd46c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c50u>() = 1u;
        botw::global_at<be<u32>, 0x10487c54u>() = 0x101347d0u;
    }
    if (param_b != 0x10487c54u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x101346f8u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027dea84(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ba48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ba48u>() = 1u;
        botw::global_at<be<u32>, 0x1048ba4cu>() = 0x10134bccu;
    }
    if (param_b != 0x1048ba4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x10134b7cu;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027f97a0(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ba40u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ba40u>() = 1u;
        botw::global_at<be<u32>, 0x1048ba44u>() = 0x10138cf8u;
    }
    if (param_b != 0x1048ba44u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x10138c20u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_027f9818(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c5cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486c5cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ba3cu>() = 0x10138cf8u;
    }
    if (param_b != 0x1048ba3cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x10138c20u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02805924(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x027fe888u, self);
    if (res_1 != 0u) {
        botw::abi::call<void>(0x027fe888u, self);
        u32 val_3 = 0u;
        if (!((static_cast<u32>(fieldAt<be<u32>>(self, 0x90u)) + 0xfffffffeu) >= 9u)) {
            u32 val_2 = 0u;
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x90u))) == 2)) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        return (val_3 & 0xffu);
    } else {
        return 0u;
    }
}

u32 helper_ai_028614bc(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cc0u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cc0u>() = 1u;
        botw::global_at<be<u32>, 0x10485cc4u>() = 0x1014849cu;
    }
    if (param_b != 0x10485cc4u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485ce8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cecu>() = 0x101483f4u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10485cecu))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10485cecu))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02861544(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c5cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486c5cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ba3cu>() = 0x101484ccu;
    }
    if (param_b != 0x1048ba3cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x101483f4u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02868320(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c50u>() = 1u;
        botw::global_at<be<u32>, 0x10487c54u>() = 0x101492bcu;
    }
    if (param_b != 0x10487c54u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x101491b4u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0286bcf4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048a294u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048a294u>() = 1u;
        botw::global_at<be<u32>, 0x1048a290u>() = 0x10149af8u;
    }
    if (param_b != 0x1048a290u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x10149a98u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_028707bc(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c5cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486c5cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ba3cu>() = 0x1014a1d8u;
    }
    if (param_b != 0x1048ba3cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x1014a178u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_0287314c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    u32 val_2 = 1u;
    if (!(ptr_res_1 == nullptr)) {
        val_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_2 ^ 0x80000000u);
    botw::abi::call<void>(
        0x02873090u, self,
        static_cast<f32>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)))));
    return;
}

u32 helper_ai_02878aac(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488270u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10488270u>() = 1u;
        botw::global_at<be<u32>, 0x1048826cu>() = 0x1014b8c0u;
    }
    if (param_b != 0x1048826cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1014b870u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02892b88(void* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_4 = 0u;
    if (!(!flag_2)) {
        u32 val_3 = 0u;
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x54u))) <
                static_cast<f64>(0.0f)))) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_028a4874(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487c50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10487c50u>() = 1u;
        botw::global_at<be<u32>, 0x10487c54u>() = 0x101539b8u;
    }
    if (param_b != 0x10487c54u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x10153938u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_028f6130(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048dc40u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048dc40u>() = 1u;
        botw::global_at<be<u32>, 0x1048dc44u>() = 0x1015d76cu;
    }
    if (param_b != 0x1048dc44u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1015d594u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0293de18(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ad0cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ad0cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ad10u>() = 0x1016b5c4u;
    }
    if (param_b != 0x1048ad10u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1016b544u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0295d980(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c5cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486c5cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ba3cu>() = 0x1016dde0u;
    }
    if (param_b != 0x1048ba3cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x1016dd90u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_029686f4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c5cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486c5cu>() = 1u;
        botw::global_at<be<u32>, 0x1048ba3cu>() = 0x1016f724u;
    }
    if (param_b != 0x1048ba3cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x1016f6c4u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0296876c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ba40u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ba40u>() = 1u;
        botw::global_at<be<u32>, 0x1048ba44u>() = 0x1016f724u;
    }
    if (param_b != 0x1048ba44u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x1016f6c4u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_029687e4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048ba48u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048ba48u>() = 1u;
        botw::global_at<be<u32>, 0x1048ba4cu>() = 0x1016f724u;
    }
    if (param_b != 0x1048ba4cu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048684cu>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048684cu>() = 1u;
            botw::global_at<be<u32>, 0x1048ba38u>() = 0x1016f6c4u;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x1048ba38u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02988aa0(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048e314u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048e314u>() = 1u;
        botw::global_at<be<u32>, 0x1048e310u>() = 0x10174824u;
    }
    if (param_b != 0x1048e310u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x1017476cu;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_029ac114(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b07cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b07cu>() = 1u;
        botw::global_at<be<u32>, 0x1048b078u>() = 0x1017815cu;
    }
    if (param_b != 0x1048b078u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485eccu>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485eccu>() = 1u;
            botw::global_at<be<u32>, 0x10487120u>() = 0x101780fcu;
        }
        return (((static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) << 27u) |
                 (static_cast<u32>(std::countl_zero((param_b ^ 0x10487120u))) >> 5u)) &
                0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02d32f64(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(self, 0xe8u, 263u);
    u32 val_4 = 1u;
    if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0xb0u)) >> 6u) & 0x1u) != 0u)) {
        auto* ptr_res_2 = virtualCall<void*>(self, 0xe8u, 263u);
        u32 val_3 = 1u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0xb0u)) >> 9u) & 0x1u) != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02d36e44(u32 self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (self != 0u) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), self);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        const u32 res_2 = botw::abi::call<u32>(0x02d36df4u);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        return res_2;
    } else {
        return 4u;
    }
}

u32 helper_ai_0252ed20(void* self) {
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 39u);
    u32 val_6 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x0378c788u, (reinterpret_cast<u8*>(self) + 0x4cu));
        u32 val_5 = 0u;
        if (!(res_2 == 0u)) {
            const u32 res_3 = botw::abi::call<u32>(0x0252ec94u, self);
            u32 val_4 = 0u;
            if (!(res_3 == 0u)) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        val_6 = val_5;
    }
    return (val_6 & 0xffu);
}

u32 helper_ai_025811b4(void* self) {
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    const u32 res_2 = botw::abi::call<u32>(
        0x0294d734u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const u32 res_3 = botw::abi::call<u32>(
            0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), tmp_1);
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02581238(void* self) {
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    const u32 res_2 = botw::abi::call<u32>(
        0x0294d734u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const u32 res_3 = botw::abi::call<u32>(
            0x02950f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), tmp_1);
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

void helper_ai_025ca368(void* self, void* param_b) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0249901cu, res_1, 8u);
    }
    if (!((static_cast<u32>(fieldAt<u8>(param_b, 0x4u)) & 0x1u) == 0u)) {
        botw::abi::call<void>(0x025c8b40u, self);
    }
    if (!(((static_cast<u32>(fieldAt<u8>(param_b, 0x4u)) >> 1u) & 0x1u) == 0u)) {
        botw::abi::call<void>(0x025c4170u, self);
    }
    return;
}

u32 helper_ai_025f0d24(void* self) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_5 = 1u;
    if (!(res_2 == 0u)) {
        const u32 res_3 =
            botw::abi::call<u32>(0x02b68d54u, tmp_1, res_2,
                                 static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x124u)), 0x0u))));
        u32 val_4 = 1u;
        if (!(res_3 == 0u)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

void helper_ai_02614d78(void* self) {
    botw::abi::call<void>(0x028a4cfcu, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) ==
          0u)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
              0u)) {
            if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x0u)) ==
                  0u)) {
                botw::abi::call<void>(0x03489294u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                      1u);
            }
        }
    }
    virtualCall<void>(self, 0xcu, 37u);
    return;
}

u32 helper_ai_027fcb24(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101399fcu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_3 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_2 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x149u)) != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return ((~(val_3 + 0xffffffffu)) + val_3 + ((static_cast<u64>(val_3) + 0xffffffffull) >> 32));
}

u32 helper_ai_027ffda0(u32 self) {
    const u32 res_1 = botw::abi::call<u32>(0x027ff7a4u, self);
    u32 val_5 = 0u;
    if (!(res_1 == 0u)) {
        auto* ptr_res_2 = botw::abi::call<void*>(0x027ff7a4u, self);
        void* ptr_val_3 = (reinterpret_cast<u8*>(ptr_res_2) + 0x1a8u);
        if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x28u)) >= 5u)) {
            ptr_val_3 =
                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_2) + 0x1a8u)) +
                 static_cast<u32>(
                     static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x28u))) * 3));
        }
        u32 val_4 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x0u)) == 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

f32 helper_ai_02828550(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(
        0x03488b40u, local_buf.ptr(),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
    const f32 fres_2 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
    const f32 fres_3 = virtualCall<f32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 37u);
    return static_cast<f32>(static_cast<f64>(fres_2) * static_cast<f64>(fres_3));
}

void helper_ai_0286a78c(void* self, u32 param_b, void* param_c, void* param_d) {
    void* ptr_val_1 = (reinterpret_cast<u8*>(self) + 0x34u);
    if (!(param_b >= 2u)) {
        ptr_val_1 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x34u)) +
                     static_cast<u32>(static_cast<s32>(param_b) * 24));
    }
    const f32 ftmp_2 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x0u))) *
                         static_cast<f64>(0.5f));
    const f32 ftmp_4 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x8u))) *
                         static_cast<f64>(0.5f));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))) -
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x8u))) *
                             static_cast<f64>(0.5f))));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
    const f32 ftmp_10 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x4u))) *
                         static_cast<f64>(0.5f));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u));
    const f32 ftmp_14 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))) -
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x0u))) *
                             static_cast<f64>(0.5f))));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u));
    const f32 ftmp_18 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))) -
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_d, 0x4u))) *
                             static_cast<f64>(0.5f))));
    fieldAt<be<f32>>(ptr_val_1, 0x0u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(ptr_val_1, 0x4u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(ptr_val_1, 0x8u) = static_cast<f32>(ftmp_6);
    fieldAt<be<f32>>(ptr_val_1, 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_12) + static_cast<f64>(ftmp_2)));
    fieldAt<be<f32>>(ptr_val_1, 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_16) + static_cast<f64>(ftmp_10)));
    fieldAt<be<f32>>(ptr_val_1, 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_8) + static_cast<f64>(ftmp_4)));
    return;
}

void helper_ai_02880238(void* self, u32 param_b) {
    if (static_cast<u32>(fieldAt<u8>(self, 0x54u)) != 0u) {
        if (param_b == 0u) {
            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(60.0f);
            fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(-1.0f);
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(60.0f);
            return;
        } else {
            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(15.0f);
            fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(-1.0f);
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(15.0f);
            return;
        }
    } else {
        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(120.0f);
        fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(-1.0f);
        fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(120.0f);
        return;
    }
}

u32 helper_ai_028b6464(void* self) {
    u32 val_4 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) == 0u)) {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 54u);
        u32 val_3 = 0u;
        if (!(res_1 != 0u)) {
            u32 val_2 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x160u)) != 0u)) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_029177ec(void* self) {
    u32 val_7 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) == 0u)) {
        u32 val_6 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
            const u32 res_2 = botw::abi::call<u32>(0x0339a0d0u);
            u32 val_5 = 0u;
            if (!(res_2 == 0u)) {
                const u32 res_3 = botw::abi::call<u32>(0x0339a0d8u);
                u32 val_4 = 0u;
                if (!(res_3 != 0u)) {
                    val_4 = 1u;
                }
                val_5 = val_4;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

u32 helper_ai_02917860(void* self) {
    u32 val_7 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) == 0u)) {
        u32 val_6 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
            const u32 res_2 = botw::abi::call<u32>(0x0339a0d0u);
            u32 val_5 = 0u;
            if (res_2 == 0u) {
                val_5 = 1u;
            } else {
                const u32 res_3 = botw::abi::call<u32>(0x0339a0d8u);
                u32 val_4 = 0u;
                if (!(res_3 == 0u)) {
                    val_4 = 1u;
                }
                val_5 = val_4;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    return (val_7 & 0xffu);
}

u32 helper_ai_0297446c(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x03662994u);
    if (res_1 != 0u) {
        u32 val_4 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) ==
              0u)) {
            const u32 res_2 = botw::abi::call<u32>(0x0366b708u);
            u32 val_3 = 0u;
            if (!(res_2 == 0u)) {
                val_3 = 1u;
            }
            val_4 = val_3;
        }
        return (val_4 & 0xffu);
    } else {
        return 0u;
    }
}

u32 helper_ai_029744e0(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x03662994u);
    if (res_1 != 0u) {
        u32 val_4 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) ==
              0u)) {
            const u32 res_2 = botw::abi::call<u32>(0x0366b778u);
            u32 val_3 = 0u;
            if (!(res_2 == 0u)) {
                val_3 = 1u;
            }
            val_4 = val_3;
        }
        return (val_4 & 0xffu);
    } else {
        return 0u;
    }
}

void helper_ai_02d38240(void* self, f32 fparam_1, f32 fparam_2) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x5cu) = static_cast<f32>(fparam_1);
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x60u) = static_cast<f32>(fparam_2);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

u32 helper_ai_024cf1cc(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x02597930u, self);
    u32 val_6 = 0u;
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const u32 res_3 =
            botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const u32 res_4 = botw::abi::call<u32>(0x02b66eecu, tmp_2, res_3, 0u, 0xffffffffu);
        u32 val_5 = 0u;
        if (!(res_4 == 0u)) {
            val_5 = 1u;
        }
        val_6 = val_5;
    }
    return (val_6 & 0xffu);
}

u32 helper_ai_0254e910(void* self) {
    const bool flag_1 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    u32 val_4 = 1u;
    if (!(flag_1)) {
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        u32 val_3 = 1u;
        if (!(flag_2)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02641a60(void* self) {
    const bool flag_1 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    u32 val_4 = 1u;
    if (!(flag_1)) {
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        u32 val_3 = 1u;
        if (!(flag_2)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_026b2bc8(void* self) {
    const bool flag_1 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    u32 val_4 = 1u;
    if (!(flag_1)) {
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        u32 val_3 = 1u;
        if (!(flag_2)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_026bc960(void* self) {
    const bool flag_1 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    u32 val_4 = 1u;
    if (!(flag_1)) {
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        u32 val_3 = 1u;
        if (!(flag_2)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0284ee40(void* self) {
    u32 val_4 = 1u;
    if (!(static_cast<f64>(
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))) >
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u))) -
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))))) {
        u32 val_3 = 1u;
        if (!(static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))) {
            const u32 res_1 = botw::abi::call<u32>(0x02851c14u, self);
            u32 val_2 = 1u;
            if (!(res_1 != 0u)) {
                val_2 = 0u;
            }
            val_3 = val_2;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_028586dc(void* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_4 = 1u;
    if (!(flag_2)) {
        u32 val_3 = 1u;
        if (!((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0285874c(void* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_4 = 1u;
    if (!(flag_2)) {
        u32 val_3 = 1u;
        if (!(((static_cast<u32>(fieldAt<u8>(self, 0xbu)) >> 1u) & 0x1u) != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_02885a4c(void* self) {
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x34u))) >
            static_cast<f64>(1.1920929e-07f)))) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x34u));
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x34u))) >
              static_cast<f64>(1.1920929e-07f))) {
            botw::abi::call<void>(0x02885a2cu, self);
        }
    }
    return;
}

u32 helper_ai_028f5c70(void* self) {
    const bool flag_1 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    u32 val_4 = 1u;
    if (!(flag_1)) {
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        u32 val_3 = 1u;
        if (!(flag_2)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0299ae84(void* self, u32 param_b) {
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u, param_b);
    u32 val_5 = 0u;
    if (ptr_res_1 == nullptr) {
        u32 val_2 = 1u;
        if (!((param_b + 0xffffffe3u) <= 4u)) {
            val_2 = 0u;
        }
        val_5 = val_2;
    } else {
        u32 val_4 = 1u;
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u))) <= 0)) {
            u32 val_3 = 1u;
            if (!((param_b + 0xffffffe3u) <= 4u)) {
                val_3 = 0u;
            }
            val_4 = val_3;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

u32 helper_ai_02d35a30(void* self) {
    const u32 res_1 = virtualCall<u32>(self, 0xe8u, 176u);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = virtualCall<u32>(self, 0xe8u, 287u);
        u32 val_3 = 0u;
        if (!(static_cast<s32>(res_2) <= 1)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_02520d40(void* self, u32 param_b) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0348609cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x180u)));
    if (!(res_1 == param_b)) {
        botw::abi::call<void>(0x03489294u, static_cast<u32>(fieldAt<be<u32>>(self, 0x180u)),
                              param_b);
    }
    const u32 res_2 =
        botw::abi::call<u32>(0x0348609cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x17cu)));
    if (!(res_2 == param_b)) {
        botw::abi::call<void>(0x03489294u, static_cast<u32>(fieldAt<be<u32>>(self, 0x17cu)),
                              param_b);
    }
    return;
}

void helper_ai_025c239c(void* self, u32 param_b) {
    if (param_b == ((static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) >> 1u) & 0x1u)) {
        return;
    }
    if (param_b == 0u) {
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffffdu);
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<be<u32>>(self, 0x28cu) = tmp_2;
        if (rawPtr(fieldAt<gptr<void>>(tmp_3, 0x3b0u)) == nullptr) {
            return;
        }
        if (param_b == 0u) {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(tmp_3, 0x3b0u));
            const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(
                                   rawPtr(fieldAt<gptr<void>>(tmp_3, 0x3b0u)), 0x14u)) &
                               0xfdffffffu);
            fieldAt<be<u32>>(tmp_4, 0x14u) = tmp_5;
            return;
        } else {
            auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(tmp_3, 0x3b0u));
            const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(
                                   rawPtr(fieldAt<gptr<void>>(tmp_3, 0x3b0u)), 0x14u)) |
                               0x2000000u);
            fieldAt<be<u32>>(tmp_7, 0x14u) = tmp_8;
            return;
        }
    } else {
        const u32 tmp_10 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) | 0x2u);
        auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<be<u32>>(self, 0x28cu) = tmp_10;
        if (rawPtr(fieldAt<gptr<void>>(tmp_11, 0x3b0u)) == nullptr) {
            return;
        }
        if (param_b == 0u) {
            auto* tmp_12 = rawPtr(fieldAt<gptr<void>>(tmp_11, 0x3b0u));
            const u32 tmp_13 = (static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(tmp_11, 0x3b0u)), 0x14u)) &
                                0xfdffffffu);
            fieldAt<be<u32>>(tmp_12, 0x14u) = tmp_13;
            return;
        } else {
            auto* tmp_15 = rawPtr(fieldAt<gptr<void>>(tmp_11, 0x3b0u));
            const u32 tmp_16 = (static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(tmp_11, 0x3b0u)), 0x14u)) |
                                0x2000000u);
            fieldAt<be<u32>>(tmp_15, 0x14u) = tmp_16;
            return;
        }
    }
}

u32 helper_ai_026705c4(void* self) {
    u32 val_6 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u)) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const u32 res_2 =
            botw::abi::call<u32>(0x02c1b6c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
        u32 val_5 = 0u;
        if (res_2 != 0u) {
            val_5 = 1u;
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x02c1b5c4u, tmp_1, 0u);
            u32 val_4 = 0u;
            if (!(res_3 == 0u)) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        val_6 = val_5;
    }
    return (val_6 & 0xffu);
}

void helper_ai_02681554(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
    botw::abi::call<void>(0x02b32b50u, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr());
    botw::abi::call<void>(0x02680294u, self,
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u)),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)), 0xffffffffu);
    botw::abi::call<void>(0x025975acu, self);
    return;
}

f32 helper_ai_0269957c(void* self) {
    if (!(static_cast<f64>(static_cast<f32>(
              ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
               static_cast<f64>(static_cast<f32>(
                   ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))))))))))) >
          static_cast<f64>(0.0f))) {
        return static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))))))))));
    }
    const f32 ftmp_3 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>((-(
            (static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(
                     (1.0 /
                      std::sqrt(static_cast<f64>(static_cast<f32>((
                          (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                 static_cast<f64>(
                     (1.0 /
                      std::sqrt(static_cast<f64>(static_cast<f32>((
                          (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))))) *
             static_cast<f64>(static_cast<f32>((
                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))) -
            static_cast<f64>(3.0f))))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>((
                1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                          (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
            static_cast<f64>(0.5f))));
    const f32 ftmp_7 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))))))))));
    const f32 ftmp_11 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                static_cast<f64>(0.5f))))));
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                static_cast<f64>(0.5f))))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                static_cast<f64>(0.5f))))));
    fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_11);
    return static_cast<f32>(static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_3));
}

f32 helper_ai_0284c9c0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const f32 fres_1 = virtualCall<f32>(self, 0xcu, 33u);
    const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_2;
    return static_cast<f32>(
        ((static_cast<f64>(
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) *
          static_cast<f64>(static_cast<f32>(
              (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
               static_cast<f64>(4503601774854144.0))))) +
         static_cast<f64>(fres_1)));
}

f32 helper_ai_0284ca2c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const f32 fres_1 = virtualCall<f32>(self, 0xcu, 34u);
    const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_2;
    return static_cast<f32>(
        ((static_cast<f64>(
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) *
          static_cast<f64>(static_cast<f32>(
              (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
               static_cast<f64>(4503601774854144.0))))) +
         static_cast<f64>(fres_1)));
}

f32 helper_ai_0284ca98(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const f32 fres_1 = virtualCall<f32>(self, 0xcu, 35u);
    const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_2;
    return static_cast<f32>(
        ((static_cast<f64>(
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) *
          static_cast<f64>(static_cast<f32>(
              (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
               static_cast<f64>(4503601774854144.0))))) +
         static_cast<f64>(fres_1)));
}

u32 helper_ai_02861904(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) != 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10148998u>("\345\276\205\346\251\237");
        const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_2 = 0u;
        if (!(res_1 != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_028a5bd0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x84u)) == 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10153de4u>("\351\200\232\345\270\270");
        const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

f32 helper_ai_028d7bc4(void* self) {
    if (!(static_cast<f64>(static_cast<f32>(
              ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
               static_cast<f64>(static_cast<f32>(
                   ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))))))))))) >
          static_cast<f64>(0.0f))) {
        return static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))))))))));
    }
    const f32 ftmp_3 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>((-(
            (static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(
                     (1.0 /
                      std::sqrt(static_cast<f64>(static_cast<f32>((
                          (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                 static_cast<f64>(
                     (1.0 /
                      std::sqrt(static_cast<f64>(static_cast<f32>((
                          (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))))) *
             static_cast<f64>(static_cast<f32>((
                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))) -
            static_cast<f64>(3.0f))))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>((
                1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                          (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
            static_cast<f64>(0.5f))));
    const f32 ftmp_7 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))))))))));
    const f32 ftmp_11 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                static_cast<f64>(0.5f))))));
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                static_cast<f64>(0.5f))))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                             static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(self, 0x4u)))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
                          static_cast<f64>(static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x4u)))))))))))))) *
                static_cast<f64>(0.5f))))));
    fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_11);
    return static_cast<f32>(static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_3));
}

u32 helper_ai_0251257c(void* self, u32 param_b, f32 fparam_1) {
    u32 val_6 = 0u;
    if (static_cast<s32>(param_b) != 1) {
        u32 val_3 = 0u;
        if (!(param_b != 0u)) {
            f32 fval_1 = static_cast<f32>(fieldAt<be<f32>>(self, 0x90u));
            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x90u))) <
                    static_cast<f64>(fparam_1)))) {
                fval_1 = fparam_1;
            }
            fieldAt<be<f32>>(self, 0x90u) = static_cast<f32>(fval_1);
            u32 val_2 = 0u;
            if (!(static_cast<f64>(fval_1) > static_cast<f64>(fparam_1))) {
                fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(0.0f);
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        val_6 = val_3;
    } else {
        f32 fval_4 = static_cast<f32>(fieldAt<be<f32>>(self, 0x90u));
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x90u))) >
                static_cast<f64>(fparam_1)))) {
            fval_4 = fparam_1;
        }
        fieldAt<be<f32>>(self, 0x90u) = static_cast<f32>(fval_4);
        u32 val_5 = 0u;
        if (!(static_cast<f64>(fval_4) < static_cast<f64>(fparam_1))) {
            fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(0.0f);
            val_5 = 1u;
        }
        val_6 = val_5;
    }
    return val_6;
}

void helper_ai_027ff73c(void* self) {
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 46u);
    if (!(res_1 == 0u)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)) ==
              0u)) {
            botw::abi::call<void>(0x02b51bb8u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        }
    }
    return;
}

void helper_ai_029a4104(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_3 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10177620u;
    auto* ptr_res_4 = botw::abi::call<void*>(
        0x030ec10cu, (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x390u)) + 0xd4u), local_buf.ptr(),
        1u, 1u);
    if (!(ptr_res_4 == nullptr)) {
        fieldAt<be<u32>>(ptr_res_4, 0x0u) = tmp_3;
    }
    return;
}

void helper_ai_02d381d8(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x54u) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x58u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d382b4(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x64u) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x68u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d3831c(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x6cu) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x70u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}
BOTW_EXPORT(0x02830f1c, &helper_ai_02830f1c);
BOTW_EXPORT(0x02861d20, &helper_ai_02861d20);
BOTW_EXPORT(0x0287c64c, &helper_ai_0287c64c);
BOTW_EXPORT(0x02921c6c, &helper_ai_02921c6c);
BOTW_EXPORT(0x02994bc0, &helper_ai_02994bc0);
BOTW_EXPORT(0x024ce5bc, &helper_ai_024ce5bc);
BOTW_EXPORT(0x024cef4c, &helper_ai_024cef4c);
BOTW_EXPORT(0x024f46f8, &helper_ai_024f46f8);
BOTW_EXPORT(0x025f22ec, &helper_ai_025f22ec);
BOTW_EXPORT(0x0274b08c, &helper_ai_0274b08c);
BOTW_EXPORT(0x02750bc0, &helper_ai_02750bc0);
BOTW_EXPORT(0x027f0e6c, &helper_ai_027f0e6c);
BOTW_EXPORT(0x027f7f44, &helper_ai_027f7f44);
BOTW_EXPORT(0x0281780c, &helper_ai_0281780c);
BOTW_EXPORT(0x028d2d80, &helper_ai_028d2d80);
BOTW_EXPORT(0x0297428c, &helper_ai_0297428c);
BOTW_EXPORT(0x029ac94c, &helper_ai_029ac94c);
BOTW_EXPORT(0x02d38034, &helper_ai_02d38034);
BOTW_EXPORT(0x02d380c0, &helper_ai_02d380c0);
BOTW_EXPORT(0x02d3814c, &helper_ai_02d3814c);
BOTW_EXPORT(0x0327513c, &helper_ai_0327513c);
BOTW_EXPORT(0x03275298, &helper_ai_03275298);
BOTW_EXPORT(0x0253d468, &helper_ai_0253d468);
BOTW_EXPORT(0x0253d50c, &helper_ai_0253d50c);
BOTW_EXPORT(0x026207dc, &helper_ai_026207dc);
BOTW_EXPORT(0x02620864, &helper_ai_02620864);
BOTW_EXPORT(0x0265b5c0, &helper_ai_0265b5c0);
BOTW_EXPORT(0x0265b648, &helper_ai_0265b648);
BOTW_EXPORT(0x027973c8, &helper_ai_027973c8);
BOTW_EXPORT(0x027fc878, &helper_ai_027fc878);
BOTW_EXPORT(0x0285cc1c, &helper_ai_0285cc1c);
BOTW_EXPORT(0x028d18d0, &helper_ai_028d18d0);
BOTW_EXPORT(0x028fec9c, &helper_ai_028fec9c);
BOTW_EXPORT(0x0296bb90, &helper_ai_0296bb90);
BOTW_EXPORT(0x0296bc18, &helper_ai_0296bc18);
BOTW_EXPORT(0x02502bc8, &helper_ai_02502bc8);
BOTW_EXPORT(0x02592f60, &helper_ai_02592f60);
BOTW_EXPORT(0x0269ba74, &helper_ai_0269ba74);
BOTW_EXPORT(0x02725024, &helper_ai_02725024);
BOTW_EXPORT(0x0273e69c, &helper_ai_0273e69c);
BOTW_EXPORT(0x0273e86c, &helper_ai_0273e86c);
BOTW_EXPORT(0x0281e854, &helper_ai_0281e854);
BOTW_EXPORT(0x02834700, &helper_ai_02834700);
BOTW_EXPORT(0x028a3104, &helper_ai_028a3104);
BOTW_EXPORT(0x024c9dbc, &helper_ai_024c9dbc);
BOTW_EXPORT(0x024f1754, &helper_ai_024f1754);
BOTW_EXPORT(0x024f596c, &helper_ai_024f596c);
BOTW_EXPORT(0x024f7d64, &helper_ai_024f7d64);
BOTW_EXPORT(0x024ff02c, &helper_ai_024ff02c);
BOTW_EXPORT(0x02501480, &helper_ai_02501480);
BOTW_EXPORT(0x02503e20, &helper_ai_02503e20);
BOTW_EXPORT(0x025106d8, &helper_ai_025106d8);
BOTW_EXPORT(0x0253cc7c, &helper_ai_0253cc7c);
BOTW_EXPORT(0x025458e4, &helper_ai_025458e4);
BOTW_EXPORT(0x02551e2c, &helper_ai_02551e2c);
BOTW_EXPORT(0x025e954c, &helper_ai_025e954c);
BOTW_EXPORT(0x025f71a0, &helper_ai_025f71a0);
BOTW_EXPORT(0x025f729c, &helper_ai_025f729c);
BOTW_EXPORT(0x0262779c, &helper_ai_0262779c);
BOTW_EXPORT(0x02661e18, &helper_ai_02661e18);
BOTW_EXPORT(0x02664238, &helper_ai_02664238);
BOTW_EXPORT(0x0269e78c, &helper_ai_0269e78c);
BOTW_EXPORT(0x026ce888, &helper_ai_026ce888);
BOTW_EXPORT(0x02752380, &helper_ai_02752380);
BOTW_EXPORT(0x02752fac, &helper_ai_02752fac);
BOTW_EXPORT(0x02762010, &helper_ai_02762010);
BOTW_EXPORT(0x027dd634, &helper_ai_027dd634);
BOTW_EXPORT(0x02800ab4, &helper_ai_02800ab4);
BOTW_EXPORT(0x028057e4, &helper_ai_028057e4);
BOTW_EXPORT(0x028209cc, &helper_ai_028209cc);
BOTW_EXPORT(0x0283c534, &helper_ai_0283c534);
BOTW_EXPORT(0x02871684, &helper_ai_02871684);
BOTW_EXPORT(0x0288a500, &helper_ai_0288a500);
BOTW_EXPORT(0x0288c50c, &helper_ai_0288c50c);
BOTW_EXPORT(0x0289f85c, &helper_ai_0289f85c);
BOTW_EXPORT(0x028a6c04, &helper_ai_028a6c04);
BOTW_EXPORT(0x028fbdd0, &helper_ai_028fbdd0);
BOTW_EXPORT(0x0290e71c, &helper_ai_0290e71c);
BOTW_EXPORT(0x0295bd94, &helper_ai_0295bd94);
BOTW_EXPORT(0x02988c00, &helper_ai_02988c00);
BOTW_EXPORT(0x024f9ec4, &helper_ai_024f9ec4);
BOTW_EXPORT(0x024fdd40, &helper_ai_024fdd40);
BOTW_EXPORT(0x02530108, &helper_ai_02530108);
BOTW_EXPORT(0x02548d14, &helper_ai_02548d14);
BOTW_EXPORT(0x025c8094, &helper_ai_025c8094);
BOTW_EXPORT(0x02625498, &helper_ai_02625498);
BOTW_EXPORT(0x02669ad0, &helper_ai_02669ad0);
BOTW_EXPORT(0x02801b90, &helper_ai_02801b90);
BOTW_EXPORT(0x028662c0, &helper_ai_028662c0);
BOTW_EXPORT(0x028d7dd4, &helper_ai_028d7dd4);
BOTW_EXPORT(0x028f76b4, &helper_ai_028f76b4);
BOTW_EXPORT(0x02913f9c, &helper_ai_02913f9c);
BOTW_EXPORT(0x02914018, &helper_ai_02914018);
BOTW_EXPORT(0x024c6554, &helper_ai_024c6554);
BOTW_EXPORT(0x024d6574, &helper_ai_024d6574);
BOTW_EXPORT(0x024eaa98, &helper_ai_024eaa98);
BOTW_EXPORT(0x024f8190, &helper_ai_024f8190);
BOTW_EXPORT(0x0250d488, &helper_ai_0250d488);
BOTW_EXPORT(0x02523530, &helper_ai_02523530);
BOTW_EXPORT(0x0252dd00, &helper_ai_0252dd00);
BOTW_EXPORT(0x0252dd78, &helper_ai_0252dd78);
BOTW_EXPORT(0x0252e220, &helper_ai_0252e220);
BOTW_EXPORT(0x02557704, &helper_ai_02557704);
BOTW_EXPORT(0x02563658, &helper_ai_02563658);
BOTW_EXPORT(0x02566330, &helper_ai_02566330);
BOTW_EXPORT(0x025663a8, &helper_ai_025663a8);
BOTW_EXPORT(0x02566420, &helper_ai_02566420);
BOTW_EXPORT(0x02596b9c, &helper_ai_02596b9c);
BOTW_EXPORT(0x025ae148, &helper_ai_025ae148);
BOTW_EXPORT(0x025db914, &helper_ai_025db914);
BOTW_EXPORT(0x025dba5c, &helper_ai_025dba5c);
BOTW_EXPORT(0x02602ffc, &helper_ai_02602ffc);
BOTW_EXPORT(0x026068ec, &helper_ai_026068ec);
BOTW_EXPORT(0x0260eca8, &helper_ai_0260eca8);
BOTW_EXPORT(0x0263ab84, &helper_ai_0263ab84);
BOTW_EXPORT(0x0263afa8, &helper_ai_0263afa8);
BOTW_EXPORT(0x02678ad4, &helper_ai_02678ad4);
BOTW_EXPORT(0x026ac7d8, &helper_ai_026ac7d8);
BOTW_EXPORT(0x026af414, &helper_ai_026af414);
BOTW_EXPORT(0x02713df0, &helper_ai_02713df0);
BOTW_EXPORT(0x0272f490, &helper_ai_0272f490);
BOTW_EXPORT(0x02734484, &helper_ai_02734484);
BOTW_EXPORT(0x0274cefc, &helper_ai_0274cefc);
BOTW_EXPORT(0x02752e4c, &helper_ai_02752e4c);
BOTW_EXPORT(0x02760a70, &helper_ai_02760a70);
BOTW_EXPORT(0x0278405c, &helper_ai_0278405c);
BOTW_EXPORT(0x027841a4, &helper_ai_027841a4);
BOTW_EXPORT(0x027a45a4, &helper_ai_027a45a4);
BOTW_EXPORT(0x027dd46c, &helper_ai_027dd46c);
BOTW_EXPORT(0x027dea84, &helper_ai_027dea84);
BOTW_EXPORT(0x027f97a0, &helper_ai_027f97a0);
BOTW_EXPORT(0x027f9818, &helper_ai_027f9818);
BOTW_EXPORT(0x02805924, &helper_ai_02805924);
BOTW_EXPORT(0x028614bc, &helper_ai_028614bc);
BOTW_EXPORT(0x02861544, &helper_ai_02861544);
BOTW_EXPORT(0x02868320, &helper_ai_02868320);
BOTW_EXPORT(0x0286bcf4, &helper_ai_0286bcf4);
BOTW_EXPORT(0x028707bc, &helper_ai_028707bc);
BOTW_EXPORT(0x0287314c, &helper_ai_0287314c);
BOTW_EXPORT(0x02878aac, &helper_ai_02878aac);
BOTW_EXPORT(0x02892b88, &helper_ai_02892b88);
BOTW_EXPORT(0x028a4874, &helper_ai_028a4874);
BOTW_EXPORT(0x028f6130, &helper_ai_028f6130);
BOTW_EXPORT(0x0293de18, &helper_ai_0293de18);
BOTW_EXPORT(0x0295d980, &helper_ai_0295d980);
BOTW_EXPORT(0x029686f4, &helper_ai_029686f4);
BOTW_EXPORT(0x0296876c, &helper_ai_0296876c);
BOTW_EXPORT(0x029687e4, &helper_ai_029687e4);
BOTW_EXPORT(0x02988aa0, &helper_ai_02988aa0);
BOTW_EXPORT(0x029ac114, &helper_ai_029ac114);
BOTW_EXPORT(0x02d32f64, &helper_ai_02d32f64);
BOTW_EXPORT(0x02d36e44, &helper_ai_02d36e44);
BOTW_EXPORT(0x0252ed20, &helper_ai_0252ed20);
BOTW_EXPORT(0x025811b4, &helper_ai_025811b4);
BOTW_EXPORT(0x02581238, &helper_ai_02581238);
BOTW_EXPORT(0x025ca368, &helper_ai_025ca368);
BOTW_EXPORT(0x025f0d24, &helper_ai_025f0d24);
BOTW_EXPORT(0x02614d78, &helper_ai_02614d78);
BOTW_EXPORT(0x027fcb24, &helper_ai_027fcb24);
BOTW_EXPORT(0x027ffda0, &helper_ai_027ffda0);
BOTW_EXPORT(0x02828550, &helper_ai_02828550);
BOTW_EXPORT(0x0286a78c, &helper_ai_0286a78c);
BOTW_EXPORT(0x02880238, &helper_ai_02880238);
BOTW_EXPORT(0x028b6464, &helper_ai_028b6464);
BOTW_EXPORT(0x029177ec, &helper_ai_029177ec);
BOTW_EXPORT(0x02917860, &helper_ai_02917860);
BOTW_EXPORT(0x0297446c, &helper_ai_0297446c);
BOTW_EXPORT(0x029744e0, &helper_ai_029744e0);
BOTW_EXPORT(0x02d38240, &helper_ai_02d38240);
BOTW_EXPORT(0x024cf1cc, &helper_ai_024cf1cc);
BOTW_EXPORT(0x0254e910, &helper_ai_0254e910);
BOTW_EXPORT(0x02641a60, &helper_ai_02641a60);
BOTW_EXPORT(0x026b2bc8, &helper_ai_026b2bc8);
BOTW_EXPORT(0x026bc960, &helper_ai_026bc960);
BOTW_EXPORT(0x0284ee40, &helper_ai_0284ee40);
BOTW_EXPORT(0x028586dc, &helper_ai_028586dc);
BOTW_EXPORT(0x0285874c, &helper_ai_0285874c);
BOTW_EXPORT(0x02885a4c, &helper_ai_02885a4c);
BOTW_EXPORT(0x028f5c70, &helper_ai_028f5c70);
BOTW_EXPORT(0x0299ae84, &helper_ai_0299ae84);
BOTW_EXPORT(0x02d35a30, &helper_ai_02d35a30);
BOTW_EXPORT(0x02520d40, &helper_ai_02520d40);
BOTW_EXPORT(0x025c239c, &helper_ai_025c239c);
BOTW_EXPORT(0x026705c4, &helper_ai_026705c4);
BOTW_EXPORT(0x02681554, &helper_ai_02681554);
BOTW_EXPORT(0x0269957c, &helper_ai_0269957c);
BOTW_EXPORT(0x0284c9c0, &helper_ai_0284c9c0);
BOTW_EXPORT(0x0284ca2c, &helper_ai_0284ca2c);
BOTW_EXPORT(0x0284ca98, &helper_ai_0284ca98);
BOTW_EXPORT(0x02861904, &helper_ai_02861904);
BOTW_EXPORT(0x028a5bd0, &helper_ai_028a5bd0);
BOTW_EXPORT(0x028d7bc4, &helper_ai_028d7bc4);
BOTW_EXPORT(0x0251257c, &helper_ai_0251257c);
BOTW_EXPORT(0x027ff73c, &helper_ai_027ff73c);
BOTW_EXPORT(0x029a4104, &helper_ai_029a4104);
BOTW_EXPORT(0x02d381d8, &helper_ai_02d381d8);
BOTW_EXPORT(0x02d382b4, &helper_ai_02d382b4);
BOTW_EXPORT(0x02d3831c, &helper_ai_02d3831c);

} // namespace uking::ai
