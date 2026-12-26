// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_ai_026358c4(void* self) {
    botw::GuestLocal<LocalStorage<0x70u>> local_buf;
    botw::abi::call<void>(0x02b7f8a0u, (reinterpret_cast<u8*>(self) + 0x1acu),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_1 == nullptr) {
        return;
    } else {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x40u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x44u));
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x48u));
        const f32 ftmp_9 = (-(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>((-(ftmp_4)));
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_9);
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_11;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_12;
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_13);
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>((-(ftmp_15)));
        const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_19;
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_17);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_20);
        f32 fval_30 =
            static_cast<f32>(((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(ftmp_13) * static_cast<f64>(ftmp_13))))))));
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_13) *
                                                            static_cast<f64>(ftmp_13))))))))) >
                static_cast<f64>(0.0f)))) {
            const f32 ftmp_22 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(
                                       static_cast<f32>(static_cast<f64>(ftmp_13) *
                                                        static_cast<f64>(ftmp_13)))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_23 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(
                                       static_cast<f32>(static_cast<f64>(ftmp_13) *
                                                        static_cast<f64>(ftmp_13)))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_24 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(
                                       static_cast<f32>(static_cast<f64>(ftmp_13) *
                                                        static_cast<f64>(ftmp_13)))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_22);
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_23);
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_24);
            fval_30 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_13) *
                                                            static_cast<f64>(ftmp_13))))))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(
                                       static_cast<f32>(static_cast<f64>(ftmp_13) *
                                                        static_cast<f64>(ftmp_13)))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_13) *
                                               static_cast<f64>(ftmp_13)))))))))))) *
                        static_cast<f64>(0.5f))))));
        }
        if (!(!(static_cast<f64>(fval_30) < static_cast<f64>(1.1920929e-07f)))) {
            const f32 ftmp_31 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>());
            const f32 ftmp_33 = static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>());
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_31);
            const f32 ftmp_35 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_33);
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_35);
        }
        const u32 tmp_38 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_38;
        const u32 tmp_39 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        const u32 tmp_40 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_40;
        fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_39;
        virtualCall<void>(self, 0xcu, 36u, local_buf.ptr());
        auto* tmp_41 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_42 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        const f32 ftmp_44 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_45 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_42);
        const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(tmp_41, 0x214u));
        const f32 ftmp_48 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_46);
        const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(tmp_41, 0x224u));
        const f32 ftmp_52 =
            static_cast<f32>(static_cast<f64>(ftmp_48) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_41, 0x224u))));
        const f32 ftmp_54 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
        const f32 ftmp_55 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_50);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_52);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_44) - static_cast<f64>(ftmp_54)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_45) - static_cast<f64>(ftmp_55)));
        botw::abi::call<void>(0x037cfcc4u, local_buf.ptr(), local_buf.ptr(),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
            const f32 ftmp_64 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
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
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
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
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_65 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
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
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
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
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_66 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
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
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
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
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x4u)))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_66);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_64);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_65);
        }
        auto* tmp_69 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_70 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_70);
        const f32 ftmp_72 = static_cast<f32>(fieldAt<be<f32>>(tmp_69, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_72);
        const f32 ftmp_74 = static_cast<f32>(fieldAt<be<f32>>(tmp_69, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_74);
        botw::abi::call<void>(0x037cfcc4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
        if (!(!(static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 local_buf.ptr(), 0x1cu))))))))))) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_76 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x1cu)))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x1cu)))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)))))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x1cu)))))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_77 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x1cu)))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x1cu)))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)))))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x1cu)))))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_84 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x1cu)))))))))))))) *
                             static_cast<f64>(
                                 (1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                       static_cast<f64>(static_cast<f32>(
                                           ((static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    local_buf.ptr(), 0x1cu)))))))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)))))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x1cu)))))))))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_84);
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_76);
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_77);
        }
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.159999996f);
        botw::abi::call<void>(0x037942c0u, (reinterpret_cast<u8*>(self) + 0x1d0u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                              static_cast<f32>(0.159999996f), static_cast<f32>(0.0160000008f));
        botw::abi::call<void>(0x03793fccu, (reinterpret_cast<u8*>(self) + 0x1d0u));
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                rawPtr(fieldAt<gptr<void>>(self, 0x190u)), 0x0u))) == static_cast<f64>(0.0f)) {
            botw::abi::call<void>(
                0x02b7fe28u, (reinterpret_cast<u8*>(self) + 0x1acu), local_buf.ptr(),
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 1u,
                static_cast<f32>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x198u)), 0x0u))),
                static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d0u))),
                static_cast<f32>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d0u))) *
                    static_cast<f64>(0.100000001f))));
            botw::abi::call<void>(0x037cd9b8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), local_buf.ptr(),
                                  0x10549de8u);
            botw::abi::call<void>(
                0x03713060u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                9u,
                (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u)) * 57.295776f) *
                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x64u)));
            fieldAt<u8>(self, 0x1e8u) = static_cast<u8>(1u);
            return;
        } else {
            if (static_cast<u32>(fieldAt<u8>(self, 0x1e8u)) != 0u) {
                const f32 ftmp_95 =
                    static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x190u)), 0x0u))) *
                                     static_cast<f64>(0.100000001f));
                const f32 ftmp_101 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                const f32 ftmp_105 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                const f32 ftmp_107 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_95);
                const f32 fres_109 = botw::abi::call<f32>(0x04210d48u, static_cast<f32>(ftmp_95));
                if ((((static_cast<f64>(static_cast<f32>(
                           ((static_cast<f64>(ftmp_105) * static_cast<f64>(ftmp_101)) +
                            static_cast<f64>(ftmp_107)))) < static_cast<f64>(fres_109))
                          ? 1u
                          : 0u) ^
                     0x1u) != 0u) {
                    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
                    fieldAt<u8>(self, 0x1e8u) = static_cast<u8>(0u);
                    botw::abi::call<void>(0x037942c0u, (reinterpret_cast<u8*>(self) + 0x1d0u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u),
                                          static_cast<f32>(0.159999996f),
                                          static_cast<f32>(0.0160000008f));
                    return;
                } else {
                    botw::abi::call<void>(
                        0x02b7fe28u, (reinterpret_cast<u8*>(self) + 0x1acu), local_buf.ptr(),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 1u,
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x198u)), 0x0u))),
                        static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d0u))),
                        static_cast<f32>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d0u))) *
                            static_cast<f64>(0.100000001f))));
                    botw::abi::call<void>(0x037cd9b8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                          local_buf.ptr(), 0x10549de8u);
                    botw::abi::call<void>(
                        0x03713060u,
                        static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                        9u,
                        (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u)) * 57.295776f) *
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x64u)));
                    fieldAt<u8>(self, 0x1e8u) = static_cast<u8>(1u);
                    return;
                }
            } else {
                const f32 ftmp_110 = static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))))));
                const f32 fres_112 = botw::abi::call<f32>(
                    0x04210d48u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x190u)), 0x0u))));
                if ((((static_cast<f64>(ftmp_110) < static_cast<f64>(fres_112)) ? 1u : 0u) ^
                     0x1u) == 0u) {
                    botw::abi::call<void>(
                        0x02b7fe28u, (reinterpret_cast<u8*>(self) + 0x1acu), local_buf.ptr(),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 1u,
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x198u)), 0x0u))),
                        static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d0u))),
                        static_cast<f32>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d0u))) *
                            static_cast<f64>(0.100000001f))));
                    botw::abi::call<void>(0x037cd9b8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                          local_buf.ptr(), 0x10549de8u);
                    botw::abi::call<void>(
                        0x03713060u,
                        static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                        9u,
                        (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u)) * 57.295776f) *
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x64u)));
                    fieldAt<u8>(self, 0x1e8u) = static_cast<u8>(1u);
                    return;
                } else {
                    if (static_cast<u32>(fieldAt<u8>(self, 0x1e8u)) == 0u) {
                        fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
                        fieldAt<u8>(self, 0x1e8u) = static_cast<u8>(0u);
                        botw::abi::call<void>(0x037942c0u, (reinterpret_cast<u8*>(self) + 0x1d0u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u),
                                              static_cast<f32>(0.159999996f),
                                              static_cast<f32>(0.0160000008f));
                        return;
                    } else {
                        const f32 ftmp_116 = static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x190u)), 0x0u))) *
                            static_cast<f64>(0.100000001f));
                        const f32 ftmp_122 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                        const f32 ftmp_126 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                        const f32 ftmp_128 = static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_116);
                        const f32 fres_130 =
                            botw::abi::call<f32>(0x04210d48u, static_cast<f32>(ftmp_116));
                        if ((((static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_126) * static_cast<f64>(ftmp_122)) +
                                    static_cast<f64>(ftmp_128)))) < static_cast<f64>(fres_130))
                                  ? 1u
                                  : 0u) ^
                             0x1u) != 0u) {
                            fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
                            fieldAt<u8>(self, 0x1e8u) = static_cast<u8>(0u);
                            botw::abi::call<void>(
                                0x037942c0u, (reinterpret_cast<u8*>(self) + 0x1d0u),
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u),
                                static_cast<f32>(0.159999996f), static_cast<f32>(0.0160000008f));
                            return;
                        } else {
                            botw::abi::call<void>(
                                0x02b7fe28u, (reinterpret_cast<u8*>(self) + 0x1acu),
                                local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                1u,
                                static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x198u)), 0x0u))),
                                static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d0u))),
                                static_cast<f32>(
                                    static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                         fieldAt<be<f32>>(self, 0x1d0u))) *
                                                     static_cast<f64>(0.100000001f))));
                            botw::abi::call<void>(0x037cd9b8u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                                  local_buf.ptr(), 0x10549de8u);
                            botw::abi::call<void>(
                                0x03713060u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                9u,
                                ((static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u)) *
                                  57.295776f) *
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x64u))));
                            fieldAt<u8>(self, 0x1e8u) = static_cast<u8>(1u);
                            return;
                        }
                    }
                }
            }
        }
    }
}

u32 helper_ai_025098a4(void* self) {
    botw::GuestLocal<LocalStorage<0xa8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    const f32 ftmp_5 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_3);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_11);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x7cu) = tmp_10;
    auto* tmp_14 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x78u) = tmp_7;
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x78u));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x80u) = tmp_13;
    const f32 ftmp_17 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_14, 0x0u))) -
                         static_cast<f64>(ftmp_15));
    const f32 ftmp_18 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_14, 0x4u))) -
                         static_cast<f64>(ftmp_16));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(ftmp_17);
    fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(ftmp_18);
    const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x60u));
    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
    const f32 ftmp_27 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_14, 0x8u))) -
                         static_cast<f64>(ftmp_19));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_23;
    fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_27);
    const u32 tmp_29 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_24;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_29;
    botw::abi::call<void>(0x02b6659cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x9cu), tmp_1);
    const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xa4u));
    const u32 tmp_31 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x9cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_30;
    const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xa0u));
    const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_31;
    const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_32;
    const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>((-(ftmp_33)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>((-(ftmp_35)));
    const u32 tmp_39 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x48u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>((-(ftmp_37)));
    const u32 tmp_40 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = tmp_40;
    const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x70u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = tmp_39;
    const u32 tmp_43 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x50u));
    const f32 ftmp_44 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x6cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_44);
    fieldAt<be<u32>>(local_buf.ptr(), 0x74u) = tmp_43;
    const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_41);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_46);
    f32 fval_56 =
        static_cast<f32>(((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                               static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_41) *
                                                                 static_cast<f64>(ftmp_41))))))));
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                      static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_41) *
                                                        static_cast<f64>(ftmp_41))))))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_48 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_41) *
                                               static_cast<f64>(ftmp_41)))))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_41) *
                                               static_cast<f64>(ftmp_41)))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_41) * static_cast<f64>(ftmp_41)))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_41) *
                                                              static_cast<f64>(ftmp_41)))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_49 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_41) *
                                               static_cast<f64>(ftmp_41)))))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_41) *
                                               static_cast<f64>(ftmp_41)))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_41) * static_cast<f64>(ftmp_41)))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_41) *
                                                              static_cast<f64>(ftmp_41)))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_50 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_41) *
                                               static_cast<f64>(ftmp_41)))))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_41) *
                                               static_cast<f64>(ftmp_41)))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_41) * static_cast<f64>(ftmp_41)))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_41) *
                                                              static_cast<f64>(ftmp_41)))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_48);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_49);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_50);
        fval_56 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                      static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_41) *
                                                        static_cast<f64>(ftmp_41))))))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_41) *
                                               static_cast<f64>(ftmp_41)))))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_41) *
                                               static_cast<f64>(ftmp_41)))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_41) * static_cast<f64>(ftmp_41)))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_46) * static_cast<f64>(ftmp_46)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_44) * static_cast<f64>(ftmp_44)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_41) *
                                                              static_cast<f64>(ftmp_41)))))))))))) *
                    static_cast<f64>(0.5f))))));
    }
    if (!(!(static_cast<f64>(fval_56) < static_cast<f64>(1.1920929e-07f)))) {
        const f32 ftmp_57 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>());
        const f32 ftmp_59 = static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>());
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_57);
        const f32 ftmp_61 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_59);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_61);
    }
    const u32 tmp_63 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const u32 tmp_64 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x88u) = tmp_64;
    const u32 tmp_65 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8cu) = tmp_63;
    fieldAt<be<u32>>(local_buf.ptr(), 0x84u) = tmp_65;
    botw::abi::call<void>(0x037cfcc4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x84u));
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x28u))))))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_66 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x28u)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x28u)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x28u)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x28u)))))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_67 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x28u)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x28u)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x28u)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x28u)))))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_70 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x28u)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x28u)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x28u)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x28u)))))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_70);
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_66);
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_67);
    }
    const f32 ftmp_78 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_78);
    const f32 ftmp_80 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_80);
    const f32 ftmp_82 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_82);
    botw::abi::call<void>(0x02b6659cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x9cu), tmp_1);
    const u32 tmp_84 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xa4u));
    const u32 tmp_85 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x9cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_84;
    const u32 tmp_86 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xa0u));
    const f32 ftmp_87 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_85;
    const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_86;
    const f32 ftmp_93 = (-(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>((-(ftmp_89)));
    const u32 tmp_95 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x54u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(ftmp_93);
    const u32 tmp_96 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x58u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>((-(ftmp_87)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = tmp_96;
    const f32 ftmp_97 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x70u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = tmp_95;
    const u32 tmp_99 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x5cu));
    const f32 ftmp_100 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x6cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x74u) = tmp_99;
    const f32 ftmp_102 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u)))) +
         static_cast<f64>(
             static_cast<f32>(((static_cast<f64>(ftmp_100) * static_cast<f64>(ftmp_100)) +
                               static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_97) *
                                                                 static_cast<f64>(ftmp_97))))))));
    const f32 ftmp_104 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_104);
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_100);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_97);
    f32 fval_112 = ftmp_102;
    if (!(!(static_cast<f64>(ftmp_102) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_108 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))))) *
                        static_cast<f64>(ftmp_102)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_110 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))))) *
                        static_cast<f64>(ftmp_102)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_111 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))))) *
                        static_cast<f64>(ftmp_102)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_110);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_111);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_108);
        fval_112 = static_cast<f32>(
            static_cast<f64>(ftmp_102) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))))) *
                        static_cast<f64>(ftmp_102)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_102)))) *
                    static_cast<f64>(0.5f))))));
    }
    if (!(!(static_cast<f64>(fval_112) < static_cast<f64>(1.1920929e-07f)))) {
        const f32 ftmp_114 = static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>());
        const f32 ftmp_116 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>());
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_116);
        const f32 ftmp_118 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_114);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_118);
    }
    const u32 tmp_120 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const u32 tmp_121 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_122 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x90u) = tmp_120;
    fieldAt<be<u32>>(local_buf.ptr(), 0x98u) = tmp_122;
    fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = tmp_121;
    botw::abi::call<void>(0x037cfcc4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x90u));
    f32 fval_143 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    f32 fval_144 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    f32 fval_145 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x1cu))))))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_131 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        const f32 ftmp_135 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                     static_cast<f64>(static_cast<f32>(
                                         ((static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                  local_buf.ptr(), 0x1cu)))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                     static_cast<f64>(static_cast<f32>(
                                         ((static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                  local_buf.ptr(), 0x1cu)))))))))))))))) *
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                      static_cast<f64>(
                          static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                              static_cast<f64>(static_cast<f32>(
                                  fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               ((static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)))))))))))))) *
                static_cast<f64>(0.5f))));
        const f32 ftmp_137 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x1cu)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x1cu)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x1cu)))))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_138 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x1cu)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x1cu)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x1cu)))))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_137);
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_138);
        const f32 ftmp_139 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        const f32 ftmp_141 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_131) * static_cast<f64>(ftmp_135)));
        fval_143 = static_cast<f32>(static_cast<f64>(ftmp_131) * static_cast<f64>(ftmp_135));
        fval_144 = ftmp_139;
        fval_145 = ftmp_141;
    }
    fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(fval_145);
    fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(fval_144);
    const f32 ftmp_148 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))))) +
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))))));
    const f32 ftmp_154 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(fval_143);
    const f32 fres_156 = botw::abi::call<f32>(0x04210d48u, static_cast<f32>(ftmp_5));
    return (((static_cast<f64>(
                  static_cast<f32>(((static_cast<f64>(fval_143) * static_cast<f64>(ftmp_154)) +
                                    static_cast<f64>(ftmp_148)))) < static_cast<f64>(fres_156))
                 ? 1u
                 : 0u) ^
            0x1u);
}

// Whether the target is behind the actor (up to 30 degrees to either side).
bool helper_ai_0274ee78(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    sead::Vector3f back = actorFront(actor);
    projectOnPlane(back, actorUp(actor));
    normalize(back);
    back.x = -back.x;
    back.y = -back.y;
    back.z = -back.z;
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u);
    sead::Vector3f direction =
        offsetBetween(actorPosition(rawPtr(fieldAt<gptr<void>>(self, 0x0u))), target);
    flatten(direction);
    return !isAngleAbove(back, direction, 0.523598790f);
}

u32 helper_ai_0255bb40(void* self) {
    botw::GuestLocal<LocalStorage<0xb4u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x25cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_8;
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x260u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_9;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x264u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(0.0f);
    auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_10;
    const u32 tmp_12 = (static_cast<u32>(fieldAt<be<u32>>(tmp_11, 0x0u)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_12;
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    auto* tmp_15 = rawPtr(fieldAt<gptr<void>>(self, 0x3cu));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
    const f32 ftmp_18 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
         static_cast<f64>(4503601774854144.0)));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))) *
        static_cast<f64>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
             static_cast<f64>(4503601774854144.0)))));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) *
        static_cast<f64>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
             static_cast<f64>(4503601774854144.0)))));
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_20);
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(ftmp_21);
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x50u));
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x54u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_16) * static_cast<f64>(ftmp_18)));
    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x58u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_26;
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_27;
    const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_28;
    const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x80u) = tmp_14;
    fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_24) + static_cast<f64>(ftmp_29)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x60u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_25) + static_cast<f64>(ftmp_30)));
    const u32 tmp_33 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x60u));
    const u32 tmp_34 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x5cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x64u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_6) + static_cast<f64>(ftmp_31)));
    const u32 tmp_35 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_34;
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_33;
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_35;
    const u32 tmp_36 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const u32 tmp_37 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x84u) = tmp_37;
    fieldAt<be<u32>>(local_buf.ptr(), 0x88u) = tmp_36;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8cu) = tmp_34;
    fieldAt<be<u32>>(local_buf.ptr(), 0x90u) = tmp_33;
    fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = tmp_35;
    const u32 tmp_38 = static_cast<u32>(fieldAt<be<u32>>(tmp_15, 0x0u));
    const f32 ftmp_39 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_38;
    auto* tmp_41 = rawPtr(fieldAt<gptr<void>>(self, 0x40u));
    const u32 tmp_42 = static_cast<u32>(fieldAt<be<u32>>(tmp_15, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_42;
    const u32 tmp_43 = static_cast<u32>(fieldAt<be<u32>>(tmp_15, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_39);
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_43;
    const u32 tmp_44 = static_cast<u32>(fieldAt<be<u32>>(tmp_41, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_44;
    const u32 tmp_45 = static_cast<u32>(fieldAt<be<u32>>(tmp_41, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_45;
    const u32 tmp_46 = static_cast<u32>(fieldAt<be<u32>>(tmp_41, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_46;
    const f32 fres_47 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
    if (!(static_cast<f64>(fres_47) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) {
        const u32 tmp_49 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = (tmp_49 ^ 0x80000000u);
        const f32 ftmp_52 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        const f32 ftmp_53 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
        const f32 ftmp_54 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_60 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
             static_cast<f64>(4503601774854144.0)));
        const f32 ftmp_62 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                 static_cast<f64>(4503601774854144.0)))));
        const f32 ftmp_63 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                 static_cast<f64>(4503601774854144.0)))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_62);
        fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(ftmp_63);
        const u32 tmp_64 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
        const u32 tmp_65 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_54) * static_cast<f64>(ftmp_60)));
        const u32 tmp_66 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_65;
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_64;
        const f32 ftmp_67 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        const f32 ftmp_68 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_66;
        const f32 ftmp_69 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
        const f32 ftmp_71 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_52) + static_cast<f64>(ftmp_67)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_53) + static_cast<f64>(ftmp_68)));
        const u32 tmp_73 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
        const u32 tmp_74 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_73;
        fieldAt<be<f32>>(local_buf.ptr(), 0x7cu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_71) + static_cast<f64>(ftmp_69)));
        const u32 tmp_75 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x7cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_74;
        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_75;
    } else {
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) > static_cast<f64>(0.0f)) {
            auto* tmp_77 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
            const f32 ftmp_80 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) /
                                     static_cast<f64>(fres_47))));
            const f32 ftmp_84 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) /
                                     static_cast<f64>(fres_47))));
            const f32 ftmp_85 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) /
                                     static_cast<f64>(fres_47))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_84);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_85);
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_80);
            const u32 tmp_86 = static_cast<u32>(fieldAt<be<u32>>(tmp_77, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = (tmp_86 ^ 0x80000000u);
            const f32 ftmp_87 = static_cast<f32>(
                static_cast<f64>(ftmp_84) *
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                     static_cast<f64>(4503601774854144.0)))));
            const f32 ftmp_88 = static_cast<f32>(
                static_cast<f64>(ftmp_85) *
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                     static_cast<f64>(4503601774854144.0)))));
            const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
            const f32 ftmp_91 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
            const f32 ftmp_92 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
            const f32 ftmp_95 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_87);
            fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(ftmp_88);
            const u32 tmp_97 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
            const u32 tmp_98 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_98;
            fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_97;
            const f32 ftmp_99 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
            const f32 ftmp_100 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_80) * static_cast<f64>(ftmp_95)));
            const u32 tmp_101 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_101;
            const f32 ftmp_102 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_91) + static_cast<f64>(ftmp_99)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_92) + static_cast<f64>(ftmp_100)));
            const u32 tmp_104 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
            const u32 tmp_105 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_104;
            fieldAt<be<f32>>(local_buf.ptr(), 0x7cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_89) + static_cast<f64>(ftmp_102)));
            const u32 tmp_106 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x7cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_105;
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_106;
        } else {
            const u32 tmp_108 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = (tmp_108 ^ 0x80000000u);
            const f32 ftmp_111 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
            const f32 ftmp_112 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
            const f32 ftmp_113 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            const f32 ftmp_119 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                 static_cast<f64>(4503601774854144.0)));
            const f32 ftmp_121 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                     static_cast<f64>(4503601774854144.0)))));
            const f32 ftmp_122 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                     static_cast<f64>(4503601774854144.0)))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_121);
            fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(ftmp_122);
            const u32 tmp_123 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
            const u32 tmp_124 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_113) * static_cast<f64>(ftmp_119)));
            const u32 tmp_125 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_124;
            fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_123;
            const f32 ftmp_126 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
            const f32 ftmp_127 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_125;
            const f32 ftmp_128 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
            const f32 ftmp_130 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_111) + static_cast<f64>(ftmp_126)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_112) + static_cast<f64>(ftmp_127)));
            const u32 tmp_132 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
            const u32 tmp_133 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_132;
            fieldAt<be<f32>>(local_buf.ptr(), 0x7cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_130) + static_cast<f64>(ftmp_128)));
            const u32 tmp_134 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x7cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_133;
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_134;
        }
    }
    const u32 tmp_145 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
    const u32 tmp_146 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x38u));
    const u32 tmp_147 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x98u) = tmp_147;
    fieldAt<be<u32>>(local_buf.ptr(), 0x9cu) = tmp_145;
    const u32 tmp_148 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0xa4u) = tmp_146;
    fieldAt<be<u32>>(local_buf.ptr(), 0xa8u) = tmp_148;
    const u32 tmp_149 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x40u));
    const u32 tmp_150 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xacu) = tmp_149;
    fieldAt<be<u32>>(local_buf.ptr(), 0xa0u) = tmp_150;
    const f32 fres_151 = botw::abi::call<f32>(0x0255bafcu, self);
    const f32 fres_152 =
        botw::abi::call<f32>(0x030c4a10u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x80u),
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x98u), 0x0u, 0x0u);
    return (((static_cast<f64>(fres_152) >
              static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fres_151) * static_cast<f64>(fres_151))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

// Whether the actor faces the target (up to 45 degrees to either side).
bool helper_ai_02745214(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const sead::Vector3f up = actorUp(actor);
    sead::Vector3f front = actorFront(rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    projectOnPlane(front, up);
    normalize(front);
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u);
    sead::Vector3f direction =
        offsetBetween(actorPosition(rawPtr(fieldAt<gptr<void>>(self, 0x0u))), target);
    projectOnPlane(direction, up);
    normalize(direction);
    return !isAngleAbove(front, direction, 0.785398185f);
}

bool helper_ai_02508230(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const sead::Vector3f up = actorUp(actor);
    const auto* head =
        botw::abi::call<const void*>(0x0294ed78u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    sead::Vector3f front;
    front.x = fieldAt<be<f32>>(head, 0x8u);
    front.y = fieldAt<be<f32>>(head, 0x18u);
    front.z = fieldAt<be<f32>>(head, 0x28u);
    projectOnPlane(front, up);
    normalize(front);
    sead::Vector3f target;
    target.x = fieldAt<be<f32>>(head, 0xcu);
    target.y = fieldAt<be<f32>>(head, 0x1cu);
    target.z = fieldAt<be<f32>>(head, 0x2cu);
    sead::Vector3f direction =
        offsetBetween(actorPosition(rawPtr(fieldAt<gptr<void>>(self, 0x0u))), target);
    projectOnPlane(direction, up);
    normalize(direction);
    return !isAngleAbove(front, direction, aiParam<f32>(self, 0x4cu));
}

// Whether the actor faces away from the target, both seen from above.
bool helper_ai_0261e190(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    sead::Vector3f front = actorFront(actor);
    projectOnPlane(front, actorUp(actor));
    normalize(front);
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u);
    sead::Vector3f direction =
        offsetBetween(actorPosition(rawPtr(fieldAt<gptr<void>>(self, 0x0u))), target);
    flatten(direction);
    return isAngleAbove(front, direction, aiParam<f32>(self, 0x28u));
}

// Whether the actor faces away from the target, both seen from above.
bool helper_ai_0265c07c(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    sead::Vector3f front = actorFront(actor);
    projectOnPlane(front, actorUp(actor));
    normalize(front);
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u);
    sead::Vector3f direction =
        offsetBetween(actorPosition(rawPtr(fieldAt<gptr<void>>(self, 0x0u))), target);
    flatten(direction);
    return isAngleAbove(front, direction, aiParam<f32>(self, 0x20u));
}

