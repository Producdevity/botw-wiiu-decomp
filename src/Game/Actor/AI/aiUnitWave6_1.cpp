// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_ai_027d8a18(void* self, void* param_b, void* param_c, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x8u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_2;
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_9;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_7);
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_15) - static_cast<f64>(ftmp_13)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_16) - static_cast<f64>(ftmp_14)));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    f32 fval_27 = static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7));
    f32 fval_28 = ftmp_17;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                       static_cast<f64>(ftmp_7)))))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_19 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                            static_cast<f64>(ftmp_7))))))))))) *
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                            static_cast<f64>(ftmp_7))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                                static_cast<f64>(ftmp_7))) *
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                                static_cast<f64>(ftmp_7))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_21 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                            static_cast<f64>(ftmp_7))))))))))) *
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                            static_cast<f64>(ftmp_7))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                                static_cast<f64>(ftmp_7))) *
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                                static_cast<f64>(ftmp_7))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_22 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                            static_cast<f64>(ftmp_7))))))))))) *
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                            static_cast<f64>(ftmp_7))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                                static_cast<f64>(ftmp_7))) *
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_11) -
                                                                static_cast<f64>(ftmp_7))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(ftmp_17) * static_cast<f64>(ftmp_17)) +
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_7))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_21);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_22);
        const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_19);
        fval_27 = ftmp_19;
        fval_28 = ftmp_25;
    }
    if (!(!(static_cast<f64>(fval_28) == static_cast<f64>(0.0f)))) {
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) ==
                static_cast<f64>(0.0f)))) {
            if (!(!(static_cast<f64>(fval_27) == static_cast<f64>(0.0f)))) {
                const f32 ftmp_29 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df4u>());
                const f32 ftmp_31 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df8u>());
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_29);
                const f32 ftmp_35 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dfcu>());
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_31);
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_35);
            }
        }
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485d38u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485d38u>() = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const f32 ftmp_40 = static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>());
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_40);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_40);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_40);
    f32 loop_fval_42 = 0.0f;
    f32 loop_fval_43 = 0.0f;
    f32 loop_fval_44 = 0.785398185f;
    f32 out_fval_46 = 0.0f;
    u32 loop_exit_47 = 0u;
    while (true) {
        const f32 ftmp_48 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_48);
        const f32 ftmp_52 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_50);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_52);
        botw::abi::call<void>(0x037ce568u, local_buf.ptr(), static_cast<f32>(loop_fval_43));
        const u32 tmp_54 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const f32 ftmp_63 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
              static_cast<f64>(fparam_1)) +
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u)))));
        const f32 ftmp_65 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(fparam_1))) +
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))));
        const f32 ftmp_66 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(fparam_1))) +
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_65);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_66);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_63);
        const u32 res_67 = botw::abi::call<u32>(
            0x02b680ecu, tmp_54, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), local_buf.ptr(),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u), 0xffffffffu, static_cast<f32>(-1.0f));
        if (res_67 == 0u) {
            f32 fval_68 = 0.0f;
            if (static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 param_c, 0x8u)))))))))) > static_cast<f64>(0.0f)) {
                fval_68 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(param_c, 0x0u))))) *
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(param_c, 0x0u)))))) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(param_c, 0x8u))))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(param_c, 0x8u))))))))))))) *
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(param_c, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(param_c, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(param_c, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(param_c, 0x8u))))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                       static_cast<f64>(
                                           static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u)))))) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                          static_cast<f64>(
                                              static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(param_c, 0x8u))))))))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(param_c, 0x0u))))) *
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(param_c, 0x0u)))))) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(param_c, 0x8u))))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(param_c, 0x8u))))))))))))) *
                            static_cast<f64>(0.5f))))) *
                    static_cast<f64>(static_cast<f32>((
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u)))))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u)))))))))));
            } else {
                fval_68 = static_cast<f32>(
                    static_cast<f64>(0.0f) *
                    static_cast<f64>(static_cast<f32>((
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u)))))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u)))))))))));
            }
            if (!(static_cast<f64>(loop_fval_42) < static_cast<f64>(fval_68))) {
                if (!(static_cast<f64>(std::fabs(static_cast<f32>(
                          static_cast<f64>(loop_fval_43) + static_cast<f64>(loop_fval_44)))) >
                      static_cast<f64>(3.14159274f))) {
                    loop_fval_43 = static_cast<f32>(static_cast<f64>(loop_fval_43) +
                                                    static_cast<f64>(loop_fval_44));
                    loop_fval_44 = (-(static_cast<f32>(
                        static_cast<f64>(((loop_fval_44 >= 0.0) ? static_cast<f64>(1.0f)
                                                                : static_cast<f64>(-1.0f))) *
                        static_cast<f64>(
                            static_cast<f32>(static_cast<f64>(std::fabs(loop_fval_44)) +
                                             static_cast<f64>(0.785398185f))))));
                    continue;
                } else {
                    loop_fval_43 = static_cast<f32>(static_cast<f64>(loop_fval_43) +
                                                    static_cast<f64>(loop_fval_44));
                    loop_fval_44 = (-(static_cast<f32>(
                        static_cast<f64>(((loop_fval_44 >= 0.0) ? static_cast<f64>(1.0f)
                                                                : static_cast<f64>(-1.0f))) *
                        static_cast<f64>(
                            static_cast<f32>(static_cast<f64>(std::fabs(loop_fval_44)) +
                                             static_cast<f64>(0.785398185f))))));
                    out_fval_46 = std::fabs(loop_fval_44);
                    loop_exit_47 = 1u;
                    break;
                }
            } else {
                const f32 ftmp_73 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
                const f32 ftmp_81 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
                const f32 ftmp_83 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_83);
                fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_73);
                fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_81);
                if (res_67 != 0u) {
                    loop_fval_42 = fval_68;
                    out_fval_46 = ftmp_83;
                    loop_exit_47 = 2u;
                    break;
                } else {
                    if (!(static_cast<f64>(std::fabs(static_cast<f32>(
                              static_cast<f64>(loop_fval_43) + static_cast<f64>(loop_fval_44)))) >
                          static_cast<f64>(3.14159274f))) {
                        loop_fval_42 = fval_68;
                        loop_fval_43 = static_cast<f32>(static_cast<f64>(loop_fval_43) +
                                                        static_cast<f64>(loop_fval_44));
                        loop_fval_44 = (-(static_cast<f32>(
                            static_cast<f64>(((loop_fval_44 >= 0.0) ? static_cast<f64>(1.0f)
                                                                    : static_cast<f64>(-1.0f))) *
                            static_cast<f64>(
                                static_cast<f32>(static_cast<f64>(std::fabs(loop_fval_44)) +
                                                 static_cast<f64>(0.785398185f))))));
                        continue;
                    } else {
                        loop_fval_42 = fval_68;
                        loop_fval_43 = static_cast<f32>(static_cast<f64>(loop_fval_43) +
                                                        static_cast<f64>(loop_fval_44));
                        loop_fval_44 = (-(static_cast<f32>(
                            static_cast<f64>(((loop_fval_44 >= 0.0) ? static_cast<f64>(1.0f)
                                                                    : static_cast<f64>(-1.0f))) *
                            static_cast<f64>(
                                static_cast<f32>(static_cast<f64>(std::fabs(loop_fval_44)) +
                                                 static_cast<f64>(0.785398185f))))));
                        out_fval_46 = std::fabs(loop_fval_44);
                        loop_exit_47 = 1u;
                        break;
                    }
                }
            }
        } else {
            if (!(static_cast<f64>(loop_fval_42) < static_cast<f64>(fparam_1))) {
                if (!(static_cast<f64>(std::fabs(static_cast<f32>(
                          static_cast<f64>(loop_fval_43) + static_cast<f64>(loop_fval_44)))) >
                      static_cast<f64>(3.14159274f))) {
                    loop_fval_43 = static_cast<f32>(static_cast<f64>(loop_fval_43) +
                                                    static_cast<f64>(loop_fval_44));
                    loop_fval_44 = (-(static_cast<f32>(
                        static_cast<f64>(((loop_fval_44 >= 0.0) ? static_cast<f64>(1.0f)
                                                                : static_cast<f64>(-1.0f))) *
                        static_cast<f64>(
                            static_cast<f32>(static_cast<f64>(std::fabs(loop_fval_44)) +
                                             static_cast<f64>(0.785398185f))))));
                    continue;
                } else {
                    loop_fval_43 = static_cast<f32>(static_cast<f64>(loop_fval_43) +
                                                    static_cast<f64>(loop_fval_44));
                    loop_fval_44 = (-(static_cast<f32>(
                        static_cast<f64>(((loop_fval_44 >= 0.0) ? static_cast<f64>(1.0f)
                                                                : static_cast<f64>(-1.0f))) *
                        static_cast<f64>(
                            static_cast<f32>(static_cast<f64>(std::fabs(loop_fval_44)) +
                                             static_cast<f64>(0.785398185f))))));
                    out_fval_46 = std::fabs(loop_fval_44);
                    loop_exit_47 = 1u;
                    break;
                }
            } else {
                const f32 ftmp_85 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                const f32 ftmp_87 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_85);
                fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_87);
                fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_89);
                if (res_67 != 0u) {
                    loop_fval_42 = fparam_1;
                    out_fval_46 = ftmp_85;
                    loop_exit_47 = 2u;
                    break;
                } else {
                    if (!(static_cast<f64>(std::fabs(static_cast<f32>(
                              static_cast<f64>(loop_fval_43) + static_cast<f64>(loop_fval_44)))) >
                          static_cast<f64>(3.14159274f))) {
                        loop_fval_42 = fparam_1;
                        loop_fval_43 = static_cast<f32>(static_cast<f64>(loop_fval_43) +
                                                        static_cast<f64>(loop_fval_44));
                        loop_fval_44 = (-(static_cast<f32>(
                            static_cast<f64>(((loop_fval_44 >= 0.0) ? static_cast<f64>(1.0f)
                                                                    : static_cast<f64>(-1.0f))) *
                            static_cast<f64>(
                                static_cast<f32>(static_cast<f64>(std::fabs(loop_fval_44)) +
                                                 static_cast<f64>(0.785398185f))))));
                        continue;
                    } else {
                        loop_fval_42 = fparam_1;
                        loop_fval_43 = static_cast<f32>(static_cast<f64>(loop_fval_43) +
                                                        static_cast<f64>(loop_fval_44));
                        loop_fval_44 = (-(static_cast<f32>(
                            static_cast<f64>(((loop_fval_44 >= 0.0) ? static_cast<f64>(1.0f)
                                                                    : static_cast<f64>(-1.0f))) *
                            static_cast<f64>(
                                static_cast<f32>(static_cast<f64>(std::fabs(loop_fval_44)) +
                                                 static_cast<f64>(0.785398185f))))));
                        out_fval_46 = std::fabs(loop_fval_44);
                        loop_exit_47 = 1u;
                        break;
                    }
                }
            }
        }
    }
    if (loop_exit_47 == 1u) {
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) ==
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))))) {
            const f32 ftmp_93 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
            const f32 ftmp_95 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_95);
            const f32 ftmp_97 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_93);
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_97);
        } else {
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) ==
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))))) {
                const f32 ftmp_101 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
                const f32 ftmp_105 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
                fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_105);
                const f32 ftmp_107 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
                fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_101);
                fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_107);
            } else {
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) ==
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) {
                    const f32 ftmp_109 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                    const f32 ftmp_111 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                    const f32 ftmp_113 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_113);
                    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_111);
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_109);
                } else {
                    const f32 ftmp_117 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
                    const f32 ftmp_121 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
                    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_121);
                    const f32 ftmp_123 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
                    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_117);
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_123);
                }
            }
        }
        return;
    } else {
        if (!(static_cast<f64>(out_fval_46) == static_cast<f64>(out_fval_46))) {
            const f32 ftmp_125 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
            const f32 ftmp_127 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_127);
            const f32 ftmp_129 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_125);
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_129);
        } else {
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) ==
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))))) {
                const f32 ftmp_131 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
                const f32 ftmp_135 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
                fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_135);
                const f32 ftmp_137 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
                fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_131);
                fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_137);
            } else {
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) ==
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) {
                    const f32 ftmp_139 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                    const f32 ftmp_141 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_141);
                    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_139);
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(out_fval_46);
                } else {
                    const f32 ftmp_143 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
                    const f32 ftmp_147 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
                    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_147);
                    const f32 ftmp_149 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
                    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_143);
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_149);
                }
            }
        }
        return;
    }
}