u32 helper_ai_0291e618(void* self) {
    botw::GuestLocal<LocalStorage<0x84u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 == 0u) {
        return 0xffffffffu;
    } else {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_9);
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x220u));
        const f32 ftmp_17 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(5.0f));
        const f32 ftmp_18 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(5.0f));
        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_17);
        fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_18);
        const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
        const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_19;
        fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_20;
        const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
        const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
            static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_15) * static_cast<f64>(5.0f)));
        const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_21) + static_cast<f64>(ftmp_23)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_22) + static_cast<f64>(ftmp_24)));
        const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_25;
        const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x40u));
        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_26;
        const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_27;
        const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_7) + static_cast<f64>(ftmp_28)));
        const u32 tmp_34 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x44u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_30);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_32);
        fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_34;
        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_35);
        const u32 res_37 =
            botw::abi::call<u32>(0x02b678a8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u,
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1.5f);
        if (res_37 != 0u) {
            auto* ptr_res_38 =
                botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const u32 tmp_39 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_38, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_39;
            const u32 tmp_40 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_38, 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_40;
            auto* tmp_41 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const u32 tmp_42 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_38, 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_42;
            const f32 ftmp_43 = static_cast<f32>(fieldAt<be<f32>>(tmp_41, 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_43);
            const u32 tmp_45 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
            const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(tmp_41, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_46);
            const u32 tmp_48 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
            const f32 ftmp_49 = static_cast<f32>(fieldAt<be<f32>>(tmp_41, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_49);
            const u32 tmp_51 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
            const f32 ftmp_52 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_53 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x68u) = tmp_51;
            const f32 ftmp_54 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x68u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_45;
            const f32 ftmp_56 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x64u) = tmp_48;
            const f32 ftmp_60 = static_cast<f32>(
                static_cast<f64>(ftmp_52) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x60u))));
            const f32 ftmp_61 = static_cast<f32>(
                static_cast<f64>(ftmp_53) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x64u))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_60);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_61);
            const f32 ftmp_62 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_56) - static_cast<f64>(ftmp_54)));
            if (!(!(static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_56) -
                                                               static_cast<f64>(ftmp_54))) *
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_56) -
                                                               static_cast<f64>(ftmp_54)))))))) >
                    static_cast<f64>(0.0f)))) {
                const f32 ftmp_66 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))) *
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_56) - static_cast<f64>(ftmp_54))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_56) -
                                                           static_cast<f64>(ftmp_54))))))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_68 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))) *
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_56) - static_cast<f64>(ftmp_54))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_56) -
                                                           static_cast<f64>(ftmp_54))))))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_69 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))) *
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_56) - static_cast<f64>(ftmp_54))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_56) -
                                                           static_cast<f64>(ftmp_54))))))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_62) * static_cast<f64>(ftmp_62)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_56) -
                                                   static_cast<f64>(ftmp_54))))))))))) *
                            static_cast<f64>(0.5f))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_66);
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_68);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_69);
            }
            botw::abi::call<void>(0x03c6fc8cu, local_buf.ptr(),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x78u));
            return ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu))) >
                     static_cast<f64>(0.0f))
                        ? 1u
                        : 0u);
        } else {
            return 0xffffffffu;
        }
    }
}

// Whether the actor faces away from the target; a flag leaves the height out.
bool helper_ai_02905924(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    if (aiParam<u8>(self, 0x28u) != 0u)
        direction.y = 0.0f;
    normalize(direction);
    return isAngleAbove(actorFront(actor), direction, aiParam<f32>(self, 0x20u));
}

u32 helper_ai_02508544(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_6);
    auto* ptr_res_8 = botw::abi::call<void*>(0x0294e940u, tmp_1);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_8, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_9;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_8, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_10;
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_8, 0x8u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_11;
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(ftmp_12) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(ftmp_13) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_21);
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                    static_cast<f64>(ftmp_14)))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_26 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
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
        const f32 ftmp_28 = static_cast<f32>(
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
        const f32 ftmp_29 = static_cast<f32>(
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
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_26);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_28);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_29);
    }
    auto* ptr_res_31 = botw::abi::call<void*>(0x0294eb44u, tmp_1);
    const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_31, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_32;
    const u32 tmp_33 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_31, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_33;
    const u32 tmp_34 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_31, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_34;
    const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_41 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    f32 fval_49 = ftmp_35;
    f32 fval_50 = ftmp_41;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                         local_buf.ptr(), 0x14u)))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_43 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))))) *
                        static_cast<f64>(ftmp_41)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_45 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))))) *
                        static_cast<f64>(ftmp_41)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_46 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))))) *
                        static_cast<f64>(ftmp_41)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_45);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_46);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_43);
        fval_49 = ftmp_43;
        fval_50 = static_cast<f32>(
            static_cast<f64>(ftmp_41) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))))) *
                        static_cast<f64>(ftmp_41)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_41)))) *
                    static_cast<f64>(0.5f))))));
    }
    if (!(static_cast<f64>(fval_50) < static_cast<f64>(0.100000001f))) {
        const f32 ftmp_51 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
              static_cast<f64>(fval_49)) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)))))))));
        const f32 fres_53 = botw::abi::call<f32>(0x04210d48u, static_cast<f32>(0.52359879f));
        return (((static_cast<f64>(ftmp_51) < static_cast<f64>(fres_53)) ? 1u : 0u) ^ 0x1u);
    } else {
        return 0u;
    }
}

void helper_ai_025c31b8(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    const f32 fres_1 = botw::abi::call<f32>(
        0x03c6fcf0u, (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x25cu));
    if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fres_1)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
              0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const u32 tmp_3 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            botw::abi::call<void>(0x0379864cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0xffffffffu;
            fieldAt<u8>(local_buf.ptr(), 0x4u) = static_cast<u8>(0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0u;
            fieldAt<u8>(local_buf.ptr(), 0xcu) = static_cast<u8>(0u);
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x101b179cu>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
            auto* ptr_res_4 = botw::abi::call<void*>(
                0x03180344u, (tmp_3 + 0x4u), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (!(ptr_res_4 == nullptr)) {
                void* loop_ptr_5 = ptr_res_4;
                while (true) {
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(loop_ptr_5, 0x9cu))) >
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x0u)))) {
                        break;
                    } else {
                        if (static_cast<s32>(
                                static_cast<u32>(fieldAt<be<u32>>(loop_ptr_5, 0x8u))) == -1) {
                            botw::abi::call<void>(
                                0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x80000beu;
                            auto* receiver = botw::abi::call<void*>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                            botw::abi::call<void>(0x03799f3cu, tmp_2, receiver, local_buf.ptr(),
                                                  0x0u, 0x1u);
                        } else {
                            const u32 res_22 = botw::abi::call<u32>(
                                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(loop_ptr_5, 0x4u)));
                            auto* ptr_res_23 = botw::abi::call<void*>(
                                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(loop_ptr_5, 0x4u)),
                                static_cast<u32>(fieldAt<be<u32>>(loop_ptr_5, 0x8u)),
                                static_cast<u32>(fieldAt<u8>(loop_ptr_5, 0xcu)));
                            if (!(ptr_res_23 == nullptr)) {
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ed570u;
                                }
                                const u32 res_26 =
                                    virtualCall<u32>(ptr_res_23, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_27 = ptr_res_23;
                                if (!(res_26 != 0u)) {
                                    ptr_val_27 = nullptr;
                                }
                                botw::abi::call<void>(
                                    0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                    ptr_val_27);
                            }
                            if (res_22 == 0u) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x80000beu;
                                auto* receiver = botw::abi::call<void*>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                                botw::abi::call<void>(0x03799f3cu, tmp_2, receiver, local_buf.ptr(),
                                                      0x0u, 0x1u);
                            } else {
                                botw::abi::call<void>(0x030bb69cu, res_22);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x80000beu;
                                auto* receiver = botw::abi::call<void*>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                                botw::abi::call<void>(0x03799f3cu, tmp_2, receiver, local_buf.ptr(),
                                                      0x0u, 0x1u);
                            }
                        }
                        auto* ptr_res_30 = botw::abi::call<void*>(
                            0x03180344u, (tmp_3 + 0x4u),
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                        if (ptr_res_30 != nullptr) {
                            loop_ptr_5 = ptr_res_30;
                            continue;
                        } else {
                            loop_ptr_5 = ptr_res_30;
                            break;
                        }
                    }
                }
            }
            botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 2u);
            botw::abi::call<void>(0x03180688u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  0u);
        }
    } else {
        if (!(!(static_cast<f64>(fres_1) > static_cast<f64>(1.1920929e-07f)))) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0u)) {
                auto* tmp_31 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_32 = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
                botw::abi::call<void>(0x0379864cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0xffffffffu;
                fieldAt<u8>(local_buf.ptr(), 0x4u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0u;
                fieldAt<u8>(local_buf.ptr(), 0xcu) = static_cast<u8>(0u);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x101b179cu>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
                auto* ptr_res_33 = botw::abi::call<void*>(
                    0x03180344u, (tmp_32 + 0x4u), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if (!(ptr_res_33 == nullptr)) {
                    void* loop_ptr_34 = ptr_res_33;
                    while (true) {
                        if (static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(loop_ptr_34, 0x9cu))) >
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x0u)))) {
                            break;
                        } else {
                            if (static_cast<s32>(
                                    static_cast<u32>(fieldAt<be<u32>>(loop_ptr_34, 0x8u))) == -1) {
                                botw::abi::call<void>(
                                    0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                    0u);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x80000beu;
                                auto* receiver = botw::abi::call<void*>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                                botw::abi::call<void>(0x03799f3cu, tmp_31, receiver,
                                                      local_buf.ptr(), 0x0u, 0x1u);
                            } else {
                                const u32 res_51 = botw::abi::call<u32>(
                                    0x0378d87cu,
                                    static_cast<u32>(fieldAt<be<u32>>(loop_ptr_34, 0x4u)));
                                auto* ptr_res_52 = botw::abi::call<void*>(
                                    0x0378d8dcu,
                                    static_cast<u32>(fieldAt<be<u32>>(loop_ptr_34, 0x4u)),
                                    static_cast<u32>(fieldAt<be<u32>>(loop_ptr_34, 0x8u)),
                                    static_cast<u32>(fieldAt<u8>(loop_ptr_34, 0xcu)));
                                if (!(ptr_res_52 == nullptr)) {
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ed570u;
                                    }
                                    const u32 res_55 =
                                        virtualCall<u32>(ptr_res_52, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_56 = ptr_res_52;
                                    if (!(res_55 != 0u)) {
                                        ptr_val_56 = nullptr;
                                    }
                                    botw::abi::call<void>(
                                        0x031f9dc0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                        ptr_val_56);
                                }
                                if (res_51 == 0u) {
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x80000beu;
                                    auto* receiver = botw::abi::call<void*>(
                                        0x030e0414u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                                    botw::abi::call<void>(0x03799f3cu, tmp_31, receiver,
                                                          local_buf.ptr(), 0x0u, 0x1u);
                                } else {
                                    botw::abi::call<void>(0x030bb69cu, res_51);
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x80000beu;
                                    auto* receiver = botw::abi::call<void*>(
                                        0x030e0414u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                                    botw::abi::call<void>(0x03799f3cu, tmp_31, receiver,
                                                          local_buf.ptr(), 0x0u, 0x1u);
                                }
                            }
                            auto* ptr_res_59 = botw::abi::call<void*>(
                                0x03180344u, (tmp_32 + 0x4u),
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                            if (ptr_res_59 != nullptr) {
                                loop_ptr_34 = ptr_res_59;
                                continue;
                            } else {
                                loop_ptr_34 = ptr_res_59;
                                break;
                            }
                        }
                    }
                }
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                      2u);
                botw::abi::call<void>(0x03180688u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0u);
            }
        }
    }
    return;
}

// Whether the actor faces the target, seen from above.
bool helper_ai_025395e8(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    flatten(direction);
    return !isAngleAbove(actorFront(actor), direction, aiParam<f32>(self, 0x24u));
}

// Whether the actor faces the target, seen from above.
bool helper_ai_025b91a0(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    flatten(direction);
    return !isAngleAbove(actorFront(actor), direction, aiParam<f32>(self, 0x20u));
}

u32 helper_ai_027893e8(void* self, void* param_b) {
    const void* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::GuestLocal<sead::Vector3f> front;
    front->x = fieldAt<be<f32>>(actor, 0x200u);
    front->y = fieldAt<be<f32>>(actor, 0x210u);
    front->z = fieldAt<be<f32>>(actor, 0x220u);
    const f32 x =
        static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)) - fieldAt<be<f32>>(actor, 0x204u);
    const f32 z =
        static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)) - fieldAt<be<f32>>(actor, 0x224u);
    const f32 scale = horizontalScale(x, z);
    botw::GuestLocal<sead::Vector3f> direction;
    direction->x = x * scale;
    direction->y = 0.0f * scale;
    direction->z = z * scale;
    return angleBetween(front.ptr(), direction.ptr()) < 0.0872664601f ? 1u : 0u;
}

u32 helper_ai_02797538(void* self, void* param_b) {
    const void* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::GuestLocal<sead::Vector3f> front;
    front->x = fieldAt<be<f32>>(actor, 0x200u);
    front->y = fieldAt<be<f32>>(actor, 0x210u);
    front->z = fieldAt<be<f32>>(actor, 0x220u);
    const f32 x =
        static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)) - fieldAt<be<f32>>(actor, 0x204u);
    const f32 z =
        static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)) - fieldAt<be<f32>>(actor, 0x224u);
    const f32 scale = horizontalScale(x, z);
    botw::GuestLocal<sead::Vector3f> direction;
    direction->x = x * scale;
    direction->y = 0.0f * scale;
    direction->z = z * scale;
    return angleBetween(front.ptr(), direction.ptr()) < 0.0872664601f ? 1u : 0u;
}

u32 helper_ai_02753638(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_2);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_7);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_9;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x4u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_10;
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x8u));
    const f32 ftmp_16 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_11));
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_12));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_13;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_16);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_20 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_7))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_7)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_7)));
    f32 fval_28 = ftmp_20;
    if (!(!(static_cast<f64>(ftmp_20) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_24 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))))) *
                        static_cast<f64>(ftmp_20)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_26 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))))) *
                        static_cast<f64>(ftmp_20)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))))) *
                        static_cast<f64>(ftmp_20)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_26);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_27);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
        fval_28 = static_cast<f32>(
            static_cast<f64>(ftmp_20) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))))) *
                        static_cast<f64>(ftmp_20)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                    static_cast<f64>(0.5f))))));
    }
    if (static_cast<f64>(fval_28) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))) {
        const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_30);
        const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
        const f32 ftmp_36 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_34);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
        u32 val_55 = 0u;
        if (static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_30) * static_cast<f64>(ftmp_30)) +
                                  static_cast<f64>(ftmp_36)))) > static_cast<f64>(0.0f)) {
            auto* tmp_38 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
            const f32 ftmp_41 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                (-((static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_30) *
                                                         static_cast<f64>(ftmp_30)) +
                                                        static_cast<f64>(ftmp_36))))))) *
                                        static_cast<f64>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_30) *
                                                         static_cast<f64>(ftmp_30)) +
                                                        static_cast<f64>(ftmp_36))))))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_30) * static_cast<f64>(ftmp_30)) +
                                         static_cast<f64>(ftmp_36))))) -
                                   static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            ((static_cast<f64>(ftmp_30) *
                                                              static_cast<f64>(ftmp_30)) +
                                                             static_cast<f64>(ftmp_36))))))) *
                                static_cast<f64>(0.5f))))))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                (-((static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_30) *
                                                         static_cast<f64>(ftmp_30)) +
                                                        static_cast<f64>(ftmp_36))))))) *
                                        static_cast<f64>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_30) *
                                                         static_cast<f64>(ftmp_30)) +
                                                        static_cast<f64>(ftmp_36))))))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_30) * static_cast<f64>(ftmp_30)) +
                                         static_cast<f64>(ftmp_36))))) -
                                   static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            ((static_cast<f64>(ftmp_30) *
                                                              static_cast<f64>(ftmp_30)) +
                                                             static_cast<f64>(ftmp_36))))))) *
                                static_cast<f64>(0.5f))))))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))));
            const f32 ftmp_43 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_30) * static_cast<f64>(ftmp_30)) +
                                           static_cast<f64>(ftmp_36))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_30) * static_cast<f64>(ftmp_30)) +
                                           static_cast<f64>(ftmp_36))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_30) * static_cast<f64>(ftmp_30)) +
                              static_cast<f64>(ftmp_36))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_30) * static_cast<f64>(ftmp_30)) +
                                        static_cast<f64>(ftmp_36))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_49 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_43);
            const f32 fres_51 = botw::abi::call<f32>(
                0x04210d48u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_38, 0x0u))));
            val_55 = ((static_cast<f64>(static_cast<f32>(
                           ((static_cast<f64>(ftmp_43) * static_cast<f64>(ftmp_49)) +
                            static_cast<f64>(ftmp_41)))) < static_cast<f64>(fres_51))
                          ? 1u
                          : 0u);
        } else {
            const f32 ftmp_52 = static_cast<f32>(
                ((static_cast<f64>(ftmp_34) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))))));
            const f32 fres_54 = botw::abi::call<f32>(
                0x04210d48u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
            val_55 = ((static_cast<f64>(ftmp_52) < static_cast<f64>(fres_54)) ? 1u : 0u);
        }
        return val_55;
    } else {
        return 1u;
    }
}

u32 helper_ai_026e0008(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294f588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 != 0u) {
        return 0u;
    } else {
        if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) !=
            nullptr) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            auto* tmp_3 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
            fieldAt<gptr<void>>(local_buf.ptr(), 0x14u) = tmp_2;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x101b1314u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            if (static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0x1c4u)) == 0u) {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                return 0u;
            } else {
                auto* ptr_res_5 =
                    botw::abi::call<void*>(0x03180344u,
                                           static_cast<u32>(fieldAt<be<u32>>(
                                               (reinterpret_cast<u8*>(tmp_3) + 0x1c4u), 0x0u)),
                                           local_buf.ptr());
                if (ptr_res_5 == nullptr) {
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                    return 0u;
                } else {
                    void* loop_ptr_7 = ptr_res_5;
                    u32 loop_exit_23 = 0u;
                    while (true) {
                        const u32 res_24 = botw::abi::call<u32>(
                            0x026dffdcu, self, (reinterpret_cast<u8*>(loop_ptr_7) + 0x7cu),
                            (reinterpret_cast<u8*>(loop_ptr_7) + 0x4u));
                        if (res_24 == 0u) {
                            if (static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>(tmp_3) + 0x1c4u), 0x0u)) == 0u) {
                                loop_exit_23 = 2u;
                                break;
                            } else {
                                auto* ptr_res_25 = botw::abi::call<void*>(
                                    0x03180344u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(tmp_3) + 0x1c4u), 0x0u)),
                                    local_buf.ptr());
                                if (ptr_res_25 != nullptr) {
                                    loop_ptr_7 = ptr_res_25;
                                    continue;
                                } else {
                                    loop_ptr_7 = ptr_res_25;
                                    loop_exit_23 = 2u;
                                    break;
                                }
                            }
                        } else {
                            loop_exit_23 = 1u;
                            break;
                        }
                    }
                    if (loop_exit_23 == 1u) {
                        virtualCall<void>(param_b, 0x0u, 13u, loop_ptr_7);
                        botw::abi::call<void>(0x03c6fe5cu,
                                              (reinterpret_cast<u8*>(loop_ptr_7) + 0x4cu),
                                              (reinterpret_cast<u8*>(param_b) + 0x4cu));
                        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_7, 0x7cu));
                        fieldAt<be<f32>>(param_b, 0x7cu) = static_cast<f32>(ftmp_28);
                        const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_7, 0x80u));
                        fieldAt<be<f32>>(param_b, 0x80u) = static_cast<f32>(ftmp_30);
                        const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_7, 0x84u));
                        fieldAt<be<f32>>(param_b, 0x84u) = static_cast<f32>(ftmp_32);
                        const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_7, 0x88u));
                        fieldAt<be<f32>>(param_b, 0x88u) = static_cast<f32>(ftmp_34);
                        const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_7, 0x8cu));
                        fieldAt<be<f32>>(param_b, 0x8cu) = static_cast<f32>(ftmp_36);
                        const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_7, 0x90u));
                        fieldAt<be<f32>>(param_b, 0x90u) = static_cast<f32>(ftmp_38);
                        const u32 tmp_40 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_7, 0x94u));
                        fieldAt<be<u32>>(param_b, 0x94u) = tmp_40;
                        const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_7, 0x98u));
                        fieldAt<be<f32>>(param_b, 0x98u) = static_cast<f32>(ftmp_41);
                        const f32 ftmp_43 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_7, 0x9cu));
                        fieldAt<be<f32>>(param_b, 0x9cu) = static_cast<f32>(ftmp_43);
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
}

// Whether the actor faces the target, seen from above.
bool helper_ai_02655350(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u);
    sead::Vector3f front = actorFront(actor);
    flatten(front);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    flatten(direction);
    return !isAngleAbove(front, direction, aiParam<f32>(self, 0x38u));
}

u32 helper_ai_0279b798(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    u32 loop_val_1 = 0u;
    u32 loop_val_2 = 0xau;
    u32 loop_val_3 = 0u;
    u32 loop_exit_19 = 0u;
    while (true) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        if (loop_val_1 >= 0xau) {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x9cu), 0x4u))) == -1) {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if ((loop_val_2 + 0xffffffffu) != 0u) {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0xcu);
                    continue;
                } else {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0xcu);
                    loop_exit_19 = 1u;
                    break;
                }
            } else {
                const u32 res_20 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(
                                     (reinterpret_cast<u8*>(self) + 0x9cu), 0x0u)));
                auto* ptr_res_21 = botw::abi::call<void*>(
                    0x0378d8dcu,
                    static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x9cu), 0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x9cu), 0x4u)),
                    static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x9cu), 0x8u)));
                u32 val_25 = 0u;
                if (!(ptr_res_21 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012e634u;
                    }
                    const u32 res_22 = virtualCall<u32>(ptr_res_21, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_23 = ptr_res_21;
                    if (!(res_22 != 0u)) {
                        ptr_val_23 = nullptr;
                    }
                    const u32 res_24 =
                        botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_23);
                    val_25 = res_24;
                }
                if (res_20 == 0u) {
                    if (val_25 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_19 = 3u;
                            break;
                        }
                    } else {
                        const u32 res_26 = botw::abi::call<u32>(
                            0x0378da88u, (reinterpret_cast<u8*>(self) + 0x90u));
                        if (res_26 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            if ((loop_val_2 + 0xffffffffu) != 0u) {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                continue;
                            } else {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                loop_exit_19 = 3u;
                                break;
                            }
                        } else {
                            const u32 res_27 =
                                botw::abi::call<u32>(0x02020e5cu, local_buf.ptr(),
                                                     (reinterpret_cast<u8*>(self) + 0x90u));
                            if (res_27 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    loop_exit_19 = 3u;
                                    break;
                                }
                            } else {
                                loop_exit_19 = 2u;
                                break;
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_20);
                    if (val_25 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_19 = 3u;
                            break;
                        }
                    } else {
                        const u32 res_28 = botw::abi::call<u32>(
                            0x0378da88u, (reinterpret_cast<u8*>(self) + 0x90u));
                        if (res_28 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            if ((loop_val_2 + 0xffffffffu) != 0u) {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                continue;
                            } else {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                loop_exit_19 = 3u;
                                break;
                            }
                        } else {
                            const u32 res_29 =
                                botw::abi::call<u32>(0x02020e5cu, local_buf.ptr(),
                                                     (reinterpret_cast<u8*>(self) + 0x90u));
                            if (res_29 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    loop_exit_19 = 3u;
                                    break;
                                }
                            } else {
                                loop_exit_19 = 2u;
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) + loop_val_3),
                    0x4u))) != -1) {
                const u32 res_30 = botw::abi::call<u32>(
                    0x0378d87cu,
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) + loop_val_3),
                        0x0u)));
                auto* ptr_res_31 = botw::abi::call<void*>(
                    0x0378d8dcu,
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) + loop_val_3),
                        0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) + loop_val_3),
                        0x4u)),
                    static_cast<u32>(fieldAt<u8>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) + loop_val_3),
                        0x8u)));
                u32 val_35 = 0u;
                if (!(ptr_res_31 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012e634u;
                    }
                    const u32 res_32 = virtualCall<u32>(ptr_res_31, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_33 = ptr_res_31;
                    if (!(res_32 != 0u)) {
                        ptr_val_33 = nullptr;
                    }
                    const u32 res_34 =
                        botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_33);
                    val_35 = res_34;
                }
                if (res_30 == 0u) {
                    if (val_35 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_19 = 3u;
                            break;
                        }
                    } else {
                        const u32 res_36 = botw::abi::call<u32>(
                            0x0378da88u, (reinterpret_cast<u8*>(self) + 0x90u));
                        if (res_36 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            if ((loop_val_2 + 0xffffffffu) != 0u) {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                continue;
                            } else {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                loop_exit_19 = 3u;
                                break;
                            }
                        } else {
                            const u32 res_37 =
                                botw::abi::call<u32>(0x02020e5cu, local_buf.ptr(),
                                                     (reinterpret_cast<u8*>(self) + 0x90u));
                            if (res_37 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    loop_exit_19 = 3u;
                                    break;
                                }
                            } else {
                                loop_exit_19 = 2u;
                                break;
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_30);
                    if (val_35 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_19 = 3u;
                            break;
                        }
                    } else {
                        const u32 res_38 = botw::abi::call<u32>(
                            0x0378da88u, (reinterpret_cast<u8*>(self) + 0x90u));
                        if (res_38 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            if ((loop_val_2 + 0xffffffffu) != 0u) {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                continue;
                            } else {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                loop_exit_19 = 3u;
                                break;
                            }
                        } else {
                            const u32 res_39 =
                                botw::abi::call<u32>(0x02020e5cu, local_buf.ptr(),
                                                     (reinterpret_cast<u8*>(self) + 0x90u));
                            if (res_39 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    loop_exit_19 = 3u;
                                    break;
                                }
                            } else {
                                loop_exit_19 = 2u;
                                break;
                            }
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if ((loop_val_2 + 0xffffffffu) != 0u) {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0xcu);
                    continue;
                } else {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0xcu);
                    loop_exit_19 = 1u;
                    break;
                }
            }
        }
    }
    if (loop_exit_19 == 1u) {
        return 0u;
    } else if (loop_exit_19 == 2u) {
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        return 1u;
    } else {
        return 0u;
    }
}