void helper_ai_02846674(void* self) {
    botw::GuestLocal<LocalStorage<0xb4u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) == 0u)) {
        void* ptr_val_69 = nullptr;
        f32 fval_70 = 0.0f;
        f32 fval_71 = 0.0f;
        if (static_cast<s32>(static_cast<u32>(static_cast<s32>(
                static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x44u)))))) != 1) {
            u32 val_16 = static_cast<u32>(fieldAt<be<u32>>(self, 0x34u));
            void* ptr_val_17 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            f32 fval_18 = 0.0f;
            if (!(static_cast<u32>(static_cast<s32>(
                      static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x44u))))) != 0u)) {
                const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x34u));
                auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu));
                const f64 ftmp_5 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(
                    static_cast<s32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu))))));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                    static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_5)));
                const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_7 ^ 0x80000000u);
                u32 val_9 = tmp_7;
                if (!(static_cast<f64>(static_cast<f32>(
                          (static_cast<f64>(
                               static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                           static_cast<f64>(4503601774854144.0)))) == static_cast<f64>(ftmp_3))) {
                    u32 val_8 = tmp_7;
                    if (!(!(static_cast<f64>(ftmp_3) < static_cast<f64>(0.0f)))) {
                        val_8 = (tmp_7 + 0xffffffffu);
                    }
                    val_9 = val_8;
                }
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_9 ^ 0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                val_16 = tmp_1;
                ptr_val_17 = tmp_2;
                fval_18 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)));
            }
            botw::abi::call<void>(0x0314e300u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  val_16);
            botw::abi::call<void>(0x0314e300u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)));
            const f32 ftmp_25 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
            const f32 ftmp_29 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
            const f32 ftmp_30 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_29);
            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_30);
            const u32 tmp_31 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_25);
            const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
            const u32 tmp_33 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_31;
            fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_33;
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_32;
            const f32 fres_34 =
                botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
            ptr_val_69 = ptr_val_17;
            fval_70 = fval_18;
            fval_71 = fres_34;
        } else {
            const u32 tmp_35 = static_cast<u32>(fieldAt<be<u32>>(self, 0x34u));
            auto* tmp_37 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu));
            const f64 ftmp_40 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(
                static_cast<s32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu))))));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_40)));
            const u32 tmp_42 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_42 ^ 0x80000000u);
            u32 val_44 = tmp_42;
            if (!(static_cast<f64>(static_cast<f32>(
                      (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                       static_cast<f64>(4503601774854144.0)))) == static_cast<f64>(ftmp_38))) {
                u32 val_43 = tmp_42;
                if (!(static_cast<f64>(ftmp_38) < static_cast<f64>(0.0f))) {
                    val_43 = (tmp_42 + 0x1u);
                }
                val_44 = val_43;
            }
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_44 ^ 0x80000000u);
            const f32 ftmp_51 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            botw::abi::call<void>(0x0314e300u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  tmp_35);
            botw::abi::call<void>(0x0314e300u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)));
            const f32 ftmp_59 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
            const f32 ftmp_63 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
            const f32 ftmp_64 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_59);
            const u32 tmp_65 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_63);
            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_64);
            const u32 tmp_66 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
            const u32 tmp_67 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_66;
            fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_67;
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_65;
            const f32 fres_68 =
                botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
            ptr_val_69 = tmp_37;
            fval_70 = ftmp_51;
            fval_71 = fres_68;
        }
        if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_69, 0x3b8u)) == 0u) {
            const f32 ftmp_77 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x204u));
            const f32 ftmp_79 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x224u));
            const f32 ftmp_81 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x214u));
            const f32 ftmp_83 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_83);
            const f32 ftmp_85 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_81);
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_77);
            const f32 ftmp_87 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            const f32 ftmp_88 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
            const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
            const f32 ftmp_90 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_79) - static_cast<f64>(ftmp_85)));
            const u32 tmp_91 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_87) - static_cast<f64>(ftmp_89)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_88) - static_cast<f64>(ftmp_90)));
            const u32 tmp_92 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
            const u32 tmp_93 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_92;
            fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_93;
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_91;
            const f32 fres_94 =
                botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
            if (static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(fres_94) / static_cast<f64>(fval_71))) <
                static_cast<f64>(0.0f)) {
                if (static_cast<u32>(static_cast<s32>(
                        static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x44u))))) != 0u) {
                    f32 fval_95 = fval_70;
                    if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(
                              static_cast<u32>(fieldAt<u8>(self, 0x44u)))))) != 1)) {
                        fval_95 =
                            static_cast<f32>(static_cast<f64>(fval_70) - static_cast<f64>(0.0f));
                    }
                    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(fval_95);
                } else {
                    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(
                        static_cast<f32>(static_cast<f64>(fval_70) + static_cast<f64>(0.0f)));
                }
            } else {
                f32 fval_98 =
                    static_cast<f32>(static_cast<f64>(fres_94) / static_cast<f64>(fval_71));
                if (!(!(static_cast<f64>(static_cast<f32>(static_cast<f64>(fres_94) /
                                                          static_cast<f64>(fval_71))) >
                        static_cast<f64>(1.0f)))) {
                    fval_98 = 1.0f;
                }
                if (static_cast<u32>(static_cast<s32>(
                        static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x44u))))) != 0u) {
                    f32 fval_99 = fval_70;
                    if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(
                              static_cast<u32>(fieldAt<u8>(self, 0x44u)))))) != 1)) {
                        fval_99 =
                            static_cast<f32>(static_cast<f64>(fval_70) - static_cast<f64>(fval_98));
                    }
                    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(fval_99);
                } else {
                    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(
                        static_cast<f32>(static_cast<f64>(fval_70) + static_cast<f64>(fval_98)));
                }
            }
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(botw::global_at<gptr<void>, 0x1047c3d8u>()), 0xf0u)) != 0u) {
                const u32 tmp_102 = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x1047c3d8u>()), 0xf0u));
                botw::abi::call<void>(
                    0x03c7006cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u),
                    static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x204u))),
                    static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x214u))),
                    static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x224u))));
                botw::abi::call<void>(0x034d3d40u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x80u),
                                      tmp_102, (reinterpret_cast<u8*>(ptr_val_69) + 0x3b8u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u));
                botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x80u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u));
                const f32 ftmp_103 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
                const f32 ftmp_105 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu));
                const f32 ftmp_107 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
                const f32 ftmp_108 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_109 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x6cu));
                const f32 ftmp_111 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_103);
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_105);
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_109);
                const f32 ftmp_113 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                const f32 ftmp_114 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_105) - static_cast<f64>(ftmp_111)));
                const u32 tmp_115 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_113) - static_cast<f64>(ftmp_107)));
                fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_114) - static_cast<f64>(ftmp_108)));
                const u32 tmp_116 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
                const u32 tmp_117 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_116;
                fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_117;
                fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_115;
                const f32 fres_118 = botw::abi::call<f32>(
                    0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
                if (!(static_cast<f64>(static_cast<f32>(static_cast<f64>(fres_118) /
                                                        static_cast<f64>(fval_71))) <
                      static_cast<f64>(0.0f))) {
                    f32 fval_119 =
                        static_cast<f32>(static_cast<f64>(fres_118) / static_cast<f64>(fval_71));
                    if (!(!(static_cast<f64>(static_cast<f32>(static_cast<f64>(fres_118) /
                                                              static_cast<f64>(fval_71))) >
                            static_cast<f64>(1.0f)))) {
                        fval_119 = 1.0f;
                    }
                    if (static_cast<u32>(static_cast<s32>(
                            static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x44u))))) != 0u) {
                        f32 fval_120 = fval_70;
                        if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(
                                  static_cast<u32>(fieldAt<u8>(self, 0x44u)))))) != 1)) {
                            fval_120 = static_cast<f32>(static_cast<f64>(fval_70) -
                                                        static_cast<f64>(fval_119));
                        }
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(fval_120);
                    } else {
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(static_cast<f32>(
                            static_cast<f64>(fval_70) + static_cast<f64>(fval_119)));
                    }
                } else {
                    if (static_cast<u32>(static_cast<s32>(
                            static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x44u))))) != 0u) {
                        f32 fval_123 = fval_70;
                        if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(
                                  static_cast<u32>(fieldAt<u8>(self, 0x44u)))))) != 1)) {
                            fval_123 = static_cast<f32>(static_cast<f64>(fval_70) -
                                                        static_cast<f64>(0.0f));
                        }
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(fval_123);
                    } else {
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(
                            static_cast<f32>(static_cast<f64>(fval_70) + static_cast<f64>(0.0f)));
                    }
                }
            } else {
                const f32 ftmp_132 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x204u));
                const f32 ftmp_134 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x224u));
                const f32 ftmp_136 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x214u));
                const f32 ftmp_138 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_69, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_138);
                const f32 ftmp_140 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_136);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_132);
                const f32 ftmp_142 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                const f32 ftmp_143 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
                const f32 ftmp_144 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
                const f32 ftmp_145 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_134) - static_cast<f64>(ftmp_140)));
                const u32 tmp_146 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_142) - static_cast<f64>(ftmp_144)));
                fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_143) - static_cast<f64>(ftmp_145)));
                const u32 tmp_147 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
                const u32 tmp_148 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_147;
                fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_148;
                fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_146;
                const f32 fres_149 = botw::abi::call<f32>(
                    0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
                if (static_cast<f64>(
                        static_cast<f32>(static_cast<f64>(fres_149) / static_cast<f64>(fval_71))) <
                    static_cast<f64>(0.0f)) {
                    if (static_cast<u32>(static_cast<s32>(
                            static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x44u))))) != 0u) {
                        f32 fval_150 = fval_70;
                        if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(
                                  static_cast<u32>(fieldAt<u8>(self, 0x44u)))))) != 1)) {
                            fval_150 = static_cast<f32>(static_cast<f64>(fval_70) -
                                                        static_cast<f64>(0.0f));
                        }
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(fval_150);
                    } else {
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(
                            static_cast<f32>(static_cast<f64>(fval_70) + static_cast<f64>(0.0f)));
                    }
                } else {
                    f32 fval_153 =
                        static_cast<f32>(static_cast<f64>(fres_149) / static_cast<f64>(fval_71));
                    if (!(!(static_cast<f64>(static_cast<f32>(static_cast<f64>(fres_149) /
                                                              static_cast<f64>(fval_71))) >
                            static_cast<f64>(1.0f)))) {
                        fval_153 = 1.0f;
                    }
                    if (static_cast<u32>(static_cast<s32>(
                            static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x44u))))) != 0u) {
                        f32 fval_154 = fval_70;
                        if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(
                                  static_cast<u32>(fieldAt<u8>(self, 0x44u)))))) != 1)) {
                            fval_154 = static_cast<f32>(static_cast<f64>(fval_70) -
                                                        static_cast<f64>(fval_153));
                        }
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(fval_154);
                    } else {
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(static_cast<f32>(
                            static_cast<f64>(fval_70) + static_cast<f64>(fval_153)));
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_02688ffc(void* self) {
    botw::GuestLocal<LocalStorage<0x64u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0u)) {
            if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
                  nullptr)) {
                auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                auto* tmp_2 =
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
                virtualCallThis<void>(self, 0x2cu, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
                const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_3;
                const u32 res_4 = botw::abi::call<u32>(
                    0x03985f28u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x330u)),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = res_4;
                fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = res_4;
                virtualCallThis<void>(self, 0x34u, 2u, (reinterpret_cast<u8*>(self) + 0x30u));
                const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
                const u32 res_7 = botw::abi::call<u32>(
                    0x03985f28u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x330u)),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                const u32 tmp_8 = static_cast<u32>(
                    static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(local_buf.ptr(), 0xcu))));
                fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = res_7;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = res_7;
                if (!(static_cast<s32>(tmp_8) == -1)) {
                    if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(
                              static_cast<s16>(fieldAt<be<s16>>(local_buf.ptr(), 0xeu))))) == -1)) {
                        if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(
                                  fieldAt<be<s16>>(local_buf.ptr(), 0x10u))))) == -1)) {
                            if (!(static_cast<s32>(
                                      static_cast<u32>(static_cast<s32>(static_cast<s16>(
                                          fieldAt<be<s16>>(local_buf.ptr(), 0x12u))))) == -1)) {
                                botw::abi::call<void>(0x037114d0u, tmp_2, 1u);
                                u32 val_9 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u));
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x94u)) <= 1u)) {
                                    val_9 =
                                        (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)) + 0x34u);
                                }
                                botw::abi::call<void>(
                                    0x03718858u, val_9,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u);
                                u32 val_10 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u));
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x94u)) <= 1u)) {
                                    val_10 =
                                        (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)) + 0x34u);
                                }
                                botw::abi::call<void>(
                                    0x03718858u, val_10,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 3u);
                                u32 val_11 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u));
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x94u)) <= 1u)) {
                                    val_11 =
                                        (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)) + 0x34u);
                                }
                                botw::abi::call<void>(0x03717e4cu, val_11);
                                botw::abi::call<void>(0x037114d0u, tmp_2, 0u);
                                botw::abi::call<void>(
                                    0x03718858u, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 3u);
                                botw::abi::call<void>(
                                    0x03718858u, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0u);
                                botw::abi::call<void>(
                                    0x03717e4cu, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)));
                                auto* ptr_res_12 = botw::abi::call<void*>(0x02b62bc8u, tmp_1);
                                if (!(ptr_res_12 == nullptr)) {
                                    const u32 res_13 = virtualCall<u32>(
                                        ptr_res_12, 0x1cu, 26u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
                                    if (!(res_13 == 0u)) {
                                        const u32 tmp_14 = static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x48u));
                                        const u32 tmp_15 = static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x50u));
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_14;
                                        const u32 tmp_16 = static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu));
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_15;
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_16;
                                        const f32 ftmp_17 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
                                        const f32 ftmp_19 = static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) =
                                            static_cast<f32>(ftmp_17);
                                        const u32 tmp_21 = static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                                        const f32 ftmp_22 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                            static_cast<f32>(ftmp_22);
                                        const f32 ftmp_24 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_21;
                                        const u32 tmp_26 = static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                            static_cast<f32>(ftmp_24);
                                        const u32 tmp_27 = static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
                                        const f32 ftmp_28 = static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                                        const f32 ftmp_29 = static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_27;
                                        const f32 ftmp_30 = static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_26;
                                        const f32 ftmp_34 = static_cast<f32>(
                                            static_cast<f64>(ftmp_28) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x34u))));
                                        const f32 ftmp_35 = static_cast<f32>(
                                            static_cast<f64>(ftmp_29) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x38u))));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                                            static_cast<f32>(ftmp_34);
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                                            static_cast<f32>(ftmp_35);
                                        const f32 ftmp_36 = static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                                            static_cast<f32>(0.0f);
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
                                            static_cast<f32>(static_cast<f64>(ftmp_19) -
                                                             static_cast<f64>(ftmp_30)));
                                        if (static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(ftmp_36) *
                                                  static_cast<f64>(ftmp_36)) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>(
                                                         static_cast<f64>(ftmp_19) -
                                                         static_cast<f64>(ftmp_30))) *
                                                     static_cast<f64>(static_cast<f32>(
                                                         static_cast<f64>(ftmp_19) -
                                                         static_cast<f64>(ftmp_30)))))))) >
                                            static_cast<f64>(0.0f)) {
                                            const f32 ftmp_38 = static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(static_cast<f32>((-(
                                                        (static_cast<f64>(static_cast<f32>(
                                                             static_cast<f64>((
                                                                 1.0 /
                                                                 std::sqrt(static_cast<f64>(static_cast<
                                                                                            f32>((
                                                                     (static_cast<f64>(ftmp_36) *
                                                                      static_cast<f64>(ftmp_36)) +
                                                                     static_cast<f64>(static_cast<f32>(
                                                                         static_cast<f64>(
                                                                             static_cast<f32>(
                                                                                 static_cast<f64>(
                                                                                     ftmp_19) -
                                                                                 static_cast<f64>(
                                                                                     ftmp_30))) *
                                                                         static_cast<f64>(static_cast<
                                                                                          f32>(
                                                                             static_cast<f64>(
                                                                                 ftmp_19) -
                                                                             static_cast<f64>(
                                                                                 ftmp_30))))))))))) *
                                                             static_cast<f64>(
                                                                 (1.0 /
                                                                  std::sqrt(static_cast<
                                                                            f64>(static_cast<f32>((
                                                                      (static_cast<f64>(ftmp_36) *
                                                                       static_cast<f64>(ftmp_36)) +
                                                                      static_cast<
                                                                          f64>(static_cast<f32>(
                                                                          static_cast<f64>(
                                                                              static_cast<f32>(
                                                                                  static_cast<f64>(
                                                                                      ftmp_19) -
                                                                                  static_cast<f64>(
                                                                                      ftmp_30))) *
                                                                          static_cast<
                                                                              f64>(static_cast<f32>(
                                                                              static_cast<f64>(
                                                                                  ftmp_19) -
                                                                              static_cast<f64>(
                                                                                  ftmp_30))))))))))))) *
                                                         static_cast<f64>(static_cast<f32>(
                                                             ((static_cast<f64>(ftmp_36) *
                                                               static_cast<f64>(ftmp_36)) +
                                                              static_cast<f64>(static_cast<f32>(
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      static_cast<f64>(ftmp_19) -
                                                                      static_cast<f64>(ftmp_30))) *
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      static_cast<f64>(ftmp_19) -
                                                                      static_cast<f64>(
                                                                          ftmp_30))))))))) -
                                                        static_cast<f64>(3.0f))))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(
                                                            (1.0 /
                                                             std::sqrt(static_cast<f64>(static_cast<
                                                                                        f32>((
                                                                 (static_cast<f64>(ftmp_36) *
                                                                  static_cast<f64>(ftmp_36)) +
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     static_cast<f64>(static_cast<
                                                                                      f32>(
                                                                         static_cast<f64>(ftmp_19) -
                                                                         static_cast<f64>(
                                                                             ftmp_30))) *
                                                                     static_cast<f64>(static_cast<
                                                                                      f32>(
                                                                         static_cast<f64>(ftmp_19) -
                                                                         static_cast<f64>(
                                                                             ftmp_30))))))))))) *
                                                        static_cast<f64>(0.5f))))));
                                            const f32 ftmp_42 = static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(static_cast<f32>((-(
                                                        (static_cast<f64>(static_cast<f32>(
                                                             static_cast<f64>((
                                                                 1.0 /
                                                                 std::sqrt(static_cast<f64>(static_cast<
                                                                                            f32>((
                                                                     (static_cast<f64>(ftmp_36) *
                                                                      static_cast<f64>(ftmp_36)) +
                                                                     static_cast<f64>(static_cast<f32>(
                                                                         static_cast<f64>(
                                                                             static_cast<f32>(
                                                                                 static_cast<f64>(
                                                                                     ftmp_19) -
                                                                                 static_cast<f64>(
                                                                                     ftmp_30))) *
                                                                         static_cast<f64>(static_cast<
                                                                                          f32>(
                                                                             static_cast<f64>(
                                                                                 ftmp_19) -
                                                                             static_cast<f64>(
                                                                                 ftmp_30))))))))))) *
                                                             static_cast<f64>(
                                                                 (1.0 /
                                                                  std::sqrt(static_cast<
                                                                            f64>(static_cast<f32>((
                                                                      (static_cast<f64>(ftmp_36) *
                                                                       static_cast<f64>(ftmp_36)) +
                                                                      static_cast<
                                                                          f64>(static_cast<f32>(
                                                                          static_cast<f64>(
                                                                              static_cast<f32>(
                                                                                  static_cast<f64>(
                                                                                      ftmp_19) -
                                                                                  static_cast<f64>(
                                                                                      ftmp_30))) *
                                                                          static_cast<
                                                                              f64>(static_cast<f32>(
                                                                              static_cast<f64>(
                                                                                  ftmp_19) -
                                                                              static_cast<f64>(
                                                                                  ftmp_30))))))))))))) *
                                                         static_cast<f64>(static_cast<f32>(
                                                             ((static_cast<f64>(ftmp_36) *
                                                               static_cast<f64>(ftmp_36)) +
                                                              static_cast<f64>(static_cast<f32>(
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      static_cast<f64>(ftmp_19) -
                                                                      static_cast<f64>(ftmp_30))) *
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      static_cast<f64>(ftmp_19) -
                                                                      static_cast<f64>(
                                                                          ftmp_30))))))))) -
                                                        static_cast<f64>(3.0f))))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(
                                                            (1.0 /
                                                             std::sqrt(static_cast<f64>(static_cast<
                                                                                        f32>((
                                                                 (static_cast<f64>(ftmp_36) *
                                                                  static_cast<f64>(ftmp_36)) +
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     static_cast<f64>(static_cast<
                                                                                      f32>(
                                                                         static_cast<f64>(ftmp_19) -
                                                                         static_cast<f64>(
                                                                             ftmp_30))) *
                                                                     static_cast<f64>(static_cast<
                                                                                      f32>(
                                                                         static_cast<f64>(ftmp_19) -
                                                                         static_cast<f64>(
                                                                             ftmp_30))))))))))) *
                                                        static_cast<f64>(0.5f))))));
                                            const f32 ftmp_43 = static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(static_cast<f32>((-(
                                                        (static_cast<f64>(static_cast<f32>(
                                                             static_cast<f64>((
                                                                 1.0 /
                                                                 std::sqrt(static_cast<f64>(static_cast<
                                                                                            f32>((
                                                                     (static_cast<f64>(ftmp_36) *
                                                                      static_cast<f64>(ftmp_36)) +
                                                                     static_cast<f64>(static_cast<f32>(
                                                                         static_cast<f64>(
                                                                             static_cast<f32>(
                                                                                 static_cast<f64>(
                                                                                     ftmp_19) -
                                                                                 static_cast<f64>(
                                                                                     ftmp_30))) *
                                                                         static_cast<f64>(static_cast<
                                                                                          f32>(
                                                                             static_cast<f64>(
                                                                                 ftmp_19) -
                                                                             static_cast<f64>(
                                                                                 ftmp_30))))))))))) *
                                                             static_cast<f64>(
                                                                 (1.0 /
                                                                  std::sqrt(static_cast<
                                                                            f64>(static_cast<f32>((
                                                                      (static_cast<f64>(ftmp_36) *
                                                                       static_cast<f64>(ftmp_36)) +
                                                                      static_cast<
                                                                          f64>(static_cast<f32>(
                                                                          static_cast<f64>(
                                                                              static_cast<f32>(
                                                                                  static_cast<f64>(
                                                                                      ftmp_19) -
                                                                                  static_cast<f64>(
                                                                                      ftmp_30))) *
                                                                          static_cast<
                                                                              f64>(static_cast<f32>(
                                                                              static_cast<f64>(
                                                                                  ftmp_19) -
                                                                              static_cast<f64>(
                                                                                  ftmp_30))))))))))))) *
                                                         static_cast<f64>(static_cast<f32>(
                                                             ((static_cast<f64>(ftmp_36) *
                                                               static_cast<f64>(ftmp_36)) +
                                                              static_cast<f64>(static_cast<f32>(
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      static_cast<f64>(ftmp_19) -
                                                                      static_cast<f64>(ftmp_30))) *
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      static_cast<f64>(ftmp_19) -
                                                                      static_cast<f64>(
                                                                          ftmp_30))))))))) -
                                                        static_cast<f64>(3.0f))))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(
                                                            (1.0 /
                                                             std::sqrt(static_cast<f64>(static_cast<
                                                                                        f32>((
                                                                 (static_cast<f64>(ftmp_36) *
                                                                  static_cast<f64>(ftmp_36)) +
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     static_cast<f64>(static_cast<
                                                                                      f32>(
                                                                         static_cast<f64>(ftmp_19) -
                                                                         static_cast<f64>(
                                                                             ftmp_30))) *
                                                                     static_cast<f64>(static_cast<
                                                                                      f32>(
                                                                         static_cast<f64>(ftmp_19) -
                                                                         static_cast<f64>(
                                                                             ftmp_30))))))))))) *
                                                        static_cast<f64>(0.5f))))));
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                                                static_cast<f32>(ftmp_42);
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                                                static_cast<f32>(ftmp_43);
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                                                static_cast<f32>(ftmp_38);
                                            const f32 ftmp_50 = static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(tmp_1, 0x218u))) *
                                                    static_cast<f64>(ftmp_38) +
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(tmp_1, 0x208u))) *
                                                        static_cast<f64>(ftmp_43) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(tmp_1, 0x1f8u))) *
                                                        static_cast<f64>(ftmp_42))))));
                                            const f32 ftmp_51 = static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(tmp_1, 0x21cu))) *
                                                    static_cast<f64>(ftmp_38) +
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(tmp_1, 0x20cu))) *
                                                        static_cast<f64>(ftmp_43) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(tmp_1, 0x1fcu))) *
                                                        static_cast<f64>(ftmp_42))))));
                                            const f32 ftmp_56 = static_cast<f32>((
                                                (static_cast<f64>(ftmp_38) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(tmp_1, 0x220u)))) +
                                                static_cast<f64>(static_cast<f32>((
                                                    (static_cast<f64>(static_cast<f32>(
                                                         fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                                                     static_cast<f64>(static_cast<f32>(
                                                         fieldAt<be<f32>>(tmp_1, 0x200u)))) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(
                                                            static_cast<f32>(fieldAt<be<f32>>(
                                                                local_buf.ptr(), 0x4u))) *
                                                        static_cast<f64>(
                                                            static_cast<f32>(fieldAt<be<f32>>(
                                                                tmp_1, 0x210u))))))))));
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                                                static_cast<f32>(ftmp_50);
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                                                static_cast<f32>(ftmp_51);
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                                                static_cast<f32>(ftmp_56);
                                        } else {
                                            const f32 ftmp_64 = static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(tmp_1, 0x218u))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(ftmp_19) -
                                                        static_cast<f64>(ftmp_30))) +
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(tmp_1, 0x208u))) *
                                                        static_cast<f64>(
                                                            static_cast<f32>(fieldAt<be<f32>>(
                                                                local_buf.ptr(), 0x4u))) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(tmp_1, 0x1f8u))) *
                                                        static_cast<f64>(
                                                            static_cast<f32>(fieldAt<be<f32>>(
                                                                local_buf.ptr(), 0x0u))))))));
                                            const f32 ftmp_65 = static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(tmp_1, 0x21cu))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(ftmp_19) -
                                                        static_cast<f64>(ftmp_30))) +
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(tmp_1, 0x20cu))) *
                                                        static_cast<f64>(
                                                            static_cast<f32>(fieldAt<be<f32>>(
                                                                local_buf.ptr(), 0x4u))) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(static_cast<f32>(
                                                            fieldAt<be<f32>>(tmp_1, 0x1fcu))) *
                                                        static_cast<f64>(
                                                            static_cast<f32>(fieldAt<be<f32>>(
                                                                local_buf.ptr(), 0x0u))))))));
                                            const f32 ftmp_70 = static_cast<f32>(
                                                ((static_cast<f64>(
                                                      static_cast<f32>(static_cast<f64>(ftmp_19) -
                                                                       static_cast<f64>(ftmp_30))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(tmp_1, 0x220u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_36) *
                                                       static_cast<f64>(static_cast<f32>(
                                                           fieldAt<be<f32>>(tmp_1, 0x200u)))) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(0.0f) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  tmp_1, 0x210u))))))))));
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                                                static_cast<f32>(ftmp_64);
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                                                static_cast<f32>(ftmp_65);
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                                                static_cast<f32>(ftmp_70);
                                        }
                                        botw::abi::call<void>(
                                            0x037cd9b8u,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                            local_buf.ptr(), 0x10549df4u, 0x10549de8u);
                                        const f32 ftmp_79 = static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x58u))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))))) *
                                            static_cast<f64>(57.2957764f));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) =
                                            static_cast<f32>(ftmp_79);
                                        botw::abi::call<void>(0x03713060u, tmp_2, 9u);
                                    }
                                }
                                virtualCallThis<void>(self, 0x3cu, 2u,
                                                      (reinterpret_cast<u8*>(self) + 0x38u));
                                const u32 tmp_81 = static_cast<u32>(fieldAt<be<u32>>(self, 0x38u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_81;
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                                    rodataStr<0x10263910u>("");
                                botw::abi::call<void>(0x0370dcf8u);
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_0264a694(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x264b360u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100ff50cu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_2 != 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff500u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                              local_buf.ptr(), 0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff524u;
        virtualCallThis<void>(self, 0x48u, 2u, (reinterpret_cast<u8*>(self) + 0x44u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff480u;
        virtualCallThis<void>(self, 0x5cu, 2u, (reinterpret_cast<u8*>(self) + 0x58u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x58u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff490u;
        virtualCallThis<void>(self, 0x64u, 2u, (reinterpret_cast<u8*>(self) + 0x60u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff4a0u;
        virtualCallThis<void>(self, 0x6cu, 2u, (reinterpret_cast<u8*>(self) + 0x68u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x68u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff4b0u;
        virtualCallThis<void>(self, 0x74u, 2u, (reinterpret_cast<u8*>(self) + 0x70u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff4c0u;
        virtualCallThis<void>(self, 0x7cu, 2u, (reinterpret_cast<u8*>(self) + 0x78u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff4d0u;
        virtualCallThis<void>(self, 0x84u, 2u, (reinterpret_cast<u8*>(self) + 0x80u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff4e0u;
        virtualCallThis<void>(self, 0x8cu, 2u, (reinterpret_cast<u8*>(self) + 0x88u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x100ff4f0u>("ThrowPartsName8");
        virtualCallThis<void>(self, 0x94u, 2u, (reinterpret_cast<u8*>(self) + 0x90u));
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x90u)), local_buf.ptr(), 0u,
                              0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x100ff518u>("\346\212\225\343\201\222\343\202\213"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x264b3fcu, 0u);
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x264b3fcu, 0u);
    }
    return;
}

void helper_ai_025c262c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x44u>> local_buf;
    f32 fval_69 = 0.0f;
    if (param_b == 0u) {
        f32 fval_34 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u));
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
              0u)) {
            const u32 tmp_2 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            const f32 ftmp_4 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0xffffffffu;
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x101b1198u;
            auto* ptr_res_6 = botw::abi::call<void*>(
                0x03180344u, (tmp_2 + 0x4u), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            if (!(ptr_res_6 == nullptr)) {
                void* loop_ptr_7 = ptr_res_6;
                while (true) {
                    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                loop_ptr_7, 0x9cu))) < static_cast<f64>(ftmp_4)))) {
                        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                        if (static_cast<s32>(
                                static_cast<u32>(fieldAt<be<u32>>(loop_ptr_7, 0x8u))) == -1) {
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                            const u32 res_25 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                            botw::abi::call<void>(
                                0x02b38984u, (reinterpret_cast<u8*>(self) + 0xacu), res_25, 1u);
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        } else {
                            const u32 res_26 = botw::abi::call<u32>(
                                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(loop_ptr_7, 0x4u)));
                            auto* ptr_res_27 = botw::abi::call<void*>(
                                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(loop_ptr_7, 0x4u)),
                                static_cast<u32>(fieldAt<be<u32>>(loop_ptr_7, 0x8u)));
                            if (!(ptr_res_27 == nullptr)) {
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ed570u;
                                }
                                const u32 res_29 =
                                    virtualCall<u32>(ptr_res_27, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_30 = ptr_res_27;
                                if (!(res_29 != 0u)) {
                                    ptr_val_30 = nullptr;
                                }
                                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_30);
                            }
                            if (res_26 == 0u) {
                                const u32 res_31 =
                                    botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                                botw::abi::call<void>(
                                    0x02b38984u, (reinterpret_cast<u8*>(self) + 0xacu), res_31, 1u);
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            } else {
                                botw::abi::call<void>(0x030bb69cu, res_26);
                                const u32 res_32 =
                                    botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                                botw::abi::call<void>(
                                    0x02b38984u, (reinterpret_cast<u8*>(self) + 0xacu), res_32, 1u);
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            }
                        }
                    }
                    auto* ptr_res_33 =
                        botw::abi::call<void*>(0x03180344u, (tmp_2 + 0x4u),
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    if (ptr_res_33 != nullptr) {
                        loop_ptr_7 = ptr_res_33;
                        continue;
                    } else {
                        loop_ptr_7 = ptr_res_33;
                        break;
                    }
                }
            }
            botw::abi::call<void>(0x03180688u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u);
            fval_34 = ftmp_4;
        }
        fval_69 = fval_34;
    } else {
        f32 fval_68 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u));
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
              0u)) {
            const u32 tmp_36 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            const f32 ftmp_38 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0xffffffffu;
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x101b1198u;
            auto* ptr_res_40 = botw::abi::call<void*>(
                0x03180344u, (tmp_36 + 0x4u), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            if (!(ptr_res_40 == nullptr)) {
                void* loop_ptr_41 = ptr_res_40;
                while (true) {
                    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                loop_ptr_41, 0x9cu))) < static_cast<f64>(ftmp_38)))) {
                        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                        if (static_cast<s32>(
                                static_cast<u32>(fieldAt<be<u32>>(loop_ptr_41, 0x8u))) == -1) {
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                            const u32 res_59 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                            botw::abi::call<void>(
                                0x02b38984u, (reinterpret_cast<u8*>(self) + 0xacu), res_59, 1u);
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        } else {
                            const u32 res_60 = botw::abi::call<u32>(
                                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(loop_ptr_41, 0x4u)));
                            auto* ptr_res_61 = botw::abi::call<void*>(
                                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(loop_ptr_41, 0x4u)),
                                static_cast<u32>(fieldAt<be<u32>>(loop_ptr_41, 0x8u)));
                            if (!(ptr_res_61 == nullptr)) {
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ed570u;
                                }
                                const u32 res_63 =
                                    virtualCall<u32>(ptr_res_61, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_64 = ptr_res_61;
                                if (!(res_63 != 0u)) {
                                    ptr_val_64 = nullptr;
                                }
                                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_64);
                            }
                            if (res_60 == 0u) {
                                const u32 res_65 =
                                    botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                                botw::abi::call<void>(
                                    0x02b38984u, (reinterpret_cast<u8*>(self) + 0xacu), res_65, 1u);
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            } else {
                                botw::abi::call<void>(0x030bb69cu, res_60);
                                const u32 res_66 =
                                    botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                                botw::abi::call<void>(
                                    0x02b38984u, (reinterpret_cast<u8*>(self) + 0xacu), res_66, 1u);
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            }
                        }
                    }
                    auto* ptr_res_67 =
                        botw::abi::call<void*>(0x03180344u, (tmp_36 + 0x4u),
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    if (ptr_res_67 != nullptr) {
                        loop_ptr_41 = ptr_res_67;
                        continue;
                    } else {
                        loop_ptr_41 = ptr_res_67;
                        break;
                    }
                }
            }
            botw::abi::call<void>(0x03180688u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u);
            fval_68 = ftmp_38;
        }
        fval_69 = fval_68;
    }
    if (!(param_b == 0u)) {
        botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
        auto* tmp_70 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_71 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_71);
        const f32 ftmp_73 = static_cast<f32>(fieldAt<be<f32>>(tmp_70, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_73);
        const f32 ftmp_75 = static_cast<f32>(fieldAt<be<f32>>(tmp_70, 0x224u));
        const f32 ftmp_77 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_75);
        const u32 tmp_79 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
        const u32 tmp_80 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_79;
        const f32 ftmp_81 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_80;
        const u32 tmp_83 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
        const f32 ftmp_86 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_77) - static_cast<f64>(ftmp_81))) *
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_77) - static_cast<f64>(ftmp_81)))))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_83;
        f32 fval_90 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) -
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_77) -
                                                           static_cast<f64>(ftmp_81))) *
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_77) -
                                                           static_cast<f64>(ftmp_81)))))))) >
                static_cast<f64>(0.0f)))) {
            fval_90 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_86)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_86)))))) *
                        static_cast<f64>(ftmp_86)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_86)))) *
                    static_cast<f64>(0.5f))));
        }
        if (!(!(static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(fval_90) * static_cast<f64>(ftmp_86))) <
                static_cast<f64>(fval_69)))) {
            virtualCallThis<void>(self, 0x94u, 2u, (reinterpret_cast<u8*>(self) + 0x90u));
            botw::abi::call<void>(0x02959104u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(self) + 0xacu),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x90u)));
        }
    }
    return;
}