u32 helper_ai_027c1384(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    u32 loop_val_1 = 0u;
    u32 loop_val_2 = 0xau;
    u32 loop_val_3 = 0u;
    u32 loop_exit_19 = 0u;
    while (true) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        if (loop_val_1 >= 0xau) {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xa4u), 0x4u))) == -1) {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if ((loop_val_2 + 0xffffffffu) != 0u) {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0xcu);
                    continue;
                } else {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0xcu);
                    loop_exit_19 = 1u;
                    break;
                }
            } else {
                const u32 res_20 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(
                                     (reinterpret_cast<u8*>(self) + 0xa4u), 0x0u)));
                auto* ptr_res_21 = botw::abi::call<void*>(
                    0x0378d8dcu,
                    static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xa4u), 0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xa4u), 0x4u)),
                    static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(self) + 0xa4u), 0x8u)));
                u32 val_25 = 0u;
                if (!(ptr_res_21 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10131514u;
                    }
                    const u32 res_22 = virtualCall<u32>(ptr_res_21, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_23 = ptr_res_21;
                    if (!(res_22 != 0u)) {
                        ptr_val_23 = nullptr;
                    }
                    const u32 res_24 =
                        botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_23);
                    val_25 = res_24;
                }
                if (res_20 == 0u) {
                    if (val_25 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_19 = 3u;
                            break;
                        }
                    } else {
                        const u32 res_26 = botw::abi::call<u32>(
                            0x0378da88u, (reinterpret_cast<u8*>(self) + 0x98u));
                        if (res_26 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            if ((loop_val_2 + 0xffffffffu) != 0u) {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                continue;
                            } else {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                loop_exit_19 = 3u;
                                break;
                            }
                        } else {
                            const u32 res_27 =
                                botw::abi::call<u32>(0x02020e5cu, local_buf.ptr(),
                                                     (reinterpret_cast<u8*>(self) + 0x98u));
                            if (res_27 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    loop_exit_19 = 3u;
                                    break;
                                }
                            } else {
                                loop_exit_19 = 2u;
                                break;
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_20);
                    if (val_25 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_19 = 3u;
                            break;
                        }
                    } else {
                        const u32 res_28 = botw::abi::call<u32>(
                            0x0378da88u, (reinterpret_cast<u8*>(self) + 0x98u));
                        if (res_28 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            if ((loop_val_2 + 0xffffffffu) != 0u) {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                continue;
                            } else {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                loop_exit_19 = 3u;
                                break;
                            }
                        } else {
                            const u32 res_29 =
                                botw::abi::call<u32>(0x02020e5cu, local_buf.ptr(),
                                                     (reinterpret_cast<u8*>(self) + 0x98u));
                            if (res_29 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    loop_exit_19 = 3u;
                                    break;
                                }
                            } else {
                                loop_exit_19 = 2u;
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) + loop_val_3),
                    0x4u))) != -1) {
                const u32 res_30 = botw::abi::call<u32>(
                    0x0378d87cu,
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) + loop_val_3),
                        0x0u)));
                auto* ptr_res_31 = botw::abi::call<void*>(
                    0x0378d8dcu,
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) + loop_val_3),
                        0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) + loop_val_3),
                        0x4u)),
                    static_cast<u32>(fieldAt<u8>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) + loop_val_3),
                        0x8u)));
                u32 val_35 = 0u;
                if (!(ptr_res_31 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10131514u;
                    }
                    const u32 res_32 = virtualCall<u32>(ptr_res_31, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_33 = ptr_res_31;
                    if (!(res_32 != 0u)) {
                        ptr_val_33 = nullptr;
                    }
                    const u32 res_34 =
                        botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_33);
                    val_35 = res_34;
                }
                if (res_30 == 0u) {
                    if (val_35 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_19 = 3u;
                            break;
                        }
                    } else {
                        const u32 res_36 = botw::abi::call<u32>(
                            0x0378da88u, (reinterpret_cast<u8*>(self) + 0x98u));
                        if (res_36 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            if ((loop_val_2 + 0xffffffffu) != 0u) {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                continue;
                            } else {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                loop_exit_19 = 3u;
                                break;
                            }
                        } else {
                            const u32 res_37 =
                                botw::abi::call<u32>(0x02020e5cu, local_buf.ptr(),
                                                     (reinterpret_cast<u8*>(self) + 0x98u));
                            if (res_37 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    loop_exit_19 = 3u;
                                    break;
                                }
                            } else {
                                loop_exit_19 = 2u;
                                break;
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_30);
                    if (val_35 == 0u) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_19 = 3u;
                            break;
                        }
                    } else {
                        const u32 res_38 = botw::abi::call<u32>(
                            0x0378da88u, (reinterpret_cast<u8*>(self) + 0x98u));
                        if (res_38 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            if ((loop_val_2 + 0xffffffffu) != 0u) {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                continue;
                            } else {
                                loop_val_1 = (loop_val_1 + 0x1u);
                                loop_val_2 = (loop_val_2 + 0xffffffffu);
                                loop_val_3 = (loop_val_3 + 0xcu);
                                loop_exit_19 = 3u;
                                break;
                            }
                        } else {
                            const u32 res_39 =
                                botw::abi::call<u32>(0x02020e5cu, local_buf.ptr(),
                                                     (reinterpret_cast<u8*>(self) + 0x98u));
                            if (res_39 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_val_3 = (loop_val_3 + 0xcu);
                                    loop_exit_19 = 3u;
                                    break;
                                }
                            } else {
                                loop_exit_19 = 2u;
                                break;
                            }
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if ((loop_val_2 + 0xffffffffu) != 0u) {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0xcu);
                    continue;
                } else {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0xcu);
                    loop_exit_19 = 1u;
                    break;
                }
            }
        }
    }
    if (loop_exit_19 == 1u) {
        return 0u;
    } else if (loop_exit_19 == 2u) {
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        return 1u;
    } else {
        return 0u;
    }
}

// Whether the actor faces its target, seen from above.
bool helper_ai_0273d394(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const sead::Vector3f position = actorPosition(actor);
    const auto* target = botw::abi::call<const sead::Vector3f*>(0x0294e940u, actor);
    sead::Vector3f direction = offsetBetween(position, *target);
    flatten(direction);
    sead::Vector3f front = actorFront(rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    flatten(front);
    return !isAngleAbove(direction, front, aiParam<f32>(self, 0x30u));
}

// Whether the actor faces away from the target.
bool helper_ai_0255c060(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    normalize(direction);
    return isAngleAbove(actorFront(actor), direction, aiParam<f32>(self, 0x30u));
}

// Whether the actor faces away from the target.
bool helper_ai_026ca800(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    normalize(direction);
    return isAngleAbove(actorFront(actor), direction, aiParam<f32>(self, 0x30u));
}

u32 helper_ai_0274b998(void* self) {
    botw::GuestLocal<LocalStorage<0x58u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* ptr_res_2 = botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    botw::abi::call<void>(0x0379864cu, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
    f32 fval_7 = 0.0f;
    f32 fval_8 = 0.0f;
    if (rawPtr(fieldAt<gptr<void>>(tmp_1, 0x38cu)) == nullptr) {
        f32 fval_3 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 ptr_res_2, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_3 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_2, 0x8u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        fval_7 = 5.0f;
        fval_8 = fval_3;
    } else {
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(tmp_1, 0x38cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(-1.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
        fieldAt<u8>(local_buf.ptr(), 0x3cu) = static_cast<u8>(0u);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101235b0u;
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(0.0f);
        f32 fval_5 = 0.0f;
        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x1c4u)) == 0u)) {
            virtualCall<void>(
                rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(tmp_4) + 0x1c4u), 0x0u)), 0x38u,
                3u, local_buf.ptr());
            fval_5 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        }
        f32 fval_6 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 ptr_res_2, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_6 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_2, 0x8u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        fval_7 = fval_5;
        fval_8 = fval_6;
    }
    return (
        (static_cast<f64>(static_cast<f32>(
             static_cast<f64>(fval_8) *
             static_cast<f64>(static_cast<f32>((
                 (static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             ptr_res_2, 0x8u)))))))))))) > static_cast<f64>(fval_7))
            ? 1u
            : 0u);
}

void helper_ai_0263a314(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x02b29ba0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 < 1u) {
        const u32 tmp_3 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_3 ^ 0x80000000u);
        const f32 ftmp_4 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_4);
        fieldAt<u8>(self, 0x71u) = static_cast<u8>(
            (((static_cast<f64>(static_cast<f32>(
                   (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                    static_cast<f64>(4503601774854144.0)))) < static_cast<f64>(0.0f))
                  ? 1u
                  : 0u) ^
             0x1u));
    } else {
        if (res_1 == 1u) {
            const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) ^
                               0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_6;
            const f32 ftmp_7 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_7);
            fieldAt<u8>(self, 0x71u) = static_cast<u8>(
                (((static_cast<f64>(static_cast<f32>((
                       static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                       static_cast<f64>(4503601774854144.0)))) < static_cast<f64>(0.0f))
                      ? 1u
                      : 0u) ^
                 0x1u));
        } else {
            if (res_1 == 2u) {
                const u32 tmp_10 = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_10 ^ 0x80000000u);
            } else {
                const u32 tmp_11 = (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)) ^
                                    0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_11;
            }
            const f32 ftmp_12 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_12);
            fieldAt<u8>(self, 0x71u) = static_cast<u8>(
                (((static_cast<f64>(static_cast<f32>((
                       static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                       static_cast<f64>(4503601774854144.0)))) < static_cast<f64>(0.0f))
                      ? 1u
                      : 0u) ^
                 0x1u));
        }
    }
    const char* child_name_14 =
        rodataStr<0x100fd0f8u>("\347\204\241\346\225\265\343\203\242\343\203\274\343\203\211");
    if (!((((static_cast<f64>(static_cast<f32>(
                 (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                  static_cast<f64>(4503601774854144.0)))) < static_cast<f64>(0.0f))
                ? 1u
                : 0u) ^
           0x1u) == 0u)) {
        child_name_14 = rodataStr<0x100fd0f0u>("\351\200\232\345\270\270");
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_14, nullptr);
    auto* tmp_15 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<u8>(tmp_15, 0x0u) = static_cast<u8>(0u);
    return;
}

u32 helper_ai_027f6b70(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x70u)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x70u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10139268u;
        u32 val_58 = 0u;
        if (param_b >= 4u) {
            u32 val_29 = 0u;
            if (static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_1) + 0x1c4u), 0x0u)) !=
                0u) {
                void* ptr_val_2 = (reinterpret_cast<u8*>(tmp_1) + 0x1c4u);
                if (!(param_b >= 4u)) {
                    ptr_val_2 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(tmp_1) + 0x1c4u)) +
                                 (((param_b << 2u) | (param_b >> 30u)) & 0xfffffffcu));
                }
                const u32 res_3 = botw::abi::call<u32>(
                    0x03180344u, static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x0u)),
                    local_buf.ptr());
                u32 val_28 = 0u;
                if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u)) ==
                    0u) {
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                    val_28 = res_3;
                } else {
                    u32 val_27 = 0u;
                    if (res_3 == 0u) {
                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                        val_27 = res_3;
                    } else {
                        u32 loop_val_4 = res_3;
                        u32 loop_exit_20 = 0u;
                        while (true) {
                            const u32 res_21 =
                                botw::abi::call<u32>(0x027f6480u, self, (loop_val_4 + 0x4u));
                            if (res_21 != 0u) {
                                loop_exit_20 = 2u;
                                break;
                            } else {
                                if (param_b >= 4u) {
                                    if (static_cast<u32>(fieldAt<be<u32>>(
                                            (reinterpret_cast<u8*>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x70u))) +
                                             0x1c4u),
                                            0x0u)) == 0u) {
                                        loop_exit_20 = 1u;
                                        break;
                                    } else {
                                        void* ptr_val_22 = (reinterpret_cast<u8*>(rawPtr(
                                                                fieldAt<gptr<void>>(self, 0x70u))) +
                                                            0x1c4u);
                                        if (!(param_b >= 4u)) {
                                            ptr_val_22 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(rawPtr(
                                                          fieldAt<gptr<void>>(self, 0x70u))) +
                                                      0x1c4u)) +
                                                 (((param_b << 2u) | (param_b >> 30u)) &
                                                  0xfffffffcu));
                                        }
                                        const u32 res_23 = botw::abi::call<u32>(
                                            0x03180344u,
                                            static_cast<u32>(fieldAt<be<u32>>(ptr_val_22, 0x0u)),
                                            local_buf.ptr());
                                        if (res_23 != 0u) {
                                            loop_val_4 = res_23;
                                            continue;
                                        } else {
                                            loop_val_4 = res_23;
                                            loop_exit_20 = 2u;
                                            break;
                                        }
                                    }
                                } else {
                                    if (static_cast<u32>(fieldAt<be<u32>>(
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(
                                                      rawPtr(fieldAt<gptr<void>>(self, 0x70u))) +
                                                  0x1c4u)) +
                                             (((param_b << 2u) | (param_b >> 30u)) & 0xfffffffcu)),
                                            0x0u)) == 0u) {
                                        loop_exit_20 = 1u;
                                        break;
                                    } else {
                                        void* ptr_val_24 = (reinterpret_cast<u8*>(rawPtr(
                                                                fieldAt<gptr<void>>(self, 0x70u))) +
                                                            0x1c4u);
                                        if (!(param_b >= 4u)) {
                                            ptr_val_24 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(rawPtr(
                                                          fieldAt<gptr<void>>(self, 0x70u))) +
                                                      0x1c4u)) +
                                                 (((param_b << 2u) | (param_b >> 30u)) &
                                                  0xfffffffcu));
                                        }
                                        const u32 res_25 = botw::abi::call<u32>(
                                            0x03180344u,
                                            static_cast<u32>(fieldAt<be<u32>>(ptr_val_24, 0x0u)),
                                            local_buf.ptr());
                                        if (res_25 != 0u) {
                                            loop_val_4 = res_25;
                                            continue;
                                        } else {
                                            loop_val_4 = res_25;
                                            loop_exit_20 = 2u;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        u32 val_26 = 0u;
                        if (loop_exit_20 == 1u) {
                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                            val_26 = 0u;
                        } else {
                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                            val_26 = loop_val_4;
                        }
                        val_27 = val_26;
                    }
                    val_28 = val_27;
                }
                val_29 = val_28;
            } else {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                val_29 = 0u;
            }
            val_58 = val_29;
        } else {
            u32 val_57 = 0u;
            if (static_cast<u32>(fieldAt<be<u32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(tmp_1) + 0x1c4u)) +
                     (((param_b << 2u) | (param_b >> 30u)) & 0xfffffffcu)),
                    0x0u)) == 0u) {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                val_57 = 0u;
            } else {
                void* ptr_val_30 = (reinterpret_cast<u8*>(tmp_1) + 0x1c4u);
                if (!(param_b >= 4u)) {
                    ptr_val_30 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(tmp_1) + 0x1c4u)) +
                                  (((param_b << 2u) | (param_b >> 30u)) & 0xfffffffcu));
                }
                const u32 res_31 = botw::abi::call<u32>(
                    0x03180344u, static_cast<u32>(fieldAt<be<u32>>(ptr_val_30, 0x0u)),
                    local_buf.ptr());
                u32 val_56 = 0u;
                if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u)) ==
                    0u) {
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                    val_56 = res_31;
                } else {
                    u32 val_55 = 0u;
                    if (res_31 == 0u) {
                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                        val_55 = res_31;
                    } else {
                        u32 loop_val_32 = res_31;
                        u32 loop_exit_48 = 0u;
                        while (true) {
                            const u32 res_49 =
                                botw::abi::call<u32>(0x027f6480u, self, (loop_val_32 + 0x4u));
                            if (res_49 != 0u) {
                                loop_exit_48 = 2u;
                                break;
                            } else {
                                if (param_b >= 4u) {
                                    if (static_cast<u32>(fieldAt<be<u32>>(
                                            (reinterpret_cast<u8*>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x70u))) +
                                             0x1c4u),
                                            0x0u)) == 0u) {
                                        loop_exit_48 = 1u;
                                        break;
                                    } else {
                                        void* ptr_val_50 = (reinterpret_cast<u8*>(rawPtr(
                                                                fieldAt<gptr<void>>(self, 0x70u))) +
                                                            0x1c4u);
                                        if (!(param_b >= 4u)) {
                                            ptr_val_50 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(rawPtr(
                                                          fieldAt<gptr<void>>(self, 0x70u))) +
                                                      0x1c4u)) +
                                                 (((param_b << 2u) | (param_b >> 30u)) &
                                                  0xfffffffcu));
                                        }
                                        const u32 res_51 = botw::abi::call<u32>(
                                            0x03180344u,
                                            static_cast<u32>(fieldAt<be<u32>>(ptr_val_50, 0x0u)),
                                            local_buf.ptr());
                                        if (res_51 != 0u) {
                                            loop_val_32 = res_51;
                                            continue;
                                        } else {
                                            loop_val_32 = res_51;
                                            loop_exit_48 = 2u;
                                            break;
                                        }
                                    }
                                } else {
                                    if (static_cast<u32>(fieldAt<be<u32>>(
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(
                                                      rawPtr(fieldAt<gptr<void>>(self, 0x70u))) +
                                                  0x1c4u)) +
                                             (((param_b << 2u) | (param_b >> 30u)) & 0xfffffffcu)),
                                            0x0u)) == 0u) {
                                        loop_exit_48 = 1u;
                                        break;
                                    } else {
                                        void* ptr_val_52 = (reinterpret_cast<u8*>(rawPtr(
                                                                fieldAt<gptr<void>>(self, 0x70u))) +
                                                            0x1c4u);
                                        if (!(param_b >= 4u)) {
                                            ptr_val_52 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(rawPtr(
                                                          fieldAt<gptr<void>>(self, 0x70u))) +
                                                      0x1c4u)) +
                                                 (((param_b << 2u) | (param_b >> 30u)) &
                                                  0xfffffffcu));
                                        }
                                        const u32 res_53 = botw::abi::call<u32>(
                                            0x03180344u,
                                            static_cast<u32>(fieldAt<be<u32>>(ptr_val_52, 0x0u)),
                                            local_buf.ptr());
                                        if (res_53 != 0u) {
                                            loop_val_32 = res_53;
                                            continue;
                                        } else {
                                            loop_val_32 = res_53;
                                            loop_exit_48 = 2u;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        u32 val_54 = 0u;
                        if (loop_exit_48 == 1u) {
                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                            val_54 = 0u;
                        } else {
                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                            val_54 = loop_val_32;
                        }
                        val_55 = val_54;
                    }
                    val_56 = val_55;
                }
                val_57 = val_56;
            }
            val_58 = val_57;
        }
        return val_58;
    } else {
        return 0u;
    }
}

u32 helper_ai_025ee570(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == nullptr) {
        return 0u;
    } else {
        void* ptr_val_5 =
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            auto* tmp_2 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100f1be8u;
            ptr_val_5 = tmp_2;
            ptr_val_6 = tmp_1;
        }
        if (ptr_val_6 == nullptr) {
            return 0u;
        } else {
            const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u, 0x104867b8u);
            if (res_7 == 0u) {
                return 0u;
            } else {
                if (ptr_val_6 != nullptr) {
                    botw::abi::call<void>(0x02b8a280u, local_buf.ptr());
                    if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0x1c4u)) == 0u) {
                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                        return 0u;
                    } else {
                        const u32 res_9 = botw::abi::call<u32>(
                            0x03180344u,
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>(ptr_val_5) + 0x1c4u), 0x0u)),
                            local_buf.ptr());
                        if (res_9 == 0u) {
                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                            return 0u;
                        } else {
                            u32 loop_val_11 = res_9;
                            u32 out_val_17 = 0u;
                            u32 loop_exit_27 = 0u;
                            while (true) {
                                const u32 res_28 =
                                    botw::abi::call<u32>(0x025ee314u, self, (loop_val_11 + 0x4u));
                                if (res_28 == 0u) {
                                    if (static_cast<u32>(fieldAt<be<u32>>(
                                            (reinterpret_cast<u8*>(ptr_val_5) + 0x1c4u), 0x0u)) ==
                                        0u) {
                                        out_val_17 = (loop_val_11 + 0x4u);
                                        loop_exit_27 = 2u;
                                        break;
                                    } else {
                                        const u32 res_29 = botw::abi::call<u32>(
                                            0x03180344u,
                                            static_cast<u32>(fieldAt<be<u32>>(
                                                (reinterpret_cast<u8*>(ptr_val_5) + 0x1c4u), 0x0u)),
                                            local_buf.ptr());
                                        if (res_29 != 0u) {
                                            loop_val_11 = res_29;
                                            continue;
                                        } else {
                                            loop_val_11 = res_29;
                                            out_val_17 = (loop_val_11 + 0x4u);
                                            loop_exit_27 = 2u;
                                            break;
                                        }
                                    }
                                } else {
                                    out_val_17 = (loop_val_11 + 0x4u);
                                    loop_exit_27 = 1u;
                                    break;
                                }
                            }
                            if (loop_exit_27 == 1u) {
                                botw::abi::call<void>(0x0378dc60u, param_b, out_val_17);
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
        }
    }
}

u32 helper_ai_0291ed24(void* self) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 != 0u) {
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
        auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_6;
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_7);
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_10);
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
        const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_15;
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_12;
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_9;
        const f32 ftmp_24 = static_cast<f32>(
            static_cast<f64>(ftmp_16) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))));
        const f32 ftmp_25 = static_cast<f32>(
            static_cast<f64>(ftmp_17) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_24);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_25);
        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_18)));
        void* ptr_val_35 = tmp_5;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_18))) *
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_18)))))))) >
                static_cast<f64>(0.0f)))) {
            auto* tmp_28 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_29 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))))))))))))) *
                         static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                                   static_cast<f64>(ftmp_18))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_18))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_18))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_18))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_30 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))))))))))))) *
                         static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                                   static_cast<f64>(ftmp_18))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_18))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_18))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_18))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_31 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_18))))))))))))) *
                         static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                                   static_cast<f64>(ftmp_18))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_18))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_18))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_18))))))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_31);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_29);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_30);
            ptr_val_35 = tmp_28;
        }
        const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_35, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_36);
        const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_35, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_38);
        const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_35, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_40);
        botw::abi::call<void>(0x03c6fc8cu, local_buf.ptr(),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
        return ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) >
                 static_cast<f64>(0.0f))
                    ? 1u
                    : 0u);
    } else {
        return 0xffffffffu;
    }
}

u32 helper_ai_024ef114(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_10));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_11));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
    const f32 ftmp_22 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_14))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_14)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    f32 fval_42 = 0.0f;
    f32 fval_43 = 0.0f;
    f32 fval_44 = 0.0f;
    if (static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_14))) *
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_14)))))))) >
        static_cast<f64>(0.0f)) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_14)));
        const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_29 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))))) *
                            static_cast<f64>(ftmp_22)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                        static_cast<f64>(0.5f))))))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        const f32 ftmp_33 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))))) *
                            static_cast<f64>(ftmp_22)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                        static_cast<f64>(0.5f))))))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        const f32 ftmp_34 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))))) *
                            static_cast<f64>(ftmp_22)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                        static_cast<f64>(0.5f))))))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_33);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_34);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_29);
        fval_42 = ftmp_29;
        fval_43 = ftmp_27;
        fval_44 = ftmp_33;
    } else {
        const f32 ftmp_38 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_16) -
                                                               static_cast<f64>(ftmp_14))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        const f32 ftmp_40 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        const f32 ftmp_41 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_38);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_40);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_41);
        fval_42 = ftmp_38;
        fval_43 = ftmp_10;
        fval_44 = ftmp_40;
    }
    const f32 ftmp_45 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_43) + static_cast<f64>(fval_44)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(1.0f) + static_cast<f64>(1.0f)));
    const f32 ftmp_51 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u))) -
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_45) + static_cast<f64>(fval_42))))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u))) -
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_45) + static_cast<f64>(fval_42)))))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_45) + static_cast<f64>(fval_42)));
    f32 fval_55 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) -
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u))) -
                        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_45) +
                                                          static_cast<f64>(fval_42))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u))) -
                        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_45) +
                                                          static_cast<f64>(fval_42)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_55 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_51)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_51)))))) *
                    static_cast<f64>(ftmp_51)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_51)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_55) * static_cast<f64>(ftmp_51))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

// Whether the actor faces the target, seen from above.
bool helper_ai_0276ad94(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    flatten(direction);
    return !isAngleAbove(actorFront(actor), direction, aiParam<f32>(self, 0x38u));
}

// Whether the actor faces the target, seen from above.
bool helper_ai_0276e530(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    flatten(direction);
    return !isAngleAbove(actorFront(actor), direction, aiParam<f32>(self, 0x34u));
}

// Whether the actor faces the target, seen from above.
bool helper_ai_025f0560(void* self, void* param_b) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(param_b, 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    flatten(direction);
    return !isAngleAbove(actorFront(actor), direction, aiParam<f32>(self, 0x130u));
}

u32 helper_ai_028060cc(void* self) {
    const auto* target = botw::abi::call<const sead::Vector3f*>(
        0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const void* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    sead::Vector3f direction;
    direction.x = target->x - fieldAt<be<f32>>(actor, 0x204u);
    direction.y = target->y - fieldAt<be<f32>>(actor, 0x214u);
    direction.z = target->z - fieldAt<be<f32>>(actor, 0x224u);
    normalize(direction);
    sead::Vector3f front;
    front.x = fieldAt<be<f32>>(actor, 0x200u);
    front.y = fieldAt<be<f32>>(actor, 0x210u);
    front.z = fieldAt<be<f32>>(actor, 0x220u);
    const f32 cosine = clampAbs(dotProduct(&direction, &front), 0.99999f);
    const f32 angle = botw::abi::call<f32>(0x04211114u, cosine);
    return angle > 0.261799395f ? 0u : 1u;
}

u32 helper_ai_025f3d90(void* self) {
    botw::GuestLocal<LocalStorage<0x30u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_8;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_11;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_5;
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_12;
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x4u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_13;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x8u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_16;
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(ftmp_14));
    const f32 ftmp_23 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_17));
    const f32 ftmp_24 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_18));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_23);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_24);
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
    f32 fval_46 = 0.0f;
    f32 fval_48 = 0.0f;
    if (static_cast<f64>(
            static_cast<f32>(((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                                static_cast<f64>(ftmp_21)))))) >
        static_cast<f64>(0.0f)) {
        auto* tmp_27 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                              static_cast<f64>(ftmp_21))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                            static_cast<f64>(ftmp_21))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                                static_cast<f64>(ftmp_21))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_30);
        const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(tmp_27, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_32);
        const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(tmp_27, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_34);
        const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(tmp_27, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_36);
        fval_46 = static_cast<f32>(
            static_cast<f64>(ftmp_28) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                              static_cast<f64>(ftmp_21))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                            static_cast<f64>(ftmp_21))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                                static_cast<f64>(ftmp_21))))))))) *
                    static_cast<f64>(0.5f))))));
        fval_48 = ftmp_36;
    } else {
        const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_38);
        const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_40);
        const f32 ftmp_42 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
        const f32 ftmp_44 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_42);
        fval_46 = ftmp_44;
        fval_48 = ftmp_42;
    }
    const f32 ftmp_49 = static_cast<f32>(
        ((static_cast<f64>(fval_48) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                 static_cast<f64>(fval_46))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                 static_cast<f64>(1.0f)))))));
    const f32 fres_51 =
        botw::abi::call<f32>(0x04210d48u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))));
    return (((static_cast<f64>(ftmp_49) > static_cast<f64>(fres_51)) ? 1u : 0u) ^ 0x1u);
}

u32 helper_ai_025f839c(void* self) {
    botw::GuestLocal<LocalStorage<0x40u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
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
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_12;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_13;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(ftmp_10) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(ftmp_11) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_14);
    const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_21);
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_22;
    const f32 ftmp_27 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(ftmp_18) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))))) *
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(ftmp_18) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
              static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(ftmp_23) * static_cast<f64>(ftmp_23))))))));
    const f32 ftmp_29 = static_cast<f32>(
        static_cast<f64>(ftmp_18) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_29);
    void* ptr_val_38 = tmp_4;
    f32 fval_39 = ftmp_20;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_18) - static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_18) - static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))))) +
                static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_23) *
                                                       static_cast<f64>(ftmp_23))))))))) >
            static_cast<f64>(0.0f)))) {
        auto* tmp_31 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_32 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))))) *
                        static_cast<f64>(ftmp_27)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_36 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))))) *
                        static_cast<f64>(ftmp_27)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_32);
        ptr_val_38 = tmp_31;
        fval_39 = ftmp_36;
    }
    const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_42 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_38, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_42);
    const u32 tmp_44 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_45 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_38, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_45);
    const u32 tmp_47 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_48 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_38, 0x220u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_44;
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_47;
    const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_51 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_48);
    const u32 tmp_52 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    auto* tmp_53 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_52;
    const f32 ftmp_54 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
          static_cast<f64>(ftmp_40)) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_50) * static_cast<f64>(fval_39))) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_51) * static_cast<f64>(1.0f)))))));
    const f32 fres_56 = botw::abi::call<f32>(
        0x04210d48u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_53, 0x0u))));
    return (((static_cast<f64>(ftmp_54) < static_cast<f64>(fres_56)) ? 1u : 0u) ^ 0x1u);
}

u32 helper_ai_025b4234(void* self) {
    botw::GuestLocal<LocalStorage<0x30u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x16cu));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x164u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_2;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_10;
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_5;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_13;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(self, 0x168u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_17;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_16;
    const f32 ftmp_22 = static_cast<f32>(
        static_cast<f64>(ftmp_18) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))));
    const f32 ftmp_23 = static_cast<f32>(
        static_cast<f64>(ftmp_19) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_22);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_23);
    const f32 ftmp_24 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_14))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_14)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_14)));
    f32 fval_49 = 0.0f;
    f32 fval_50 = 0.0f;
    if (static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_14))) *
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_14)))))))) >
        static_cast<f64>(0.0f)) {
        auto* tmp_28 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_29 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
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
        const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_29);
        const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(tmp_28, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_33);
        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(tmp_28, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_35);
        const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(tmp_28, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_37);
        fval_49 = ftmp_37;
        fval_50 = static_cast<f32>(
            static_cast<f64>(ftmp_31) *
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
    } else {
        const f32 ftmp_39 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_39);
        const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_41);
        const f32 ftmp_43 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
        const f32 ftmp_45 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_43);
        fval_49 = ftmp_43;
        fval_50 = ftmp_45;
    }
    const f32 ftmp_51 = static_cast<f32>(
        ((static_cast<f64>(fval_49) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                 static_cast<f64>(fval_50))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                 static_cast<f64>(1.0f)))))));
    const f32 fres_53 =
        botw::abi::call<f32>(0x04210d48u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x180u)), 0x0u))));
    return (((static_cast<f64>(ftmp_51) > static_cast<f64>(fres_53)) ? 1u : 0u) ^ 0x1u);
}

u32 helper_ai_0286d0c8(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    u32 loop_val_1 = 5u;
    u32 loop_val_2 = 0u;
    u32 loop_val_3 = 0u;
    u32 loop_exit_4 = 0u;
    while (true) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        if (loop_val_3 >= 5u) {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x20u), 0x4u))) == -1) {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                const u32 res_5 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if (res_5 != 0u) {
                    loop_exit_4 = 2u;
                    break;
                } else {
                    if ((loop_val_1 + 0xffffffffu) != 0u) {
                        loop_val_1 = (loop_val_1 + 0xffffffffu);
                        loop_val_2 = (loop_val_2 + 0xcu);
                        loop_val_3 = (loop_val_3 + 0x1u);
                        continue;
                    } else {
                        loop_val_1 = (loop_val_1 + 0xffffffffu);
                        loop_val_2 = (loop_val_2 + 0xcu);
                        loop_val_3 = (loop_val_3 + 0x1u);
                        loop_exit_4 = 1u;
                        break;
                    }
                }
            } else {
                const u32 res_6 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(
                                     (reinterpret_cast<u8*>(self) + 0x20u), 0x0u)));
                auto* ptr_res_7 = botw::abi::call<void*>(
                    0x0378d8dcu,
                    static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x20u), 0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x20u), 0x4u)),
                    static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x20u), 0x8u)));
                if (!(ptr_res_7 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10149f14u;
                    }
                    const u32 res_8 = virtualCall<u32>(ptr_res_7, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_9 = ptr_res_7;
                    if (!(res_8 != 0u)) {
                        ptr_val_9 = nullptr;
                    }
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_9);
                }
                if (res_6 == 0u) {
                    const u32 res_10 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    if (res_10 != 0u) {
                        loop_exit_4 = 2u;
                        break;
                    } else {
                        if ((loop_val_1 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                            loop_val_2 = (loop_val_2 + 0xcu);
                            loop_val_3 = (loop_val_3 + 0x1u);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                            loop_val_2 = (loop_val_2 + 0xcu);
                            loop_val_3 = (loop_val_3 + 0x1u);
                            loop_exit_4 = 1u;
                            break;
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_6);
                    const u32 res_11 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    if (res_11 != 0u) {
                        loop_exit_4 = 2u;
                        break;
                    } else {
                        if ((loop_val_1 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                            loop_val_2 = (loop_val_2 + 0xcu);
                            loop_val_3 = (loop_val_3 + 0x1u);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                            loop_val_2 = (loop_val_2 + 0xcu);
                            loop_val_3 = (loop_val_3 + 0x1u);
                            loop_exit_4 = 1u;
                            break;
                        }
                    }
                }
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) + loop_val_2),
                    0x4u))) != -1) {
                const u32 res_12 = botw::abi::call<u32>(
                    0x0378d87cu,
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) + loop_val_2),
                        0x0u)));
                auto* ptr_res_13 = botw::abi::call<void*>(
                    0x0378d8dcu,
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) + loop_val_2),
                        0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) + loop_val_2),
                        0x4u)),
                    static_cast<u32>(fieldAt<u8>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) + loop_val_2),
                        0x8u)));
                if (!(ptr_res_13 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10149f14u;
                    }
                    const u32 res_14 = virtualCall<u32>(ptr_res_13, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_15 = ptr_res_13;
                    if (!(res_14 != 0u)) {
                        ptr_val_15 = nullptr;
                    }
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_15);
                }
                if (res_12 == 0u) {
                    const u32 res_16 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    if (res_16 != 0u) {
                        loop_exit_4 = 2u;
                        break;
                    } else {
                        if ((loop_val_1 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                            loop_val_2 = (loop_val_2 + 0xcu);
                            loop_val_3 = (loop_val_3 + 0x1u);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                            loop_val_2 = (loop_val_2 + 0xcu);
                            loop_val_3 = (loop_val_3 + 0x1u);
                            loop_exit_4 = 1u;
                            break;
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_12);
                    const u32 res_17 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    if (res_17 != 0u) {
                        loop_exit_4 = 2u;
                        break;
                    } else {
                        if ((loop_val_1 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                            loop_val_2 = (loop_val_2 + 0xcu);
                            loop_val_3 = (loop_val_3 + 0x1u);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                            loop_val_2 = (loop_val_2 + 0xcu);
                            loop_val_3 = (loop_val_3 + 0x1u);
                            loop_exit_4 = 1u;
                            break;
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                const u32 res_18 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if (res_18 != 0u) {
                    loop_exit_4 = 2u;
                    break;
                } else {
                    if ((loop_val_1 + 0xffffffffu) != 0u) {
                        loop_val_1 = (loop_val_1 + 0xffffffffu);
                        loop_val_2 = (loop_val_2 + 0xcu);
                        loop_val_3 = (loop_val_3 + 0x1u);
                        continue;
                    } else {
                        loop_val_1 = (loop_val_1 + 0xffffffffu);
                        loop_val_2 = (loop_val_2 + 0xcu);
                        loop_val_3 = (loop_val_3 + 0x1u);
                        loop_exit_4 = 1u;
                        break;
                    }
                }
            }
        }
    }
    if (loop_exit_4 == 1u) {
        return 0xffffffffu;
    } else {
        return loop_val_3;
    }
}

u32 helper_ai_0288f1b4(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
        const u32 tmp_3 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_8;
        const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_14;
        const f32 ftmp_21 = static_cast<f32>(
            static_cast<f64>(ftmp_19) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_15) - static_cast<f64>(ftmp_17)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_18)));
        const f32 ftmp_25 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
        f32 fval_29 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                       static_cast<f64>(ftmp_21)))))) >
                static_cast<f64>(0.0f)))) {
            fval_29 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))))) *
                        static_cast<f64>(ftmp_25)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                    static_cast<f64>(0.5f))));
        }
        const f32 ftmp_32 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
        const f32 fres_34 = botw::abi::call<f32>(
            0x02b6bce4u, tmp_1,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
        return (((static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(fval_29) * static_cast<f64>(ftmp_25))) >
                  static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(ftmp_32) + static_cast<f64>(fres_34))))
                     ? 1u
                     : 0u) ^
                0x1u);
    } else {
        return 0u;
    }
}

u32 helper_ai_027f3f30(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x44u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x70u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x1a0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x1b0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x1c0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10138cd8u>("");
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x1c8u)) == 0u)) {
        virtualCall<void>(
            rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(tmp_1) + 0x1c8u), 0x0u)), 0x38u, 3u,
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    }
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
    const f32 ftmp_15 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_15);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_16;
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_17;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_6)));
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_20;
    f32 fval_23 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu)))) +
         static_cast<f64>(
             static_cast<f32>(((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                               static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) *
                                                                 static_cast<f64>(ftmp_18))))))));
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu)))) +
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                      static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) *
                                                        static_cast<f64>(ftmp_18))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_23 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu)))) +
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                      static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) *
                                                        static_cast<f64>(ftmp_18))))))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x3cu)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_18) *
                                               static_cast<f64>(ftmp_18)))))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x3cu)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_18) *
                                               static_cast<f64>(ftmp_18)))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x3cu)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_18) *
                                                              static_cast<f64>(ftmp_18)))))))))))) *
                    static_cast<f64>(0.5f))))));
    }
    return (((static_cast<f64>(fval_23) >
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_025f6dfc(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr) {
        return 0u;
    } else {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_8;
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
        const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_16;
        const f32 ftmp_21 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_17) - static_cast<f64>(ftmp_14)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_15)));
        const f32 ftmp_23 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
        f32 fval_25 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) *
                                                       static_cast<f64>(ftmp_21)))))) >
                static_cast<f64>(0.0f)))) {
            fval_25 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))))) *
                        static_cast<f64>(ftmp_23)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))) *
                    static_cast<f64>(0.5f))));
        }
        if (static_cast<f64>(
                static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(ftmp_23))) <
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u)))) {
            return 0u;
        } else {
            if (!(static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(ftmp_23))) >
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x0u))))) {
                return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x6cu))) >
                          static_cast<f64>(1.1920929e-07f))
                             ? 1u
                             : 0u) ^
                        0x1u);
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_027d3db8(void* self) {
    auto* chemical = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (chemical != nullptr) {
        auto* lock = reinterpret_cast<u8*>(chemical) + 0x198u;
        botw::abi::call<void>(0x030bb668u, lock);
        const u8 state = fieldAt<u8>(chemical, 0x248u);
        botw::abi::call<void>(0x030bb69cu, lock);
        if (state == 2u) {
            return 1u;
        }
    }

    auto* target = botw::abi::call<void*>(0x033a6198u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x84u)) + 0x20u);
    auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 diff_x = fieldAt<be<f32>>(target, 0x0u) - fieldAt<be<f32>>(actor, 0x204u);
    const f32 diff_z = fieldAt<be<f32>>(target, 0x8u) - fieldAt<be<f32>>(actor, 0x224u);
    const f32 distance_squared = std::fma(diff_x, diff_x, diff_z * diff_z);
    const f32 inv_distance = distance_squared > 0.0f ? invSqrt(distance_squared) : 0.0f;
    const f32 radius = fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u);
    return inv_distance * distance_squared < radius ? 1u : 0u;
}

u32 helper_ai_025d8d40(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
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
    const f32 ftmp_22 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    f32 fval_24 = ftmp_22;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)))))) >
            static_cast<f64>(0.0f)))) {
        fval_24 = static_cast<f32>(
            static_cast<f64>(ftmp_22) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))))) *
                        static_cast<f64>(ftmp_22)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                    static_cast<f64>(0.5f))))));
    }
    const f32 ftmp_25 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))) +
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u))));
    const u32 res_27 = virtualCall<u32>(self, 0xcu, 34u);
    const f32 fres_28 = botw::abi::call<f32>(0x02b6bce4u, tmp_1, res_27);
    return (
        (static_cast<f64>(fval_24) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_25) + static_cast<f64>(fres_28))))
            ? 1u
            : 0u);
}

u32 helper_ai_025d8f40(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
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
    const f32 ftmp_22 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    f32 fval_24 = ftmp_22;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)))))) >
            static_cast<f64>(0.0f)))) {
        fval_24 = static_cast<f32>(
            static_cast<f64>(ftmp_22) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))))) *
                        static_cast<f64>(ftmp_22)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                    static_cast<f64>(0.5f))))));
    }
    const f32 ftmp_25 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))) +
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))));
    const u32 res_27 = virtualCall<u32>(self, 0xcu, 34u);
    const f32 fres_28 = botw::abi::call<f32>(0x02b6bce4u, tmp_1, res_27);
    return (
        (static_cast<f64>(fval_24) <
         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_25) + static_cast<f64>(fres_28))))
            ? 1u
            : 0u);
}

u32 helper_ai_025db140(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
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
    const f32 ftmp_22 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    f32 fval_24 = ftmp_22;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)))))) >
            static_cast<f64>(0.0f)))) {
        fval_24 = static_cast<f32>(
            static_cast<f64>(ftmp_22) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))))) *
                        static_cast<f64>(ftmp_22)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_22)))) *
                    static_cast<f64>(0.5f))))));
    }
    const f32 ftmp_25 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))) +
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u))));
    const u32 res_27 = virtualCall<u32>(self, 0xcu, 34u);
    const f32 fres_28 = botw::abi::call<f32>(0x02b6bce4u, tmp_1, res_27);
    return (
        (static_cast<f64>(fval_24) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_25) + static_cast<f64>(fres_28))))
            ? 1u
            : 0u);
}

u32 helper_ai_0265da70(void* self) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 =
        botw::abi::call<u32>(0x02c1b5c4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
    if (res_2 != 0u) {
        const u32 res_3 = botw::abi::call<u32>(0x02c1b788u, tmp_1);
        if (static_cast<s32>(res_3) <= 0) {
            const u32 res_4 = botw::abi::call<u32>(0x02c1b68cu, tmp_1);
            if (!(static_cast<s32>(res_4) <= 0)) {
                u32 val_5 = res_4;
                if (!(static_cast<s32>(res_4) > 0)) {
                    val_5 = 1u;
                }
                u32 loop_val_6 = 0u;
                u32 loop_val_7 = val_5;
                u32 out_val_14 = 0u;
                u32 loop_exit_23 = 0u;
                while (true) {
                    const u32 res_24 = botw::abi::call<u32>(0x02c1b650u, tmp_1, loop_val_6);
                    if (res_24 == 0u) {
                        if ((loop_val_7 + 0xffffffffu) != 0u) {
                            loop_val_6 = (loop_val_6 + 0x1u);
                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                            continue;
                        } else {
                            loop_val_6 = (loop_val_6 + 0x1u);
                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                            out_val_14 = res_24;
                            loop_exit_23 = 2u;
                            break;
                        }
                    } else {
                        out_val_14 = res_24;
                        loop_exit_23 = 1u;
                        break;
                    }
                }
                if (loop_exit_23 == 1u) {
                    const u32 res_25 = botw::abi::call<u32>(
                        0x02b174e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xffffffffu);
                    if (!(res_25 == 0u)) {
                        botw::abi::call<void>(0x0265d8c4u, self, out_val_14);
                    }
                } else {
                }
            }
        } else {
            u32 val_26 = res_3;
            if (!(static_cast<s32>(res_3) > 0)) {
                val_26 = 1u;
            }
            u32 loop_val_27 = 0u;
            u32 loop_val_28 = val_26;
            u32 out_val_35 = 0u;
            u32 loop_exit_45 = 0u;
            while (true) {
                const u32 res_46 = botw::abi::call<u32>(0x02c1b74cu, tmp_1, loop_val_27);
                if (res_46 == 0u) {
                    if ((loop_val_28 + 0xffffffffu) != 0u) {
                        loop_val_27 = (loop_val_27 + 0x1u);
                        loop_val_28 = (loop_val_28 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_27 = (loop_val_27 + 0x1u);
                        loop_val_28 = (loop_val_28 + 0xffffffffu);
                        out_val_35 = res_46;
                        loop_exit_45 = 2u;
                        break;
                    }
                } else {
                    out_val_35 = res_46;
                    loop_exit_45 = 1u;
                    break;
                }
            }
            if (loop_exit_45 == 1u) {
                const u32 res_47 = botw::abi::call<u32>(
                    0x02b174e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xffffffffu);
                if (!(res_47 == 0u)) {
                    botw::abi::call<void>(0x0265d8c4u, self, out_val_35);
                }
            } else {
                const u32 res_48 = botw::abi::call<u32>(0x02c1b68cu, tmp_1);
                if (!(static_cast<s32>(res_48) <= 0)) {
                    u32 val_49 = res_48;
                    if (!(static_cast<s32>(res_48) > 0)) {
                        val_49 = 1u;
                    }
                    u32 loop_val_50 = 0u;
                    u32 loop_val_51 = val_49;
                    u32 out_val_58 = 0u;
                    u32 loop_exit_67 = 0u;
                    while (true) {
                        const u32 res_68 = botw::abi::call<u32>(0x02c1b650u, tmp_1, loop_val_50);
                        if (res_68 == 0u) {
                            if ((loop_val_51 + 0xffffffffu) != 0u) {
                                loop_val_50 = (loop_val_50 + 0x1u);
                                loop_val_51 = (loop_val_51 + 0xffffffffu);
                                continue;
                            } else {
                                loop_val_50 = (loop_val_50 + 0x1u);
                                loop_val_51 = (loop_val_51 + 0xffffffffu);
                                out_val_58 = res_68;
                                loop_exit_67 = 2u;
                                break;
                            }
                        } else {
                            out_val_58 = res_68;
                            loop_exit_67 = 1u;
                            break;
                        }
                    }
                    if (loop_exit_67 == 1u) {
                        const u32 res_69 = botw::abi::call<u32>(
                            0x02b174e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            0xffffffffu);
                        if (!(res_69 == 0u)) {
                            botw::abi::call<void>(0x0265d8c4u, self, out_val_58);
                        }
                    } else {
                    }
                }
            }
        }
        return 1u;
    } else {
        const u32 res_70 = botw::abi::call<u32>(0x02c1b6c0u, tmp_1, 0u);
        if (res_70 == 0u) {
            return 0u;
        } else {
            const u32 res_71 = botw::abi::call<u32>(0x02c1b788u, tmp_1);
            if (static_cast<s32>(res_71) <= 0) {
                const u32 res_72 = botw::abi::call<u32>(0x02c1b68cu, tmp_1);
                if (!(static_cast<s32>(res_72) <= 0)) {
                    u32 val_73 = res_72;
                    if (!(static_cast<s32>(res_72) > 0)) {
                        val_73 = 1u;
                    }
                    u32 loop_val_74 = 0u;
                    u32 loop_val_75 = val_73;
                    u32 out_val_82 = 0u;
                    u32 loop_exit_91 = 0u;
                    while (true) {
                        const u32 res_92 = botw::abi::call<u32>(0x02c1b650u, tmp_1, loop_val_74);
                        if (res_92 == 0u) {
                            if ((loop_val_75 + 0xffffffffu) != 0u) {
                                loop_val_74 = (loop_val_74 + 0x1u);
                                loop_val_75 = (loop_val_75 + 0xffffffffu);
                                continue;
                            } else {
                                loop_val_74 = (loop_val_74 + 0x1u);
                                loop_val_75 = (loop_val_75 + 0xffffffffu);
                                out_val_82 = res_92;
                                loop_exit_91 = 2u;
                                break;
                            }
                        } else {
                            out_val_82 = res_92;
                            loop_exit_91 = 1u;
                            break;
                        }
                    }
                    if (loop_exit_91 == 1u) {
                        const u32 res_93 = botw::abi::call<u32>(
                            0x02b174e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            0xffffffffu);
                        if (!(res_93 == 0u)) {
                            botw::abi::call<void>(0x0265d8c4u, self, out_val_82);
                        }
                    } else {
                    }
                }
            } else {
                u32 val_94 = res_71;
                if (!(static_cast<s32>(res_71) > 0)) {
                    val_94 = 1u;
                }
                u32 loop_val_95 = 0u;
                u32 loop_val_96 = val_94;
                u32 out_val_103 = 0u;
                u32 loop_exit_113 = 0u;
                while (true) {
                    const u32 res_114 = botw::abi::call<u32>(0x02c1b74cu, tmp_1, loop_val_95);
                    if (res_114 == 0u) {
                        if ((loop_val_96 + 0xffffffffu) != 0u) {
                            loop_val_95 = (loop_val_95 + 0x1u);
                            loop_val_96 = (loop_val_96 + 0xffffffffu);
                            continue;
                        } else {
                            loop_val_95 = (loop_val_95 + 0x1u);
                            loop_val_96 = (loop_val_96 + 0xffffffffu);
                            out_val_103 = res_114;
                            loop_exit_113 = 2u;
                            break;
                        }
                    } else {
                        out_val_103 = res_114;
                        loop_exit_113 = 1u;
                        break;
                    }
                }
                if (loop_exit_113 == 1u) {
                    const u32 res_115 = botw::abi::call<u32>(
                        0x02b174e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xffffffffu);
                    if (!(res_115 == 0u)) {
                        botw::abi::call<void>(0x0265d8c4u, self, out_val_103);
                    }
                } else {
                    const u32 res_116 = botw::abi::call<u32>(0x02c1b68cu, tmp_1);
                    if (!(static_cast<s32>(res_116) <= 0)) {
                        u32 val_117 = res_116;
                        if (!(static_cast<s32>(res_116) > 0)) {
                            val_117 = 1u;
                        }
                        u32 loop_val_118 = 0u;
                        u32 loop_val_119 = val_117;
                        u32 out_val_126 = 0u;
                        u32 loop_exit_135 = 0u;
                        while (true) {
                            const u32 res_136 =
                                botw::abi::call<u32>(0x02c1b650u, tmp_1, loop_val_118);
                            if (res_136 == 0u) {
                                if ((loop_val_119 + 0xffffffffu) != 0u) {
                                    loop_val_118 = (loop_val_118 + 0x1u);
                                    loop_val_119 = (loop_val_119 + 0xffffffffu);
                                    continue;
                                } else {
                                    loop_val_118 = (loop_val_118 + 0x1u);
                                    loop_val_119 = (loop_val_119 + 0xffffffffu);
                                    out_val_126 = res_136;
                                    loop_exit_135 = 2u;
                                    break;
                                }
                            } else {
                                out_val_126 = res_136;
                                loop_exit_135 = 1u;
                                break;
                            }
                        }
                        if (loop_exit_135 == 1u) {
                            const u32 res_137 = botw::abi::call<u32>(
                                0x02b174e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                0xffffffffu);
                            if (!(res_137 == 0u)) {
                                botw::abi::call<void>(0x0265d8c4u, self, out_val_126);
                            }
                        } else {
                        }
                    }
                }
            }
            return 1u;
        }
    }
}

u32 helper_ai_02824aec(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486fbcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
        botw::global_at<be<u32>, 0x10486fbcu>() = 1u;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x1013f680u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0x0u, 0u, 0x1048712cu);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    if (ptr_val_5 != nullptr) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        u32 loop_val_6 = 8u;
        u32 loop_val_7 = 0u;
        u32 loop_exit_23 = 0u;
        while (true) {
            const u32 res_24 =
                botw::abi::call<u32>(0x02b481a0u, ptr_val_5, (loop_val_7 + 0xbu), local_buf.ptr());
            if (res_24 == 0u) {
                if ((loop_val_6 + 0xffffffffu) != 0u) {
                    loop_val_6 = (loop_val_6 + 0xffffffffu);
                    loop_val_7 = (loop_val_7 + 0x1u);
                    continue;
                } else {
                    loop_val_6 = (loop_val_6 + 0xffffffffu);
                    loop_val_7 = (loop_val_7 + 0x1u);
                    loop_exit_23 = 2u;
                    break;
                }
            } else {
                const u32 res_25 = botw::abi::call<u32>(0x030e0facu, local_buf.ptr());
                if (res_25 == 0u) {
                    if ((loop_val_6 + 0xffffffffu) != 0u) {
                        loop_val_6 = (loop_val_6 + 0xffffffffu);
                        loop_val_7 = (loop_val_7 + 0x1u);
                        continue;
                    } else {
                        loop_val_6 = (loop_val_6 + 0xffffffffu);
                        loop_val_7 = (loop_val_7 + 0x1u);
                        loop_exit_23 = 2u;
                        break;
                    }
                } else {
                    loop_exit_23 = 1u;
                    break;
                }
            }
        }
        if (loop_exit_23 == 1u) {
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            return 0u;
        } else {
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            return 1u;
        }
    } else {
        return 0u;
    }
}

u32 helper_ai_0283df74(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486fbcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
        botw::global_at<be<u32>, 0x10486fbcu>() = 1u;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x10143004u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0x0u, 0u, 0x1048712cu);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    if (ptr_val_5 != nullptr) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        u32 loop_val_6 = 8u;
        u32 loop_val_7 = 0u;
        u32 loop_exit_23 = 0u;
        while (true) {
            const u32 res_24 =
                botw::abi::call<u32>(0x02b481a0u, ptr_val_5, (loop_val_7 + 0x19u), local_buf.ptr());
            if (res_24 == 0u) {
                if ((loop_val_6 + 0xffffffffu) != 0u) {
                    loop_val_6 = (loop_val_6 + 0xffffffffu);
                    loop_val_7 = (loop_val_7 + 0x1u);
                    continue;
                } else {
                    loop_val_6 = (loop_val_6 + 0xffffffffu);
                    loop_val_7 = (loop_val_7 + 0x1u);
                    loop_exit_23 = 2u;
                    break;
                }
            } else {
                const u32 res_25 = botw::abi::call<u32>(0x030e0facu, local_buf.ptr());
                if (res_25 == 0u) {
                    if ((loop_val_6 + 0xffffffffu) != 0u) {
                        loop_val_6 = (loop_val_6 + 0xffffffffu);
                        loop_val_7 = (loop_val_7 + 0x1u);
                        continue;
                    } else {
                        loop_val_6 = (loop_val_6 + 0xffffffffu);
                        loop_val_7 = (loop_val_7 + 0x1u);
                        loop_exit_23 = 2u;
                        break;
                    }
                } else {
                    loop_exit_23 = 1u;
                    break;
                }
            }
        }
        if (loop_exit_23 == 1u) {
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            return 0u;
        } else {
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            return 1u;
        }
    } else {
        return 0u;
    }
}

u32 helper_ai_027476f8(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u)) != 0u) {
        const u32 res_1 = botw::abi::call<u32>(0x026fb404u, self, param_b, param_c);
        return res_1;
    } else {
        if ((((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 1u) & 0x1u) ^ 0x1u) == 0u) {
            const u32 res_2 = botw::abi::call<u32>(0x026fb404u, self, param_b, param_c);
            return res_2;
        } else {
            if ((((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 6u) & 0x1u) ^ 0x1u) == 0u) {
                const u32 res_3 = botw::abi::call<u32>(0x026fb404u, self, param_b, param_c);
                return res_3;
            } else {
                if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
                    nullptr) {
                    const u32 res_5 = botw::abi::call<u32>(0x026fb404u, self, param_b, param_c);
                    return res_5;
                } else {
                    auto* tmp_6 = rawPtr(
                        fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
                    botw::abi::call<void>(0x02b89174u, local_buf.ptr(),
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
                    if (static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_6) + 0x1d0u),
                                                          0x0u)) == 0u) {
                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                        const u32 res_7 = botw::abi::call<u32>(0x026fb404u, self, param_b, param_c);
                        return res_7;
                    } else {
                        const u32 res_8 = botw::abi::call<u32>(
                            0x03180344u,
                            static_cast<u32>(
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_6) + 0x1d0u), 0x0u)),
                            local_buf.ptr());
                        if (res_8 == 0u) {
                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                            const u32 res_9 =
                                botw::abi::call<u32>(0x026fb404u, self, param_b, param_c);
                            return res_9;
                        } else {
                            u32 loop_val_10 = res_8;
                            u32 loop_exit_26 = 0u;
                            while (true) {
                                const u32 res_27 =
                                    virtualCall<u32>(self, 0xcu, 44u, (loop_val_10 + 0x7cu),
                                                     (loop_val_10 + 0x4u), 0u);
                                if (res_27 != 0u) {
                                    if (static_cast<u32>(fieldAt<be<u32>>(
                                            (reinterpret_cast<u8*>(tmp_6) + 0x1d0u), 0x0u)) == 0u) {
                                        loop_exit_26 = 2u;
                                        break;
                                    } else {
                                        const u32 res_28 = botw::abi::call<u32>(
                                            0x03180344u,
                                            static_cast<u32>(fieldAt<be<u32>>(
                                                (reinterpret_cast<u8*>(tmp_6) + 0x1d0u), 0x0u)),
                                            local_buf.ptr());
                                        if (res_28 != 0u) {
                                            loop_val_10 = res_28;
                                            continue;
                                        } else {
                                            loop_val_10 = res_28;
                                            loop_exit_26 = 2u;
                                            break;
                                        }
                                    }
                                } else {
                                    loop_exit_26 = 1u;
                                    break;
                                }
                            }
                            if (loop_exit_26 == 1u) {
                                botw::abi::call<void>(0x025c5248u, param_b, loop_val_10);
                                const u32 tmp_30 =
                                    (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x1u);
                                fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_30);
                                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                return 1u;
                            } else {
                                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                const u32 res_32 =
                                    botw::abi::call<u32>(0x026fb404u, self, param_b, param_c);
                                return res_32;
                            }
                        }
                    }
                }
            }
        }
    }
}