void helper_ai_025de384(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x130u>> local_buf;
    botw::abi::call<void>(0x037d02b4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xfcu), param_c,
                          0x10549de8u, param_b);
    botw::abi::call<void>(0x020227f0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xfcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xf8u) = 0x100f03e0u;
    botw::abi::call<void>(0x031f9818u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x100f0438u>("@P");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), param_b,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xcu, 4u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x100f043bu>("@R");
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0xcu, 4u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 6u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x100f043eu;
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 4u, 0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f0444u;
    virtualCallThis<void>(self, 0xc4u, 2u, (reinterpret_cast<u8*>(self) + 0xc0u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0xc0u));
    virtualCallThis<void>(self, 0xc4u, 2u, (reinterpret_cast<u8*>(self) + 0xc0u));
    u32 val_7 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xc0u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        void* loop_ptr_3 = rawPtr(fieldAt<gptr<void>>(self, 0xc0u));
        u32 loop_val_4 = 0u;
        u32 loop_exit_5 = 0u;
        while (true) {
            if (static_cast<s32>((loop_val_4 + 0x1u)) > 524288) {
                loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                loop_val_4 = (loop_val_4 + 0x1u);
                loop_exit_5 = 2u;
                break;
            } else {
                if (static_cast<u32>(
                        fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_3) + 0x1u), 0x0u)) !=
                    static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
                    loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                    loop_val_4 = (loop_val_4 + 0x1u);
                    continue;
                } else {
                    loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                    loop_val_4 = (loop_val_4 + 0x1u);
                    loop_exit_5 = 1u;
                    break;
                }
            }
        }
        u32 val_6 = 0u;
        if (loop_exit_5 == 1u) {
            val_6 = loop_val_4;
        } else {
            val_6 = 0u;
        }
        val_7 = val_6;
    }
    const u32 tmp_8 = static_cast<u32>(botw::global_at<u8, 0x10263a00u>());
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), tmp_2,
                          local_buf.ptr(), (val_7 + 0x1u), 5u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f0450u;
    virtualCallThis<void>(self, 0xccu, 2u, (reinterpret_cast<u8*>(self) + 0xc8u));
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u));
    virtualCallThis<void>(self, 0xccu, 2u, (reinterpret_cast<u8*>(self) + 0xc8u));
    u32 val_16 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x0u)) == tmp_8)) {
        void* loop_ptr_11 = rawPtr(fieldAt<gptr<void>>(self, 0xc8u));
        u32 loop_val_12 = 0u;
        u32 loop_exit_14 = 0u;
        while (true) {
            if (static_cast<s32>((loop_val_12 + 0x1u)) > 524288) {
                loop_ptr_11 = (reinterpret_cast<u8*>(loop_ptr_11) + 0x1u);
                loop_val_12 = (loop_val_12 + 0x1u);
                loop_exit_14 = 2u;
                break;
            } else {
                if (static_cast<u32>(
                        fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_11) + 0x1u), 0x0u)) != tmp_8) {
                    loop_ptr_11 = (reinterpret_cast<u8*>(loop_ptr_11) + 0x1u);
                    loop_val_12 = (loop_val_12 + 0x1u);
                    continue;
                } else {
                    loop_ptr_11 = (reinterpret_cast<u8*>(loop_ptr_11) + 0x1u);
                    loop_val_12 = (loop_val_12 + 0x1u);
                    loop_exit_14 = 1u;
                    break;
                }
            }
        }
        u32 val_15 = 0u;
        if (loop_exit_14 == 1u) {
            val_15 = loop_val_12;
        } else {
            val_15 = 0u;
        }
        val_16 = val_15;
    }
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), tmp_10,
                          local_buf.ptr(), (val_16 + 0x1u), 5u);
    auto* tmp_17 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    virtualCallThis<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x8u, 2u,
                          (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4u));
    botw::abi::call<void>(0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                          static_cast<u32>(fieldAt<be<u32>>(tmp_17, 0x4u)),
                          static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                          0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u, 1u);
    return;
}