u32 helper_ai_0259a200(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (ptr_res_1 == nullptr) {
        return 0u;
    } else {
        if (rawPtr(fieldAt<gptr<void>>(self, 0x30u)) != nullptr) {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u))) != 3) {
                botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(ptr_res_1) + 0x198u));
                const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x174u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_3;
                const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x178u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_4;
                const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x17cu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_5;
                botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(ptr_res_1) + 0x198u));
                auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_8 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
                const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_11);
                const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
                const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_13;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_16;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_10;
                const f32 fres_17 = botw::abi::call<f32>(
                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                return (((static_cast<f64>(fres_17) >
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))
                             ? 1u
                             : 0u) ^
                        0x1u);
            } else {
                return 1u;
            }
        } else {
            return 0u;
        }
    }
}

// Whether the target is in front of the actor.
bool helper_ai_025a78dc(void* self) {
    const auto* actor = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const auto& target = fieldAt<sead::Vector3f>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u);
    sead::Vector3f direction = offsetBetween(actorPosition(actor), target);
    flatten(direction);
    const sead::Vector3f front = actorFront(actor);
    return dotProduct(&front, &direction) > 0.0f;
}

u32 helper_ai_025db280(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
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
    f32 fval_23 = static_cast<f32>((
        (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)))));
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                    static_cast<f64>(ftmp_14)))))) >
            static_cast<f64>(0.0f)))) {
        fval_23 = static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                    static_cast<f64>(ftmp_14)))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                              static_cast<f64>(ftmp_14))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                            static_cast<f64>(ftmp_14))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                static_cast<f64>(ftmp_14))))))))) *
                    static_cast<f64>(0.5f))))));
    }
    auto* tmp_24 = rawPtr(fieldAt<gptr<void>>(self, 0x50u));
    const u32 res_25 = virtualCall<u32>(self, 0xcu, 34u);
    const f32 fres_26 = botw::abi::call<f32>(0x02b6bce4u, tmp_1, res_25);
    return ((static_cast<f64>(fval_23) <
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x0u))) +
                 static_cast<f64>(fres_26))))
                ? 1u
                : 0u);
}

u32 helper_ai_02806e78(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x02b61f1cu, static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u)));
    void* ptr_val_26 = nullptr;
    u32 val_27 = 0u;
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x8u))) <= 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
        void* ptr_val_3 = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xdu) {
            ptr_val_3 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                         (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                           (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                          0xfffffffcu));
        } else {
            ptr_val_3 = (reinterpret_cast<u8*>(self) + 0x94u);
        }
        ptr_val_26 = ptr_val_3;
        val_27 = 0u;
    } else {
        void* ptr_val_24 = nullptr;
        u32 val_25 = 0u;
        if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x4u)) ==
            nullptr) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
            void* ptr_val_7 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xdu) {
                ptr_val_7 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                               (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                              0xfffffffcu));
            } else {
                ptr_val_7 = (reinterpret_cast<u8*>(self) + 0x94u);
            }
            ptr_val_24 = ptr_val_7;
            val_25 = 0u;
        } else {
            void* ptr_val_22 = nullptr;
            u32 val_23 = 0u;
            if ((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x4u)) +
                 0xfffffd78u) == 0u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
                void* ptr_val_11 = nullptr;
                if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xdu) {
                    ptr_val_11 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                         (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                           (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                          0xfffffffcu));
                } else {
                    ptr_val_11 = (reinterpret_cast<u8*>(self) + 0x94u);
                }
                ptr_val_22 = ptr_val_11;
                val_23 = 0u;
            } else {
                void* ptr_val_12 =
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x4u));
                if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x4u)) ==
                      nullptr)) {
                    ptr_val_12 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x4u))) -
                                  0x288u);
                }
                void* ptr_val_20 = nullptr;
                u32 val_21 = 0u;
                if (ptr_val_12 != nullptr) {
                    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_12, 0x278u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_15;
                    void* ptr_val_16 = nullptr;
                    if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >= 0xdu) {
                        ptr_val_16 = (reinterpret_cast<u8*>(self) + 0x94u);
                    } else {
                        ptr_val_16 =
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                               (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                              0xfffffffcu));
                    }
                    ptr_val_20 = ptr_val_16;
                    val_21 = tmp_15;
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
                    void* ptr_val_19 = nullptr;
                    if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xdu) {
                        ptr_val_19 =
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                               (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                              0xfffffffcu));
                    } else {
                        ptr_val_19 = (reinterpret_cast<u8*>(self) + 0x94u);
                    }
                    ptr_val_20 = ptr_val_19;
                    val_21 = 0u;
                }
                ptr_val_22 = ptr_val_20;
                val_23 = val_21;
            }
            ptr_val_24 = ptr_val_22;
            val_25 = val_23;
        }
        ptr_val_26 = ptr_val_24;
        val_27 = val_25;
    }
    fieldAt<be<u32>>(ptr_val_26, 0x0u) =
        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_26, 0x0u)) + 0x1u);
    const u32 res_28 = botw::abi::call<u32>(0x02805864u, self);
    if (!(res_28 != 0u)) {
        if (static_cast<s32>(val_27) == 4) {
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) ==
                  5)) {
                const u32 res_29 = botw::abi::call<u32>(0x027fe888u, self);
                if (!(res_29 == 0u)) {
                    botw::abi::call<void>(0x02b48c44u, res_29,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                }
            }
        } else {
            if (static_cast<s32>(val_27) == 5) {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) ==
                      5)) {
                    const u32 res_30 = botw::abi::call<u32>(0x027fe888u, self);
                    if (!(res_30 == 0u)) {
                        botw::abi::call<void>(0x02b48c44u, res_30,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    }
                }
            } else {
                if (static_cast<s32>(val_27) == 6) {
                    if (!(static_cast<s32>(
                              static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) == 5)) {
                        const u32 res_31 = botw::abi::call<u32>(0x027fe888u, self);
                        if (!(res_31 == 0u)) {
                            botw::abi::call<void>(0x02b48c44u, res_31,
                                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        }
                    }
                } else {
                    if (static_cast<s32>(val_27) == 7) {
                        if (!(static_cast<s32>(static_cast<u32>(
                                  fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) == 5)) {
                            const u32 res_32 = botw::abi::call<u32>(0x027fe888u, self);
                            if (!(res_32 == 0u)) {
                                botw::abi::call<void>(
                                    0x02b48c44u, res_32,
                                    static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                            }
                        }
                    } else {
                        if (!(static_cast<s32>(val_27) != 8)) {
                            if (!(static_cast<s32>(static_cast<u32>(
                                      fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) == 5)) {
                                const u32 res_33 = botw::abi::call<u32>(0x027fe888u, self);
                                if (!(res_33 == 0u)) {
                                    botw::abi::call<void>(
                                        0x02b48c44u, res_33,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return val_27;
}

u32 helper_ai_024e72d0(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))) < static_cast<f64>(0.0f))) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
        botw::abi::call<void>(0x0379864cu, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x48u));
        auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x3cu));
        const f32 ftmp_10 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
        const f32 ftmp_11 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
        const f32 ftmp_12 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_10);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_11);
        f32 fval_16 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x0u))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x0u))));
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x0u))) >
                static_cast<f64>(0.0f)))) {
            fval_16 =
                static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x0u))) *
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x0u))));
        }
        return ((static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(ftmp_12)))) > static_cast<f64>(fval_16))
                    ? 1u
                    : 0u);
    } else {
        return 0u;
    }
}

u32 helper_ai_026fb6e0(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_2 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_4);
        botw::abi::call<void>(0x0379864cu, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        f32 fval_6 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(
                          static_cast<f32>(static_cast<f64>(ftmp_2) -
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                      static_cast<f64>(
                          static_cast<f32>(static_cast<f64>(ftmp_2) -
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_4) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_4) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 local_buf.ptr(), 0x14u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_6 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(ftmp_2) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(ftmp_2) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(ftmp_4) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(ftmp_4) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x14u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(ftmp_2) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(ftmp_2) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(ftmp_4) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(ftmp_4) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x14u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(ftmp_2) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                           static_cast<f64>(
                               static_cast<f32>(static_cast<f64>(ftmp_2) -
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(ftmp_4) -
                                  static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(ftmp_4) -
                                  static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(ftmp_2) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(ftmp_2) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(ftmp_4) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(ftmp_4) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x14u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        return (((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(fval_6) *
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(ftmp_2) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                            static_cast<f64>(
                                static_cast<f32>(static_cast<f64>(ftmp_2) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_4) -
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_4) -
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))))))))))) <
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2a4u)), 0x0u))))
                     ? 1u
                     : 0u) ^
                0x1u);
    } else {
        return 0u;
    }
}

u32 helper_ai_0298cd1c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x02c1b5c4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
    if (res_1 == 0u) {
        return 0u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02c1b68cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (static_cast<s32>(res_2) <= 0) {
            return 0u;
        } else {
            u32 loop_val_3 = 0u;
            u32 loop_val_4 = res_2;
            u32 loop_exit_5 = 0u;
            while (true) {
                const u32 res_6 = botw::abi::call<u32>(
                    0x02c1b650u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), loop_val_3);
                if (res_6 == 0u) {
                    if ((loop_val_4 + 0xffffffffu) != 0u) {
                        loop_val_3 = (loop_val_3 + 0x1u);
                        loop_val_4 = (loop_val_4 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_3 = (loop_val_3 + 0x1u);
                        loop_val_4 = (loop_val_4 + 0xffffffffu);
                        loop_exit_5 = 2u;
                        break;
                    }
                } else {
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.0f);
                    botw::abi::call<void>(0x037cd9b8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                          local_buf.ptr(), param_b, (res_6 + 0xcu), 0x10549de8u);
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x0u))) < static_cast<f64>(1.74532926f)) {
                        if ((loop_val_4 + 0xffffffffu) != 0u) {
                            loop_val_3 = (loop_val_3 + 0x1u);
                            loop_val_4 = (loop_val_4 + 0xffffffffu);
                            continue;
                        } else {
                            loop_val_3 = (loop_val_3 + 0x1u);
                            loop_val_4 = (loop_val_4 + 0xffffffffu);
                            loop_exit_5 = 2u;
                            break;
                        }
                    } else {
                        loop_exit_5 = 1u;
                        break;
                    }
                }
            }
            if (loop_exit_5 == 1u) {
                return 1u;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02613554(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(
        0x03191b70u, static_cast<u32>(botw::global_at<be<u32>, 0x1046cf88u>()));
    if (ptr_res_1 != nullptr) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x34u));
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_2;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x38u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_5;
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x3cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_3;
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_6;
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_4;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_9;
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_10)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_14)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_13) - static_cast<f64>(ftmp_15)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x40u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_16;
        const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x44u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_17;
        const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x48u));
        const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_18;
        const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_19) - static_cast<f64>(ftmp_14)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_15)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
        return ((static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(
                          static_cast<f32>(static_cast<f64>(ftmp_21) - static_cast<f64>(ftmp_10))) *
                      static_cast<f64>(
                          static_cast<f32>(static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_10)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 local_buf.ptr(), 0x4u)))))))))) > static_cast<f64>(0.0f))
                    ? 1u
                    : 0u);
    } else {
        return 0u;
    }
}

u32 helper_ai_02877214(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x1014b910u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return 0u;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104864a4u);
        if (res_5 == 0u) {
            return 0u;
        } else {
            if (ptr_val_4 == nullptr) {
                return 0u;
            } else {
                if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                    if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                        if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                            return 1u;
                        } else {
                            const u32 res_6 = botw::abi::call<u32>(
                                0x024a6820u, rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)));
                            if (res_6 != 0u) {
                                return 0u;
                            } else {
                                return 1u;
                            }
                        }
                    } else {
                        if ((static_cast<u32>(fieldAt<u8>(
                                 rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)), 0x10u)) &
                             0x1u) != 0u) {
                            return 0u;
                        } else {
                            if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                                return 1u;
                            } else {
                                const u32 res_7 = botw::abi::call<u32>(
                                    0x024a6820u, rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)));
                                if (res_7 != 0u) {
                                    return 0u;
                                } else {
                                    return 1u;
                                }
                            }
                        }
                    }
                } else {
                    if ((static_cast<u32>(
                             fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)), 0x10u)) &
                         0x1u) == 0u) {
                        if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                            if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                                return 1u;
                            } else {
                                const u32 res_8 = botw::abi::call<u32>(
                                    0x024a6820u, rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)));
                                if (res_8 != 0u) {
                                    return 0u;
                                } else {
                                    return 1u;
                                }
                            }
                        } else {
                            if ((static_cast<u32>(fieldAt<u8>(
                                     rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)), 0x10u)) &
                                 0x1u) != 0u) {
                                return 0u;
                            } else {
                                if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                                    return 1u;
                                } else {
                                    const u32 res_9 = botw::abi::call<u32>(
                                        0x024a6820u,
                                        rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)));
                                    if (res_9 != 0u) {
                                        return 0u;
                                    } else {
                                        return 1u;
                                    }
                                }
                            }
                        }
                    } else {
                        if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                            if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                                if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                                    return 1u;
                                } else {
                                    const u32 res_10 = botw::abi::call<u32>(
                                        0x024a6820u,
                                        rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)));
                                    if (res_10 != 0u) {
                                        return 0u;
                                    } else {
                                        return 1u;
                                    }
                                }
                            } else {
                                if ((static_cast<u32>(fieldAt<u8>(
                                         rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)), 0x10u)) &
                                     0x1u) != 0u) {
                                    return 0u;
                                } else {
                                    if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                                        return 1u;
                                    } else {
                                        const u32 res_11 = botw::abi::call<u32>(
                                            0x024a6820u,
                                            rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)));
                                        if (res_11 != 0u) {
                                            return 0u;
                                        } else {
                                            return 1u;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)), 0x8u))) >
                                  static_cast<f64>(0.0f))
                                     ? 1u
                                     : 0u) != 0u) {
                                return 1u;
                            } else {
                                if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                                    if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) == nullptr) {
                                        return 1u;
                                    } else {
                                        const u32 res_12 = botw::abi::call<u32>(
                                            0x024a6820u,
                                            rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)));
                                        if (res_12 != 0u) {
                                            return 0u;
                                        } else {
                                            return 1u;
                                        }
                                    }
                                } else {
                                    if ((static_cast<u32>(fieldAt<u8>(
                                             rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)),
                                             0x10u)) &
                                         0x1u) != 0u) {
                                        return 0u;
                                    } else {
                                        if (rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)) ==
                                            nullptr) {
                                            return 1u;
                                        } else {
                                            const u32 res_13 = botw::abi::call<u32>(
                                                0x024a6820u,
                                                rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x970u)));
                                            if (res_13 != 0u) {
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
            }
        }
    }
}

u32 helper_ai_025bfc88(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_7);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_14;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_15);
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_11;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_17;
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_20)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_19) - static_cast<f64>(ftmp_21)));
    auto* tmp_24 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const f32 fres_25 =
        botw::abi::call<f32>(0x02b6bce4u, tmp_4, static_cast<u32>(fieldAt<be<u32>>(tmp_6, 0x0u)));
    return (
        (static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(
                   static_cast<f32>(static_cast<f64>(ftmp_9) - static_cast<f64>(ftmp_22))) *
               static_cast<f64>(
                   static_cast<f32>(static_cast<f64>(ftmp_9) - static_cast<f64>(ftmp_22)))) +
              static_cast<f64>(static_cast<f32>((
                  (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                      static_cast<f64>(
                          static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))))))))))) <
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x0u))) +
                 static_cast<f64>(fres_25))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x0u))) +
                 static_cast<f64>(fres_25))))))
            ? 1u
            : 0u);
}

u32 helper_ai_0270971c(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_8);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_12;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_15;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_16;
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_19);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_20);
    const f32 ftmp_25 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_17))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_17)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_17)));
    f32 fval_29 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_17))) *
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_10) -
                                                       static_cast<f64>(ftmp_17)))))))) >
            static_cast<f64>(0.0f)))) {
        fval_29 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))))) *
                    static_cast<f64>(ftmp_25)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_29) * static_cast<f64>(ftmp_25))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_0276af68(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_8);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_12;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_15;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_16;
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_19);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_20);
    const f32 ftmp_25 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_17))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_17)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_17)));
    f32 fval_29 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_17))) *
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_10) -
                                                       static_cast<f64>(ftmp_17)))))))) >
            static_cast<f64>(0.0f)))) {
        fval_29 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))))) *
                    static_cast<f64>(ftmp_25)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_29) * static_cast<f64>(ftmp_25))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_02947de0(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x40u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_7);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_14;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_15);
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_11;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_17;
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_20)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_19) - static_cast<f64>(ftmp_21)));
    auto* tmp_24 = rawPtr(fieldAt<gptr<void>>(self, 0x5cu));
    const f32 fres_25 =
        botw::abi::call<f32>(0x02b6bce4u, tmp_4, static_cast<u32>(fieldAt<be<u32>>(tmp_6, 0x0u)));
    return (
        (static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(
                   static_cast<f32>(static_cast<f64>(ftmp_9) - static_cast<f64>(ftmp_22))) *
               static_cast<f64>(
                   static_cast<f32>(static_cast<f64>(ftmp_9) - static_cast<f64>(ftmp_22)))) +
              static_cast<f64>(static_cast<f32>((
                  (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                      static_cast<f64>(
                          static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))))))))))) <
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x0u))) +
                 static_cast<f64>(fres_25))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x0u))) +
                 static_cast<f64>(fres_25))))))
            ? 1u
            : 0u);
}

u32 helper_ai_0273d2a4(void* self) {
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
    auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 ftmp_9 = static_cast<f32>(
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
    const f32 fres_11 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return (((static_cast<f64>(ftmp_9) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_8, 0x0u))) +
                  static_cast<f64>(fres_11))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_024e6bd8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    void* ptr_val_15 = nullptr;
    f32 fval_16 = 0.0f;
    if (param_b == 0u) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_2 = static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))));
        auto* ptr_res_4 =
            botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_5;
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_6;
        const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_7;
        ptr_val_15 = tmp_1;
        fval_16 = ftmp_2;
    } else {
        auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_9 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) +
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) +
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))));
        auto* ptr_res_11 =
            botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_11, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_12;
        const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_11, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_13;
        const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_11, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_14;
        ptr_val_15 = tmp_8;
        fval_16 = ftmp_9;
    }
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_15, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_15, 0x214u));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
    const f32 ftmp_25 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_15, 0x224u))));
    const f32 ftmp_27 = static_cast<f32>(
        static_cast<f64>(ftmp_21) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
    const f32 ftmp_28 = static_cast<f32>(
        static_cast<f64>(ftmp_22) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_27);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_28);
    return ((static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                  static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(ftmp_25) * static_cast<f64>(ftmp_25)))))) <
             static_cast<f64>(fval_16))
                ? 1u
                : 0u);
}

u32 helper_ai_024edf80(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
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
    f32 fval_22 = static_cast<f32>((
        (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)))));
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                    static_cast<f64>(ftmp_14)))))) >
            static_cast<f64>(0.0f)))) {
        fval_22 = static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                    static_cast<f64>(ftmp_14)))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                              static_cast<f64>(ftmp_14))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                            static_cast<f64>(ftmp_14))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) *
                                                                static_cast<f64>(ftmp_14))))))))) *
                    static_cast<f64>(0.5f))))));
    }
    return (((static_cast<f64>(fval_22) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_024e4e44(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr) {
        return 0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
            0u) {
            return 0u;
        } else {
            const u32 tmp_2 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b1198u;
            auto* ptr_res_3 = botw::abi::call<void*>(0x03180344u, (tmp_2 + 0x4u), local_buf.ptr());
            if (ptr_res_3 == nullptr) {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                return 0u;
            } else {
                void* loop_ptr_4 = ptr_res_3;
                u32 loop_exit_19 = 0u;
                while (true) {
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(loop_ptr_4, 0x9cu))) <
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
                        auto* ptr_res_20 =
                            botw::abi::call<void*>(0x03180344u, (tmp_2 + 0x4u), local_buf.ptr());
                        if (ptr_res_20 != nullptr) {
                            loop_ptr_4 = ptr_res_20;
                            continue;
                        } else {
                            loop_ptr_4 = ptr_res_20;
                            loop_exit_19 = 2u;
                            break;
                        }
                    } else {
                        loop_exit_19 = 1u;
                        break;
                    }
                }
                if (loop_exit_19 == 1u) {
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

u32 helper_ai_024e77d0(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))) < static_cast<f64>(0.0f))) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
        auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x40u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_14)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_15)));
        return (
            ((static_cast<f64>(static_cast<f32>(
                  ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(
                           static_cast<f32>(static_cast<f64>(ftmp_8) - static_cast<f64>(ftmp_16))) *
                       static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_8) -
                                                         static_cast<f64>(ftmp_16)))))))) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_18, 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_18, 0x0u))))))
                 ? 1u
                 : 0u) ^
            0x1u);
    } else {
        return 0u;
    }
}

u32 helper_ai_0273ca68(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    u32 val_2 = 1u;
    if (!(ptr_res_1 == nullptr)) {
        val_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    }
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_2 ^ 0x80000000u);
    const f32 ftmp_4 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    const u32 res_6 = virtualCall<u32>(tmp_3, 0xe8u, 29u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_6 ^ 0x80000000u);
    return (((static_cast<f64>(ftmp_4) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                       static_cast<f64>(4503601774854144.0)))) *
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_0273ce24(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    u32 val_2 = 1u;
    if (!(ptr_res_1 == nullptr)) {
        val_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    }
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_2 ^ 0x80000000u);
    const f32 ftmp_4 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    const u32 res_6 = virtualCall<u32>(tmp_3, 0xe8u, 29u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_6 ^ 0x80000000u);
    return (((static_cast<f64>(ftmp_4) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                       static_cast<f64>(4503601774854144.0)))) *
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_024e6cd4(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)),
                                                           0x0u))) > static_cast<f64>(0.0f)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_5;
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_10);
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
        auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_8) - static_cast<f64>(ftmp_14)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_9) - static_cast<f64>(ftmp_15)));
        return ((static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                           static_cast<f64>(ftmp_16))) *
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                           static_cast<f64>(ftmp_16)))))))) >
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_18, 0x0u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_18, 0x0u))))))
                    ? 1u
                    : 0u);
    } else {
        return 0u;
    }
}

u32 helper_ai_027909d8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xb8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 8u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 2u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xdu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0xau;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0xcu;
    botw::abi::call<void>(0x034cc1f8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0u,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    u32 loop_val_1 = 5u;
    void* loop_ptr_2 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u);
    while (true) {
        const u32 tmp_18 =
            static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_2) + 0x4u), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_18;
        botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                              local_buf.ptr());
        if ((loop_val_1 + 0xffffffffu) != 0u) {
            loop_val_1 = (loop_val_1 + 0xffffffffu);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x4u);
            continue;
        } else {
            loop_val_1 = (loop_val_1 + 0xffffffffu);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x4u);
            break;
        }
    }
    const u32 result =
        botw::abi::call<u32>(0x037988bcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x034c9df4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), result,
                          param_b);
    const u32 res_21 =
        botw::abi::call<u32>(0x034cc2ccu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x0u);
    botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 2u);
    return res_21;
}

void helper_ai_0285843c(void* self, u32 param_b) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488178u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        botw::global_at<be<u32>, 0x10488178u>() = 1u;
        botw::global_at<be<u32>, 0x1048817cu>() = 0x10147424u;
        ptr_val_2 = tmp_1;
    }
    u32 val_23 = 0u;
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0x0u, 0u, 0x1048817cu);
        u32 val_22 = 0u;
        if (!(res_3 == 0u)) {
            u32 val_21 = 0u;
            if (!(ptr_val_2 == nullptr)) {
                u32 val_20 = 0u;
                if (!((reinterpret_cast<u8*>(ptr_val_2) + 0x24u) ==
                      (reinterpret_cast<u8*>(ptr_val_2) + 0x224u))) {
                    u32 loop_val_4 = 0u;
                    void* loop_ptr_5 = (reinterpret_cast<u8*>(ptr_val_2) + 0x24u);
                    while (true) {
                        const u32 res_18 = botw::abi::call<u32>(0x0378db34u, loop_ptr_5);
                        u32 val_19 = loop_val_4;
                        if (!(res_18 == 0u)) {
                            val_19 = (loop_val_4 + 0x1u);
                        }
                        if ((reinterpret_cast<u8*>(loop_ptr_5) + 0x10u) !=
                            (reinterpret_cast<u8*>(ptr_val_2) + 0x224u)) {
                            loop_val_4 = val_19;
                            loop_ptr_5 = (reinterpret_cast<u8*>(loop_ptr_5) + 0x10u);
                            continue;
                        } else {
                            loop_val_4 = val_19;
                            loop_ptr_5 = (reinterpret_cast<u8*>(loop_ptr_5) + 0x10u);
                            break;
                        }
                    }
                    val_20 = loop_val_4;
                }
                val_21 = val_20;
            }
            val_22 = val_21;
        }
        val_23 = val_22;
    }
    virtualCall<void>(self, 0xcu, 33u, val_23, param_b);
    return;
}

u32 helper_ai_02517d2c(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_8;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_18;
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(ftmp_14) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_19) - static_cast<f64>(ftmp_16)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_17)));
    const f32 ftmp_25 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
    f32 fval_27 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)))))) >
            static_cast<f64>(0.0f)))) {
        fval_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))))) *
                    static_cast<f64>(ftmp_25)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(ftmp_25))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_0251994c(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x58u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_8;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_18;
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(ftmp_14) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_19) - static_cast<f64>(ftmp_16)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_17)));
    const f32 ftmp_25 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
    f32 fval_27 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)))))) >
            static_cast<f64>(0.0f)))) {
        fval_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))))) *
                    static_cast<f64>(ftmp_25)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(ftmp_25))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_025b90c8(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_8;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_18;
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(ftmp_14) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_19) - static_cast<f64>(ftmp_16)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_17)));
    const f32 ftmp_25 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
    f32 fval_27 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)))))) >
            static_cast<f64>(0.0f)))) {
        fval_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))))) *
                    static_cast<f64>(ftmp_25)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(ftmp_25))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_025c8a60(void* self, void* param_b, u32 param_c) {
    if (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x1c4u)) == 0u) {
        return 0u;
    } else {
        const u32 res_1 = botw::abi::call<u32>(
            0x03180344u,
            static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)),
            param_c);
        if (res_1 == 0u) {
            return 0u;
        } else {
            u32 loop_val_2 = res_1;
            u32 loop_exit_3 = 0u;
            while (true) {
                const u32 res_4 = virtualCall<u32>(self, 0xcu, 44u, (loop_val_2 + 0x7cu),
                                                   (loop_val_2 + 0x4u), 0u);
                if (res_4 != 0u) {
                    if (static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                          0x0u)) == 0u) {
                        loop_exit_3 = 2u;
                        break;
                    } else {
                        const u32 res_5 = botw::abi::call<u32>(
                            0x03180344u,
                            static_cast<u32>(
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)),
                            param_c);
                        if (res_5 != 0u) {
                            loop_val_2 = res_5;
                            continue;
                        } else {
                            loop_val_2 = res_5;
                            loop_exit_3 = 2u;
                            break;
                        }
                    }
                } else {
                    loop_exit_3 = 1u;
                    break;
                }
            }
            if (loop_exit_3 == 1u) {
                return loop_val_2;
            } else {
                return 0u;
            }
        }
    }
}

// Finds the next entry of the target list that the AI accepts, or the target it has already.
void* helper_ai_026ade14(void* self, void* param_b, void* param_c) {
    auto* target = botw::abi::call<u8*>(0x025c8a60u, self, param_b, param_c);
    if (target != nullptr && fieldAt<be<u32>>(target, 0x94u) != 0u)
        return target;
    fieldAt<be<s32>>(param_c, 0x0u) = -1;
    const auto& list = fieldAt<gptr<void>>(param_b, 0x1d0u);
    while (rawPtr(list) != nullptr) {
        target = botw::abi::call<u8*>(0x03180344u, rawPtr(list), param_c);
        if (target == nullptr ||
            virtualCall<u32>(self, 0xcu, 45u, target + 0x7cu, target + 0x4u) != 0u)
            return target;
    }
    return nullptr;
}

u32 helper_ai_025f3874(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_3);
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_6);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_9);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_8;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_5;
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_11;
        const f32 ftmp_16 =
            static_cast<f32>(static_cast<f64>(ftmp_12) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
        const f32 ftmp_17 =
            static_cast<f32>(static_cast<f64>(ftmp_13) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x4u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_16);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_17);
        const f32 ftmp_20 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_20);
        f32 fval_22 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                       static_cast<f64>(ftmp_20)))))) >
                static_cast<f64>(0.0f)))) {
            fval_22 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                              static_cast<f64>(ftmp_20))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                            static_cast<f64>(ftmp_20))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                                static_cast<f64>(ftmp_20))))))))) *
                    static_cast<f64>(0.5f))));
        }
        return (
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_22) *
                  static_cast<f64>(static_cast<f32>((
                      (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                      static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                        static_cast<f64>(ftmp_20)))))))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
    } else {
        return 0u;
    }
}

u32 helper_ai_0272ba04(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_3);
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_6);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_9);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_8;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_5;
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_11;
        const f32 ftmp_16 =
            static_cast<f32>(static_cast<f64>(ftmp_12) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
        const f32 ftmp_17 =
            static_cast<f32>(static_cast<f64>(ftmp_13) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x4u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_16);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_17);
        const f32 ftmp_20 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_20);
        f32 fval_22 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                       static_cast<f64>(ftmp_20)))))) >
                static_cast<f64>(0.0f)))) {
            fval_22 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                              static_cast<f64>(ftmp_20))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                            static_cast<f64>(ftmp_20))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                                static_cast<f64>(ftmp_20))))))))) *
                    static_cast<f64>(0.5f))));
        }
        return (
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_22) *
                  static_cast<f64>(static_cast<f32>((
                      (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                      static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) *
                                                        static_cast<f64>(ftmp_20)))))))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
    } else {
        return 0u;
    }
}

u32 helper_ai_029360b0(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::abi::call<void>(0x0379864cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                              local_buf.ptr());
        f32 fval_2 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 tmp_1, 0x224u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_2 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(tmp_1, 0x204u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(tmp_1, 0x204u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(tmp_1, 0x224u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(tmp_1, 0x224u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(tmp_1, 0x204u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(tmp_1, 0x204u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(tmp_1, 0x224u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(tmp_1, 0x224u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                         static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                         static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(tmp_1, 0x224u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(tmp_1, 0x224u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        return (
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_2) *
                  static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u)))))) +
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u)))))))))))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
    } else {
        return 0u;
    }
}

u32 helper_ai_025a4030(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_8;
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_14;
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(ftmp_19));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_17) - static_cast<f64>(ftmp_15)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_16)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
    const f32 fres_23 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
    return (((static_cast<f64>(fres_23) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_025a5e48(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_3;
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_5;
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_7);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_10);
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_6;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_9;
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(ftmp_12));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_14) - static_cast<f64>(ftmp_16)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_15) - static_cast<f64>(ftmp_17)));
    const f32 ftmp_20 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_12);
    f32 fval_22 = 0.0f;
    if (!(!(static_cast<f64>(ftmp_20) > static_cast<f64>(0.0f)))) {
        fval_22 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))))) *
                    static_cast<f64>(ftmp_20)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_20)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_22) * static_cast<f64>(ftmp_20))) > static_cast<f64>(5.0f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_025fb5e8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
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
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                      static_cast<f64>(ftmp_2))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                      static_cast<f64>(ftmp_2)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                         static_cast<f64>(ftmp_4))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                         static_cast<f64>(ftmp_4)))))))) > static_cast<f64>(0.0f)))) {
        fval_7 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                 ((static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(static_cast<f32>(
                                                           fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                                                       static_cast<f64>(ftmp_2))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(static_cast<f32>(
                                                           fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                                                       static_cast<f64>(ftmp_2)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(static_cast<f32>(
                                                              fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                                                          static_cast<f64>(ftmp_4))) *
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(static_cast<f32>(
                                                              fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                                                          static_cast<f64>(ftmp_4))))))))))) *
                     static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                 ((static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(static_cast<f32>(
                                                           fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                                                       static_cast<f64>(ftmp_2))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(static_cast<f32>(
                                                           fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                                                       static_cast<f64>(ftmp_2)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(static_cast<f32>(
                                                              fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                                                          static_cast<f64>(ftmp_4))) *
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(static_cast<f32>(
                                                              fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                                                          static_cast<f64>(ftmp_4))))))))))))) *
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                          static_cast<f64>(ftmp_2))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                          static_cast<f64>(ftmp_2)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                             static_cast<f64>(ftmp_4))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                             static_cast<f64>(ftmp_4))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>((
                    1.0 /
                    std::sqrt(static_cast<f64>(static_cast<f32>((
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                             static_cast<f64>(ftmp_2))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                             static_cast<f64>(ftmp_2)))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                                static_cast<f64>(ftmp_4))) *
                            static_cast<f64>(
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                                                 static_cast<f64>(ftmp_4))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return ((static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(fval_7) *
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                          static_cast<f64>(ftmp_2))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x0u))) -
                          static_cast<f64>(ftmp_2)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                             static_cast<f64>(ftmp_4))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x8u))) -
                             static_cast<f64>(ftmp_4)))))))))) >
             static_cast<f64>(static_cast<f32>(
                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))
                ? 1u
                : 0u);
}

void helper_ai_0327acc8(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029ded8u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104864bcu);
        if (res_5 == 0u) {
            return;
        } else {
            if (ptr_val_4 == nullptr) {
                return;
            } else {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 197u);
                if (res_6 == 0u) {
                    fieldAt<u8>(ptr_val_4, 0x5f8u) = static_cast<u8>(0xffffffffu);
                    return;
                } else {
                    botw::abi::call<void>(0x0327ac28u, self);
                    return;
                }
            }
        }
    }
}

u32 helper_ai_024ef720(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(self, 0x48u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_6;
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x44u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
    f32 fval_17 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4))) *
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                       static_cast<f64>(ftmp_4)))))))) >
            static_cast<f64>(0.0f)))) {
        fval_17 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4))) *
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                              static_cast<f64>(ftmp_4))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                            static_cast<f64>(ftmp_4))) *
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                            static_cast<f64>(ftmp_4))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                                static_cast<f64>(ftmp_4))) *
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                                static_cast<f64>(ftmp_4))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return ((static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(fval_17) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                            static_cast<f64>(ftmp_4))) *
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                            static_cast<f64>(ftmp_4)))))))))) >
             static_cast<f64>(static_cast<f32>(
                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_024f0684(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(self, 0xb8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_6;
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0xb0u))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0xb4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
    f32 fval_17 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4))) *
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                       static_cast<f64>(ftmp_4)))))))) >
            static_cast<f64>(0.0f)))) {
        fval_17 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_4))) *
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                              static_cast<f64>(ftmp_4))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                            static_cast<f64>(ftmp_4))) *
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                            static_cast<f64>(ftmp_4))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                                static_cast<f64>(ftmp_4))) *
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                                static_cast<f64>(ftmp_4))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return ((static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(fval_17) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                            static_cast<f64>(ftmp_4))) *
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) -
                                                            static_cast<f64>(ftmp_4)))))))))) >
             static_cast<f64>(static_cast<f32>(
                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa4u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_02650df0(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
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
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_7;
    auto* ptr_res_11 = botw::abi::call<void*>(0x02b62a40u);
    auto* tmp_12 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_19);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_20);
    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_25 =
        static_cast<f32>(static_cast<f64>(ftmp_17) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_21;
    const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_22;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_25);
    const u32 tmp_29 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_29;
    return ((static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                  static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(ftmp_30) * static_cast<f64>(ftmp_30)) +
                       static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_27) *
                                                         static_cast<f64>(ftmp_27))))))))) <
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_12, 0x0u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_12, 0x0u))))))
                ? 1u
                : 0u);
}

u32 helper_ai_0272ee28(void* self) {
    // Finds the first of the 0x10 byte entries that 0x0378da88 rejects.
    const s32 count = fieldAt<be<s32>>(self, 0x58u);
    for (u32 i = 0u; static_cast<s32>(i) < count; ++i) {
        u32 entry = fieldAt<be<u32>>(self, 0x5cu);
        if (i < fieldAt<be<u32>>(self, 0x58u))
            entry += i * 0x10u;
        if (botw::abi::call<u32>(0x0378da88u, entry + 0x4u) == 0u) {
            entry = fieldAt<be<u32>>(self, 0x5cu);
            return i < fieldAt<be<u32>>(self, 0x58u) ? entry + i * 0x10u : entry;
        }
    }
    return 0u;
}

u32 helper_ai_0277f83c(void* self, void* param_b, void* param_c) {
    if ((reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(param_b, 0x4u))) - 0xcu) ==
        (reinterpret_cast<u8*>(param_b) - 0xcu)) {
        return 0u;
    } else {
        void* loop_ptr_1 =
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(param_b, 0x4u))) - 0xcu);
        u32 loop_exit_2 = 0u;
        while (true) {
            const u32 res_3 =
                botw::abi::call<u32>(0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                     loop_ptr_1, 0u, 0xffffffffu);
            if (res_3 == 0u) {
                if ((reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(loop_ptr_1, 0x10u))) -
                     0xcu) != (reinterpret_cast<u8*>(param_b) - 0xcu)) {
                    loop_ptr_1 =
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(loop_ptr_1, 0x10u))) -
                         0xcu);
                    continue;
                } else {
                    loop_ptr_1 =
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(loop_ptr_1, 0x10u))) -
                         0xcu);
                    loop_exit_2 = 2u;
                    break;
                }
            } else {
                loop_exit_2 = 1u;
                break;
            }
        }
        if (loop_exit_2 == 1u) {
            const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_1, 0x0u));
            fieldAt<be<f32>>(param_c, 0x0u) = static_cast<f32>(ftmp_5);
            const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_1, 0x4u));
            fieldAt<be<f32>>(param_c, 0x4u) = static_cast<f32>(ftmp_7);
            const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(loop_ptr_1, 0x8u));
            fieldAt<be<f32>>(param_c, 0x8u) = static_cast<f32>(ftmp_9);
            return 1u;
        } else {
            return 0u;
        }
    }
}

u32 helper_ai_024eee4c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(self, 0x48u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_10 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                             static_cast<f64>(ftmp_6))) *
        static_cast<f64>(
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                             static_cast<f64>(ftmp_6))));
    const f32 ftmp_12 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                         static_cast<f64>(ftmp_6));
    const f32 ftmp_16 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))));
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x44u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_16);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_12);
    f32 fval_20 = 0.0f;
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                  static_cast<f64>(ftmp_10)))) > static_cast<f64>(0.0f)))) {
        fval_20 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                        static_cast<f64>(ftmp_10))))))) *
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                        static_cast<f64>(ftmp_10))))))))) *
                    static_cast<f64>(
                        static_cast<f32>(((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                          static_cast<f64>(ftmp_10))))) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                static_cast<f64>(ftmp_10))))))) *
                static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_20) *
                                   static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                        static_cast<f64>(ftmp_10)))))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

void helper_ai_027479d8(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x026fae84u, self, param_b, param_c);
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 51u, param_c);
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u))) != -1)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10122cc0u>("\346\224\273\346\222\203\345\217\215\345\277\234");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (!(res_3 == 0u)) {
            if (static_cast<s32>(res_1) != 2) {
                if (!(static_cast<s32>(res_1) != 9)) {
                    fieldAt<be<u32>>(param_b, 0x0u) = res_1;
                }
            } else {
                const u32 tmp_4 = static_cast<u32>(fieldAt<be<u16>>(param_b, 0x8u));
                fieldAt<be<u32>>(param_b, 0x0u) = res_1;
                fieldAt<be<u16>>(param_b, 0x8u) = static_cast<u16>((tmp_4 | 0x480u));
            }
        }
    }
    return;
}

bool helper_ai_0278cd70(void* self) {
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
    const u32 res_11 = botw::abi::call<u32>(0x02b40034u, tmp_1);
    const f32 distance =
        botw::abi::call<f32>(0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                             static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)));
    return distance < (res_11 != 0u ? 3.0f : 2.5f);
}

u32 helper_ai_02845148(void* self) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 =
        botw::abi::call<u32>(0x02c1b38cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
    if (res_2 == 0u) {
        return 0u;
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x02c1b418u, tmp_1);
        if (static_cast<s32>(res_3) <= 0) {
            return 0u;
        } else {
            u32 loop_val_4 = 0u;
            u32 loop_val_5 = res_3;
            u32 loop_exit_6 = 0u;
            while (true) {
                const u32 res_7 = botw::abi::call<u32>(0x02c1b350u, tmp_1, loop_val_4);
                const u32 res_8 = botw::abi::call<u32>(
                    0x0378daccu, (res_7 + 0x34u), static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
                if (res_8 == 0u) {
                    if ((loop_val_5 + 0xffffffffu) != 0u) {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xffffffffu);
                        loop_exit_6 = 2u;
                        break;
                    }
                } else {
                    loop_exit_6 = 1u;
                    break;
                }
            }
            if (loop_exit_6 == 1u) {
                return 1u;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_028d07f0(void* self, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    virtualCall<void>(self, 0xcu, 33u, local_buf.ptr(), static_cast<f32>(fparam_1));
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(
                                  fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               ((static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return ((static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(fval_1) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  local_buf.ptr(), 0x8u)))))))))))) < static_cast<f64>(fparam_1))
                ? 1u
                : 0u);
}

u32 helper_ai_032c356c(u32 self, u32 param_b, void* param_c) {
    u32 loop_val_1 = (self + 0x10u);
    u32 loop_val_2 = 0u;
    u32 loop_val_3 = 0u;
    u32 loop_exit_4 = 0u;
    while (true) {
        u32 loop_val_5 = loop_val_1;
        u32 loop_val_6 = loop_val_1;
        u32 loop_val_7 = loop_val_2;
        u32 loop_val_8 = loop_val_3;
        u32 loop_val_9 = loop_val_2;
        u32 loop_exit_23 = 0u;
        while (true) {
            if (loop_val_8 >= 8u) {
                const u32 res_24 =
                    botw::abi::call<u32>(0x032c3040u, loop_val_5, param_b,
                                         static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u)));
                if (res_24 != 0u) {
                    if (static_cast<s32>((loop_val_8 + 0x1u)) < 8) {
                        if ((loop_val_8 + 0x1u) >= 8u) {
                            loop_val_5 = (self + 0x10u);
                            loop_val_6 = (loop_val_6 + 0x54u);
                            loop_val_7 = (loop_val_7 + 0x4u);
                            loop_val_8 = (loop_val_8 + 0x1u);
                            loop_val_9 = (loop_val_9 + 0x4u);
                            continue;
                        } else {
                            loop_val_5 = res_24;
                            loop_val_6 = (loop_val_6 + 0x54u);
                            loop_val_7 = (loop_val_7 + 0x4u);
                            loop_val_8 = (loop_val_8 + 0x1u);
                            loop_val_9 = (loop_val_9 + 0x4u);
                            loop_exit_23 = 1u;
                            break;
                        }
                    } else {
                        loop_val_5 = res_24;
                        loop_val_6 = (loop_val_6 + 0x54u);
                        loop_val_7 = (loop_val_7 + 0x4u);
                        loop_val_8 = (loop_val_8 + 0x1u);
                        loop_val_9 = (loop_val_9 + 0x4u);
                        loop_exit_23 = 3u;
                        break;
                    }
                } else {
                    loop_val_5 = res_24;
                    loop_exit_23 = 2u;
                    break;
                }
            } else {
                const u32 res_25 =
                    botw::abi::call<u32>(0x032c3040u, loop_val_5, param_b,
                                         static_cast<u32>(fieldAt<be<u32>>(
                                             (reinterpret_cast<u8*>(param_c) + loop_val_9), 0x0u)));
                if (res_25 == 0u) {
                    loop_val_5 = res_25;
                    loop_exit_23 = 2u;
                    break;
                } else {
                    if (static_cast<s32>((loop_val_8 + 0x1u)) < 8) {
                        if ((loop_val_8 + 0x1u) >= 8u) {
                            loop_val_5 = (self + 0x10u);
                            loop_val_6 = (loop_val_6 + 0x54u);
                            loop_val_7 = (loop_val_7 + 0x4u);
                            loop_val_8 = (loop_val_8 + 0x1u);
                            loop_val_9 = (loop_val_9 + 0x4u);
                            continue;
                        } else {
                            loop_val_5 = res_25;
                            loop_val_6 = (loop_val_6 + 0x54u);
                            loop_val_7 = (loop_val_7 + 0x4u);
                            loop_val_8 = (loop_val_8 + 0x1u);
                            loop_val_9 = (loop_val_9 + 0x4u);
                            loop_exit_23 = 1u;
                            break;
                        }
                    } else {
                        loop_val_5 = res_25;
                        loop_val_6 = (loop_val_6 + 0x54u);
                        loop_val_7 = (loop_val_7 + 0x4u);
                        loop_val_8 = (loop_val_8 + 0x1u);
                        loop_val_9 = (loop_val_9 + 0x4u);
                        loop_exit_23 = 3u;
                        break;
                    }
                }
            }
        }
        if (loop_exit_23 == 1u) {
            loop_val_1 = loop_val_6;
            loop_val_2 = loop_val_7;
            loop_val_3 = loop_val_8;
            continue;
        } else if (loop_exit_23 == 2u) {
            loop_val_1 = loop_val_6;
            loop_val_2 = loop_val_7;
            loop_val_3 = loop_val_8;
            loop_exit_4 = 1u;
            break;
        } else {
            loop_val_1 = loop_val_6;
            loop_val_2 = loop_val_7;
            loop_val_3 = loop_val_8;
            loop_exit_4 = 2u;
            break;
        }
    }
    if (loop_exit_4 == 1u) {
        return 0u;
    } else {
        return 1u;
    }
}

u32 helper_ai_027702d4(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (param_b == 0u) {
        return 0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x1bu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x23u;
        void* loop_ptr_1 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u);
        u32 loop_val_2 = 0u;
        u32 loop_exit_3 = 0u;
        while (true) {
            void* loop_ptr_4 = loop_ptr_1;
            void* loop_ptr_5 = loop_ptr_1;
            u32 loop_val_6 = loop_val_2;
            u32 loop_exit_21 = 0u;
            while (true) {
                const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_4, 0x0u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_22;
                const u32 res_23 = botw::abi::call<u32>(0x0209c1d4u, param_b, local_buf.ptr());
                if (res_23 == 0u) {
                    if (static_cast<s32>((loop_val_6 + 0x1u)) < 2) {
                        if ((loop_val_6 + 0x1u) >= 2u) {
                            loop_ptr_4 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u);
                            loop_ptr_5 = (reinterpret_cast<u8*>(loop_ptr_5) + 0x4u);
                            loop_val_6 = (loop_val_6 + 0x1u);
                            continue;
                        } else {
                            loop_ptr_5 = (reinterpret_cast<u8*>(loop_ptr_5) + 0x4u);
                            loop_val_6 = (loop_val_6 + 0x1u);
                            loop_exit_21 = 1u;
                            break;
                        }
                    } else {
                        loop_ptr_5 = (reinterpret_cast<u8*>(loop_ptr_5) + 0x4u);
                        loop_val_6 = (loop_val_6 + 0x1u);
                        loop_exit_21 = 3u;
                        break;
                    }
                } else {
                    loop_exit_21 = 2u;
                    break;
                }
            }
            if (loop_exit_21 == 1u) {
                loop_ptr_1 = loop_ptr_5;
                loop_val_2 = loop_val_6;
                continue;
            } else if (loop_exit_21 == 2u) {
                loop_ptr_1 = loop_ptr_5;
                loop_val_2 = loop_val_6;
                loop_exit_3 = 1u;
                break;
            } else {
                loop_ptr_1 = loop_ptr_5;
                loop_val_2 = loop_val_6;
                loop_exit_3 = 2u;
                break;
            }
        }
        if (loop_exit_3 == 1u) {
            return 1u;
        } else {
            return 0u;
        }
    }
}

u32 helper_ai_0277a9a8(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x8u));
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_2;
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
    const f32 ftmp_7 =
        static_cast<f32>(static_cast<f64>(ftmp_4) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_6;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_11;
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_14;
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_17;
    return ((static_cast<f64>(static_cast<f32>((
                 (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(ftmp_9)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_15) -
                                                           static_cast<f64>(ftmp_12))) *
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) -
                                                           static_cast<f64>(ftmp_12))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_16) -
                                                           static_cast<f64>(ftmp_13))) *
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_19) -
                                                           static_cast<f64>(ftmp_13)))))))))) <
             static_cast<f64>(0.0f))
                ? 1u
                : 0u);
}

u32 helper_ai_02802e8c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x02b61f1cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)));
    void* ptr_val_25 = nullptr;
    u32 val_26 = 0u;
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x8u))) <= 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
        void* ptr_val_3 = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xbu) {
            ptr_val_3 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x60u)) +
                         (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                           (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                          0xfffffffcu));
        } else {
            ptr_val_3 = (reinterpret_cast<u8*>(self) + 0x60u);
        }
        ptr_val_25 = ptr_val_3;
        val_26 = 0u;
    } else {
        void* ptr_val_23 = nullptr;
        u32 val_24 = 0u;
        if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x4u)) ==
            nullptr) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
            void* ptr_val_6 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xbu) {
                ptr_val_6 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x60u)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                               (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                              0xfffffffcu));
            } else {
                ptr_val_6 = (reinterpret_cast<u8*>(self) + 0x60u);
            }
            ptr_val_23 = ptr_val_6;
            val_24 = 0u;
        } else {
            void* ptr_val_21 = nullptr;
            u32 val_22 = 0u;
            if ((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x4u)) +
                 0xfffffd78u) == 0u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
                void* ptr_val_10 = nullptr;
                if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xbu) {
                    ptr_val_10 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x60u)) +
                         (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                           (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                          0xfffffffcu));
                } else {
                    ptr_val_10 = (reinterpret_cast<u8*>(self) + 0x60u);
                }
                ptr_val_21 = ptr_val_10;
                val_22 = 0u;
            } else {
                void* ptr_val_11 =
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x4u));
                if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x4u)) ==
                      nullptr)) {
                    ptr_val_11 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x4u))) -
                                  0x288u);
                }
                void* ptr_val_19 = nullptr;
                u32 val_20 = 0u;
                if (ptr_val_11 != nullptr) {
                    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_11, 0x278u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_14;
                    void* ptr_val_15 = nullptr;
                    if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >= 0xbu) {
                        ptr_val_15 = (reinterpret_cast<u8*>(self) + 0x60u);
                    } else {
                        ptr_val_15 =
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x60u)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                               (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                              0xfffffffcu));
                    }
                    ptr_val_19 = ptr_val_15;
                    val_20 = tmp_14;
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
                    void* ptr_val_18 = nullptr;
                    if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) < 0xbu) {
                        ptr_val_18 =
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x60u)) +
                             (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                               (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                              0xfffffffcu));
                    } else {
                        ptr_val_18 = (reinterpret_cast<u8*>(self) + 0x60u);
                    }
                    ptr_val_19 = ptr_val_18;
                    val_20 = 0u;
                }
                ptr_val_21 = ptr_val_19;
                val_22 = val_20;
            }
            ptr_val_23 = ptr_val_21;
            val_24 = val_22;
        }
        ptr_val_25 = ptr_val_23;
        val_26 = val_24;
    }
    fieldAt<be<u32>>(ptr_val_25, 0x0u) =
        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_25, 0x0u)) + 0x1u);
    return val_26;
}

u32 helper_ai_02517228(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_10;
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_15;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_16;
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(ftmp_8) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_17));
    const f32 ftmp_22 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_18));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_21);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_19);
    const f32 fres_25 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
    return (((static_cast<f64>(fres_25) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_02519660(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x58u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_10;
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_15;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_16;
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(ftmp_8) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_17));
    const f32 ftmp_22 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_18));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_21);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_19);
    const f32 fres_25 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
    return (((static_cast<f64>(fres_25) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_025e2874(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294f4f4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 == 0u) {
        botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              local_buf.ptr());
        const f32 fres_3 = botw::abi::call<f32>(0x03c6fd44u, local_buf.ptr(),
                                                static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
        return ((static_cast<f64>(fres_3) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                    ? 1u
                    : 0u);
    } else {
        const u32 res_4 = botw::abi::call<u32>(0x030ea2f4u, self);
        u32 val_7 = 0u;
        if (!(res_4 != 0u)) {
            const u32 res_5 =
                botw::abi::call<u32>(0x02b64ed8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                     static_cast<f32>(2.0f));
            u32 val_6 = 0u;
            if (!(res_5 != 0u)) {
                val_6 = 1u;
            }
            val_7 = val_6;
        }
        return (val_7 & 0xffu);
    }
}

u32 helper_ai_02616938(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, local_buf.ptr());
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(
                                  fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               ((static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(
             static_cast<f64>(fval_1) *
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))))))))) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) +
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_026169f0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, local_buf.ptr());
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(
                                  fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               ((static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(
             static_cast<f64>(fval_1) *
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))))))))) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) +
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_02616b64(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, local_buf.ptr());
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(
                                  fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               ((static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(
             static_cast<f64>(fval_1) *
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))))))))) <
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) +
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_0265513c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x3cu));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_8;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_5;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_11;
    const f32 ftmp_12 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    const f32 fres_16 = botw::abi::call<f32>(0x02654b98u, self);
    return (
        ((static_cast<f64>(
              static_cast<f32>(((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) *
                                                                  static_cast<f64>(ftmp_12)))))) >
          static_cast<f64>(static_cast<f32>(static_cast<f64>(fres_16) * static_cast<f64>(fres_16))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_026c663c(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_5);
    auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 fres_8 =
        botw::abi::call<f32>(0x02b6bce4u, tmp_1, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x0u)));
    return (((static_cast<f64>(static_cast<f32>(
                  ((static_cast<f64>(
                        static_cast<f32>(static_cast<f64>(ftmp_3) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) *
                    static_cast<f64>(
                        static_cast<f32>(static_cast<f64>(ftmp_3) -
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) +
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(ftmp_5) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(ftmp_5) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u)))))))))) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x0u))) +
                      static_cast<f64>(fres_8))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x0u))) +
                      static_cast<f64>(fres_8))))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_027ad758(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(self, 0x170u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(self, 0x174u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_14 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x178u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_14);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_6) - static_cast<f64>(ftmp_12)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_7) - static_cast<f64>(ftmp_13)));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_16;
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_17;
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_21 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_20;
    f32 fval_23 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)))))) >
            static_cast<f64>(0.0f)))) {
        fval_23 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))))) *
                    static_cast<f64>(ftmp_21)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_21)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_23) * static_cast<f64>(ftmp_21))) >
         static_cast<f64>(
             static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
            ? 1u
            : 0u);
}

u32 helper_ai_027f2c24(u32 self) {
    if (botw::abi::call<u32>(0x027f109cu, self) == 0u)
        return 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        if (i == 1u)
            continue;
        const u32 entry = botw::abi::call<u32>(0x027f2ba0u, self, i, 0x1u);
        if (entry != 0u && botw::abi::call<u32>(0x0378da88u, entry + 0x4u) != 0u)
            return entry;
    }
    return 0u;
}