u32 helper_ai_02791acc(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    u32 loop_val_1 = 0u;
    u32 loop_val_2 = 0u;
    u32 loop_exit_3 = 0u;
    while (true) {
        u32 loop_val_4 = loop_val_1;
        u32 loop_val_5 = loop_val_2;
        u32 loop_val_6 = loop_val_2;
        u32 loop_exit_23 = 0u;
        while (true) {
            const u32 res_24 = botw::abi::call<u32>(
                0x0378da88u,
                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xc4u)) + loop_val_2));
            if (res_24 == 0u) {
                if (static_cast<s32>((loop_val_4 + 0x1u)) < 10) {
                    if ((loop_val_4 + 0x1u) >= 0xau) {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        continue;
                    } else {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        loop_exit_23 = 1u;
                        break;
                    }
                } else {
                    loop_val_4 = (loop_val_4 + 0x1u);
                    loop_val_5 = (loop_val_5 + 0xcu);
                    loop_val_6 = (loop_val_6 + 0xcu);
                    loop_exit_23 = 3u;
                    break;
                }
            } else {
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                void* ptr_val_85 = nullptr;
                if (loop_val_4 >= 0xau) {
                    void* ptr_val_54 = nullptr;
                    if (static_cast<s32>(static_cast<u32>(
                            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xc4u), 0x4u))) == -1) {
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                        auto* ptr_res_25 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_26);
                        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_28);
                        auto* tmp_30 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_31);
                        ptr_val_54 = tmp_30;
                    } else {
                        const u32 res_33 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(
                                             (reinterpret_cast<u8*>(self) + 0xc4u), 0x0u)));
                        auto* ptr_res_34 = botw::abi::call<void*>(
                            0x0378d8dcu,
                            static_cast<u32>(
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xc4u), 0x0u)),
                            static_cast<u32>(
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xc4u), 0x4u)));
                        if (!(ptr_res_34 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012d764u;
                            }
                            const u32 res_35 = virtualCall<u32>(ptr_res_34, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_36 = ptr_res_34;
                            if (!(res_35 != 0u)) {
                                ptr_val_36 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_36);
                        }
                        void* ptr_val_53 = nullptr;
                        if (res_33 == 0u) {
                            auto* ptr_res_37 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_38 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_37, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_38);
                            const f32 ftmp_40 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_37, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_40);
                            auto* tmp_42 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_43 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_37, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_43);
                            ptr_val_53 = tmp_42;
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_33);
                            auto* ptr_res_45 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_46 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_45, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_46);
                            const f32 ftmp_48 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_45, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_48);
                            auto* tmp_50 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_51 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_45, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_51);
                            ptr_val_53 = tmp_50;
                        }
                        ptr_val_54 = ptr_val_53;
                    }
                    ptr_val_85 = ptr_val_54;
                } else {
                    void* ptr_val_84 = nullptr;
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xc4u)) +
                             loop_val_6),
                            0x4u))) != -1) {
                        const u32 res_55 = botw::abi::call<u32>(
                            0x0378d87cu,
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xc4u)) +
                                 loop_val_6),
                                0x0u)));
                        auto* ptr_res_56 = botw::abi::call<void*>(
                            0x0378d8dcu,
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xc4u)) +
                                 loop_val_6),
                                0x0u)),
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xc4u)) +
                                 loop_val_6),
                                0x4u)));
                        if (!(ptr_res_56 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012d764u;
                            }
                            const u32 res_57 = virtualCall<u32>(ptr_res_56, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_58 = ptr_res_56;
                            if (!(res_57 != 0u)) {
                                ptr_val_58 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_58);
                        }
                        void* ptr_val_75 = nullptr;
                        if (res_55 == 0u) {
                            auto* ptr_res_59 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_60 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_59, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_60);
                            const f32 ftmp_62 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_59, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_62);
                            auto* tmp_64 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_65 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_59, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_65);
                            ptr_val_75 = tmp_64;
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_55);
                            auto* ptr_res_67 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_68 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_67, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_68);
                            const f32 ftmp_70 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_67, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_70);
                            auto* tmp_72 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_73 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_67, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_73);
                            ptr_val_75 = tmp_72;
                        }
                        ptr_val_84 = ptr_val_75;
                    } else {
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                        auto* ptr_res_76 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_77 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_76, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_77);
                        const f32 ftmp_79 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_76, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_79);
                        auto* tmp_81 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const f32 ftmp_82 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_76, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_82);
                        ptr_val_84 = tmp_81;
                    }
                    ptr_val_85 = ptr_val_84;
                }
                const f32 ftmp_86 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_85, 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_86);
                const u32 tmp_88 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_85, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_89);
                const u32 tmp_91 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                const f32 ftmp_92 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_85, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_92);
                const u32 tmp_94 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_91;
                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_88;
                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_94;
                const f32 fres_95 = botw::abi::call<f32>(
                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if (!(static_cast<f64>(fres_95) < static_cast<f64>(150.0f))) {
                    if (static_cast<s32>((loop_val_4 + 0x1u)) < 10) {
                        if ((loop_val_4 + 0x1u) >= 0xau) {
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_val_5 = (loop_val_5 + 0xcu);
                            loop_val_6 = (loop_val_6 + 0xcu);
                            continue;
                        } else {
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_val_5 = (loop_val_5 + 0xcu);
                            loop_val_6 = (loop_val_6 + 0xcu);
                            loop_exit_23 = 1u;
                            break;
                        }
                    } else {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        loop_exit_23 = 3u;
                        break;
                    }
                } else {
                    loop_exit_23 = 2u;
                    break;
                }
            }
        }
        if (loop_exit_23 == 1u) {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            continue;
        } else if (loop_exit_23 == 2u) {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            loop_exit_3 = 1u;
            break;
        } else {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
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

u32 helper_ai_0279ba40(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    u32 loop_val_1 = 0u;
    u32 loop_val_2 = 0u;
    u32 loop_exit_3 = 0u;
    while (true) {
        u32 loop_val_4 = loop_val_1;
        u32 loop_val_5 = loop_val_2;
        u32 loop_val_6 = loop_val_2;
        u32 loop_exit_23 = 0u;
        while (true) {
            const u32 res_24 = botw::abi::call<u32>(
                0x0378da88u,
                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) + loop_val_2));
            if (res_24 == 0u) {
                if (static_cast<s32>((loop_val_4 + 0x1u)) < 10) {
                    if ((loop_val_4 + 0x1u) >= 0xau) {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        continue;
                    } else {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        loop_exit_23 = 1u;
                        break;
                    }
                } else {
                    loop_val_4 = (loop_val_4 + 0x1u);
                    loop_val_5 = (loop_val_5 + 0xcu);
                    loop_val_6 = (loop_val_6 + 0xcu);
                    loop_exit_23 = 3u;
                    break;
                }
            } else {
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                void* ptr_val_87 = nullptr;
                if (loop_val_4 >= 0xau) {
                    void* ptr_val_55 = nullptr;
                    if (static_cast<s32>(static_cast<u32>(
                            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x9cu), 0x4u))) == -1) {
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                        auto* ptr_res_25 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_26);
                        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_28);
                        auto* tmp_30 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_31);
                        ptr_val_55 = tmp_30;
                    } else {
                        const u32 res_33 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(
                                             (reinterpret_cast<u8*>(self) + 0x9cu), 0x0u)));
                        auto* ptr_res_34 = botw::abi::call<void*>(
                            0x0378d8dcu,
                            static_cast<u32>(
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x9cu), 0x0u)),
                            static_cast<u32>(
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x9cu), 0x4u)));
                        if (!(ptr_res_34 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012e634u;
                            }
                            const u32 res_36 =
                                virtualCall<u32>(ptr_res_34, 0xe8u, 0u, 0x10485cdcu,
                                                 rawPtr(fieldAt<gptr<void>>(ptr_res_34, 0xe8u)));
                            void* ptr_val_37 = ptr_res_34;
                            if (!(res_36 != 0u)) {
                                ptr_val_37 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_37);
                        }
                        void* ptr_val_54 = nullptr;
                        if (res_33 == 0u) {
                            auto* ptr_res_38 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_39 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_39);
                            const f32 ftmp_41 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_41);
                            auto* tmp_43 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_44 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_44);
                            ptr_val_54 = tmp_43;
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_33);
                            auto* ptr_res_46 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_47 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_46, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_47);
                            const f32 ftmp_49 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_46, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_49);
                            auto* tmp_51 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_52 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_46, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_52);
                            ptr_val_54 = tmp_51;
                        }
                        ptr_val_55 = ptr_val_54;
                    }
                    ptr_val_87 = ptr_val_55;
                } else {
                    void* ptr_val_86 = nullptr;
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) +
                             loop_val_6),
                            0x4u))) != -1) {
                        const u32 res_56 = botw::abi::call<u32>(
                            0x0378d87cu,
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) +
                                 loop_val_6),
                                0x0u)));
                        auto* ptr_res_57 = botw::abi::call<void*>(
                            0x0378d8dcu,
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) +
                                 loop_val_6),
                                0x0u)),
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x9cu)) +
                                 loop_val_6),
                                0x4u)));
                        if (!(ptr_res_57 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012e634u;
                            }
                            const u32 res_59 =
                                virtualCall<u32>(ptr_res_57, 0xe8u, 0u, 0x10485cdcu,
                                                 rawPtr(fieldAt<gptr<void>>(ptr_res_57, 0xe8u)));
                            void* ptr_val_60 = ptr_res_57;
                            if (!(res_59 != 0u)) {
                                ptr_val_60 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_60);
                        }
                        void* ptr_val_77 = nullptr;
                        if (res_56 == 0u) {
                            auto* ptr_res_61 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_62 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_61, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_62);
                            const f32 ftmp_64 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_61, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_64);
                            auto* tmp_66 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_67 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_61, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_67);
                            ptr_val_77 = tmp_66;
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_56);
                            auto* ptr_res_69 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_70 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_69, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_70);
                            const f32 ftmp_72 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_69, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_72);
                            auto* tmp_74 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_75 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_69, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_75);
                            ptr_val_77 = tmp_74;
                        }
                        ptr_val_86 = ptr_val_77;
                    } else {
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                        auto* ptr_res_78 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_79 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_78, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_79);
                        const f32 ftmp_81 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_78, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_81);
                        auto* tmp_83 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const f32 ftmp_84 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_78, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_84);
                        ptr_val_86 = tmp_83;
                    }
                    ptr_val_87 = ptr_val_86;
                }
                const f32 ftmp_88 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_87, 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_88);
                const u32 tmp_90 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                const f32 ftmp_91 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_87, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_91);
                const u32 tmp_93 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                const f32 ftmp_94 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_87, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_94);
                const u32 tmp_96 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_93;
                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_90;
                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_96;
                const f32 fres_97 = botw::abi::call<f32>(
                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                const f32 ftmp_98 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if (!(static_cast<f64>(fres_97) < static_cast<f64>(ftmp_98))) {
                    if (static_cast<s32>((loop_val_4 + 0x1u)) < 10) {
                        if ((loop_val_4 + 0x1u) >= 0xau) {
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_val_5 = (loop_val_5 + 0xcu);
                            loop_val_6 = (loop_val_6 + 0xcu);
                            continue;
                        } else {
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_val_5 = (loop_val_5 + 0xcu);
                            loop_val_6 = (loop_val_6 + 0xcu);
                            loop_exit_23 = 1u;
                            break;
                        }
                    } else {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        loop_exit_23 = 3u;
                        break;
                    }
                } else {
                    loop_exit_23 = 2u;
                    break;
                }
            }
        }
        if (loop_exit_23 == 1u) {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            continue;
        } else if (loop_exit_23 == 2u) {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            loop_exit_3 = 1u;
            break;
        } else {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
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

u32 helper_ai_027c18d4(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    u32 loop_val_1 = 0u;
    u32 loop_val_2 = 0u;
    u32 loop_exit_3 = 0u;
    while (true) {
        u32 loop_val_4 = loop_val_1;
        u32 loop_val_5 = loop_val_2;
        u32 loop_val_6 = loop_val_2;
        u32 loop_exit_23 = 0u;
        while (true) {
            const u32 res_24 = botw::abi::call<u32>(
                0x0378da88u,
                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) + loop_val_2));
            if (res_24 == 0u) {
                if (static_cast<s32>((loop_val_4 + 0x1u)) < 10) {
                    if ((loop_val_4 + 0x1u) >= 0xau) {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        continue;
                    } else {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        loop_exit_23 = 1u;
                        break;
                    }
                } else {
                    loop_val_4 = (loop_val_4 + 0x1u);
                    loop_val_5 = (loop_val_5 + 0xcu);
                    loop_val_6 = (loop_val_6 + 0xcu);
                    loop_exit_23 = 3u;
                    break;
                }
            } else {
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                void* ptr_val_87 = nullptr;
                if (loop_val_4 >= 0xau) {
                    void* ptr_val_55 = nullptr;
                    if (static_cast<s32>(static_cast<u32>(
                            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xa4u), 0x4u))) == -1) {
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                        auto* ptr_res_25 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_26);
                        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_28);
                        auto* tmp_30 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_31);
                        ptr_val_55 = tmp_30;
                    } else {
                        const u32 res_33 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(
                                             (reinterpret_cast<u8*>(self) + 0xa4u), 0x0u)));
                        auto* ptr_res_34 = botw::abi::call<void*>(
                            0x0378d8dcu,
                            static_cast<u32>(
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xa4u), 0x0u)),
                            static_cast<u32>(
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xa4u), 0x4u)));
                        if (!(ptr_res_34 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10131514u;
                            }
                            const u32 res_36 =
                                virtualCall<u32>(ptr_res_34, 0xe8u, 0u, 0x10485cdcu,
                                                 rawPtr(fieldAt<gptr<void>>(ptr_res_34, 0xe8u)));
                            void* ptr_val_37 = ptr_res_34;
                            if (!(res_36 != 0u)) {
                                ptr_val_37 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_37);
                        }
                        void* ptr_val_54 = nullptr;
                        if (res_33 == 0u) {
                            auto* ptr_res_38 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_39 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_39);
                            const f32 ftmp_41 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_41);
                            auto* tmp_43 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_44 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_44);
                            ptr_val_54 = tmp_43;
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_33);
                            auto* ptr_res_46 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_47 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_46, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_47);
                            const f32 ftmp_49 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_46, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_49);
                            auto* tmp_51 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_52 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_46, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_52);
                            ptr_val_54 = tmp_51;
                        }
                        ptr_val_55 = ptr_val_54;
                    }
                    ptr_val_87 = ptr_val_55;
                } else {
                    void* ptr_val_86 = nullptr;
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) +
                             loop_val_6),
                            0x4u))) != -1) {
                        const u32 res_56 = botw::abi::call<u32>(
                            0x0378d87cu,
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) +
                                 loop_val_6),
                                0x0u)));
                        auto* ptr_res_57 = botw::abi::call<void*>(
                            0x0378d8dcu,
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) +
                                 loop_val_6),
                                0x0u)),
                            static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa4u)) +
                                 loop_val_6),
                                0x4u)));
                        if (!(ptr_res_57 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10131514u;
                            }
                            const u32 res_59 =
                                virtualCall<u32>(ptr_res_57, 0xe8u, 0u, 0x10485cdcu,
                                                 rawPtr(fieldAt<gptr<void>>(ptr_res_57, 0xe8u)));
                            void* ptr_val_60 = ptr_res_57;
                            if (!(res_59 != 0u)) {
                                ptr_val_60 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_60);
                        }
                        void* ptr_val_77 = nullptr;
                        if (res_56 == 0u) {
                            auto* ptr_res_61 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_62 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_61, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_62);
                            const f32 ftmp_64 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_61, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_64);
                            auto* tmp_66 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_67 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_61, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_67);
                            ptr_val_77 = tmp_66;
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_56);
                            auto* ptr_res_69 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_70 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_69, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_70);
                            const f32 ftmp_72 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_69, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_72);
                            auto* tmp_74 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_75 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_69, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_75);
                            ptr_val_77 = tmp_74;
                        }
                        ptr_val_86 = ptr_val_77;
                    } else {
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                        auto* ptr_res_78 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_79 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_78, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_79);
                        const f32 ftmp_81 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_78, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_81);
                        auto* tmp_83 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const f32 ftmp_84 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_78, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_84);
                        ptr_val_86 = tmp_83;
                    }
                    ptr_val_87 = ptr_val_86;
                }
                const f32 ftmp_88 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_87, 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_88);
                const u32 tmp_90 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                const f32 ftmp_91 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_87, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_91);
                const u32 tmp_93 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                const f32 ftmp_94 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_87, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_94);
                const u32 tmp_96 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_93;
                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_90;
                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_96;
                const f32 fres_97 = botw::abi::call<f32>(
                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                const f32 ftmp_98 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if (!(static_cast<f64>(fres_97) < static_cast<f64>(ftmp_98))) {
                    if (static_cast<s32>((loop_val_4 + 0x1u)) < 10) {
                        if ((loop_val_4 + 0x1u) >= 0xau) {
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_val_5 = (loop_val_5 + 0xcu);
                            loop_val_6 = (loop_val_6 + 0xcu);
                            continue;
                        } else {
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_val_5 = (loop_val_5 + 0xcu);
                            loop_val_6 = (loop_val_6 + 0xcu);
                            loop_exit_23 = 1u;
                            break;
                        }
                    } else {
                        loop_val_4 = (loop_val_4 + 0x1u);
                        loop_val_5 = (loop_val_5 + 0xcu);
                        loop_val_6 = (loop_val_6 + 0xcu);
                        loop_exit_23 = 3u;
                        break;
                    }
                } else {
                    loop_exit_23 = 2u;
                    break;
                }
            }
        }
        if (loop_exit_23 == 1u) {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            continue;
        } else if (loop_exit_23 == 2u) {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
            loop_exit_3 = 1u;
            break;
        } else {
            loop_val_1 = loop_val_4;
            loop_val_2 = loop_val_5;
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

void helper_ai_0282a75c(void* self, u32 param_b, u32 param_c, u32 param_d) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<u8>(self, 0xe4u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc8u));
    virtualCallThis<void>(self, 0xe8u, 2u, (reinterpret_cast<u8*>(self) + 0xc8u));
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x198u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0u);
    if (static_cast<s32>(tmp_1) == -1) {
        botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
        botw::abi::call<void>(0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x282abd0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x194u)));
        auto* ptr_res_3 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x194u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x198u)));
        if (!(ptr_res_3 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1013fa68u;
            }
            const u32 res_5 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u);
            void* ptr_val_6 = ptr_res_3;
            if (!(res_5 != 0u)) {
                ptr_val_6 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  ptr_val_6);
        }
        if (res_2 == 0u) {
            botw::abi::call<void>(0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x282abd0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_2);
            botw::abi::call<void>(0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x282abd0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013fc78u>("TargetActor");
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(self) + 0x194u), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013fc68u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), param_c,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013fc90u>("WaitTime");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), param_d,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013fc70u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1013fc84u>("\345\277\265\345\217\227\344\277\241"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x282ac6cu, 0u);
    botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 2u);
    return;
}

void helper_ai_02979ea8(void* self, u32 param_b, u32 param_c, u32 param_d) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<u8>(self, 0xdcu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc0u));
    virtualCallThis<void>(self, 0xe0u, 2u, (reinterpret_cast<u8*>(self) + 0xc0u));
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x48u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0u);
    if (static_cast<s32>(tmp_1) == -1) {
        botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
        botw::abi::call<void>(0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x297b080u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)));
        auto* ptr_res_3 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)));
        if (!(ptr_res_3 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10172b10u;
            }
            const u32 res_5 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u);
            void* ptr_val_6 = ptr_res_3;
            if (!(res_5 != 0u)) {
                ptr_val_6 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  ptr_val_6);
        }
        if (res_2 == 0u) {
            botw::abi::call<void>(0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x297b080u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_2);
            botw::abi::call<void>(0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x297b080u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10172b74u>("TargetActor");
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(self) + 0x44u), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172b64u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), param_c,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10172b8cu>("WaitTime");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), param_d,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172b6cu;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10172b80u>("\345\277\265\345\217\227\344\277\241"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x297b11cu, 0u);
    botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 2u);
    return;
}