u32 helper_ai_02539890(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_10;
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_15;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_16;
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(ftmp_8) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(ftmp_17));
    const f32 ftmp_22 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(ftmp_18));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_21);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_19);
    const f32 fres_25 = botw::abi::call<f32>(0x03c6fcf0u, local_buf.ptr());
    return ((static_cast<f64>(fres_25) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_0258f74c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_5;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_13;
    f32 fval_14 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_11) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_11) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_11) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_11) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(tmp_2, 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_11) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_11) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(tmp_2, 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(ftmp_11) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(ftmp_11) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>((
                         (static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(ftmp_11) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(ftmp_11) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_14) *
                  static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(ftmp_11) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(ftmp_11) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u)))))))))))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_026c46b4(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011147cu;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return 1u;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
        if (res_5 == 0u) {
            return 1u;
        } else {
            if (ptr_val_4 != nullptr) {
                return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_4, 0x9f4u))) >
                          static_cast<f64>(1.1920929e-07f))
                             ? 1u
                             : 0u) ^
                        0x1u);
            } else {
                return 1u;
            }
        }
    }
}

u32 helper_ai_0272eb1c(void* self) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x58u))) <= 0) {
        return 0u;
    } else {
        u32 loop_val_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x58u));
        u32 loop_val_2 = 0u;
        u32 loop_val_3 = 0u;
        u32 loop_val_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x58u));
        u32 loop_exit_5 = 0u;
        while (true) {
            u32 val_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu));
            if (!(loop_val_3 >= loop_val_1)) {
                val_6 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) + loop_val_2);
            }
            const u32 res_7 = botw::abi::call<u32>(0x0378da88u, (val_6 + 0x4u));
            if (res_7 != 0u) {
                if ((loop_val_4 + 0xffffffffu) == 0u) {
                    loop_val_2 = (loop_val_2 + 0x10u);
                    loop_val_3 = (loop_val_3 + 0x1u);
                    loop_val_4 = (loop_val_4 + 0xffffffffu);
                    loop_exit_5 = 2u;
                    break;
                } else {
                    loop_val_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x58u));
                    loop_val_2 = (loop_val_2 + 0x10u);
                    loop_val_3 = (loop_val_3 + 0x1u);
                    loop_val_4 = (loop_val_4 + 0xffffffffu);
                    continue;
                }
            } else {
                loop_exit_5 = 1u;
                break;
            }
        }
        if (loop_exit_5 == 1u) {
            return 1u;
        } else {
            return 0u;
        }
    }
}

u32 helper_ai_024e1edc(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_12;
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_13;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_19 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(ftmp_10) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(ftmp_10) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_6) - static_cast<f64>(ftmp_14))) *
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_6) - static_cast<f64>(ftmp_14)))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_16;
    f32 fval_23 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_10) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_10) - static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        static_cast<f32>(static_cast<f64>(ftmp_6) - static_cast<f64>(ftmp_14))) *
                    static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_6) -
                                                      static_cast<f64>(ftmp_14)))))))) >
            static_cast<f64>(0.0f)))) {
        fval_23 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))))) *
                    static_cast<f64>(ftmp_19)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_19)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (((static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_23) * static_cast<f64>(ftmp_19))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_02750b10(void* self) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x02c19788u, tmp_1);
    if (res_2 == 0u) {
        return 0u;
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x02c197d4u, tmp_1);
        if (static_cast<s32>(res_3) <= 0) {
            return 0u;
        } else {
            u32 loop_val_4 = 0u;
            u32 loop_val_5 = res_3;
            u32 loop_exit_6 = 0u;
            while (true) {
                const u32 res_7 = botw::abi::call<u32>(0x02c1974cu, tmp_1, loop_val_4);
                if (res_7 == 0u) {
                    if ((loop_val_5 + 0xffffffffu) != 0u) {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xffffffffu);
                        loop_exit_6 = 2u;
                        break;
                    }
                } else {
                    const u32 res_8 = botw::abi::call<u32>(0x03396390u, (res_7 + 0xb0u));
                    if (res_8 == 0u) {
                        if ((loop_val_5 + 0xffffffffu) != 0u) {
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_val_5 = (loop_val_5 + 0xffffffffu);
                            continue;
                        } else {
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_val_5 = (loop_val_5 + 0xffffffffu);
                            loop_exit_6 = 2u;
                            break;
                        }
                    } else {
                        loop_exit_6 = 1u;
                        break;
                    }
                }
            }
            if (loop_exit_6 == 1u) {
                return 1u;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02936000(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_5;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_13;
    f32 fval_14 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_11) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_11) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_11) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_11) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(tmp_2, 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_11) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_11) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(tmp_2, 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(ftmp_11) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(ftmp_11) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>((
                         (static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(ftmp_11) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(ftmp_11) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return ((static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(fval_14) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(ftmp_11) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(ftmp_11) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u)))))))))))) <
             static_cast<f64>(static_cast<f32>(
                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_0327c030(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(self, 0x84u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(self, 0x88u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_6;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_9;
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(self, 0x8cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_14;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_4) - static_cast<f64>(ftmp_12)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_5) - static_cast<f64>(ftmp_13)));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_20;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_15) - static_cast<f64>(ftmp_17)));
    const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_19;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_21;
    const f32 fres_22 =
        botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    return (((static_cast<f64>(fres_22) <
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x90u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_026f9998(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (param_b != nullptr) {
        const f32 ftmp_3 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x224u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x214u));
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_13 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
            static_cast<f64>(ftmp_9));
        const f32 ftmp_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
            static_cast<f64>(ftmp_10));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
        const f32 ftmp_15 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_3) * static_cast<f64>(ftmp_3)))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_3);
        f32 fval_19 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_3) * static_cast<f64>(ftmp_3)))))) >
                static_cast<f64>(0.0f)))) {
            fval_19 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))))) *
                        static_cast<f64>(ftmp_15)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                    static_cast<f64>(0.5f))));
        }
        return (((static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(fval_19) * static_cast<f64>(ftmp_15))) >
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xe0u)), 0x0u))))
                     ? 1u
                     : 0u) ^
                0x1u);
    } else {
        return 0u;
    }
}

u32 helper_ai_024e6b30(void* self) {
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
    const f32 ftmp_12 = static_cast<f32>(
        static_cast<f64>(ftmp_8) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(ftmp_9) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
    auto* tmp_20 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_12);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_13);
    return ((static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(
                          static_cast<f32>(static_cast<f64>(ftmp_18) - static_cast<f64>(ftmp_16))) *
                      static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_18) -
                                                        static_cast<f64>(ftmp_16)))))))) >
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x0u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x0u))))))
                ? 1u
                : 0u);
}

u32 helper_ai_024e88a4(void* self) {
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
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    auto* tmp_16 = rawPtr(fieldAt<gptr<void>>(self, 0xa4u));
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(ftmp_10) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(ftmp_11) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_17);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_18);
    return ((static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(
                          static_cast<f32>(static_cast<f64>(ftmp_12) - static_cast<f64>(ftmp_14))) *
                      static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_12) -
                                                        static_cast<f64>(ftmp_14)))))))) <
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))))))
                ? 1u
                : 0u);
}

u32 helper_ai_0271dea8(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x02b62bc4u);
    if (res_1 == 0u) {
        return 0u;
    } else {
        auto* ptr_res_2 = botw::abi::call<void*>(0x02b62a40u);
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u));
        auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_4;
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_9);
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
        const f32 fres_13 = botw::abi::call<f32>(0x03c6fd44u, local_buf.ptr(),
                                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        return (((static_cast<f64>(fres_13) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))
                     ? 1u
                     : 0u) ^
                0x1u);
    }
}

u32 helper_ai_0273d88c(void* self) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* ptr_res_2 = botw::abi::call<void*>(0x0294e940u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    f32 fval_3 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             ptr_res_2, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
        fval_3 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                                  static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(ptr_res_2, 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(
             static_cast<f64>(fval_3) *
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u)))))))))))) >
         static_cast<f64>(
             static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))))
            ? 1u
            : 0u);
}

u32 helper_ai_027f2514(void* self, u32 param_b, u32 param_c) {
    const u32 res_1 = botw::abi::call<u32>(0x027f0e4cu, self);
    while (true) {
        u8* slot = static_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x70u))) + 0x1c4u;
        if (param_b < 4u)
            slot += param_b * 4u;
        const u32 list = fieldAt<be<u32>>(slot, 0x0u);
        if (list == 0u)
            return 0u;
        const u32 entry = botw::abi::call<u32>(0x03180344u, list, param_c);
        if (entry == 0u || botw::abi::call<u32>(0x0378daccu, entry + 0x4u, res_1) == 0u)
            return entry;
    }
}

void helper_ai_0269e0f8(u32 self, void* param_b) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x330u)) == 0u)) {
        botw::abi::call<void>(0x03986184u, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x330u)), 0u);
        const u32 res_1 = botw::abi::call<u32>(0x0294df04u, param_b);
        if (res_1 == 0u) {
            botw::abi::call<void>(0x0269aafcu, param_b, 1u);
            u32 loop_val_2 = 3u;
            u32 loop_val_3 = 0u;
            while (true) {
                botw::abi::call<void>(0x0269b54cu, param_b, 1u, loop_val_3);
                if ((loop_val_2 + 0xffffffffu) != 0u) {
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0x1u);
                    continue;
                } else {
                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                    loop_val_3 = (loop_val_3 + 0x1u);
                    break;
                }
            }
            botw::abi::call<void>(0x0269b028u, param_b);
        } else {
            botw::abi::call<void>(0x0269aafcu, param_b, 1u);
            botw::abi::call<void>(0x0269b028u, param_b);
        }
    }
    return;
}

u32 helper_ai_0290d098(void* self) {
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
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_7;
    auto* ptr_res_11 = botw::abi::call<void*>(0x0294e940u, tmp_1);
    return (
        (static_cast<f64>(static_cast<f32>((
             (static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u)))))))))) >
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) +
                 static_cast<f64>(static_cast<f32>(
                     fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) +
                 static_cast<f64>(static_cast<f32>(
                     fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))))))
            ? 1u
            : 0u);
}

u32 helper_ai_025319dc(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x025317e0u, self, local_buf.ptr());
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))) *
                     static_cast<f64>(
                         (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                local_buf.ptr(), 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(
                                  fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               ((static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(
             static_cast<f64>(fval_1) *
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))))))))) >
         static_cast<f64>(
             static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
            ? 1u
            : 0u);
}

u32 helper_ai_0287c78c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_17 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_7) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u))))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_7) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u)))))))));
    const f32 ftmp_23 =
        static_cast<f32>(static_cast<f64>(ftmp_7) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_23);
    f32 fval_25 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_7) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_7) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_25 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_17)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_17)))))) *
                    static_cast<f64>(ftmp_17)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_17)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(ftmp_17))) >
         static_cast<f64>(
             static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
            ? 1u
            : 0u);
}

u32 helper_ai_0287c82c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_17 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_7) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u))))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_7) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u)))))))));
    const f32 ftmp_23 =
        static_cast<f32>(static_cast<f64>(ftmp_7) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_23);
    f32 fval_25 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_7) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_7) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_25 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_17)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_17)))))) *
                    static_cast<f64>(ftmp_17)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_17)))) *
                                 static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(ftmp_17))) >
         static_cast<f64>(
             static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))
            ? 1u
            : 0u);
}

u32 helper_ai_02744f64(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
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
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_5;
    const f32 fres_12 =
        botw::abi::call<f32>(0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), tmp_2);
    const f32 fres_13 = botw::abi::call<f32>(0x02744f20u, self);
    return (((static_cast<f64>(fres_12) > static_cast<f64>(fres_13)) ? 1u : 0u) ^ 0x1u);
}

u32 helper_ai_0252b12c(u32 self) {
    u32 loop_val_1 = 0u;
    u32 loop_val_2 = (self + 0x24u);
    u32 loop_exit_3 = 0u;
    while (true) {
        u32 loop_val_4 = loop_val_2;
        u32 loop_val_5 = loop_val_1;
        u32 loop_val_6 = loop_val_2;
        u32 loop_exit_22 = 0u;
        while (true) {
            const u32 res_23 = botw::abi::call<u32>(0x0378c7b0u, loop_val_4);
            if (res_23 != 0u) {
                if (static_cast<s32>((loop_val_5 + 0x1u)) < 20) {
                    if ((loop_val_5 + 0x1u) >= 0x14u) {
                        loop_val_4 = (self + 0x24u);
                        loop_val_5 = (loop_val_5 + 0x1u);
                        loop_val_6 = (loop_val_6 + 0x8u);
                        continue;
                    } else {
                        loop_val_4 = res_23;
                        loop_val_5 = (loop_val_5 + 0x1u);
                        loop_val_6 = (loop_val_6 + 0x8u);
                        loop_exit_22 = 1u;
                        break;
                    }
                } else {
                    loop_val_4 = res_23;
                    loop_val_5 = (loop_val_5 + 0x1u);
                    loop_val_6 = (loop_val_6 + 0x8u);
                    loop_exit_22 = 3u;
                    break;
                }
            } else {
                loop_val_4 = res_23;
                loop_exit_22 = 2u;
                break;
            }
        }
        if (loop_exit_22 == 1u) {
            loop_val_1 = loop_val_5;
            loop_val_2 = loop_val_6;
            continue;
        } else if (loop_exit_22 == 2u) {
            loop_val_1 = loop_val_5;
            loop_val_2 = loop_val_6;
            loop_exit_3 = 1u;
            break;
        } else {
            loop_val_1 = loop_val_5;
            loop_val_2 = loop_val_6;
            loop_exit_3 = 2u;
            break;
        }
    }
    if (loop_exit_3 == 1u) {
        return 0u;
    } else {
        return 1u;
    }
}

u32 helper_ai_026f80ac(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x026f7dd0u, self);
    f32 fval_3 = 0.0f;
    if (res_1 != 0u) {
        fieldAt<be<f32>>(self, 0x114u) = static_cast<f32>(15.0f);
        fval_3 = 15.0f;
    } else {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x114u),
                              static_cast<f32>(-1.0f));
        f32 fval_2 = static_cast<f32>(fieldAt<be<f32>>(self, 0x114u));
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x114u))) <
                static_cast<f64>(0.0f)))) {
            fieldAt<be<f32>>(self, 0x114u) = static_cast<f32>(0.0f);
            fval_2 = 0.0f;
        }
        fval_3 = fval_2;
    }
    return (((static_cast<f64>(fval_3) > static_cast<f64>(0.0f)) ? 1u : 0u) ^ 0x1u);
}

u32 helper_ai_0290bf54(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const f32 ftmp_1 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    botw::abi::call<void>(0x03191eb0u, local_buf.ptr());
    return (
        (static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(ftmp_3))) *
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(ftmp_3)))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                      static_cast<f64>(ftmp_1))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                      static_cast<f64>(ftmp_1)))))))) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) *
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_0290f658(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x0290f37cu, self);
    f32 fval_3 = 0.0f;
    if (res_1 != 0u) {
        fieldAt<be<f32>>(self, 0xd4u) = static_cast<f32>(15.0f);
        fval_3 = 15.0f;
    } else {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0xd4u),
                              static_cast<f32>(-1.0f));
        f32 fval_2 = static_cast<f32>(fieldAt<be<f32>>(self, 0xd4u));
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0xd4u))) <
                static_cast<f64>(0.0f)))) {
            fieldAt<be<f32>>(self, 0xd4u) = static_cast<f32>(0.0f);
            fval_2 = 0.0f;
        }
        fval_3 = fval_2;
    }
    return (((static_cast<f64>(fval_3) > static_cast<f64>(0.0f)) ? 1u : 0u) ^ 0x1u);
}

u32 helper_ai_0292aa64(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1f8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x208u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x218u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_8);
    auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(tmp_10, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_15;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(tmp_10, 0x4u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_16;
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(tmp_10, 0x8u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_19;
    return (
        (static_cast<f64>(static_cast<f32>((
             (static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) -
                  static_cast<f64>(ftmp_13))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_17))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_21) - static_cast<f64>(ftmp_18))) *
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))))))) < static_cast<f64>(0.0f))
            ? 1u
            : 0u);
}

u32 helper_ai_0298c9cc(void* self) {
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
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_7;
    auto* ptr_res_11 = botw::abi::call<void*>(0x0294e940u, tmp_1);
    return (
        (static_cast<f64>(static_cast<f32>((
             (static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u)))))))))) <
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) *
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))))
            ? 1u
            : 0u);
}

void helper_ai_027789b8(void* self) {
    u32 loop_val_1 = 0u;
    while (true) {
        botw::abi::call<void>(
            0x0383f67cu,
            (reinterpret_cast<u8*>((reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                    static_cast<u32>(static_cast<s32>(loop_val_1) * 108))) +
             0x5cu));
        if (static_cast<s32>((loop_val_1 + 0x1u)) >= 4) {
            loop_val_1 = (loop_val_1 + 0x1u);
            break;
        } else {
            u32 loop_val_17 = (loop_val_1 + 0x1u);
            u32 loop_exit_33 = 0u;
            while (true) {
                if (loop_val_17 < 4u) {
                    loop_exit_33 = 1u;
                    break;
                } else {
                    botw::abi::call<void>(
                        0x0383f67cu,
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) + 0x5cu));
                    if (static_cast<s32>((loop_val_17 + 0x1u)) < 4) {
                        loop_val_17 = (loop_val_17 + 0x1u);
                        continue;
                    } else {
                        loop_val_17 = (loop_val_17 + 0x1u);
                        loop_exit_33 = 2u;
                        break;
                    }
                }
            }
            if (loop_exit_33 == 1u) {
                loop_val_1 = loop_val_17;
                continue;
            } else {
                loop_val_1 = loop_val_17;
                break;
            }
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x3c4u)) == 0u)) {
        botw::abi::call<void>(0x02b27174u, (reinterpret_cast<u8*>(self) + 0x258u));
    }
    botw::abi::call<void>(0x0284ad50u, self);
    return;
}

u32 helper_ai_0259eb78(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x0259e598u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const f32 fres_9 = botw::abi::call<f32>(0x03c6fd44u, local_buf.ptr(),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    const f32 fres_10 = botw::abi::call<f32>(0x0259e728u, self);
    return ((static_cast<f64>(fres_9) < static_cast<f64>(fres_10)) ? 1u : 0u);
}

u32 helper_ai_0261bcf4(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_9);
    auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_16 =
        static_cast<f32>(static_cast<f64>(ftmp_12) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_11, 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
    const f32 fres_20 = botw::abi::call<f32>(
        0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), local_buf.ptr());
    return ((static_cast<f64>(fres_20) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_0261beb8(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_9);
    auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_16 =
        static_cast<f32>(static_cast<f64>(ftmp_12) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_11, 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
    const f32 fres_20 = botw::abi::call<f32>(
        0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), local_buf.ptr());
    return ((static_cast<f64>(fres_20) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_0298d90c(void* self) {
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
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_7;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_10;
    auto* ptr_res_11 = botw::abi::call<void*>(0x0294e940u, tmp_1);
    return (
        (static_cast<f64>(static_cast<f32>((
             (static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u)))))))))) <
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))))
            ? 1u
            : 0u);
}

u32 helper_ai_0277af30(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    botw::abi::call<void>(0x03191eb0u, local_buf.ptr());
    auto* ptr_res_2 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return (
        ((static_cast<f64>(static_cast<f32>((
              (static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))))) *
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u)))))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u)))))))))) <
          static_cast<f64>(static_cast<f32>(
              ((static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))))) +
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))))))))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_027f750c(void* self) {
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 36u, (reinterpret_cast<u8*>(self) + 0xfcu));
    if (!(res_1 == 0u)) {
        const f32 ftmp_3 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0xccu))) +
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u))));
        fieldAt<be<f32>>(self, 0xccu) = static_cast<f32>(ftmp_3);
    }
    const u32 res_7 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0xfcu));
    if (!(res_7 == 0u)) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0xccu));
    }
    return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0xccu))) >
              static_cast<f64>(1.1920929e-07f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_02805dc8(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    const f32 ftmp_4 = static_cast<f32>(botw::global_at<be<f32>, 0x1050ba94u>());
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_6;
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_14 = static_cast<f32>(botw::global_at<be<f32>, 0x1050ba8cu>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_13;
    auto* tmp_16 = rawPtr(fieldAt<gptr<void>>(self, 0x48u));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
        static_cast<f64>(ftmp_4));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_17;
    return ((static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(
                       static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_14))) *
                   static_cast<f64>(
                       static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_14)))) +
                  static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)))))) <
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10463cf0u>())) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10463cf0u>())) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))))))))
                ? 1u
                : 0u);
}

u32 helper_ai_0273abf8(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x50u));
    const f32 ftmp_4 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(self, 0x54u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_12;
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
    return (
        ((static_cast<f64>(static_cast<f32>(
              ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(ftmp_17) - static_cast<f64>(ftmp_15)))) +
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                       static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_13) -
                                                         static_cast<f64>(ftmp_6))))) +
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                       static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_14) -
                                                         static_cast<f64>(ftmp_7)))))))))) >
          static_cast<f64>(0.0f))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_02966644(void* self, f32 fparam_1) {
    const f32 ftmp_1 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) +
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))));
    const f32 fres_3 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return (
        ((static_cast<f64>(fparam_1) <
          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_1) + static_cast<f64>(fres_3))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_0250951c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_9;
    auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_12;
    return (
        ((static_cast<f64>(static_cast<f32>((
              (static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_10) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u))))) *
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_10) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u)))))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u)))))))))) <
          static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_0252ed94(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    botw::abi::call<void>(0x0252e010u, self, local_buf.ptr());
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 37u);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(
            0x02b66890u, local_buf.ptr(), (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_026241f4(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_9;
    auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x54u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_12;
    return (
        ((static_cast<f64>(static_cast<f32>((
              (static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_10) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u))))) *
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_10) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u)))))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u)))))))))) <
          static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x88u)), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x88u)), 0x0u))))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_026d72bc(void* self, f32 fparam_1) {
    const f32 ftmp_1 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) +
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))));
    const f32 fres_3 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return ((static_cast<f64>(fparam_1) > static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(ftmp_1) + static_cast<f64>(fres_3))))
                ? 1u
                : 0u);
}

u32 helper_ai_026e30b0(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (static_cast<s32>(param_b) <= 0) {
        return 0u;
    } else {
        u32 loop_val_1 = param_b;
        u32 loop_exit_17 = 0u;
        while (true) {
            const u32 res_18 = botw::abi::call<u32>(0x026e2a9cu, self, local_buf.ptr());
            if (res_18 == 0u) {
                if ((loop_val_1 + 0xffffffffu) != 0u) {
                    loop_val_1 = (loop_val_1 + 0xffffffffu);
                    continue;
                } else {
                    loop_val_1 = (loop_val_1 + 0xffffffffu);
                    loop_exit_17 = 2u;
                    break;
                }
            } else {
                loop_exit_17 = 1u;
                break;
            }
        }
        if (loop_exit_17 == 1u) {
            botw::abi::call<void>(0x026e2f80u, self, local_buf.ptr());
            return 1u;
        } else {
            return 0u;
        }
    }
}

u32 helper_ai_028563a4(void* self) {
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)),
                                               0x8u))))))))))))) *
                     static_cast<f64>((
                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)),
                                               0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return (
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(fval_1) *
              static_cast<f64>(static_cast<f32>(
                  ((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) +
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u)))))))))))) >
          static_cast<f64>(
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))
             ? 1u
             : 0u) ^
        0x1u);
}

void helper_ai_0285b3e8(void* self, u32 param_b) {
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xb4u));
    u32 loop_val_1 = 4u;
    void* loop_ptr_2 = (reinterpret_cast<u8*>(self) + 0xc4u);
    while (true) {
        botw::abi::call<void>(0x03988318u, loop_ptr_2);
        if ((loop_val_1 + 0xffffffffu) != 0u) {
            loop_val_1 = (loop_val_1 + 0xffffffffu);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x20u);
            continue;
        } else {
            loop_val_1 = (loop_val_1 + 0xffffffffu);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x20u);
            break;
        }
    }
    fieldAt<be<u32>>(self, 0x140u) = 0u;
    botw::abi::call<void>(0x0284af10u, self, param_b);
    return;
}

u32 helper_ai_02729cf0(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_9;
    auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_12;
    return (
        ((static_cast<f64>(static_cast<f32>((
              (static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_10) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u))))) *
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_10) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u)))))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u)))))))))) >
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x58u))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_0272a47c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_9;
    auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_12;
    return (
        ((static_cast<f64>(static_cast<f32>((
              (static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_10) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u))))) *
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_10) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u)))))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u)))))))))) >
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4cu))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_0277aeb8(void* self, void* param_b) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return (
        ((static_cast<f64>(static_cast<f32>(
              ((static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))))) +
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))))))))) >
          static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_0290ccfc(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(self, 0x38u));
    const f32 ftmp_4 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(self, 0x40u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_9);
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_8;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_13;
    auto* tmp_16 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
        static_cast<f64>(ftmp_6));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_17;
    return ((static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(
                       static_cast<f32>(static_cast<f64>(ftmp_14) - static_cast<f64>(ftmp_2))) *
                   static_cast<f64>(
                       static_cast<f32>(static_cast<f64>(ftmp_14) - static_cast<f64>(ftmp_2)))) +
                  static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)))))) >
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_16, 0x0u))))))
                ? 1u
                : 0u);
}

u32 helper_ai_0273ab84(void* self, void* param_b) {
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(
                                            static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(
                                            static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)))))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(
                                               static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(
                                               static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x3cu)),
                                               0x8u))))))))))))) *
                     static_cast<f64>((
                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(
                                            static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(
                                            static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)))))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(
                                               static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(
                                               static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x3cu)),
                                               0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return (
        (static_cast<f64>(static_cast<f32>(
             static_cast<f64>(fval_1) *
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)))))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x8u)))))))))))) >
         static_cast<f64>(
             static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))
            ? 1u
            : 0u);
}

u32 helper_ai_02747f98(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          local_buf.ptr());
    return (
        ((static_cast<f64>(static_cast<f32>(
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
                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u)))))))))) <
          static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_025197a8(void* self) {
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x80u));
    f32 fval_1 = static_cast<f32>(fieldAt<be<f32>>(self, 0x80u));
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x80u))) >
          static_cast<f64>(1.1920929e-07f))) {
        fieldAt<be<f32>>(self, 0x80u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(self, 0x88u) = static_cast<f32>(-1.0f);
        fieldAt<be<f32>>(self, 0x84u) = static_cast<f32>(0.0f);
        fval_1 = 0.0f;
    }
    return (((static_cast<f64>(fval_1) > static_cast<f64>(1.1920929e-07f)) ? 1u : 0u) ^ 0x1u);
}

u32 helper_ai_02565d70(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const f32 fres_9 = botw::abi::call<f32>(0x03c6fcc8u, local_buf.ptr(), tmp_6);
    return ((static_cast<f64>(fres_9) >
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) +
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) +
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))))))))
                ? 1u
                : 0u);
}

u32 helper_ai_0260ee5c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x02b62a40u);
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
    const f32 fres_5 =
        botw::abi::call<f32>(0x03c6fcc8u, local_buf.ptr(), (reinterpret_cast<u8*>(self) + 0xfcu));
    return (
        ((static_cast<f64>(fres_5) <
          static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0xb0u)), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0xb0u)), 0x0u))))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_026c74e4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    const u32 res_8 = botw::abi::call<u32>(0x0294e940u, tmp_1);
    const f32 fres_9 = botw::abi::call<f32>(0x03c6fd44u, res_8, local_buf.ptr());
    return ((static_cast<f64>(fres_9) > static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) +
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))))
                ? 1u
                : 0u);
}

u32 helper_ai_02749510(void* self, f32 fparam_1) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 fres_2 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
    return (((static_cast<f64>(fparam_1) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))) +
                  static_cast<f64>(fres_2))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_028d0d60(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    botw::abi::call<void>(0x0379864cu, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    return ((static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_2) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) >
             static_cast<f64>(static_cast<f32>(
                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_02965af4(void* self, f32 fparam_1) {
    const f32 fres_1 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return (
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(fres_1) + static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) <
          static_cast<f64>(fparam_1))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_024dfce8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          local_buf.ptr());
    return (
        (static_cast<f64>(static_cast<f32>(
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
                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u)))))))))) >
         static_cast<f64>(40000.0f))
            ? 1u
            : 0u);
}