u32 helper_ai_02666ab4(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    if (static_cast<s32>(tmp_1) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        return 0u;
    } else {
        const u32 res_4 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)));
        auto* ptr_res_5 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)));
        u32 val_11 = 0u;
        if (!(ptr_res_5 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x101040bcu;
            }
            const u32 res_8 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
            void* ptr_val_9 = ptr_res_5;
            if (!(res_8 != 0u)) {
                ptr_val_9 = nullptr;
            }
            const u32 res_10 = botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_9);
            val_11 = res_10;
        }
        if (res_4 == 0u) {
            if (val_11 != 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                    rodataStr<0x1010411cu>("Milestone");
                u32 loop_val_12 = 3u;
                u32 loop_val_13 = 0u;
                u32 loop_val_14 = 0u;
                while (true) {
                    auto* ptr_res_30 =
                        botw::abi::call<void*>(0x030e24ccu, local_buf.ptr(),
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    virtualCall<void>(ptr_res_30, 0x4u, 2u);
                    const u32 res_31 = botw::abi::call<u32>(0x037b5cb8u);
                    if (!(res_31 == 0u)) {
                        void* ptr_val_32 = (reinterpret_cast<u8*>(self) + 0xecu);
                        if (!(loop_val_14 >= 3u)) {
                            ptr_val_32 =
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xecu)) +
                                 loop_val_13);
                        }
                        botw::abi::call<void>(0x0378dce8u, ptr_val_32, res_31);
                    }
                    if ((loop_val_12 + 0xffffffffu) != 0u) {
                        loop_val_12 = (loop_val_12 + 0xffffffffu);
                        loop_val_13 = (loop_val_13 + 0xcu);
                        loop_val_14 = (loop_val_14 + 0x1u);
                        continue;
                    } else {
                        loop_val_12 = (loop_val_12 + 0xffffffffu);
                        loop_val_13 = (loop_val_13 + 0xcu);
                        loop_val_14 = (loop_val_14 + 0x1u);
                        break;
                    }
                }
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 1u;
            } else {
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 0u;
            }
        } else {
            botw::abi::call<void>(0x030bb69cu, res_4);
            if (val_11 == 0u) {
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                    rodataStr<0x1010411cu>("Milestone");
                u32 loop_val_36 = 3u;
                u32 loop_val_37 = 0u;
                u32 loop_val_38 = 0u;
                while (true) {
                    auto* ptr_res_54 =
                        botw::abi::call<void*>(0x030e24ccu, local_buf.ptr(),
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    virtualCall<void>(ptr_res_54, 0x4u, 2u);
                    const u32 res_55 = botw::abi::call<u32>(0x037b5cb8u);
                    if (!(res_55 == 0u)) {
                        void* ptr_val_56 = (reinterpret_cast<u8*>(self) + 0xecu);
                        if (!(loop_val_38 >= 3u)) {
                            ptr_val_56 =
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xecu)) +
                                 loop_val_37);
                        }
                        botw::abi::call<void>(0x0378dce8u, ptr_val_56, res_55);
                    }
                    if ((loop_val_36 + 0xffffffffu) != 0u) {
                        loop_val_36 = (loop_val_36 + 0xffffffffu);
                        loop_val_37 = (loop_val_37 + 0xcu);
                        loop_val_38 = (loop_val_38 + 0x1u);
                        continue;
                    } else {
                        loop_val_36 = (loop_val_36 + 0xffffffffu);
                        loop_val_37 = (loop_val_37 + 0xcu);
                        loop_val_38 = (loop_val_38 + 0x1u);
                        break;
                    }
                }
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 1u;
            }
        }
    }
}

void helper_ai_025f5eb0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    virtualCall<void>(self, 0xcu, 40u);
    u32 loop_val_1 = 0u;
    void* loop_ptr_2 = (reinterpret_cast<u8*>(self) + 0x64u);
    while (true) {
        u32 loop_val_16 = loop_val_1;
        void* loop_ptr_17 = loop_ptr_2;
        u32 loop_exit_34 = 0u;
        while (true) {
            auto* ptr_res_35 = botw::abi::call<void*>(0x0378c87cu, loop_ptr_2);
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104864c8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x104864c8u>() = 1u;
                botw::global_at<be<u32>, 0x104864ccu>() = 0x100f2a0cu;
            }
            if (!(ptr_res_35 == nullptr)) {
                const u32 res_36 = virtualCall<u32>(ptr_res_35, 0xe8u, 0u, 0x104864ccu);
                if (!(res_36 == 0u)) {
                    if (!(ptr_res_35 == nullptr)) {
                        botw::abi::call<void>(0x020050fcu, ptr_res_35);
                    }
                }
            }
            if (static_cast<s32>((loop_val_16 + 0x1u)) < 3) {
                if ((loop_val_16 + 0x1u) >= 5u) {
                    loop_val_16 = (loop_val_16 + 0x1u);
                    loop_ptr_17 = (reinterpret_cast<u8*>(loop_ptr_17) + 0x8u);
                    continue;
                } else {
                    loop_val_16 = (loop_val_16 + 0x1u);
                    loop_ptr_17 = (reinterpret_cast<u8*>(loop_ptr_17) + 0x8u);
                    loop_exit_34 = 1u;
                    break;
                }
            } else {
                loop_val_16 = (loop_val_16 + 0x1u);
                loop_ptr_17 = (reinterpret_cast<u8*>(loop_ptr_17) + 0x8u);
                loop_exit_34 = 2u;
                break;
            }
        }
        if (loop_exit_34 == 1u) {
            loop_val_1 = loop_val_16;
            loop_ptr_2 = loop_ptr_17;
            continue;
        } else {
            loop_val_1 = loop_val_16;
            loop_ptr_2 = loop_ptr_17;
            break;
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f62fcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f2a64u>("IgniteHandle");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x64u), local_buf.ptr(), 0xau,
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f2a38u>("IgniteHandle2");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) + 0x8u),
                          local_buf.ptr(), 0xau, 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f2a48u>("IgniteHandle3");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) + 0x10u),
                          local_buf.ptr(), 0xau, 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_37 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2a58u;
    const u32 res_38 = botw::abi::call<u32>(0x0294e940u, tmp_37);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_38,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f2a74u>("\346\210\246\351\227\230\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f6398u, 0u);
    return;
}

void helper_ai_02899c44(void* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0u)) {
            if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
                  nullptr)) {
                auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                auto* tmp_2 =
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
                virtualCallThis<void>(self, 0x24u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
                const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_3;
                const u32 res_4 = botw::abi::call<u32>(
                    0x03985f28u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x330u)),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_4;
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = res_4;
                virtualCallThis<void>(self, 0x2cu, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
                const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_6;
                const u32 res_7 = botw::abi::call<u32>(
                    0x03985f28u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x330u)),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                const u32 tmp_8 = static_cast<u32>(
                    static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(local_buf.ptr(), 0x0u))));
                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = res_7;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = res_7;
                if (!(static_cast<s32>(tmp_8) == -1)) {
                    if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(
                              static_cast<s16>(fieldAt<be<s16>>(local_buf.ptr(), 0x2u))))) == -1)) {
                        if (!(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(
                                  fieldAt<be<s16>>(local_buf.ptr(), 0x4u))))) == -1)) {
                            if (!(static_cast<s32>(
                                      static_cast<u32>(static_cast<s32>(static_cast<s16>(
                                          fieldAt<be<s16>>(local_buf.ptr(), 0x6u))))) == -1)) {
                                botw::abi::call<void>(0x037114d0u, tmp_2, 0u);
                                botw::abi::call<void>(
                                    0x03718858u, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)),
                                    local_buf.ptr(), 0u);
                                botw::abi::call<void>(
                                    0x03718858u, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 3u);
                                botw::abi::call<void>(
                                    0x03717e4cu, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)));
                                botw::abi::call<void>(0x037114d0u, tmp_2, 1u);
                                u32 val_9 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u));
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x94u)) <= 1u)) {
                                    val_9 =
                                        (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)) + 0x34u);
                                }
                                botw::abi::call<void>(0x03718858u, val_9, local_buf.ptr(), 3u);
                                u32 val_10 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u));
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x94u)) <= 1u)) {
                                    val_10 =
                                        (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)) + 0x34u);
                                }
                                botw::abi::call<void>(
                                    0x03718858u, val_10,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u);
                                u32 val_11 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u));
                                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x94u)) <= 1u)) {
                                    val_11 =
                                        (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x98u)) + 0x34u);
                                }
                                botw::abi::call<void>(0x03717e4cu, val_11);
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_0250af34(void* self) {
    botw::GuestLocal<LocalStorage<0x118u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) != 0u) {
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x2cu));
    } else {
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x30u)) == 0u)) {
            botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x2cu));
        }
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x114u) = 0x100d2e6cu;
    botw::abi::call<void>(0x031f9818u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_5);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_7;
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_4;
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.0f);
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_10) + static_cast<f64>(ftmp_12)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_11) + static_cast<f64>(ftmp_13)));
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_16;
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_14;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_15;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_17);
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x100d2e84u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_19;
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u), 0xcu, 4u);
    const f32 ftmp_21 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(1.0f);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) = rodataStr<0x100d2e87u>("@S");
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_21);
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0xcu,
                          4u);
    virtualCallThis<void>(self, 0x28u, 2u, (reinterpret_cast<u8*>(self) + 0x24u));
    botw::abi::call<void>(0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                          static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                          (reinterpret_cast<u8*>(self) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu), 0u, 2u);
    return;
}

void helper_ai_02730f74(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    const f64 ftmp_5 = std::bit_cast<f64>(static_cast<u64>(
        static_cast<u32>(static_cast<s32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_5)));
    u32 val_7 = (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u)) - tmp_2);
    if (!(static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u)) - tmp_2)) >=
          0)) {
        val_7 = 0u;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (val_7 ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    const u32 tmp_8 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    const f64 ftmp_10 =
        std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_10)));
    const u32 tmp_16 = (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u)) + tmp_8);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27313f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011ff10u>("DynFirstActionTime");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), tmp_16,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1011fef0u>("DynSecondActionTime");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011ff24u>("DynAllActionTime");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011ff04u>("\347\226\262\343\202\214\343\202\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2731490u, 0u);
    return;
}

u32 helper_ai_028a2e40(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_1;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_9);
    u32 loop_val_11 = 0u;
    u32 loop_exit_13 = 0u;
    while (true) {
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
        u32 loop_val_20 = loop_val_11;
        u32 loop_exit_34 = 0u;
        while (true) {
            const u32 res_35 = virtualCall<u32>(self, 0xcu, 38u, local_buf.ptr());
            if (res_35 == 0u) {
                if (static_cast<s32>((loop_val_20 + 0x1u)) < 4) {
                    if ((loop_val_20 + 0x1u) != 0u) {
                        virtualCall<void>(self, 0xcu, 37u, local_buf.ptr(), (loop_val_20 + 0x1u));
                        loop_val_20 = (loop_val_20 + 0x1u);
                        continue;
                    } else {
                        loop_val_20 = (loop_val_20 + 0x1u);
                        loop_exit_34 = 1u;
                        break;
                    }
                } else {
                    loop_val_20 = (loop_val_20 + 0x1u);
                    loop_exit_34 = 3u;
                    break;
                }
            } else {
                loop_exit_34 = 2u;
                break;
            }
        }
        if (loop_exit_34 == 1u) {
            loop_val_11 = loop_val_20;
            continue;
        } else if (loop_exit_34 == 2u) {
            loop_val_11 = loop_val_20;
            loop_exit_13 = 1u;
            break;
        } else {
            loop_val_11 = loop_val_20;
            loop_exit_13 = 2u;
            break;
        }
    }
    if (loop_exit_13 == 1u) {
        const f32 ftmp_37 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
        const f32 ftmp_43 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_45 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))) +
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
        const f32 ftmp_46 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))) +
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
        const f32 ftmp_47 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_45);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_46);
        const f32 ftmp_49 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_51 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_51);
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(static_cast<f32>(
            ((static_cast<f64>(ftmp_43) * static_cast<f64>(ftmp_37)) + static_cast<f64>(ftmp_47))));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_49);
        return 1u;
    } else {
        return 0u;
    }
}

void helper_ai_024d51c0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_4 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    const u32 tmp_5 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) ^
         0x80000000u);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x44u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_5;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    const f64 ftmp_7 = static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = ((tmp_6 + 0xffffffffu) ^ 0x80000000u);
    const f64 ftmp_9 = static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_4 ^ 0x80000000u);
    if (!(static_cast<f64>((static_cast<f64>(ftmp_9) - static_cast<f64>(4503601774854144.0))) <
          static_cast<f64>((static_cast<f64>(ftmp_7) - static_cast<f64>(4503601774854144.0))))) {
        f64 fval_11 = (static_cast<f64>(ftmp_9) - static_cast<f64>(4503601774854144.0));
        if (!(!(static_cast<f64>(
                    (static_cast<f64>(ftmp_9) - static_cast<f64>(4503601774854144.0))) >
                static_cast<f64>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)))))) {
            fval_11 = (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                       static_cast<f64>(4503601774854144.0));
        }
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(std::bit_cast<f64>(
                static_cast<u64>(static_cast<u32>(static_cast<s32>(fval_11)))))));
        if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) == tmp_6)) {
            u32 val_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            void* ptr_val_22 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
                const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x10488100u>() = 1u;
                botw::global_at<be<u32>, 0x10488104u>() = 0x100ca1f0u;
                val_21 = tmp_17;
                ptr_val_22 = tmp_18;
            }
            if (!(ptr_val_22 == nullptr)) {
                const u32 res_23 = virtualCall<u32>(ptr_val_22, 0xe8u, 0u);
                if (!(res_23 == 0u)) {
                    if (!(ptr_val_22 == nullptr)) {
                        const u32 tmp_24 =
                            (static_cast<u32>(fieldAt<be<u16>>(ptr_val_22, 0x1014u)) | 0x100u);
                        fieldAt<be<u16>>(ptr_val_22, 0x1014u) = static_cast<u16>(tmp_24);
                    }
                }
            }
            fieldAt<be<u32>>(self, 0x44u) = val_21;
            botw::abi::call<void>(0x024d50d0u, self, val_21);
        }
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = static_cast<u32>(std::bit_cast<u64>(
            static_cast<f64>(std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(
                (static_cast<f64>(ftmp_7) - static_cast<f64>(4503601774854144.0)))))))));
        if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) == tmp_6)) {
            u32 val_34 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            void* ptr_val_35 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
                const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                auto* tmp_31 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x10488100u>() = 1u;
                botw::global_at<be<u32>, 0x10488104u>() = 0x100ca1f0u;
                val_34 = tmp_30;
                ptr_val_35 = tmp_31;
            }
            if (!(ptr_val_35 == nullptr)) {
                const u32 res_36 = virtualCall<u32>(ptr_val_35, 0xe8u, 0u);
                if (!(res_36 == 0u)) {
                    if (!(ptr_val_35 == nullptr)) {
                        const u32 tmp_37 =
                            (static_cast<u32>(fieldAt<be<u16>>(ptr_val_35, 0x1014u)) | 0x100u);
                        fieldAt<be<u16>>(ptr_val_35, 0x1014u) = static_cast<u16>(tmp_37);
                    }
                }
            }
            fieldAt<be<u32>>(self, 0x44u) = val_34;
            botw::abi::call<void>(0x024d50d0u, self, val_34);
        }
    }
    return;
}

void helper_ai_028b8fd4(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ba610u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156650u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<u8>(tmp_1, 0x0u)), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015662cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156620u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10156638u>("PartsName");
    virtualCallThis<void>(self, 0x44u, 2u, (reinterpret_cast<u8*>(self) + 0x40u));
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)), local_buf.ptr(), 0u,
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10156644u>("\346\212\225\343\201\222\343\202\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ba6acu, 0u);
    return;
}

void helper_ai_025c4308(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    const u32 tmp_1 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffff7u);
    fieldAt<be<u32>>(self, 0x28cu) = tmp_1;
    botw::abi::call<void>(0x025c4170u, self);
    virtualCall<void>(self, 0xcu, 40u);
    fieldAt<u8>(self, 0x1d4u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1b8u));
    virtualCallThis<void>(self, 0x1d8u, 2u, (reinterpret_cast<u8*>(self) + 0x1b8u));
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cb524u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed7ecu;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed7f8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(param_b) + 0x34u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100ed804u>(
            "\344\270\215\350\252\277\344\273\262\351\226\223\347\231\272\350\246\213"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x025c35e0u, self, (reinterpret_cast<u8*>(param_b) + 0x34u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cb5c0u, 0u);
    return;
}

void helper_ai_032766a8(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x3276a40u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1029d67cu>("SoundDelay");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1029d660u;
    virtualCallThis<void>(self, 0x28u, 2u, (reinterpret_cast<u8*>(self) + 0x24u));
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(), 0u,
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1029d670u>("SLinkInst");
    virtualCallThis<void>(self, 0x30u, 2u, (reinterpret_cast<u8*>(self) + 0x2cu));
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(), 0u,
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1029d668u>("\345\206\215\347\224\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x3276adcu, 0u);
    return;
}

u32 helper_ai_025a2d40(void* self) {
    botw::GuestLocal<LocalStorage<0x118u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xc0u)), 0x0u)) == 0u)) {
        void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100e9c7cu;
            ptr_val_7 = tmp_4;
        }
        if (!(ptr_val_7 == nullptr)) {
            const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
            if (!(res_8 == 0u)) {
                if (!(ptr_val_7 == nullptr)) {
                    const u32 tmp_9 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0xa0cu)) | 0x200u);
                    fieldAt<be<u32>>(ptr_val_7, 0xa0cu) = tmp_9;
                }
            }
        }
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xc4u)), 0x0u)) ==
              0u)) {
            botw::abi::call<void>(0x02957330u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(self) + 0xd8u), 0u);
        }
    }
    virtualCallThis<u32>(self, 0xccu, 2u, (reinterpret_cast<u8*>(self) + 0xc8u));
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u));
    virtualCallThis<u32>(self, 0xd4u, 2u, (reinterpret_cast<u8*>(self) + 0xd0u));
    botw::abi::call<void>(0x031cf5fcu, local_buf.ptr(), tmp_11,
                          static_cast<u32>(fieldAt<be<u32>>(self, 0xd0u)),
                          rodataStr<0x100e9eacu>(""));
    botw::abi::call<void>(0x0339a080u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x031cf8d0u, local_buf.ptr(), 2u);
    return 1u;
}

void helper_ai_024c037c(void* self) {
    botw::GuestLocal<LocalStorage<0x40u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x02951ce0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    virtualCall<void>(ptr_res_1, 0x4u, 2u);
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    virtualCallThis<f32>(self, 0xe4u, 2u, (reinterpret_cast<u8*>(self) + 0xe0u));
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0xe0u));
    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0xe8u));
    fieldAt<be<u32>>(self, 0xa0u) = tmp_4;
    fieldAt<be<u16>>(self, 0xa8u) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u16>>(self, 0xaau) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u16>>(self, 0xa6u) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u16>>(self, 0xa4u) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u32>>(self, 0x9cu) = tmp_2;
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_6;
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_7;
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x8u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_8;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_9) *
                                                       static_cast<f64>(ftmp_9))))))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_15 = static_cast<f32>(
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
                                                     static_cast<f64>(ftmp_9) *
                                                     static_cast<f64>(ftmp_9)))))))))))) *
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
                                                     static_cast<f64>(ftmp_9) *
                                                     static_cast<f64>(ftmp_9)))))))))))))) *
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
                                      static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_9)))))))))) -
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
                                    static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_9)))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_16 = static_cast<f32>(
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
                                                     static_cast<f64>(ftmp_9) *
                                                     static_cast<f64>(ftmp_9)))))))))))) *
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
                                                     static_cast<f64>(ftmp_9) *
                                                     static_cast<f64>(ftmp_9)))))))))))))) *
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
                                      static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_9)))))))))) -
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
                                    static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_9)))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_21 = static_cast<f32>(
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
                                                     static_cast<f64>(ftmp_9) *
                                                     static_cast<f64>(ftmp_9)))))))))))) *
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
                                                     static_cast<f64>(ftmp_9) *
                                                     static_cast<f64>(ftmp_9)))))))))))))) *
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
                                      static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_9)))))))))) -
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
                                    static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_9)))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_15);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_21);
    }
    botw::abi::call<void>(0x02017804u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(self) + 0xacu));
    return;
}

void helper_ai_02591abc(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f64 ftmp_3 =
        std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(1.10000002f))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_3)));
    u32 val_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    if (!(static_cast<s32>(tmp_2) >=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
        val_5 = tmp_2;
    }
    u32 val_6 = tmp_2;
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) <=
          static_cast<s32>(tmp_2))) {
        val_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    }
    fieldAt<be<u32>>(self, 0x98u) = val_5;
    fieldAt<be<u32>>(self, 0x9cu) = val_6;
    if (val_5 != val_6) {
        const u32 res_8 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_8) * static_cast<u64>((val_6 - val_5))) >>
                               32) +
              val_5) ^
             0x80000000u);
        const f32 ftmp_9 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_9);
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_5 ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_11 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_11);
    }
    return;
}

void helper_ai_027f0f84(void* self, u32 param_b, u32 param_c, u32 param_d, void* param_e) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) == 0u) {
        return;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0378da88u, param_b);
        if (res_1 == 0u) {
            if (param_c == 0u) {
                auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x6cu));
                fieldAt<be<u32>>(self, 0x88u) = param_c;
                fieldAt<be<u32>>(self, 0x8cu) = 3u;
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(tmp_2) + 0x844u));
                fieldAt<be<u32>>(tmp_2, 0x8b0u) = 0u;
                fieldAt<be<f32>>(self, 0xd8u) = static_cast<f32>(75.0f);
                fieldAt<be<f32>>(self, 0xdcu) = static_cast<f32>(75.0f);
                fieldAt<be<f32>>(self, 0xe0u) = static_cast<f32>(-1.0f);
            } else {
                if (!(static_cast<s32>(param_c) != 3)) {
                    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x6cu));
                    fieldAt<be<u32>>(self, 0x88u) = param_c;
                    fieldAt<be<u32>>(self, 0x8cu) = 3u;
                    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(tmp_3) + 0x844u));
                    fieldAt<be<u32>>(tmp_3, 0x8b0u) = 0u;
                    fieldAt<be<f32>>(self, 0xd8u) = static_cast<f32>(75.0f);
                    fieldAt<be<f32>>(self, 0xdcu) = static_cast<f32>(75.0f);
                    fieldAt<be<f32>>(self, 0xe0u) = static_cast<f32>(-1.0f);
                }
            }
            if (param_c != 0u) {
                fieldAt<be<u32>>(self, 0x90u) = 0u;
                fieldAt<be<u32>>(self, 0x94u) = 0u;
                return;
            } else {
                if (param_e == nullptr) {
                    fieldAt<be<u32>>(self, 0x90u) = 0u;
                    fieldAt<be<u32>>(self, 0x94u) = 0u;
                    return;
                } else {
                    const f64 ftmp_4 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(
                        static_cast<s32>(static_cast<f32>(fieldAt<be<f32>>(param_e, 0x98u))))));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_4)));
                    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                    fieldAt<be<u32>>(self, 0x90u) = tmp_6;
                    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(param_e, 0x34u));
                    fieldAt<be<u32>>(self, 0x94u) = tmp_7;
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x024984f8u,
                                  (static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) + 0x840u),
                                  param_b, 0u, 0u);
            fieldAt<be<u32>>(self, 0x88u) = param_c;
            fieldAt<be<u32>>(self, 0x8cu) = param_d;
            if (param_c != 0u) {
                fieldAt<be<u32>>(self, 0x90u) = 0u;
                fieldAt<be<u32>>(self, 0x94u) = 0u;
                return;
            } else {
                if (param_e == nullptr) {
                    fieldAt<be<u32>>(self, 0x90u) = 0u;
                    fieldAt<be<u32>>(self, 0x94u) = 0u;
                    return;
                } else {
                    const f64 ftmp_8 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(
                        static_cast<s32>(static_cast<f32>(fieldAt<be<f32>>(param_e, 0x98u))))));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_8)));
                    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                    fieldAt<be<u32>>(self, 0x90u) = tmp_10;
                    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(param_e, 0x34u));
                    fieldAt<be<u32>>(self, 0x94u) = tmp_11;
                    return;
                }
            }
        }
    }
}

void helper_ai_0250b320(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250bf94u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d2eacu>("RopeActorHandle");
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr(), 0xau,
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d2ebcu;
    virtualCallThis<void>(self, 0x38u, 2u, (reinterpret_cast<u8*>(self) + 0x34u));
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(), 0u,
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d2ed0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x80u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100d2ee4u>("\345\257\204\347\224\237\343\201\231\343\202\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250c030u, 0u);
    return;
}

void helper_ai_02d38d84(void* self, f32 fparam_1) {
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
    if (!(ptr_val_7 == nullptr)) {
        const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (!(res_8 == 0u)) {
            if (!(ptr_val_7 == nullptr)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                    static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(std::bit_cast<f64>(
                        static_cast<u64>(static_cast<u32>(static_cast<s32>(fparam_1)))))));
                botw::abi::call<void>(0x02d381d8u, ptr_val_7,
                                      static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                                      static_cast<f32>(0.0f));
            }
        }
    }
    return;
}

void helper_ai_02868b9c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)) ==
              static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
            virtualCallThis<void>(self, 0x4cu, 2u, (reinterpret_cast<u8*>(self) + 0x48u));
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x48u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_4 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x10000u);
    fieldAt<be<u32>>(tmp_3, 0x364u) = tmp_4;
    botw::abi::call<void>(0x02868b0cu, self);
    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<u8>(self, 0x24u) = static_cast<u8>(1u);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x224u));
    fieldAt<be<u32>>(self, 0x2cu) = tmp_10;
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(self, 0x28u) = tmp_13;
    fieldAt<be<u32>>(self, 0x30u) = tmp_14;
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101496acu>("\347\210\206\347\231\272"), nullptr);
    return;
}

u32 helper_ai_025e7848(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(self, 0x94u)) == 0u) {
        if (!(param_b == 0u)) {
            const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1500u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            botw::abi::call<void>(0x0339bd18u, tmp_1);
        }
        return 0u;
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x02951ac0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_3 == 0u) {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_4 != 0u) {
            } else {
                fieldAt<u8>(self, 0x94u) = static_cast<u8>(0u);
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x78u));
                virtualCallThis<void>(self, 0x98u, 2u, (reinterpret_cast<u8*>(self) + 0x78u));
            }
            return 0u;
        } else {
            fieldAt<u8>(self, 0x94u) = static_cast<u8>(0u);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x78u));
            virtualCallThis<u32>(self, 0x98u, 2u, (reinterpret_cast<u8*>(self) + 0x78u));
            virtualCall<void>(self, 0xcu, 39u);
            return 1u;
        }
    }
}

void helper_ai_026b1fc0(void* self) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_4 = ((static_cast<u32>(fieldAt<u8>(self, 0x28u)) | 0xa0u) & 0xefu);
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(tmp_4);
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(0.0f);
    const u32 res_5 = virtualCall<u32>(tmp_1, 0xe8u, 96u);
    if (!(res_5 == 0u)) {
        botw::abi::call<void>(0x03195b04u, res_5);
    }
    void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487250u>()) != 0u)) {
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487250u>() = 1u;
        botw::global_at<be<u32>, 0x1048724cu>() = 0x1010f010u;
        ptr_val_7 = tmp_6;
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
    if (!(ptr_val_10 == nullptr)) {
        u32 loop_val_11 = 0u;
        u32 loop_val_12 = 0xcu;
        while (true) {
            virtualCallThis<void>(ptr_val_10, 0xb58u, 12u,
                                  (reinterpret_cast<u8*>(ptr_val_10) + 0xb4cu), loop_val_11);
            if ((loop_val_12 + 0xffffffffu) != 0u) {
                loop_val_11 = (loop_val_11 + 0x1u);
                loop_val_12 = (loop_val_12 + 0xffffffffu);
                continue;
            } else {
                loop_val_11 = (loop_val_11 + 0x1u);
                loop_val_12 = (loop_val_12 + 0xffffffffu);
                break;
            }
        }
        botw::abi::call<void>(0x032e6914u, ptr_val_10);
    }
    return;
}

u32 helper_ai_032720e8(void* self) {
    botw::GuestLocal<LocalStorage<0x15cu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    botw::abi::call<void>(0x0379c1b4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x3cu, 0u);
    botw::abi::call<void>(0x0379c1b4u, tmp_1, 0x3du, 0u);
    botw::abi::call<void>(0x031ce948u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
    virtualCallThis<u32>(self, 0x3cu, 2u, (reinterpret_cast<u8*>(self) + 0x38u));
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x38u));
    virtualCallThis<u32>(self, 0x44u, 2u, (reinterpret_cast<u8*>(self) + 0x40u));
    botw::abi::call<void>(0x031cf3d4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u), tmp_6,
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)),
                          rodataStr<0x1029cbccu>(""));
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_1;
    fieldAt<u8>(local_buf.ptr(), 0x32u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x33u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x30u) = static_cast<u8>(1u);
    fieldAt<gptr<void>>(local_buf.ptr(), 0x34u) = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x31u) = static_cast<u8>(1u);
    botw::abi::call<void>(0x03c6fe5cu, (tmp_1 + 0x1f8u), local_buf.ptr());
    const u32 res_10 = botw::abi::call<u32>(
        0x031ca008u, static_cast<u32>(botw::global_at<be<u32>, 0x1046d3acu>()));
    botw::abi::call<void>(0x031cf8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u), 2u);
    return res_10;
}

u32 helper_ai_025d1aa8(void* self) {
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == nullptr) {
        return 1u;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x4u))) <= 0) {
            return 1u;
        } else {
            u32 loop_val_1 = static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x4u));
            u32 loop_val_2 = 0u;
            u32 loop_exit_3 = 0u;
            while (true) {
                void* ptr_val_7 = nullptr;
                if (!(static_cast<s32>(loop_val_2) >=
                      static_cast<s32>(static_cast<u32>(
                          fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                                           0x4u))))) {
                    auto* ptr_res_5 = botw::abi::call<void*>(
                        0x03178318u,
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                         0x4u),
                        loop_val_2);
                    ptr_val_7 = ptr_res_5;
                }
                if (ptr_val_7 == nullptr) {
                    if ((loop_val_1 + 0xffffffffu) == 0u) {
                        loop_val_1 = (loop_val_1 + 0xffffffffu);
                        loop_val_2 = (loop_val_2 + 0x1u);
                        loop_exit_3 = 2u;
                        break;
                    } else {
                        loop_val_1 = (loop_val_1 + 0xffffffffu);
                        loop_val_2 = (loop_val_2 + 0x1u);
                        continue;
                    }
                } else {
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_7, 0x9cu))) >
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))) {
                        loop_exit_3 = 2u;
                        break;
                    } else {
                        const u32 res_8 = botw::abi::call<u32>(
                            0x0378daccu, (reinterpret_cast<u8*>(ptr_val_7) + 0x4u),
                            (reinterpret_cast<u8*>(self) + 0x50u));
                        if (res_8 != 0u) {
                            loop_exit_3 = 1u;
                            break;
                        } else {
                            if (((static_cast<u32>(fieldAt<u8>(self, 0x68u)) >> 1u) & 0x1u) == 0u) {
                                if ((loop_val_1 + 0xffffffffu) == 0u) {
                                    loop_val_1 = (loop_val_1 + 0xffffffffu);
                                    loop_val_2 = (loop_val_2 + 0x1u);
                                    loop_exit_3 = 2u;
                                    break;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0xffffffffu);
                                    loop_val_2 = (loop_val_2 + 0x1u);
                                    continue;
                                }
                            } else {
                                const u32 res_9 = botw::abi::call<u32>(0x031766dcu, ptr_val_7, 3u);
                                if (res_9 != 0u) {
                                    loop_exit_3 = 1u;
                                    break;
                                } else {
                                    const u32 res_10 =
                                        botw::abi::call<u32>(0x031766dcu, ptr_val_7, 4u);
                                    if (res_10 == 0u) {
                                        if ((loop_val_1 + 0xffffffffu) == 0u) {
                                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                                            loop_val_2 = (loop_val_2 + 0x1u);
                                            loop_exit_3 = 2u;
                                            break;
                                        } else {
                                            loop_val_1 = (loop_val_1 + 0xffffffffu);
                                            loop_val_2 = (loop_val_2 + 0x1u);
                                            continue;
                                        }
                                    } else {
                                        loop_exit_3 = 1u;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (loop_exit_3 == 1u) {
                return 0u;
            } else {
                return 1u;
            }
        }
    }
}

void helper_ai_02854124(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x285496cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10146b1cu>("DynASKey");
    virtualCallThis<void>(self, 0x2cu, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(), 0u,
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10146b10u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10146b08u>("\345\233\236\350\273\242"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2854a08u, 0u);
    return;
}

u32 helper_ai_02656148(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x03473bc0u, param_b);
    if (static_cast<s32>(res_1) == 10) {
        return 0u;
    } else {
        if (static_cast<s32>(res_1) == 5) {
            return 0u;
        } else {
            if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x8u)), 0x2cu)) ==
                nullptr) {
                const u32 tmp_2 =
                    static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x8u)), 0x194u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_2;
                const f32 fres_3 = botw::abi::call<f32>(
                    0x03465f94u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), res_1);
                if ((((static_cast<f64>(3.40282347e+38f) < static_cast<f64>(std::fabs(fres_3)))
                          ? 1u
                          : 0u) ^
                     0x1u) == 0u) {
                    return 0u;
                } else {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)) == 0u)) {
                        botw::abi::call<void>(0x0347343cu, param_b);
                    }
                    return 1u;
                }
            } else {
                auto* tmp_4 =
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x8u)), 0x2cu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
                const u32 res_8 = virtualCallThis<u32>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x8u)), 0x2cu)),
                    0x0u, 3u, tmp_4);
                if (res_8 != 0u) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)) == 0u)) {
                        botw::abi::call<void>(0x0347343cu, param_b);
                    }
                    return 1u;
                } else {
                    return 0u;
                }
            }
        }
    }
}

u32 helper_ai_0298d9b4(void* self) {
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == nullptr) {
        return 0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x1c4u)) == 0u) {
            return 0u;
        } else {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                         (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                                          0x1c4u),
                                         0x0u)),
                                     0x0u)) == 0u) {
                return 0u;
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(
                            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                             0x1c4u),
                            0x0u)),
                        0x0u)) == 0u) {
                    return 0u;
                } else {
                    u32 loop_val_1 = 0u;
                    u32 loop_val_2 = static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(
                            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                             0x1c4u),
                            0x0u)),
                        0x0u));
                    u32 loop_exit_3 = 0u;
                    while (true) {
                        if (static_cast<u32>(fieldAt<be<u32>>(
                                (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                                 0x1c4u),
                                0x0u)) != 0u) {
                            u32 val_5 = 0u;
                            if (!(static_cast<s32>(loop_val_1) >=
                                  static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(
                                          (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                                           0x1c4u),
                                          0x0u)),
                                      0x0u))))) {
                                const u32 res_4 = botw::abi::call<u32>(
                                    0x03178318u,
                                    rawPtr(fieldAt<gptr<void>>(
                                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                                         0x1c4u),
                                        0x0u)),
                                    loop_val_1);
                                val_5 = res_4;
                            }
                            const u32 res_6 = botw::abi::call<u32>(
                                0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                            if (res_6 == 0u) {
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_exit_3 = 2u;
                                    break;
                                }
                            } else {
                                const u32 res_7 =
                                    botw::abi::call<u32>(0x0378daccu, res_6, (val_5 + 0x4u));
                                if (res_7 == 0u) {
                                    if ((loop_val_2 + 0xffffffffu) != 0u) {
                                        loop_val_1 = (loop_val_1 + 0x1u);
                                        loop_val_2 = (loop_val_2 + 0xffffffffu);
                                        continue;
                                    } else {
                                        loop_val_1 = (loop_val_1 + 0x1u);
                                        loop_val_2 = (loop_val_2 + 0xffffffffu);
                                        loop_exit_3 = 2u;
                                        break;
                                    }
                                } else {
                                    loop_exit_3 = 1u;
                                    break;
                                }
                            }
                        } else {
                            const u32 res_8 = botw::abi::call<u32>(
                                0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                            if (res_8 == 0u) {
                                if ((loop_val_2 + 0xffffffffu) != 0u) {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    continue;
                                } else {
                                    loop_val_1 = (loop_val_1 + 0x1u);
                                    loop_val_2 = (loop_val_2 + 0xffffffffu);
                                    loop_exit_3 = 2u;
                                    break;
                                }
                            } else {
                                const u32 res_9 = botw::abi::call<u32>(0x0378daccu, res_8, 4u);
                                if (res_9 == 0u) {
                                    if ((loop_val_2 + 0xffffffffu) != 0u) {
                                        loop_val_1 = (loop_val_1 + 0x1u);
                                        loop_val_2 = (loop_val_2 + 0xffffffffu);
                                        continue;
                                    } else {
                                        loop_val_1 = (loop_val_1 + 0x1u);
                                        loop_val_2 = (loop_val_2 + 0xffffffffu);
                                        loop_exit_3 = 2u;
                                        break;
                                    }
                                } else {
                                    loop_exit_3 = 1u;
                                    break;
                                }
                            }
                        }
                    }
                    if (loop_exit_3 == 1u) {
                        return 1u;
                    } else {
                        return 0u;
                    }
                }
            }
        }
    }
}

void helper_ai_027d1e24(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27d5fe8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101333c0u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x9cu), local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101333e4u;
    virtualCallThis<void>(self, 0x8cu, 2u, (reinterpret_cast<u8*>(self) + 0x88u));
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)), local_buf.ptr(), 0u,
                          0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x101333ccu>(
            "\343\203\254\343\203\274\343\203\253\347\202\271\343\201\253\347\247\273\345\213\225"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27d6084u, 0u);
    return;
}

u32 helper_ai_02795ff8(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x158u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    virtualCallThis<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x8u, 2u,
                          (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4u),
                          param_b, param_c);
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    virtualCall<void>(param_b, 0x4u, 2u);
    botw::abi::call<void>(0x031cf5fcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u), tmp_2,
                          static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                          rodataStr<0x1012e15cu>(""));
    if (!(param_c == 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = param_c;
    }
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(local_buf.ptr(), 0x31u) = static_cast<u8>(1u);
    fieldAt<u8>(local_buf.ptr(), 0x32u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x30u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x33u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_3;
    fieldAt<gptr<void>>(local_buf.ptr(), 0x34u) = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u);
    const u32 res_4 = botw::abi::call<u32>(0x02b27308u, local_buf.ptr());
    botw::abi::call<void>(0x031cf8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u), 2u);
    return res_4;
}