u32 helper_ai_0261d500(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    const u32 res_8 = botw::abi::call<u32>(0x0294e940u, tmp_1);
    const f32 fres_9 = botw::abi::call<f32>(0x03c6fd44u, local_buf.ptr(), res_8);
    return (((static_cast<f64>(fres_9) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_02627ab0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    const u32 res_8 = botw::abi::call<u32>(0x0294e940u, tmp_1);
    const f32 fres_9 = botw::abi::call<f32>(0x03c6fd44u, local_buf.ptr(), res_8);
    return (((static_cast<f64>(fres_9) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_027484b4(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu));
    const f32 ftmp_4 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_6;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_11;
    return (
        (static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_12) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x34u))))) *
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(ftmp_12) -
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x34u)))))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(ftmp_2))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                      static_cast<f64>(ftmp_2)))))))) > static_cast<f64>(16.0f))
            ? 1u
            : 0u);
}

u32 helper_ai_02749580(void* self, f32 fparam_1) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    const f32 fres_2 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
    return ((static_cast<f64>(fparam_1) >
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))) +
                 static_cast<f64>(fres_2))))
                ? 1u
                : 0u);
}

void helper_ai_02790ab4(u32 self) {
    u32 loop_val_1 = (self + 0xc4u);
    u32 loop_val_2 = 0u;
    while (true) {
        u32 loop_val_3 = loop_val_1;
        u32 loop_val_4 = loop_val_1;
        u32 loop_val_5 = loop_val_2;
        u32 loop_exit_21 = 0u;
        while (true) {
            botw::abi::call<void>(0x0378da14u, loop_val_3);
            if (static_cast<s32>((loop_val_5 + 0x1u)) < 10) {
                if ((loop_val_5 + 0x1u) >= 0xau) {
                    loop_val_3 = (self + 0xc4u);
                    loop_val_4 = (loop_val_4 + 0xcu);
                    loop_val_5 = (loop_val_5 + 0x1u);
                    continue;
                } else {
                    loop_val_4 = (loop_val_4 + 0xcu);
                    loop_val_5 = (loop_val_5 + 0x1u);
                    loop_exit_21 = 1u;
                    break;
                }
            } else {
                loop_val_4 = (loop_val_4 + 0xcu);
                loop_val_5 = (loop_val_5 + 0x1u);
                loop_exit_21 = 2u;
                break;
            }
        }
        if (loop_exit_21 == 1u) {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            continue;
        } else {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            break;
        }
    }
    return;
}

void helper_ai_027c0ab4(u32 self) {
    u32 loop_val_1 = (self + 0xa4u);
    u32 loop_val_2 = 0u;
    while (true) {
        u32 loop_val_3 = loop_val_1;
        u32 loop_val_4 = loop_val_1;
        u32 loop_val_5 = loop_val_2;
        u32 loop_exit_21 = 0u;
        while (true) {
            botw::abi::call<void>(0x0378da14u, loop_val_3);
            if (static_cast<s32>((loop_val_5 + 0x1u)) < 10) {
                if ((loop_val_5 + 0x1u) >= 0xau) {
                    loop_val_3 = (self + 0xa4u);
                    loop_val_4 = (loop_val_4 + 0xcu);
                    loop_val_5 = (loop_val_5 + 0x1u);
                    continue;
                } else {
                    loop_val_4 = (loop_val_4 + 0xcu);
                    loop_val_5 = (loop_val_5 + 0x1u);
                    loop_exit_21 = 1u;
                    break;
                }
            } else {
                loop_val_4 = (loop_val_4 + 0xcu);
                loop_val_5 = (loop_val_5 + 0x1u);
                loop_exit_21 = 2u;
                break;
            }
        }
        if (loop_exit_21 == 1u) {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            continue;
        } else {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            break;
        }
    }
    return;
}

u32 helper_ai_02784e70(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x02784dc4u, self, local_buf.ptr(), param_b);
    u32 val_2 = 1u;
    if (!(res_1 == 0u)) {
        val_2 = (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) <
                   static_cast<f64>(static_cast<f32>(
                       fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x270u)), 0x0u))))
                      ? 1u
                      : 0u) ^
                 0x1u);
    }
    return val_2;
}

void helper_ai_0279ac0c(u32 self) {
    u32 loop_val_1 = 0u;
    while (true) {
        botw::abi::call<void>(
            0x0378da14u, ((self + 0x9cu) + static_cast<u32>(static_cast<s32>(loop_val_1) * 12)));
        if (static_cast<s32>((loop_val_1 + 0x1u)) >= 10) {
            loop_val_1 = (loop_val_1 + 0x1u);
            break;
        } else {
            u32 loop_val_2 = (loop_val_1 + 0x1u);
            u32 loop_exit_18 = 0u;
            while (true) {
                if (loop_val_2 < 0xau) {
                    loop_exit_18 = 1u;
                    break;
                } else {
                    botw::abi::call<void>(0x0378da14u, (self + 0x9cu));
                    if (static_cast<s32>((loop_val_2 + 0x1u)) < 10) {
                        loop_val_2 = (loop_val_2 + 0x1u);
                        continue;
                    } else {
                        loop_val_2 = (loop_val_2 + 0x1u);
                        loop_exit_18 = 2u;
                        break;
                    }
                }
            }
            if (loop_exit_18 == 1u) {
                loop_val_1 = loop_val_2;
                continue;
            } else {
                loop_val_1 = loop_val_2;
                break;
            }
        }
    }
    return;
}

u32 helper_ai_02742910(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const f32 fres_9 = botw::abi::call<f32>(0x03c6fd44u, local_buf.ptr(), tmp_6);
    return ((static_cast<f64>(fres_9) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_028d0c2c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    virtualCall<void>(self, 0xcu, 33u, local_buf.ptr());
    return ((static_cast<f64>(std::fabs(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                     rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u)))))) > static_cast<f64>(5.0f))
                ? 1u
                : 0u);
}

u32 helper_ai_02784bd4(void* self) {
    if (((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
            0xffffffffu)) +
         static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
         ((static_cast<u64>(
               static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
           0xffffffffull) >>
          32)) != 0u) {
        return (((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))) <
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x270u)), 0x0u))))
                     ? 1u
                     : 0u) ^
                0x1u);
    } else {
        return (((static_cast<f64>(0.0f) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x270u)), 0x0u))))
                     ? 1u
                     : 0u) ^
                0x1u);
    }
}

u32 helper_ai_02967594(void* self, f32 fparam_1) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    const f32 fres_2 = botw::abi::call<f32>(0x029672fcu, self);
    return (((static_cast<f64>(fparam_1) <
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))) +
                  static_cast<f64>(fres_2))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_0296786c(void* self, f32 fparam_1) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    const f32 fres_2 = botw::abi::call<f32>(0x029672fcu, self);
    return (((static_cast<f64>(fparam_1) <
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))) +
                  static_cast<f64>(fres_2))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_025c5b80(u32 self, u32 param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x025c5940u, self, 0u);
    if (res_1 == 0u) {
        return 0u;
    } else {
        botw::abi::call<void>(0x025c5248u, param_b, res_1);
        return 1u;
    }
}

u32 helper_ai_029678cc(void* self, f32 fparam_1) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 fres_2 = botw::abi::call<f32>(0x029672fcu, self);
    return ((static_cast<f64>(fparam_1) <
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))) +
                 static_cast<f64>(fres_2))))
                ? 1u
                : 0u);
}

u32 helper_ai_02613b98(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x02b62a40u);
    const f32 fres_2 =
        botw::abi::call<f32>(0x03c6fcc8u, (reinterpret_cast<u8*>(self) + 0x34u), res_1);
    return (
        ((static_cast<f64>(fres_2) >
          static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) *
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_02714bb0(void* self) {
    botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x24u),
                          static_cast<f32>(-1.0f));
    return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) >
              static_cast<f64>(0.0f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_0274f800(void* self) {
    return (
        ((static_cast<f64>(static_cast<f32>(
              ((static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u)))))) +
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x8u))))) *
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                           rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x8u)))))))))) >
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(0.5f) * static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))))) *
              static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(0.5f) *
                                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                       rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))))))))
             ? 1u
             : 0u) ^
        0x1u);
}

u32 helper_ai_02980fcc(void* self) {
    u32 loop_val_1 = 0u;
    void* loop_ptr_2 = (reinterpret_cast<u8*>(self) + 0x5cu);
    while (true) {
        u32 loop_val_3 = loop_val_1;
        void* loop_ptr_4 = loop_ptr_2;
        void* loop_ptr_5 = loop_ptr_2;
        u32 loop_exit_6 = 0u;
        while (true) {
            if (static_cast<u32>(
                    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(loop_ptr_5, 0x0u)), 0x0u)) ==
                static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
                return loop_val_3;
            }
            if (static_cast<s32>((loop_val_3 + 0x1u)) < 2) {
                if ((loop_val_3 + 0x1u) >= 2u) {
                    loop_val_3 = (loop_val_3 + 0x1u);
                    loop_ptr_4 = (reinterpret_cast<u8*>(loop_ptr_4) + 0x158u);
                    loop_ptr_5 = (reinterpret_cast<u8*>(self) + 0x5cu);
                    continue;
                } else {
                    loop_val_3 = (loop_val_3 + 0x1u);
                    loop_ptr_4 = (reinterpret_cast<u8*>(loop_ptr_4) + 0x158u);
                    loop_exit_6 = 1u;
                    break;
                }
            } else {
                loop_val_3 = (loop_val_3 + 0x1u);
                loop_ptr_4 = (reinterpret_cast<u8*>(loop_ptr_4) + 0x158u);
                loop_exit_6 = 2u;
                break;
            }
        }
        if (loop_exit_6 == 1u) {
            loop_val_1 = loop_val_3;
            loop_ptr_2 = loop_ptr_4;
            continue;
        } else {
            loop_val_1 = loop_val_3;
            loop_ptr_2 = loop_ptr_4;
            break;
        }
    }
    return 2u;
}

u32 helper_ai_0274f360(void* self) {
    return (
        (static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(
                       fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                   static_cast<f64>(static_cast<f32>(
                       fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u))))) *
               static_cast<f64>(static_cast<f32>(
                   static_cast<f64>(static_cast<f32>(
                       fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                   static_cast<f64>(static_cast<f32>(
                       fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u)))))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x8u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                          rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x8u)))))))))) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))) *
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_02912fac(void* self) {
    const f32 fres_1 = botw::abi::call<f32>(0x02912eb4u, self);
    return (((static_cast<f64>(fres_1) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_024d74e4(void* self) {
    const f32 fres_1 = botw::abi::call<f32>(0x024d7420u, self);
    return ((static_cast<f64>(fres_1) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))
                ? 1u
                : 0u);
}

u32 helper_ai_027d1dec(u32 self, u32 param_b, f32 fparam_1) {
    if (!(static_cast<f64>(fparam_1) > static_cast<f64>(0.0f))) {
        return (((static_cast<s32>(param_b) > static_cast<s32>(self)) ? 1u : 0u) ^ 0x1u);
    } else {
        return (((static_cast<s32>(self) > static_cast<s32>(param_b)) ? 1u : 0u) ^ 0x1u);
    }
}

u32 helper_ai_027f3bbc(void* self, u32 param_b) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u)) == 0u) {
        return (((static_cast<s32>(param_b) < 2) ? 1u : 0u) ^ 0x1u);
    } else {
        return (((static_cast<s32>(param_b) < 3) ? 1u : 0u) ^ 0x1u);
    }
}

u32 helper_ai_026847ec(void* self) {
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x168u)), 0x0u))) >= 0) {
        return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u))) >
                  static_cast<f64>(1.1920929e-07f))
                     ? 1u
                     : 0u) ^
                0x1u);
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0252ebf0u, self);
        return res_1;
    }
}

u32 helper_ai_02974438(void* self) {
    u32 val_1 = 0u;
    if (!((static_cast<u32>(fieldAt<u8>(self, 0x34u)) & 0x1u) == 0u)) {
        val_1 = (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x38u))) >
                   static_cast<f64>(0.0f))
                      ? 1u
                      : 0u) ^
                 0x1u);
    }
    return val_1;
}

u32 helper_ai_0273f280(void* self, f32 fparam_1) {
    return (
        (static_cast<f64>(fparam_1) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) +
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_0273f77c(void* self, f32 fparam_1) {
    return (
        (static_cast<f64>(fparam_1) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) +
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_024d8f1c(void* self) {
    return (
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x68u))) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) *
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_024d8ff0(void* self) {
    return (
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x68u))) >
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) *
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_024d9448(void* self) {
    return (
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x68u))) <
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))) *
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))))
            ? 1u
            : 0u);
}

u32 helper_ai_024d9484(void* self) {
    return (
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x68u))) <
         static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) *
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))))
            ? 1u
            : 0u);
}
BOTW_EXPORT(0x026358c4, &helper_ai_026358c4);
BOTW_EXPORT(0x025098a4, &helper_ai_025098a4);
BOTW_EXPORT(0x0274ee78, &helper_ai_0274ee78);
BOTW_EXPORT(0x0255bb40, &helper_ai_0255bb40);
BOTW_EXPORT(0x02745214, &helper_ai_02745214);
BOTW_EXPORT(0x02508230, &helper_ai_02508230);
BOTW_EXPORT(0x0261e190, &helper_ai_0261e190);
BOTW_EXPORT(0x0265c07c, &helper_ai_0265c07c);
BOTW_EXPORT(0x0291e618, &helper_ai_0291e618);
BOTW_EXPORT(0x02905924, &helper_ai_02905924);
BOTW_EXPORT(0x02508544, &helper_ai_02508544);
BOTW_EXPORT(0x025c31b8, &helper_ai_025c31b8);
BOTW_EXPORT(0x025395e8, &helper_ai_025395e8);
BOTW_EXPORT(0x025b91a0, &helper_ai_025b91a0);
BOTW_EXPORT(0x027893e8, &helper_ai_027893e8);
BOTW_EXPORT(0x02797538, &helper_ai_02797538);
BOTW_EXPORT(0x02753638, &helper_ai_02753638);
BOTW_EXPORT(0x026e0008, &helper_ai_026e0008);
BOTW_EXPORT(0x02655350, &helper_ai_02655350);
BOTW_EXPORT(0x0279b798, &helper_ai_0279b798);
BOTW_EXPORT(0x027c1384, &helper_ai_027c1384);
BOTW_EXPORT(0x0273d394, &helper_ai_0273d394);
BOTW_EXPORT(0x0255c060, &helper_ai_0255c060);
BOTW_EXPORT(0x026ca800, &helper_ai_026ca800);
BOTW_EXPORT(0x0274b998, &helper_ai_0274b998);
BOTW_EXPORT(0x0263a314, &helper_ai_0263a314);
BOTW_EXPORT(0x027f6b70, &helper_ai_027f6b70);
BOTW_EXPORT(0x025ee570, &helper_ai_025ee570);
BOTW_EXPORT(0x0291ed24, &helper_ai_0291ed24);
BOTW_EXPORT(0x024ef114, &helper_ai_024ef114);
BOTW_EXPORT(0x0276ad94, &helper_ai_0276ad94);
BOTW_EXPORT(0x0276e530, &helper_ai_0276e530);
BOTW_EXPORT(0x025f0560, &helper_ai_025f0560);
BOTW_EXPORT(0x028060cc, &helper_ai_028060cc);
BOTW_EXPORT(0x025f3d90, &helper_ai_025f3d90);
BOTW_EXPORT(0x025f839c, &helper_ai_025f839c);
BOTW_EXPORT(0x025b4234, &helper_ai_025b4234);
BOTW_EXPORT(0x0286d0c8, &helper_ai_0286d0c8);
BOTW_EXPORT(0x0288f1b4, &helper_ai_0288f1b4);
BOTW_EXPORT(0x027f3f30, &helper_ai_027f3f30);
BOTW_EXPORT(0x025f6dfc, &helper_ai_025f6dfc);
BOTW_EXPORT(0x027d3db8, &helper_ai_027d3db8);
BOTW_EXPORT(0x025d8d40, &helper_ai_025d8d40);
BOTW_EXPORT(0x025d8f40, &helper_ai_025d8f40);
BOTW_EXPORT(0x025db140, &helper_ai_025db140);
BOTW_EXPORT(0x0265da70, &helper_ai_0265da70);
BOTW_EXPORT(0x02824aec, &helper_ai_02824aec);
BOTW_EXPORT(0x0283df74, &helper_ai_0283df74);
BOTW_EXPORT(0x027476f8, &helper_ai_027476f8);
BOTW_EXPORT(0x0259a200, &helper_ai_0259a200);
BOTW_EXPORT(0x025a78dc, &helper_ai_025a78dc);
BOTW_EXPORT(0x025db280, &helper_ai_025db280);
BOTW_EXPORT(0x02806e78, &helper_ai_02806e78);
BOTW_EXPORT(0x024e72d0, &helper_ai_024e72d0);
BOTW_EXPORT(0x026fb6e0, &helper_ai_026fb6e0);
BOTW_EXPORT(0x0298cd1c, &helper_ai_0298cd1c);
BOTW_EXPORT(0x02613554, &helper_ai_02613554);
BOTW_EXPORT(0x02877214, &helper_ai_02877214);
BOTW_EXPORT(0x025bfc88, &helper_ai_025bfc88);
BOTW_EXPORT(0x0270971c, &helper_ai_0270971c);
BOTW_EXPORT(0x0276af68, &helper_ai_0276af68);
BOTW_EXPORT(0x02947de0, &helper_ai_02947de0);
BOTW_EXPORT(0x0273d2a4, &helper_ai_0273d2a4);
BOTW_EXPORT(0x024e6bd8, &helper_ai_024e6bd8);
BOTW_EXPORT(0x024edf80, &helper_ai_024edf80);
BOTW_EXPORT(0x024e4e44, &helper_ai_024e4e44);
BOTW_EXPORT(0x024e77d0, &helper_ai_024e77d0);
BOTW_EXPORT(0x0273ca68, &helper_ai_0273ca68);
BOTW_EXPORT(0x0273ce24, &helper_ai_0273ce24);
BOTW_EXPORT(0x024e6cd4, &helper_ai_024e6cd4);
BOTW_EXPORT(0x027909d8, &helper_ai_027909d8);
BOTW_EXPORT(0x0285843c, &helper_ai_0285843c);
BOTW_EXPORT(0x02517d2c, &helper_ai_02517d2c);
BOTW_EXPORT(0x0251994c, &helper_ai_0251994c);
BOTW_EXPORT(0x025b90c8, &helper_ai_025b90c8);
BOTW_EXPORT(0x025c8a60, &helper_ai_025c8a60);
BOTW_EXPORT(0x026ade14, &helper_ai_026ade14);
BOTW_EXPORT(0x025f3874, &helper_ai_025f3874);
BOTW_EXPORT(0x0272ba04, &helper_ai_0272ba04);
BOTW_EXPORT(0x029360b0, &helper_ai_029360b0);
BOTW_EXPORT(0x025a4030, &helper_ai_025a4030);
BOTW_EXPORT(0x025a5e48, &helper_ai_025a5e48);
BOTW_EXPORT(0x025fb5e8, &helper_ai_025fb5e8);
BOTW_EXPORT(0x0327acc8, &helper_ai_0327acc8);
BOTW_EXPORT(0x024ef720, &helper_ai_024ef720);
BOTW_EXPORT(0x024f0684, &helper_ai_024f0684);
BOTW_EXPORT(0x02650df0, &helper_ai_02650df0);
BOTW_EXPORT(0x0272ee28, &helper_ai_0272ee28);
BOTW_EXPORT(0x0277f83c, &helper_ai_0277f83c);
BOTW_EXPORT(0x024eee4c, &helper_ai_024eee4c);
BOTW_EXPORT(0x027479d8, &helper_ai_027479d8);
BOTW_EXPORT(0x0278cd70, &helper_ai_0278cd70);
BOTW_EXPORT(0x02845148, &helper_ai_02845148);
BOTW_EXPORT(0x028d07f0, &helper_ai_028d07f0);
BOTW_EXPORT(0x032c356c, &helper_ai_032c356c);
BOTW_EXPORT(0x027702d4, &helper_ai_027702d4);
BOTW_EXPORT(0x0277a9a8, &helper_ai_0277a9a8);
BOTW_EXPORT(0x02802e8c, &helper_ai_02802e8c);
BOTW_EXPORT(0x02517228, &helper_ai_02517228);
BOTW_EXPORT(0x02519660, &helper_ai_02519660);
BOTW_EXPORT(0x025e2874, &helper_ai_025e2874);
BOTW_EXPORT(0x02616938, &helper_ai_02616938);
BOTW_EXPORT(0x026169f0, &helper_ai_026169f0);
BOTW_EXPORT(0x02616b64, &helper_ai_02616b64);
BOTW_EXPORT(0x0265513c, &helper_ai_0265513c);
BOTW_EXPORT(0x026c663c, &helper_ai_026c663c);
BOTW_EXPORT(0x027ad758, &helper_ai_027ad758);
BOTW_EXPORT(0x027f2c24, &helper_ai_027f2c24);
BOTW_EXPORT(0x02539890, &helper_ai_02539890);
BOTW_EXPORT(0x0258f74c, &helper_ai_0258f74c);
BOTW_EXPORT(0x026c46b4, &helper_ai_026c46b4);
BOTW_EXPORT(0x0272eb1c, &helper_ai_0272eb1c);
BOTW_EXPORT(0x024e1edc, &helper_ai_024e1edc);
BOTW_EXPORT(0x02750b10, &helper_ai_02750b10);
BOTW_EXPORT(0x02936000, &helper_ai_02936000);
BOTW_EXPORT(0x0327c030, &helper_ai_0327c030);
BOTW_EXPORT(0x026f9998, &helper_ai_026f9998);
BOTW_EXPORT(0x024e6b30, &helper_ai_024e6b30);
BOTW_EXPORT(0x024e88a4, &helper_ai_024e88a4);
BOTW_EXPORT(0x0271dea8, &helper_ai_0271dea8);
BOTW_EXPORT(0x0273d88c, &helper_ai_0273d88c);
BOTW_EXPORT(0x027f2514, &helper_ai_027f2514);
BOTW_EXPORT(0x0269e0f8, &helper_ai_0269e0f8);
BOTW_EXPORT(0x0290d098, &helper_ai_0290d098);
BOTW_EXPORT(0x025319dc, &helper_ai_025319dc);
BOTW_EXPORT(0x0287c78c, &helper_ai_0287c78c);
BOTW_EXPORT(0x0287c82c, &helper_ai_0287c82c);
BOTW_EXPORT(0x02744f64, &helper_ai_02744f64);
BOTW_EXPORT(0x0252b12c, &helper_ai_0252b12c);
BOTW_EXPORT(0x026f80ac, &helper_ai_026f80ac);
BOTW_EXPORT(0x0290bf54, &helper_ai_0290bf54);
BOTW_EXPORT(0x0290f658, &helper_ai_0290f658);
BOTW_EXPORT(0x0292aa64, &helper_ai_0292aa64);
BOTW_EXPORT(0x0298c9cc, &helper_ai_0298c9cc);
BOTW_EXPORT(0x027789b8, &helper_ai_027789b8);
BOTW_EXPORT(0x0259eb78, &helper_ai_0259eb78);
BOTW_EXPORT(0x0261bcf4, &helper_ai_0261bcf4);
BOTW_EXPORT(0x0261beb8, &helper_ai_0261beb8);
BOTW_EXPORT(0x0298d90c, &helper_ai_0298d90c);
BOTW_EXPORT(0x0277af30, &helper_ai_0277af30);
BOTW_EXPORT(0x027f750c, &helper_ai_027f750c);
BOTW_EXPORT(0x02805dc8, &helper_ai_02805dc8);
BOTW_EXPORT(0x0273abf8, &helper_ai_0273abf8);
BOTW_EXPORT(0x02966644, &helper_ai_02966644);
BOTW_EXPORT(0x0250951c, &helper_ai_0250951c);
BOTW_EXPORT(0x0252ed94, &helper_ai_0252ed94);
BOTW_EXPORT(0x026241f4, &helper_ai_026241f4);
BOTW_EXPORT(0x026d72bc, &helper_ai_026d72bc);
BOTW_EXPORT(0x026e30b0, &helper_ai_026e30b0);
BOTW_EXPORT(0x028563a4, &helper_ai_028563a4);
BOTW_EXPORT(0x0285b3e8, &helper_ai_0285b3e8);
BOTW_EXPORT(0x02729cf0, &helper_ai_02729cf0);
BOTW_EXPORT(0x0272a47c, &helper_ai_0272a47c);
BOTW_EXPORT(0x0277aeb8, &helper_ai_0277aeb8);
BOTW_EXPORT(0x0290ccfc, &helper_ai_0290ccfc);
BOTW_EXPORT(0x0273ab84, &helper_ai_0273ab84);
BOTW_EXPORT(0x02747f98, &helper_ai_02747f98);
BOTW_EXPORT(0x025197a8, &helper_ai_025197a8);
BOTW_EXPORT(0x02565d70, &helper_ai_02565d70);
BOTW_EXPORT(0x0260ee5c, &helper_ai_0260ee5c);
BOTW_EXPORT(0x026c74e4, &helper_ai_026c74e4);
BOTW_EXPORT(0x02749510, &helper_ai_02749510);
BOTW_EXPORT(0x028d0d60, &helper_ai_028d0d60);
BOTW_EXPORT(0x02965af4, &helper_ai_02965af4);
BOTW_EXPORT(0x024dfce8, &helper_ai_024dfce8);
BOTW_EXPORT(0x0261d500, &helper_ai_0261d500);
BOTW_EXPORT(0x02627ab0, &helper_ai_02627ab0);
BOTW_EXPORT(0x027484b4, &helper_ai_027484b4);
BOTW_EXPORT(0x02749580, &helper_ai_02749580);
BOTW_EXPORT(0x02790ab4, &helper_ai_02790ab4);
BOTW_EXPORT(0x027c0ab4, &helper_ai_027c0ab4);
BOTW_EXPORT(0x02784e70, &helper_ai_02784e70);
BOTW_EXPORT(0x0279ac0c, &helper_ai_0279ac0c);
BOTW_EXPORT(0x02742910, &helper_ai_02742910);
BOTW_EXPORT(0x028d0c2c, &helper_ai_028d0c2c);
BOTW_EXPORT(0x02784bd4, &helper_ai_02784bd4);
BOTW_EXPORT(0x02967594, &helper_ai_02967594);
BOTW_EXPORT(0x0296786c, &helper_ai_0296786c);
BOTW_EXPORT(0x025c5b80, &helper_ai_025c5b80);
BOTW_EXPORT(0x029678cc, &helper_ai_029678cc);
BOTW_EXPORT(0x02613b98, &helper_ai_02613b98);
BOTW_EXPORT(0x02714bb0, &helper_ai_02714bb0);
BOTW_EXPORT(0x0274f800, &helper_ai_0274f800);
BOTW_EXPORT(0x02980fcc, &helper_ai_02980fcc);
BOTW_EXPORT(0x0274f360, &helper_ai_0274f360);
BOTW_EXPORT(0x02912fac, &helper_ai_02912fac);
BOTW_EXPORT(0x024d74e4, &helper_ai_024d74e4);
BOTW_EXPORT(0x027d1dec, &helper_ai_027d1dec);
BOTW_EXPORT(0x027f3bbc, &helper_ai_027f3bbc);
BOTW_EXPORT(0x026847ec, &helper_ai_026847ec);
BOTW_EXPORT(0x02974438, &helper_ai_02974438);
BOTW_EXPORT(0x0273f280, &helper_ai_0273f280);
BOTW_EXPORT(0x0273f77c, &helper_ai_0273f77c);
BOTW_EXPORT(0x024d8f1c, &helper_ai_024d8f1c);
BOTW_EXPORT(0x024d8ff0, &helper_ai_024d8ff0);
BOTW_EXPORT(0x024d9448, &helper_ai_024d9448);
BOTW_EXPORT(0x024d9484, &helper_ai_024d9484);

} // namespace uking::ai