u32 helper_ai_025f5de8(void* self) {
    if (0 >= static_cast<s32>(static_cast<u32>(
                 fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u)))) {
        return 1u;
    } else {
        u32 loop_val_1 = 0u;
        u32 loop_val_2 = 0u;
        u32 loop_exit_3 = 0u;
        while (true) {
            if (loop_val_1 >= 5u) {
                const u32 res_4 =
                    botw::abi::call<u32>(0x0378c788u, (reinterpret_cast<u8*>(self) + 0x64u));
                if (res_4 != 0u) {
                    if (static_cast<s32>((loop_val_1 + 0x1u)) <
                        static_cast<s32>(static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u)))) {
                        loop_val_1 = (loop_val_1 + 0x1u);
                        loop_val_2 = (loop_val_2 + 0x8u);
                        continue;
                    } else {
                        loop_val_1 = (loop_val_1 + 0x1u);
                        loop_val_2 = (loop_val_2 + 0x8u);
                        loop_exit_3 = 3u;
                        break;
                    }
                } else {
                    loop_exit_3 = 2u;
                    break;
                }
            } else {
                const u32 res_5 = botw::abi::call<u32>(
                    0x0378c788u,
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) + loop_val_2));
                if (res_5 != 0u) {
                    if (static_cast<s32>((loop_val_1 + 0x1u)) <
                        static_cast<s32>(static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u)))) {
                        loop_val_1 = (loop_val_1 + 0x1u);
                        loop_val_2 = (loop_val_2 + 0x8u);
                        continue;
                    } else {
                        loop_val_1 = (loop_val_1 + 0x1u);
                        loop_val_2 = (loop_val_2 + 0x8u);
                        loop_exit_3 = 3u;
                        break;
                    }
                } else {
                    loop_exit_3 = 1u;
                    break;
                }
            }
        }
        if (loop_exit_3 == 1u) {
            return 0u;
        } else if (loop_exit_3 == 2u) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_024bf248(void* self) {
    botw::GuestLocal<LocalStorage<0x158u>> local_buf;
    virtualCallThis<u32>(self, 0x34u, 2u, (reinterpret_cast<u8*>(self) + 0x30u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    virtualCallThis<u32>(self, 0x2cu, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
    botw::abi::call<void>(0x031cf5fcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u), tmp_2,
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)),
                          rodataStr<0x100c7098u>(""));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(local_buf.ptr(), 0x32u) = static_cast<u8>(0u);
    const u32 tmp_6 = static_cast<u32>(botw::global_at<be<u32>, 0x1046d3acu>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_5;
    fieldAt<u8>(local_buf.ptr(), 0x30u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x33u) = static_cast<u8>(0u);
    fieldAt<gptr<void>>(local_buf.ptr(), 0x34u) = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u);
    fieldAt<u8>(local_buf.ptr(), 0x31u) = static_cast<u8>(0u);
    const u32 res_7 = botw::abi::call<u32>(0x031ca008u, tmp_6);
    botw::abi::call<void>(0x031cf8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u), 2u);
    return res_7;
}

void helper_ai_0252f9bc(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100d7578u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                virtualCallThis<void>(self, 0xb4u, 2u, (reinterpret_cast<u8*>(self) + 0xb0u));
                const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0xb0u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_6;
                botw::abi::call<void>(0x03126cb0u, (reinterpret_cast<u8*>(ptr_val_4) + 0xbf0u));
            }
        }
    }
    return;
}

void helper_ai_0285421c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x285496cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10146b30u;
    virtualCallThis<void>(self, 0x2cu, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(), 0u,
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10146b28u>("\345\276\205\346\251\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2854a08u, 0u);
    return;
}

void helper_ai_028b8f14(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ba610u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10156608u>("PartsName");
    virtualCallThis<void>(self, 0x44u, 2u, (reinterpret_cast<u8*>(self) + 0x40u));
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)), local_buf.ptr(), 0u,
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10156614u>("\345\274\276\347\224\237\346\210\220"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ba6acu, 0u);
    return;
}

void helper_ai_024fb644(u32 self, u32 param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x0378db34u, param_b);
    if (res_1 == 0u) {
        return;
    } else {
        u32 loop_val_2 = 0u;
        u32 loop_val_3 = 0u;
        u32 out_val_10 = 0u;
        u32 loop_exit_19 = 0u;
        while (true) {
            u32 loop_val_20 = loop_val_2;
            u32 loop_val_21 = loop_val_3;
            u32 loop_val_22 = loop_val_2;
            u32 loop_exit_38 = 0u;
            while (true) {
                const u32 res_39 =
                    botw::abi::call<u32>(0x0378db34u, ((self + 0x340u) + loop_val_2));
                if (res_39 == 0u) {
                    loop_exit_38 = 3u;
                    break;
                } else {
                    if (static_cast<s32>(loop_val_21) != 9) {
                        if (static_cast<s32>((loop_val_21 + 0x1u)) < 10) {
                            if ((loop_val_21 + 0x1u) >= 0xau) {
                                loop_val_20 = (loop_val_20 + 0xcu);
                                loop_val_21 = (loop_val_21 + 0x1u);
                                loop_val_22 = (loop_val_22 + 0xcu);
                                continue;
                            } else {
                                loop_val_20 = (loop_val_20 + 0xcu);
                                loop_val_21 = (loop_val_21 + 0x1u);
                                loop_val_22 = (loop_val_22 + 0xcu);
                                loop_exit_38 = 1u;
                                break;
                            }
                        } else {
                            loop_val_20 = (loop_val_20 + 0xcu);
                            loop_val_21 = (loop_val_21 + 0x1u);
                            loop_val_22 = (loop_val_22 + 0xcu);
                            loop_exit_38 = 4u;
                            break;
                        }
                    } else {
                        loop_exit_38 = 2u;
                        break;
                    }
                }
            }
            if (loop_exit_38 == 1u) {
                loop_val_2 = loop_val_20;
                loop_val_3 = loop_val_21;
                continue;
            } else if (loop_exit_38 == 2u) {
                loop_val_2 = loop_val_20;
                loop_val_3 = loop_val_21;
                out_val_10 = loop_val_22;
                loop_exit_19 = 1u;
                break;
            } else if (loop_exit_38 == 3u) {
                loop_val_2 = loop_val_20;
                loop_val_3 = loop_val_21;
                out_val_10 = loop_val_22;
                loop_exit_19 = 2u;
                break;
            } else {
                loop_val_2 = loop_val_20;
                loop_val_3 = loop_val_21;
                out_val_10 = loop_val_22;
                loop_exit_19 = 3u;
                break;
            }
        }
        if (loop_exit_19 == 1u) {
            botw::abi::call<void>(0x0378dc60u, ((self + 0x340u) + out_val_10), param_b);
            return;
        } else if (loop_exit_19 == 2u) {
            u32 val_40 = (self + 0x340u);
            if (!(loop_val_3 >= 0xau)) {
                val_40 = ((self + 0x340u) + out_val_10);
            }
            botw::abi::call<void>(0x0378dc60u, val_40, param_b);
            return;
        } else {
            return;
        }
    }
}

void helper_ai_0283b2b4(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    virtualCall<void>(param_b, 0xe8u, 135u, param_b);
    botw::abi::call<void>(0x0316241cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b);
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f64 ftmp_4 =
        std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_4)));
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_8;
    botw::abi::call<void>(0x02b391c4u, (reinterpret_cast<u8*>(self) + 0x54u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x02b38a18u, (reinterpret_cast<u8*>(self) + 0x54u), param_b);
    return;
}

f32 helper_ai_0284a290(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x1cu)) == 0u) {
        return 0.0f;
    } else {
        const f64 ftmp_4 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x18u))))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_4)));
        const f32 fres_7 = botw::abi::call<f32>(0x033ab34cu);
        const f32 fres_8 = virtualCall<f32>(self, 0xcu, 40u);
        return static_cast<f32>(static_cast<f64>(fres_7) * static_cast<f64>(fres_8));
    }
}

void helper_ai_02871d5c(void* self) {
    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
    virtualCallThis<void>(self, 0x50u, 2u, (reinterpret_cast<u8*>(self) + 0x30u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x100u)) == 0u)) {
        botw::abi::call<void>(0x02a3a3e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x100u)),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u, 0u);
        botw::abi::call<void>(0x02a3a3e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x100u)),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 3u, 1u);
    }
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x20u);
    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
    botw::abi::call<void>(0x0379c1b4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1cu, 1u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1014a8d4u>("\347\210\206\347\231\272\344\272\210\347\264\204"),
                     nullptr);
    return;
}

void helper_ai_027e8f7c(void* self) {
    botw::abi::call<void>(0x028a4f60u, self);
    if (static_cast<u32>(fieldAt<u8>(self, 0x98u)) == 0u) {
        virtualCallThis<void>(self, 0x94u, 2u, (reinterpret_cast<u8*>(self) + 0x90u));
        botw::abi::call<void>(
            0x037b8798u, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x90u)),
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x0u)), 0u, 0u);
        return;
    } else {
        virtualCallThis<void>(self, 0x8cu, 2u, (reinterpret_cast<u8*>(self) + 0x88u));
        botw::abi::call<void>(
            0x037b8798u, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)),
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x80u)), 0x0u)), 0u, 0u);
        fieldAt<u8>(self, 0x98u) = static_cast<u8>(0u);
        return;
    }
}

void helper_ai_0285b330(void* self, u32 param_b) {
    if (!(self == nullptr)) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10147c2cu;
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
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(self) + 0xc0u), 4u, 0x20u,
                              0x39883bcu, 0u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xb4u));
        botw::abi::call<void>(0x0284aeb8u, self, 0u);
        if (!((param_b & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void helper_ai_02995b70(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 2u;
    auto* tmp_3 =
        (reinterpret_cast<u8*>(
             (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu))) + 0xeb8u)) +
         static_cast<u32>(
             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) * 12));
    fieldAt<be<f32>>(tmp_3, 0x8u) = static_cast<f32>(-1.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 1u;
    auto* tmp_5 =
        (reinterpret_cast<u8*>(
             (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu))) + 0xeb8u)) +
         static_cast<u32>(
             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u))) * 12));
    fieldAt<be<f32>>(tmp_5, 0x8u) = static_cast<f32>(-1.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
    auto* tmp_9 =
        (reinterpret_cast<u8*>(
             (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu))) + 0xeb8u)) +
         static_cast<u32>(
             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u))) * 12));
    fieldAt<be<f32>>(tmp_9, 0x8u) = static_cast<f32>(-1.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 3u;
    auto* tmp_13 =
        (reinterpret_cast<u8*>(
             (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu))) + 0xeb8u)) +
         static_cast<u32>(
             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu))) * 12));
    fieldAt<be<f32>>(tmp_13, 0x8u) = static_cast<f32>(-1.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0xeu;
    auto* tmp_14 =
        (reinterpret_cast<u8*>(
             (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu))) + 0xeb8u)) +
         static_cast<u32>(
             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u))) * 12));
    fieldAt<be<f32>>(tmp_14, 0x8u) = static_cast<f32>(-1.0f);
    return;
}

void helper_ai_028721b4(void* self) {
    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
    virtualCallThis<void>(self, 0x50u, 2u, (reinterpret_cast<u8*>(self) + 0x30u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x100u)) == 0u)) {
        botw::abi::call<void>(0x02a3a3e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x100u)),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u, 0u);
        botw::abi::call<void>(0x02a3a3e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x100u)),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 3u, 1u);
    }
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x20u);
    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1014a904u>("\347\210\206\347\231\272"), nullptr);
    return;
}

void helper_ai_02504540(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xa8u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            virtualCallThis<void>(self, 0xacu, 2u, (reinterpret_cast<u8*>(self) + 0xa8u));
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0xa8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    return;
}

void helper_ai_025045e4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xb0u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            virtualCallThis<void>(self, 0xb4u, 2u, (reinterpret_cast<u8*>(self) + 0xb0u));
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0xb0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    return;
}

void helper_ai_02504688(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xb8u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            virtualCallThis<void>(self, 0xbcu, 2u, (reinterpret_cast<u8*>(self) + 0xb8u));
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0xb8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    return;
}

void helper_ai_0250472c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xc0u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            virtualCallThis<void>(self, 0xc4u, 2u, (reinterpret_cast<u8*>(self) + 0xc0u));
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0xc0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    return;
}

void helper_ai_025047d0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            virtualCallThis<void>(self, 0xccu, 2u, (reinterpret_cast<u8*>(self) + 0xc8u));
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    return;
}

u32 helper_ai_02529a48(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0xd0u)) == 0u) {
        u32 loop_val_1 = 0u;
        u32 loop_val_2 = 0u;
        void* loop_ptr_3 = (reinterpret_cast<u8*>(self) + 0x24u);
        u32 loop_exit_4 = 0u;
        while (true) {
            u32 loop_val_5 = loop_val_1;
            u32 loop_val_6 = loop_val_2;
            void* loop_ptr_7 = loop_ptr_3;
            u32 loop_exit_23 = 0u;
            while (true) {
                const u32 res_24 = botw::abi::call<u32>(0x0378c788u, loop_ptr_3);
                if (res_24 == 0u) {
                    if (static_cast<s32>((loop_val_6 + 0x1u)) < 20) {
                        if ((loop_val_6 + 0x1u) >= 0x14u) {
                            loop_val_6 = (loop_val_6 + 0x1u);
                            loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x8u);
                            continue;
                        } else {
                            loop_val_6 = (loop_val_6 + 0x1u);
                            loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x8u);
                            loop_exit_23 = 2u;
                            break;
                        }
                    } else {
                        loop_val_6 = (loop_val_6 + 0x1u);
                        loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x8u);
                        loop_exit_23 = 3u;
                        break;
                    }
                } else {
                    if (static_cast<s32>((loop_val_5 + 0x1u)) >=
                        static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xd4u)))) {
                        loop_val_5 = (loop_val_5 + 0x1u);
                        loop_exit_23 = 1u;
                        break;
                    } else {
                        if (static_cast<s32>((loop_val_6 + 0x1u)) < 20) {
                            if ((loop_val_6 + 0x1u) >= 0x14u) {
                                loop_val_5 = (loop_val_5 + 0x1u);
                                loop_val_6 = (loop_val_6 + 0x1u);
                                loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x8u);
                                continue;
                            } else {
                                loop_val_5 = (loop_val_5 + 0x1u);
                                loop_val_6 = (loop_val_6 + 0x1u);
                                loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x8u);
                                loop_exit_23 = 2u;
                                break;
                            }
                        } else {
                            loop_val_5 = (loop_val_5 + 0x1u);
                            loop_val_6 = (loop_val_6 + 0x1u);
                            loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x8u);
                            loop_exit_23 = 3u;
                            break;
                        }
                    }
                }
            }
            if (loop_exit_23 == 1u) {
                loop_val_1 = loop_val_5;
                loop_val_2 = loop_val_6;
                loop_ptr_3 = loop_ptr_7;
                loop_exit_4 = 1u;
                break;
            } else if (loop_exit_23 == 2u) {
                loop_val_1 = loop_val_5;
                loop_val_2 = loop_val_6;
                loop_ptr_3 = loop_ptr_7;
                continue;
            } else {
                loop_val_1 = loop_val_5;
                loop_val_2 = loop_val_6;
                loop_ptr_3 = loop_ptr_7;
                loop_exit_4 = 2u;
                break;
            }
        }
        if (loop_exit_4 == 1u) {
            return 1u;
        } else {
            return 0u;
        }
    } else {
        return 1u;
    }
}

void helper_ai_02682fa4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x170u)), 0x0u)) ==
              static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
            virtualCallThis<void>(self, 0x174u, 2u, (reinterpret_cast<u8*>(self) + 0x170u));
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x170u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    return;
}

void helper_ai_02683fb0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x178u)), 0x0u)) ==
              static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
            virtualCallThis<void>(self, 0x17cu, 2u, (reinterpret_cast<u8*>(self) + 0x178u));
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x178u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    return;
}

u32 helper_ai_026a5494(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1010d178u;
        ptr_val_3 = tmp_2;
    }
    u32 val_9 = 0x64u;
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        u32 val_8 = 0x64u;
        if (!(res_4 == 0u)) {
            u32 val_7 = 0x64u;
            if (!(ptr_val_3 == nullptr)) {
                const f64 ftmp_5 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(
                    static_cast<s32>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0x9f4u))))));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                    static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_5)));
                val_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    return val_9;
}

void helper_ai_02871e14(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x030ea2f4u, self);
    if (!(res_1 == 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
        fieldAt<u8>(tmp_2, 0x0u) = static_cast<u8>(1u);
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0u)) {
        botw::abi::call<void>(
            0x03489294u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)), 0u);
    }
    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
    virtualCallThis<void>(self, 0x50u, 2u, (reinterpret_cast<u8*>(self) + 0x30u));
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1014a8e4u>("\346\211\200\346\214\201"), nullptr);
    return;
}

void helper_ai_026a5cc0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010d4bcu;
    botw::abi::call<void>(0x0339bd18u, tmp_1);
    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010d4b4u>("\345\276\205\346\251\237"), nullptr);
    return;
}

void helper_ai_026a5d90(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010d4d0u;
    botw::abi::call<void>(0x0339bd38u, tmp_1);
    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010d4c8u>("\350\265\267\345\213\225"), nullptr);
    return;
}

void helper_ai_0293cbc4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1016b814u>("Open");
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    botw::abi::call<void>(0x0339bd18u, tmp_1);
    fieldAt<u8>(self, 0x60u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
    virtualCallThis<void>(self, 0x64u, 2u, (reinterpret_cast<u8*>(self) + 0x44u));
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)) == nullptr)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x7cu));
        fieldAt<u8>(tmp_2, 0x20u) = static_cast<u8>(0u);
    }
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1016b81cu>(
            "\343\202\257\343\203\255\343\203\274\343\202\272\345\276\205\346\251\237"),
        nullptr);
    return;
}

void helper_ai_026e01c4(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0u)) {
        const u32 tmp_1 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            1u);
        botw::abi::call<void>(0x0317f700u, tmp_1, 0u);
    }
    fieldAt<u8>(self, 0x80u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x64u));
    virtualCallThis<void>(self, 0x84u, 2u, (reinterpret_cast<u8*>(self) + 0x64u));
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10116124u>("\350\246\226\347\225\214\346\260\227\343\201\245\343\201\215"),
        nullptr);
    return;
}

void helper_ai_024f80a4(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    virtualCallThis<void>(self, 0x24u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    virtualCallThis<void>(self, 0x2cu, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x1046d3acu>());
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
    botw::abi::call<void>(0x031cb6fcu, tmp_3, local_buf.ptr(),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    return;
}

void helper_ai_0253c804(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        virtualCallThis<void>(self, 0x13cu, 2u, (reinterpret_cast<u8*>(self) + 0x138u));
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x138u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
        botw::abi::call<void>(0x0370dcf8u);
    }
    return;
}

void helper_ai_0268bb54(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    virtualCallThis<void>(self, 0x30u, 2u, (reinterpret_cast<u8*>(self) + 0x2cu));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    botw::abi::call<void>(0x0370dcfcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)),
                          local_buf.ptr(), 0u, 0u, 1u, 1u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010a0b4u>("\347\265\202\344\272\206"), nullptr);
    return;
}

u32 helper_ai_02994f40(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xbu;
    const u32 res_1 =
        botw::abi::call<u32>(0x02994ee8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    if (res_1 != 0u) {
        return 0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                (reinterpret_cast<u8*>(
                     (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu))) + 0xeb8u)) +
                 static_cast<u32>(
                     static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) *
                     12)),
                0x0u))) > static_cast<f64>(1.1920929e-07f)) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

void helper_ai_02536464(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::abi::call<void>(0x034c0f1cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        ptr_val_2 = tmp_1;
    }
    botw::abi::call<void>(0x0339bd70u, ptr_val_2);
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100d8550u>("\346\211\200\346\214\201"), nullptr);
    return;
}

void helper_ai_02857ec4(void* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    virtualCall<void>(self, 0xcu, 25u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
    const u32 res_1 = botw::abi::call<u32>(0x02857a78u, self, local_buf.ptr());
    if (!(res_1 == 0u)) {
        fieldAt<u8>(self, 0x60u) = static_cast<u8>(0u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
        virtualCallThis<void>(self, 0x64u, 2u, (reinterpret_cast<u8*>(self) + 0x44u));
        botw::abi::call<void>(0x02857c64u, self,
                              static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)));
    }
    return;
}

void helper_ai_028a4d48(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::abi::call<void>(0x034c0f1cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        ptr_val_2 = tmp_1;
    }
    botw::abi::call<void>(0x0339bd70u, ptr_val_2);
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10153bbcu>("\346\211\200\346\214\201"), nullptr);
    return;
}

void helper_ai_028a58b8(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::abi::call<void>(0x034c0f1cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        ptr_val_2 = tmp_1;
    }
    botw::abi::call<void>(0x0339bd70u, ptr_val_2);
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
    virtualCallThis<void>(self, 0x44u, 2u, (reinterpret_cast<u8*>(self) + 0x24u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10153db4u>("\346\211\200\346\214\201"), nullptr);
    return;
}

void helper_ai_02605c34(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x02605b98u, self, 0u, 0u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f5308u>("\351\243\276\343\202\212\347\224\237\346\210\220"),
                     nullptr);
    return;
}

void helper_ai_02605cb0(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x02605b98u, self, 0u, 1u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f5318u>("\345\276\205\346\251\237"), nullptr);
    return;
}

void helper_ai_02605dac(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x02605b98u, self, 0u, 0u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f5320u>("\351\243\276\343\202\213"), nullptr);
    return;
}

void helper_ai_02605e28(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x02605b98u, self, 1u, 0u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f5328u>("\351\243\276\343\202\212\345\276\205\346\251\237"),
                     nullptr);
    return;
}

void helper_ai_02605ea4(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x02605b98u, self, 0u, 0u);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100f5338u>("\351\243\276\343\202\212\343\202\262\343\203\203\343\203\210"),
        nullptr);
    return;
}

void helper_ai_0275ec50(void* self) {
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
    virtualCallThis<void>(self, 0x44u, 2u, (reinterpret_cast<u8*>(self) + 0x24u));
    botw::abi::call<void>(0x02e14da8u, 0u, 0u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101267d8u>("\345\276\205\346\251\237"), nullptr);
    return;
}

void helper_ai_0278773c(void* self) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    botw::abi::call<void>(0x0339a0c4u);
    botw::abi::call<void>(0x0339bd58u, tmp_1);
    fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x28u));
    virtualCallThis<void>(self, 0x48u, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012c624u>("\350\243\205\345\202\231\343\201\202\343\202\212"),
                     nullptr);
    return;
}

void helper_ai_02999cd8(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
    auto* tmp_4 =
        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(tmp_1) + 0xeb8u)) +
         static_cast<u32>(
             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) * 12));
    fieldAt<be<f32>>(tmp_4, 0x8u) = static_cast<f32>(0.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    auto* tmp_6 =
        (reinterpret_cast<u8*>(
             (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu))) + 0xeb8u)) +
         static_cast<u32>(
             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u))) * 12));
    fieldAt<be<f32>>(tmp_6, 0x8u) = static_cast<f32>(0.0f);
    auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 3u;
    auto* tmp_9 =
        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(tmp_8) + 0xeb8u)) +
         static_cast<u32>(
             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u))) * 12));
    fieldAt<be<f32>>(tmp_9, 0x8u) = static_cast<f32>(0.0f);
    return;
}

void helper_ai_0250c2d0(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100d3088u>("\347\210\206\347\231\272"), nullptr);
    return;
}

void helper_ai_02566970(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e14a8u>("Off\350\265\267\345\213\225"), nullptr);
    return;
}

void helper_ai_025669e0(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e14b4u>("On\350\265\267\345\213\225"), nullptr);
    return;
}

void helper_ai_0275ed24(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
    virtualCallThis<void>(self, 0x44u, 2u, (reinterpret_cast<u8*>(self) + 0x24u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101267e0u>("\350\265\267\345\213\225"), nullptr);
    return;
}

void helper_ai_027876cc(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x28u));
    virtualCallThis<void>(self, 0x48u, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012c614u>("\350\243\205\345\202\231\343\201\252\343\201\227"),
                     nullptr);
    return;
}

void helper_ai_02933ab8(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10169f38u>("\350\265\267\345\213\225"), nullptr);
    return;
}

void helper_ai_0296914c(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x54u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x38u));
    virtualCallThis<void>(self, 0x58u, 2u, (reinterpret_cast<u8*>(self) + 0x38u));
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1016fb9cu>("\350\265\267\345\213\225\345\276\214\345\276\205\346\251\237"),
        nullptr);
    return;
}

void helper_ai_02969340(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x54u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x38u));
    virtualCallThis<void>(self, 0x58u, 2u, (reinterpret_cast<u8*>(self) + 0x38u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1016fbb4u>("\350\265\267\345\213\225"), nullptr);
    return;
}

void helper_ai_029693b0(void* self) {
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x54u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x38u));
    virtualCallThis<void>(self, 0x58u, 2u, (reinterpret_cast<u8*>(self) + 0x38u));
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1016fbbcu>("\345\206\215\350\265\267\345\213\225\346\272\226\345\202\231"),
        nullptr);
    return;
}

u32 helper_ai_02834694(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_1 ^ 0x80000000u);
    const u32 tmp_4 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    const f64 ftmp_5 =
        std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_5)));
    return (((static_cast<s32>(tmp_4) >
              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

void helper_ai_028a0e00(void* self) {
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        virtualCallThis<void>(self, 0x24u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
        botw::abi::call<void>(0x037b8798u, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                              1u, 0u, 0u);
    }
    return;
}

void helper_ai_0256681c(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e1490u>("On\345\276\205\346\251\237"), nullptr);
    return;
}

void helper_ai_02566884(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e149cu>("Off\345\276\205\346\251\237"), nullptr);
    return;
}

void helper_ai_026833d8(void* self) {
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x180u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        virtualCallThis<void>(self, 0x184u, 2u, (reinterpret_cast<u8*>(self) + 0x180u));
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    return;
}

void helper_ai_02933988(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10169f20u>("On\345\276\205\346\251\237"), nullptr);
    return;
}

void helper_ai_029339f0(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10169f2cu>("Off\345\276\205\346\251\237"), nullptr);
    return;
}

void helper_ai_029691bc(void* self) {
    fieldAt<u8>(self, 0x54u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x38u));
    virtualCallThis<void>(self, 0x58u, 2u, (reinterpret_cast<u8*>(self) + 0x38u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1016fbacu>("\345\276\205\346\251\237"), nullptr);
    return;
}

void helper_ai_025c4170(void* self) {
    fieldAt<u8>(self, 0x10cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xf0u));
    virtualCallThis<void>(self, 0x110u, 2u, (reinterpret_cast<u8*>(self) + 0xf0u));
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x164u)) != 0u)) {
        botw::abi::call<void>(0x025c239cu, self, 1u);
    }
    return;
}

void helper_ai_0297cac0(void* self) {
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        virtualCallThis<void>(self, 0x70u, 2u, (reinterpret_cast<u8*>(self) + 0x6cu));
        botw::abi::call<void>(0x0359baa8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    return;
}

void helper_ai_02761a90(void* self) {
    fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x28u));
    virtualCallThis<void>(self, 0x48u, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
    return;
}

void helper_ai_02550ce4(void* self) {
    fieldAt<u8>(self, 0x64u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x48u));
    virtualCallThis<void>(self, 0x68u, 2u, (reinterpret_cast<u8*>(self) + 0x48u));
    return;
}

void helper_ai_0256b9f4(void* self) {
    fieldAt<u8>(self, 0x74u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x58u));
    virtualCallThis<void>(self, 0x78u, 2u, (reinterpret_cast<u8*>(self) + 0x58u));
    return;
}

void helper_ai_028a4cfc(void* self) {
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4cu));
    virtualCallThis<void>(self, 0x6cu, 2u, (reinterpret_cast<u8*>(self) + 0x4cu));
    return;
}

void helper_ai_028a586c(void* self) {
    fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x50u));
    virtualCallThis<void>(self, 0x70u, 2u, (reinterpret_cast<u8*>(self) + 0x50u));
    return;
}

void helper_ai_028e740c(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    return;
}

u32 helper_ai_02796d98(void* self) {
    virtualCallThis<u32>(self, 0x10u, 2u, (reinterpret_cast<u8*>(self) + 0xcu));
    return static_cast<u32>(fieldAt<be<u32>>(self, 0xcu));
}
BOTW_EXPORT(0x027d8a18, &helper_ai_027d8a18);
BOTW_EXPORT(0x02846674, &helper_ai_02846674);
BOTW_EXPORT(0x02688ffc, &helper_ai_02688ffc);
BOTW_EXPORT(0x0264a694, &helper_ai_0264a694);
BOTW_EXPORT(0x025c262c, &helper_ai_025c262c);
BOTW_EXPORT(0x025de384, &helper_ai_025de384);
BOTW_EXPORT(0x02791acc, &helper_ai_02791acc);
BOTW_EXPORT(0x0279ba40, &helper_ai_0279ba40);
BOTW_EXPORT(0x027c18d4, &helper_ai_027c18d4);
BOTW_EXPORT(0x0282a75c, &helper_ai_0282a75c);
BOTW_EXPORT(0x02979ea8, &helper_ai_02979ea8);
BOTW_EXPORT(0x02666ab4, &helper_ai_02666ab4);
BOTW_EXPORT(0x025f5eb0, &helper_ai_025f5eb0);
BOTW_EXPORT(0x02899c44, &helper_ai_02899c44);
BOTW_EXPORT(0x0250af34, &helper_ai_0250af34);
BOTW_EXPORT(0x02730f74, &helper_ai_02730f74);
BOTW_EXPORT(0x028a2e40, &helper_ai_028a2e40);
BOTW_EXPORT(0x024d51c0, &helper_ai_024d51c0);
BOTW_EXPORT(0x028b8fd4, &helper_ai_028b8fd4);
BOTW_EXPORT(0x025c4308, &helper_ai_025c4308);
BOTW_EXPORT(0x032766a8, &helper_ai_032766a8);
BOTW_EXPORT(0x025a2d40, &helper_ai_025a2d40);
BOTW_EXPORT(0x024c037c, &helper_ai_024c037c);
BOTW_EXPORT(0x02591abc, &helper_ai_02591abc);
BOTW_EXPORT(0x027f0f84, &helper_ai_027f0f84);
BOTW_EXPORT(0x0250b320, &helper_ai_0250b320);
BOTW_EXPORT(0x02d38d84, &helper_ai_02d38d84);
BOTW_EXPORT(0x02868b9c, &helper_ai_02868b9c);
BOTW_EXPORT(0x025e7848, &helper_ai_025e7848);
BOTW_EXPORT(0x026b1fc0, &helper_ai_026b1fc0);
BOTW_EXPORT(0x032720e8, &helper_ai_032720e8);
BOTW_EXPORT(0x025d1aa8, &helper_ai_025d1aa8);
BOTW_EXPORT(0x02854124, &helper_ai_02854124);
BOTW_EXPORT(0x02656148, &helper_ai_02656148);
BOTW_EXPORT(0x0298d9b4, &helper_ai_0298d9b4);
BOTW_EXPORT(0x027d1e24, &helper_ai_027d1e24);
BOTW_EXPORT(0x02795ff8, &helper_ai_02795ff8);
BOTW_EXPORT(0x025f5de8, &helper_ai_025f5de8);
BOTW_EXPORT(0x024bf248, &helper_ai_024bf248);
BOTW_EXPORT(0x0252f9bc, &helper_ai_0252f9bc);
BOTW_EXPORT(0x0285421c, &helper_ai_0285421c);
BOTW_EXPORT(0x028b8f14, &helper_ai_028b8f14);
BOTW_EXPORT(0x024fb644, &helper_ai_024fb644);
BOTW_EXPORT(0x0283b2b4, &helper_ai_0283b2b4);
BOTW_EXPORT(0x0284a290, &helper_ai_0284a290);
BOTW_EXPORT(0x02871d5c, &helper_ai_02871d5c);
BOTW_EXPORT(0x027e8f7c, &helper_ai_027e8f7c);
BOTW_EXPORT(0x0285b330, &helper_ai_0285b330);
BOTW_EXPORT(0x02995b70, &helper_ai_02995b70);
BOTW_EXPORT(0x028721b4, &helper_ai_028721b4);
BOTW_EXPORT(0x02504540, &helper_ai_02504540);
BOTW_EXPORT(0x025045e4, &helper_ai_025045e4);
BOTW_EXPORT(0x02504688, &helper_ai_02504688);
BOTW_EXPORT(0x0250472c, &helper_ai_0250472c);
BOTW_EXPORT(0x025047d0, &helper_ai_025047d0);
BOTW_EXPORT(0x02529a48, &helper_ai_02529a48);
BOTW_EXPORT(0x02682fa4, &helper_ai_02682fa4);
BOTW_EXPORT(0x02683fb0, &helper_ai_02683fb0);
BOTW_EXPORT(0x026a5494, &helper_ai_026a5494);
BOTW_EXPORT(0x02871e14, &helper_ai_02871e14);
BOTW_EXPORT(0x026a5cc0, &helper_ai_026a5cc0);
BOTW_EXPORT(0x026a5d90, &helper_ai_026a5d90);
BOTW_EXPORT(0x0293cbc4, &helper_ai_0293cbc4);
BOTW_EXPORT(0x026e01c4, &helper_ai_026e01c4);
BOTW_EXPORT(0x024f80a4, &helper_ai_024f80a4);
BOTW_EXPORT(0x0253c804, &helper_ai_0253c804);
BOTW_EXPORT(0x0268bb54, &helper_ai_0268bb54);
BOTW_EXPORT(0x02994f40, &helper_ai_02994f40);
BOTW_EXPORT(0x02536464, &helper_ai_02536464);
BOTW_EXPORT(0x02857ec4, &helper_ai_02857ec4);
BOTW_EXPORT(0x028a4d48, &helper_ai_028a4d48);
BOTW_EXPORT(0x028a58b8, &helper_ai_028a58b8);
BOTW_EXPORT(0x02605c34, &helper_ai_02605c34);
BOTW_EXPORT(0x02605cb0, &helper_ai_02605cb0);
BOTW_EXPORT(0x02605dac, &helper_ai_02605dac);
BOTW_EXPORT(0x02605e28, &helper_ai_02605e28);
BOTW_EXPORT(0x02605ea4, &helper_ai_02605ea4);
BOTW_EXPORT(0x0275ec50, &helper_ai_0275ec50);
BOTW_EXPORT(0x0278773c, &helper_ai_0278773c);
BOTW_EXPORT(0x02999cd8, &helper_ai_02999cd8);
BOTW_EXPORT(0x0250c2d0, &helper_ai_0250c2d0);
BOTW_EXPORT(0x02566970, &helper_ai_02566970);
BOTW_EXPORT(0x025669e0, &helper_ai_025669e0);
BOTW_EXPORT(0x0275ed24, &helper_ai_0275ed24);
BOTW_EXPORT(0x027876cc, &helper_ai_027876cc);
BOTW_EXPORT(0x02933ab8, &helper_ai_02933ab8);
BOTW_EXPORT(0x0296914c, &helper_ai_0296914c);
BOTW_EXPORT(0x02969340, &helper_ai_02969340);
BOTW_EXPORT(0x029693b0, &helper_ai_029693b0);
BOTW_EXPORT(0x02834694, &helper_ai_02834694);
BOTW_EXPORT(0x028a0e00, &helper_ai_028a0e00);
BOTW_EXPORT(0x0256681c, &helper_ai_0256681c);
BOTW_EXPORT(0x02566884, &helper_ai_02566884);
BOTW_EXPORT(0x026833d8, &helper_ai_026833d8);
BOTW_EXPORT(0x02933988, &helper_ai_02933988);
BOTW_EXPORT(0x029339f0, &helper_ai_029339f0);
BOTW_EXPORT(0x029691bc, &helper_ai_029691bc);
BOTW_EXPORT(0x025c4170, &helper_ai_025c4170);
BOTW_EXPORT(0x0297cac0, &helper_ai_0297cac0);
BOTW_EXPORT(0x02761a90, &helper_ai_02761a90);
BOTW_EXPORT(0x02550ce4, &helper_ai_02550ce4);
BOTW_EXPORT(0x0256b9f4, &helper_ai_0256b9f4);
BOTW_EXPORT(0x028a4cfc, &helper_ai_028a4cfc);
BOTW_EXPORT(0x028a586c, &helper_ai_028a586c);
BOTW_EXPORT(0x028e740c, &helper_ai_028e740c);
BOTW_EXPORT(0x02796d98, &helper_ai_02796d98);

} // namespace uking::ai
