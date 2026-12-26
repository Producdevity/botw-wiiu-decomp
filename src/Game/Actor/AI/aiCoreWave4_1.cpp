// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void calc_GuardianTargetLost_026a376c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x6ccu>> local_buf;
    botw::abi::call<void>(0x02674a84u);
    auto* ptr_res_1 = botw::abi::call<void*>(0x02674c94u, self);
    if (ptr_res_1 == nullptr) {
        return;
    } else {
        u32 val_5 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(ptr_res_1, 0x49u)) == 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x1010cde4u>("\351\237\263\345\217\215\345\277\234");
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_4 = 0u;
            if (!(res_3 != 0u)) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        if (val_5 == 0u) {
            auto* child_6 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_7 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
            u32 val_128 = 0u;
            if (flag_7) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                    rodataStr<0x1010cde4u>("\351\237\263\345\217\215\345\277\234");
                const u32 res_8 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                u32 val_64 = 0u;
                if (res_8 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                    const u32 res_9 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    u32 val_59 = 0u;
                    if (res_9 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x1010cdd4u>(
                            "\345\221\250\345\233\262\343\202\222\350\246\213\343\202\213");
                        const u32 res_10 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        u32 val_54 = 0u;
                        if (res_10 == 0u) {
                            const u32 res_11 = botw::abi::call<u32>(0x02674dfcu, self);
                            u32 val_14 = 0u;
                            if (!(res_11 == 0u)) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                    rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                                const u32 res_12 =
                                    botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                                u32 val_13 = 0u;
                                if (!(res_12 == 0u)) {
                                    val_13 = 1u;
                                }
                                val_14 = val_13;
                            }
                            val_54 = val_14;
                        } else {
                            auto* tmp_15 = rawPtr(fieldAt<gptr<void>>(self, 0x4cu));
                            fieldAt<be<u32>>(self, 0x38u) =
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) + 0x1u);
                            u32 val_53 = 0u;
                            if (static_cast<s32>(
                                    static_cast<u32>(fieldAt<be<u32>>(tmp_15, 0x0u))) <=
                                static_cast<s32>(
                                    (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) + 0x1u))) {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                const u32 res_16 = botw::abi::call<u32>(0x02674dfcu, self);
                                u32 val_19 = 0u;
                                if (!(res_16 == 0u)) {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                        rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                                    const u32 res_17 =
                                        botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                                    u32 val_18 = 0u;
                                    if (!(res_17 == 0u)) {
                                        val_18 = 1u;
                                    }
                                    val_19 = val_18;
                                }
                                val_53 = val_19;
                            } else {
                                const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(self, 0x34u));
                                const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(self, 0x30u));
                                fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_21);
                                const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu));
                                fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_23);
                                fieldAt<be<f32>>(self, 0x20u) = static_cast<f32>(ftmp_25);
                                botw::abi::call<void>(0x026a3400u, self);
                                const f32 ftmp_27 = (-(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))));
                                const f32 ftmp_29 = static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))) -
                                    static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))))));
                                const u32 res_31 = botw::abi::call<u32>(
                                    0x030c499cu,
                                    static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
                                    ((((res_31 << 23u) | (res_31 >> 9u)) & 0x7fffffu) |
                                     0x3f800000u);
                                const f32 ftmp_38 = static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                              static_cast<f64>(1.0f))) *
                                          static_cast<f64>(ftmp_29)) +
                                         static_cast<f64>(ftmp_27)))));
                                fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_38);
                                const u32 res_40 = botw::abi::call<u32>(
                                    0x030c499cu,
                                    static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                                    ((((res_40 << 23u) | (res_40 >> 9u)) & 0x7fffffu) |
                                     0x3f800000u);
                                const f32 ftmp_47 = static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x34u))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(1.0f))) *
                                          static_cast<f64>(ftmp_29)) +
                                         static_cast<f64>(ftmp_27)))));
                                fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_47);
                                botw::abi::call<void>(0x02674e00u, self, 6u);
                                const u32 res_49 = botw::abi::call<u32>(0x02674dfcu, self);
                                u32 val_52 = 0u;
                                if (!(res_49 == 0u)) {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                        rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                                    const u32 res_50 =
                                        botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                                    u32 val_51 = 0u;
                                    if (!(res_50 == 0u)) {
                                        val_51 = 1u;
                                    }
                                    val_52 = val_51;
                                }
                                val_53 = val_52;
                            }
                            val_54 = val_53;
                        }
                        val_59 = val_54;
                    } else {
                        botw::abi::call<void>(0x026a375cu, self);
                        const u32 res_55 = botw::abi::call<u32>(0x02674dfcu, self);
                        u32 val_58 = 0u;
                        if (!(res_55 == 0u)) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                            const u32 res_56 =
                                botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                            u32 val_57 = 0u;
                            if (!(res_56 == 0u)) {
                                val_57 = 1u;
                            }
                            val_58 = val_57;
                        }
                        val_59 = val_58;
                    }
                    val_64 = val_59;
                } else {
                    botw::abi::call<void>(0x026a3400u, self);
                    const u32 res_60 = botw::abi::call<u32>(0x02674dfcu, self);
                    u32 val_63 = 0u;
                    if (!(res_60 == 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                        const u32 res_61 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                        u32 val_62 = 0u;
                        if (!(res_61 == 0u)) {
                            val_62 = 1u;
                        }
                        val_63 = val_62;
                    }
                    val_64 = val_63;
                }
                val_128 = val_64;
            } else {
                const bool flag_65 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
                u32 val_127 = 0u;
                if (!flag_65) {
                    const u32 res_66 = botw::abi::call<u32>(0x02674dfcu, self);
                    u32 val_69 = 0u;
                    if (!(res_66 == 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                        const u32 res_67 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                        u32 val_68 = 0u;
                        if (!(res_67 == 0u)) {
                            val_68 = 1u;
                        }
                        val_69 = val_68;
                    }
                    val_127 = val_69;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                        rodataStr<0x1010cde4u>("\351\237\263\345\217\215\345\277\234");
                    const u32 res_70 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    u32 val_126 = 0u;
                    if (res_70 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                        const u32 res_71 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        u32 val_121 = 0u;
                        if (res_71 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x1010cdd4u>(
                                    "\345\221\250\345\233\262\343\202\222\350\246\213\343\202\213");
                            const u32 res_72 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                            u32 val_116 = 0u;
                            if (res_72 == 0u) {
                                const u32 res_73 = botw::abi::call<u32>(0x02674dfcu, self);
                                u32 val_76 = 0u;
                                if (!(res_73 == 0u)) {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                        rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                                    const u32 res_74 =
                                        botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                                    u32 val_75 = 0u;
                                    if (!(res_74 == 0u)) {
                                        val_75 = 1u;
                                    }
                                    val_76 = val_75;
                                }
                                val_116 = val_76;
                            } else {
                                auto* tmp_77 = rawPtr(fieldAt<gptr<void>>(self, 0x4cu));
                                fieldAt<be<u32>>(self, 0x38u) =
                                    (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) + 0x1u);
                                u32 val_115 = 0u;
                                if (static_cast<s32>(
                                        static_cast<u32>(fieldAt<be<u32>>(tmp_77, 0x0u))) <=
                                    static_cast<s32>(
                                        (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) + 0x1u))) {
                                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    const u32 res_78 = botw::abi::call<u32>(0x02674dfcu, self);
                                    u32 val_81 = 0u;
                                    if (!(res_78 == 0u)) {
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                            rodataStr<0x10263910u>("");
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                            rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                                        const u32 res_79 = botw::abi::call<u32>(0x037b82e8u, self,
                                                                                local_buf.ptr());
                                        u32 val_80 = 0u;
                                        if (!(res_79 == 0u)) {
                                            val_80 = 1u;
                                        }
                                        val_81 = val_80;
                                    }
                                    val_115 = val_81;
                                } else {
                                    const f32 ftmp_83 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x34u));
                                    const f32 ftmp_85 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x30u));
                                    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_83);
                                    const f32 ftmp_87 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu));
                                    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_85);
                                    fieldAt<be<f32>>(self, 0x20u) = static_cast<f32>(ftmp_87);
                                    botw::abi::call<void>(0x026a3400u, self);
                                    const f32 ftmp_89 = (-(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))));
                                    const f32 ftmp_91 = static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))) -
                                        static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))))));
                                    const u32 res_93 = botw::abi::call<u32>(
                                        0x030c499cu,
                                        static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
                                        ((((res_93 << 23u) | (res_93 >> 9u)) & 0x7fffffu) |
                                         0x3f800000u);
                                    const f32 ftmp_100 = static_cast<f32>(
                                        static_cast<f64>(
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) +
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                  static_cast<f64>(1.0f))) *
                                              static_cast<f64>(ftmp_91)) +
                                             static_cast<f64>(ftmp_89)))));
                                    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_100);
                                    const u32 res_102 = botw::abi::call<u32>(
                                        0x030c499cu,
                                        static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                                        ((((res_102 << 23u) | (res_102 >> 9u)) & 0x7fffffu) |
                                         0x3f800000u);
                                    const f32 ftmp_109 = static_cast<f32>(
                                        static_cast<f64>(
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x34u))) +
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                                  static_cast<f64>(1.0f))) *
                                              static_cast<f64>(ftmp_91)) +
                                             static_cast<f64>(ftmp_89)))));
                                    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_109);
                                    botw::abi::call<void>(0x02674e00u, self, 6u);
                                    const u32 res_111 = botw::abi::call<u32>(0x02674dfcu, self);
                                    u32 val_114 = 0u;
                                    if (!(res_111 == 0u)) {
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                            rodataStr<0x10263910u>("");
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                            rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                                        const u32 res_112 = botw::abi::call<u32>(0x037b82e8u, self,
                                                                                 local_buf.ptr());
                                        u32 val_113 = 0u;
                                        if (!(res_112 == 0u)) {
                                            val_113 = 1u;
                                        }
                                        val_114 = val_113;
                                    }
                                    val_115 = val_114;
                                }
                                val_116 = val_115;
                            }
                            val_121 = val_116;
                        } else {
                            botw::abi::call<void>(0x026a375cu, self);
                            const u32 res_117 = botw::abi::call<u32>(0x02674dfcu, self);
                            u32 val_120 = 0u;
                            if (!(res_117 == 0u)) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                    rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                                const u32 res_118 =
                                    botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                                u32 val_119 = 0u;
                                if (!(res_118 == 0u)) {
                                    val_119 = 1u;
                                }
                                val_120 = val_119;
                            }
                            val_121 = val_120;
                        }
                        val_126 = val_121;
                    } else {
                        botw::abi::call<void>(0x026a3400u, self);
                        const u32 res_122 = botw::abi::call<u32>(0x02674dfcu, self);
                        u32 val_125 = 0u;
                        if (!(res_122 == 0u)) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x1010cdccu>("\347\247\273\345\213\225");
                            const u32 res_123 =
                                botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                            u32 val_124 = 0u;
                            if (!(res_123 == 0u)) {
                                val_124 = 1u;
                            }
                            val_125 = val_124;
                        }
                        val_126 = val_125;
                    }
                    val_127 = val_126;
                }
                val_128 = val_127;
            }
            if (!(val_128 == 0u)) {
                auto* tmp_129 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_132 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                const f32 ftmp_134 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) -
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(ftmp_132);
                f32 fval_174 = 0.0f;
                f32 fval_175 = 0.0f;
                if (static_cast<f64>(-0.5f) > static_cast<f64>(ftmp_134)) {
                    const f32 ftmp_136 = static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x214u));
                    const f32 ftmp_138 = static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x224u));
                    botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x3cu),
                                          static_cast<f32>(0.0f));
                    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu))) >
                            static_cast<f64>(300.0f)))) {
                        botw::abi::call<void>(0x026a375cu, self);
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
                    }
                    fval_174 = ftmp_138;
                    fval_175 = ftmp_136;
                } else {
                    f32 fval_172 = 0.0f;
                    f32 fval_173 = 0.0f;
                    if (static_cast<f64>(ftmp_134) > static_cast<f64>(0.5f)) {
                        const f32 ftmp_140 = static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x214u));
                        const f32 ftmp_142 = static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x224u));
                        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x3cu),
                                              static_cast<f32>(0.0f));
                        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu))) >
                                static_cast<f64>(300.0f)))) {
                            botw::abi::call<void>(0x026a375cu, self);
                            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
                        }
                        fval_172 = ftmp_142;
                        fval_173 = ftmp_140;
                    } else {
                        f32 fval_170 = 0.0f;
                        f32 fval_171 = 0.0f;
                        if (static_cast<f64>(-0.5f) >
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x44u))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x214u)))))) {
                            const f32 ftmp_144 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x214u));
                            const f32 ftmp_146 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x224u));
                            botw::abi::call<void>(0x0379241cu,
                                                  (reinterpret_cast<u8*>(self) + 0x3cu),
                                                  static_cast<f32>(0.0f));
                            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        self, 0x3cu))) > static_cast<f64>(300.0f)))) {
                                botw::abi::call<void>(0x026a375cu, self);
                                fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
                            }
                            fval_170 = ftmp_146;
                            fval_171 = ftmp_144;
                        } else {
                            f32 fval_168 = 0.0f;
                            f32 fval_169 = 0.0f;
                            if (static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x44u))) -
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        tmp_129, 0x214u))))) > static_cast<f64>(0.5f)) {
                                const f32 ftmp_148 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x214u));
                                const f32 ftmp_150 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x224u));
                                botw::abi::call<void>(0x0379241cu,
                                                      (reinterpret_cast<u8*>(self) + 0x3cu),
                                                      static_cast<f32>(0.0f));
                                if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            self, 0x3cu))) > static_cast<f64>(300.0f)))) {
                                    botw::abi::call<void>(0x026a375cu, self);
                                    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
                                }
                                fval_168 = ftmp_150;
                                fval_169 = ftmp_148;
                            } else {
                                f32 fval_166 = 0.0f;
                                f32 fval_167 = 0.0f;
                                if (static_cast<f64>(-0.5f) >
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x48u))) -
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(tmp_129, 0x224u)))))) {
                                    const f32 ftmp_152 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x214u));
                                    const f32 ftmp_154 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x224u));
                                    botw::abi::call<void>(0x0379241cu,
                                                          (reinterpret_cast<u8*>(self) + 0x3cu),
                                                          static_cast<f32>(0.0f));
                                    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                self, 0x3cu))) > static_cast<f64>(300.0f)))) {
                                        botw::abi::call<void>(0x026a375cu, self);
                                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
                                    }
                                    fval_166 = ftmp_154;
                                    fval_167 = ftmp_152;
                                } else {
                                    f32 fval_164 = 0.0f;
                                    f32 fval_165 = 0.0f;
                                    if (static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                static_cast<f32>(fieldAt<be<f32>>(self, 0x48u))) -
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                tmp_129, 0x224u))))) > static_cast<f64>(0.5f)) {
                                        const f32 ftmp_156 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x214u));
                                        const f32 ftmp_158 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x224u));
                                        botw::abi::call<void>(0x0379241cu,
                                                              (reinterpret_cast<u8*>(self) + 0x3cu),
                                                              static_cast<f32>(0.0f));
                                        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    self, 0x3cu))) > static_cast<f64>(300.0f)))) {
                                            botw::abi::call<void>(0x026a375cu, self);
                                            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
                                        }
                                        fval_164 = ftmp_158;
                                        fval_165 = ftmp_156;
                                    } else {
                                        const f32 ftmp_160 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x214u));
                                        const f32 ftmp_162 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_129, 0x224u));
                                        botw::abi::call<void>(0x0379241cu,
                                                              (reinterpret_cast<u8*>(self) + 0x3cu),
                                                              static_cast<f32>(1.0f));
                                        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    self, 0x3cu))) > static_cast<f64>(300.0f)))) {
                                            botw::abi::call<void>(0x026a375cu, self);
                                            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
                                        }
                                        fval_164 = ftmp_162;
                                        fval_165 = ftmp_160;
                                    }
                                    fval_166 = fval_164;
                                    fval_167 = fval_165;
                                }
                                fval_168 = fval_166;
                                fval_169 = fval_167;
                            }
                            fval_170 = fval_168;
                            fval_171 = fval_169;
                        }
                        fval_172 = fval_170;
                        fval_173 = fval_171;
                    }
                    fval_174 = fval_172;
                    fval_175 = fval_173;
                }
                fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(fval_175);
                fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_132);
                fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(fval_174);
            }
            return;
        } else {
            const u32 res_176 = botw::abi::call<u32>(
                0x02674f50u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
            if (res_176 == 0u) {
                return;
            } else {
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u),
                                      0x20u, 0x34u, 0x26a3f0cu);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x6c8u) = 0u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                    rodataStr<0x1010cdf0u>("TargetPos");
                botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0xffffffffu);
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x1010cde4u>("\351\237\263\345\217\215\345\277\234"),
                                 nullptr);
                botw::abi::call<void>(0x02674e00u, self, 2u);
                botw::abi::call<void>(0x02674e3cu, self, 0u);
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u),
                                      0x20u, 0x34u, 0x26a3fa8u, 0u);
                return;
            }
        }
    }
}

void enter_ForestGiantClosestAttackSelect_0261f8d4(ksys::act::ai::Ai* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x78u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* ptr_res_2 =
        botw::abi::call<void*>(0x0294eb44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_4 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_10);
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_12);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_14);
    botw::abi::call<void>(0x02b6659cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), tmp_3);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_16;
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_17;
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_18;
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>((-(ftmp_19)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>((-(ftmp_21)));
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x40u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>((-(ftmp_23)));
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x44u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_25;
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu));
    const f32 ftmp_28 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u))) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u))));
    const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_27;
    const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_26;
    const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_32);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_34);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_30);
    f32 fval_44 = static_cast<f32>((
        (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
        static_cast<f64>(static_cast<f32>(((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28))))));
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                       static_cast<f64>(ftmp_28))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_38 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28)))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28)))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                               static_cast<f64>(ftmp_28)))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                         static_cast<f64>(ftmp_28)))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_39 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28)))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28)))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                               static_cast<f64>(ftmp_28)))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                         static_cast<f64>(ftmp_28)))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_40 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28)))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28)))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                               static_cast<f64>(ftmp_28)))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                         static_cast<f64>(ftmp_28)))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_38);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_39);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_40);
        fval_44 = static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                       static_cast<f64>(ftmp_28))))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28)))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                           static_cast<f64>(ftmp_28)))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                               static_cast<f64>(ftmp_28)))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_34) * static_cast<f64>(ftmp_34)) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_32) * static_cast<f64>(ftmp_32)) +
                                         static_cast<f64>(ftmp_28)))))))))) *
                    static_cast<f64>(0.5f))))));
    }
    if (!(!(static_cast<f64>(fval_44) < static_cast<f64>(1.1920929e-07f)))) {
        const f32 ftmp_45 = static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>());
        const f32 ftmp_47 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>());
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_47);
        const f32 ftmp_49 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_45);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_49);
    }
    const u32 tmp_51 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_52 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const u32 tmp_53 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x68u) = tmp_53;
    fieldAt<be<u32>>(local_buf.ptr(), 0x64u) = tmp_52;
    fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_51;
    botw::abi::call<void>(0x037cfcc4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
    f32 fval_74 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    f32 fval_75 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    f32 fval_76 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             local_buf.ptr(), 0x10u))))))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_62 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x10u)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x10u)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x10u)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x10u)))))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_66 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x10u)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x10u)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x10u)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x10u)))))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_67 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x10u)))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x10u)))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x10u)))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 local_buf.ptr(), 0x10u)))))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_66);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_67);
        const f32 ftmp_70 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_72 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_62);
        fval_74 = ftmp_62;
        fval_75 = ftmp_70;
        fval_76 = ftmp_72;
    }
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(fval_76);
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(fval_75);
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(fval_74);
    const f32 ftmp_77 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
    const f32 ftmp_78 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(ftmp_77);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(ftmp_78);
    const u32 tmp_83 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4cu));
    const u32 tmp_84 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x48u));
    const f32 ftmp_89 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_83;
    const f32 ftmp_91 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_89);
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_84;
    const u32 tmp_93 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x50u));
    const f32 ftmp_94 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_93;
    if (static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_91) *
                                                    static_cast<f64>(ftmp_91))))))))) >
        static_cast<f64>(0.0f)) {
        const f32 ftmp_106 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_91) *
                                               static_cast<f64>(ftmp_91)))))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_91) *
                                               static_cast<f64>(ftmp_91)))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_91) * static_cast<f64>(ftmp_91)))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_91) *
                                                              static_cast<f64>(ftmp_91)))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_107 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_91) *
                                               static_cast<f64>(ftmp_91)))))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_91) *
                                               static_cast<f64>(ftmp_91)))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_91) * static_cast<f64>(ftmp_91)))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_91) *
                                                              static_cast<f64>(ftmp_91)))))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_112 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_91) *
                                               static_cast<f64>(ftmp_91)))))))))))) *
                         static_cast<f64>((
                             1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_91) *
                                               static_cast<f64>(ftmp_91)))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                               static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(ftmp_91) * static_cast<f64>(ftmp_91)))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_91) *
                                                              static_cast<f64>(ftmp_91)))))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_112);
        if (static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>((-(
                             (static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>((
                                      1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                (static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                                static_cast<f64>(static_cast<f32>((
                                                    (static_cast<f64>(ftmp_94) *
                                                     static_cast<f64>(ftmp_94)) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(ftmp_91) *
                                                        static_cast<f64>(ftmp_91)))))))))))) *
                                  static_cast<f64>((
                                      1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                (static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                                static_cast<f64>(static_cast<f32>((
                                                    (static_cast<f64>(ftmp_94) *
                                                     static_cast<f64>(ftmp_94)) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(ftmp_91) *
                                                        static_cast<f64>(ftmp_91)))))))))))))) *
                              static_cast<f64>(static_cast<f32>((
                                  (static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                  static_cast<f64>(static_cast<f32>((
                                      (static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_91) *
                                                           static_cast<f64>(ftmp_91)))))))))) -
                             static_cast<f64>(3.0f))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>((
                                     (static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                     static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_94) * static_cast<f64>(ftmp_94)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_91) *
                                                              static_cast<f64>(ftmp_91)))))))))))) *
                             static_cast<f64>(0.5f)))))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>((-(
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>((
                                             1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                                 (static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                                 static_cast<f64>(static_cast<f32>((
                                                     (static_cast<f64>(ftmp_94) *
                                                      static_cast<f64>(ftmp_94)) +
                                                     static_cast<f64>(static_cast<f32>(
                                                         static_cast<f64>(ftmp_91) *
                                                         static_cast<f64>(ftmp_91)))))))))))) *
                                         static_cast<f64>((
                                             1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                                 (static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                                 static_cast<f64>(static_cast<f32>((
                                                     (static_cast<f64>(ftmp_94) *
                                                      static_cast<f64>(ftmp_94)) +
                                                     static_cast<f64>(static_cast<f32>(
                                                         static_cast<f64>(ftmp_91) *
                                                         static_cast<f64>(ftmp_91)))))))))))))) *
                                     static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                         static_cast<f64>(static_cast<f32>((
                                             (static_cast<f64>(ftmp_94) *
                                              static_cast<f64>(ftmp_94)) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(ftmp_91) *
                                                 static_cast<f64>(ftmp_91)))))))))) -
                                    static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((
                                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_94) *
                                                        static_cast<f64>(ftmp_94)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_91) *
                                                           static_cast<f64>(ftmp_91)))))))))))) *
                                    static_cast<f64>(0.5f))))))))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>((-(
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_94) *
                                                        static_cast<f64>(ftmp_94)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_91) *
                                                           static_cast<f64>(ftmp_91)))))))))))) *
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_94) *
                                                        static_cast<f64>(ftmp_94)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_91) *
                                                           static_cast<f64>(ftmp_91)))))))))))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         ((static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                          static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(ftmp_94) *
                                                static_cast<f64>(ftmp_94)) +
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_91) *
                                                   static_cast<f64>(ftmp_91)))))))))) -
                                    static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((
                                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_94) *
                                                        static_cast<f64>(ftmp_94)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_91) *
                                                           static_cast<f64>(ftmp_91)))))))))))) *
                                    static_cast<f64>(0.5f)))))))))))))) < static_cast<f64>(0.0f)) {
            botw::abi::call<void>(0x0261f864u, self, params);
            return;
        } else {
            if (static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) *
                      static_cast<f64>(ftmp_112)) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) *
                             static_cast<f64>(ftmp_106))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x4u))) *
                             static_cast<f64>(ftmp_107)))))))) < static_cast<f64>(0.0f)) {
                const u32 res_114 = botw::abi::call<u32>(
                    0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                if (static_cast<s32>(static_cast<u32>(
                        (static_cast<u64>(res_114) * static_cast<u64>(0x64u)) >> 32)) >=
                    static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) -
                                      static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                                           fieldAt<be<u32>>(self, 0x2cu))) *
                                                       5)))) {
                    botw::abi::call<void>(0x0261f89cu, self, params);
                    return;
                } else {
                    botw::abi::call<void>(0x0261f864u, self, params);
                    return;
                }
            } else {
                if (static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u)))))))))) <
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) *
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))))) {
                    const u32 res_115 = botw::abi::call<u32>(
                        0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                    if (static_cast<s32>(static_cast<u32>(
                            (static_cast<u64>(res_115) * static_cast<u64>(0x64u)) >> 32)) >=
                        static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) -
                                          static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                                               fieldAt<be<u32>>(self, 0x2cu))) *
                                                           5)))) {
                        botw::abi::call<void>(0x0261f89cu, self, params);
                        return;
                    } else {
                        botw::abi::call<void>(0x0261f864u, self, params);
                        return;
                    }
                } else {
                    const u32 res_116 = botw::abi::call<u32>(
                        0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                    if (static_cast<s32>(static_cast<u32>(
                            (static_cast<u64>(res_116) * static_cast<u64>(0x64u)) >> 32)) <
                        static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) -
                                          static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                                               fieldAt<be<u32>>(self, 0x2cu))) *
                                                           5)))) {
                        botw::abi::call<void>(0x0261f864u, self, params);
                        return;
                    } else {
                        botw::abi::call<void>(0x0261f89cu, self, params);
                        return;
                    }
                }
            }
        }
    } else {
        if (!(static_cast<f64>(static_cast<f32>(
                  ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))))) +
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) *
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               local_buf.ptr(), 0x28u)))))))))) < static_cast<f64>(0.0f))) {
            if (static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x8u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x0u))) *
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x4u))) *
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                local_buf.ptr(), 0x28u)))))))))) < static_cast<f64>(0.0f)) {
                const u32 res_117 = botw::abi::call<u32>(
                    0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                if (static_cast<s32>(static_cast<u32>(
                        (static_cast<u64>(res_117) * static_cast<u64>(0x64u)) >> 32)) >=
                    static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) -
                                      static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                                           fieldAt<be<u32>>(self, 0x2cu))) *
                                                       5)))) {
                    botw::abi::call<void>(0x0261f89cu, self, params);
                    return;
                } else {
                    botw::abi::call<void>(0x0261f864u, self, params);
                    return;
                }
            } else {
                if (static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u)))))))))) <
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) *
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))))) {
                    const u32 res_118 = botw::abi::call<u32>(
                        0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                    if (static_cast<s32>(static_cast<u32>(
                            (static_cast<u64>(res_118) * static_cast<u64>(0x64u)) >> 32)) >=
                        static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) -
                                          static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                                               fieldAt<be<u32>>(self, 0x2cu))) *
                                                           5)))) {
                        botw::abi::call<void>(0x0261f89cu, self, params);
                        return;
                    } else {
                        botw::abi::call<void>(0x0261f864u, self, params);
                        return;
                    }
                } else {
                    const u32 res_119 = botw::abi::call<u32>(
                        0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                    if (static_cast<s32>(static_cast<u32>(
                            (static_cast<u64>(res_119) * static_cast<u64>(0x64u)) >> 32)) <
                        static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) -
                                          static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                                               fieldAt<be<u32>>(self, 0x2cu))) *
                                                           5)))) {
                        botw::abi::call<void>(0x0261f864u, self, params);
                        return;
                    } else {
                        botw::abi::call<void>(0x0261f89cu, self, params);
                        return;
                    }
                }
            }
        } else {
            botw::abi::call<void>(0x0261f864u, self, params);
            return;
        }
    }
}

void calc_EnemyChaseTargetAndAction_0259b62c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    botw::abi::call<void>(0x0277e9d4u, self);
    const u32 res_1 = botw::abi::call<u32>(0x0277f32cu, self);
    if (res_1 == 0u) {
        botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (flag_3) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            if (res_4 == 0u) {
                return;
            } else {
                auto* child_5 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_6 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_5));
                if (!flag_6) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        } else {
            const bool flag_7 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!flag_7) {
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                const u32 res_8 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                if (res_8 == 0u) {
                    return;
                } else {
                    auto* child_9 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_10 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
                    if (!flag_10) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            }
        }
    } else {
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
        fieldAt<u8>(local_buf.ptr(), 0xcu) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x14u) = static_cast<u8>(0u);
        const u32 res_12 = botw::abi::call<u32>(0x0378da88u, tmp_11);
        if (res_12 == 0u) {
            auto* ptr_res_13 =
                botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x0u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_14);
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_19);
            botw::abi::call<void>(0x029505e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
            auto* child_21 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_22 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_21));
            if (flag_22) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                const u32 res_23 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                if (res_23 == 0u) {
                    return;
                } else {
                    auto* child_24 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_25 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_24));
                    if (!flag_25) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            } else {
                const bool flag_26 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_21));
                if (!flag_26) {
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                    const u32 res_27 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    if (res_27 == 0u) {
                        return;
                    } else {
                        auto* child_28 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                             ->vcallGetCurrentChild();
                        const bool flag_29 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_28));
                        if (!flag_29) {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    }
                }
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x4u))) == -1) {
                botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      0u);
                auto* ptr_res_31 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_31, 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_32);
                const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_31, 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_34);
                const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_31, 0x2cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_37);
                botw::abi::call<void>(0x029505e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      2u);
                auto* child_39 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_40 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_39));
                if (flag_40) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                    const u32 res_41 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    if (res_41 == 0u) {
                        return;
                    } else {
                        auto* child_42 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                             ->vcallGetCurrentChild();
                        const bool flag_43 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_42));
                        if (!flag_43) {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    }
                } else {
                    const bool flag_44 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_39));
                    if (!flag_44) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                        const u32 res_45 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        if (res_45 == 0u) {
                            return;
                        } else {
                            auto* child_46 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                 ->vcallGetCurrentChild();
                            const bool flag_47 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_46));
                            if (!flag_47) {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            } else {
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        }
                    }
                }
            } else {
                auto* tmp_48 = rawPtr(fieldAt<gptr<void>>(self, 0x4cu));
                const u32 res_49 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)));
                auto* ptr_res_50 = botw::abi::call<void*>(
                    0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_48, 0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>(tmp_48, 0x4u)),
                    static_cast<u32>(fieldAt<u8>(tmp_48, 0x8u)));
                if (!(ptr_res_50 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100e8c50u;
                    }
                    const u32 res_53 = virtualCall<u32>(ptr_res_50, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_54 = ptr_res_50;
                    if (!(res_53 != 0u)) {
                        ptr_val_54 = nullptr;
                    }
                    botw::abi::call<void>(
                        0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), ptr_val_54);
                }
                if (res_49 == 0u) {
                    auto* ptr_res_55 = botw::abi::call<void*>(
                        0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    const f32 ftmp_56 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_55, 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_56);
                    const f32 ftmp_58 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_55, 0x1cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_58);
                    const f32 ftmp_61 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_55, 0x2cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_61);
                    botw::abi::call<void>(0x029505e4u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                          local_buf.ptr());
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
                    auto* child_63 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_64 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_63));
                    if (flag_64) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                        const u32 res_65 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        if (res_65 == 0u) {
                            return;
                        } else {
                            auto* child_66 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                 ->vcallGetCurrentChild();
                            const bool flag_67 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_66));
                            if (!flag_67) {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            } else {
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        }
                    } else {
                        const bool flag_68 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_63));
                        if (!flag_68) {
                            return;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                            const u32 res_69 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                            if (res_69 == 0u) {
                                return;
                            } else {
                                auto* child_70 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                     ->vcallGetCurrentChild();
                                const bool flag_71 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_70));
                                if (!flag_71) {
                                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    return;
                                } else {
                                    aiSetFinished(
                                        reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_49);
                    auto* ptr_res_72 = botw::abi::call<void*>(
                        0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    const f32 ftmp_73 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_72, 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_73);
                    const f32 ftmp_75 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_72, 0x1cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_75);
                    const f32 ftmp_78 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_72, 0x2cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_78);
                    botw::abi::call<void>(0x029505e4u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                          local_buf.ptr());
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
                    auto* child_80 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_81 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_80));
                    if (flag_81) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                        const u32 res_82 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        if (res_82 == 0u) {
                            return;
                        } else {
                            auto* child_83 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                 ->vcallGetCurrentChild();
                            const bool flag_84 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_83));
                            if (!flag_84) {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            } else {
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        }
                    } else {
                        const bool flag_85 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_80));
                        if (!flag_85) {
                            return;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100e8c68u;
                            const u32 res_86 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                            if (res_86 == 0u) {
                                return;
                            } else {
                                auto* child_87 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                     ->vcallGetCurrentChild();
                                const bool flag_88 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_87));
                                if (!flag_88) {
                                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    return;
                                } else {
                                    aiSetFinished(
                                        reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void calc_PlayerWaterFall_02d30038(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x6b8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x037b84ecu, self);
    if (res_1 != 0u) {
        return;
    } else {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (!flag_3) {
            auto* child_4 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_5 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
            if (flag_5) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x101e24fcu>("\346\275\234\346\260\264\347\247\273\345\213\225");
                const u32 res_6 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_6 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x101e24d0u>("\347\231\273\343\202\212");
                    const u32 res_7 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (!(res_7 == 0u)) {
                        botw::abi::call<void>(
                            0x02d2fce0u, self,
                            rodataStr<0x101e250cu>(
                                "\343\202\270\343\203\243\343\203\263\343\203\227"),
                            0x0u);
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x0420cbd8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0x20u,
                                          0x34u, 0x2d307a0u);
                    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101e24c8u>("RailPtr");
                    botw::abi::call<void>(0x030ec604u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), tmp_8,
                                          local_buf.ptr(), 0xbu, 0xffffffffu);
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101e24f0u>("FrontDir");
                    botw::abi::call<void>(
                        0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                        (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xffffffffu);
                    botw::abi::call<void>(0x02d2fce0u, self,
                                          rodataStr<0x101e24d0u>("\347\231\273\343\202\212"),
                                          reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u);
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0x20u,
                                          0x34u, 0x2d3083cu, 0u);
                    return;
                }
            } else {
                const bool flag_9 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
                if (!flag_9) {
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x101e24fcu>("\346\275\234\346\260\264\347\247\273\345\213\225");
                    const u32 res_10 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (res_10 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                            rodataStr<0x101e24d0u>("\347\231\273\343\202\212");
                        const u32 res_11 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (!(res_11 == 0u)) {
                            botw::abi::call<void>(
                                0x02d2fce0u, self,
                                rodataStr<0x101e250cu>(
                                    "\343\202\270\343\203\243\343\203\263\343\203\227"),
                                0x0u);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x0420cbd8u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                              0x20u, 0x34u, 0x2d307a0u);
                        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101e24c8u>("RailPtr");
                        botw::abi::call<void>(0x030ec604u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                              tmp_12, local_buf.ptr(), 0xbu, 0xffffffffu);
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101e24f0u>("FrontDir");
                        botw::abi::call<void>(
                            0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                            (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xffffffffu);
                        botw::abi::call<void>(0x02d2fce0u, self,
                                              rodataStr<0x101e24d0u>("\347\231\273\343\202\212"),
                                              reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u);
                        botw::abi::call<void>(0x0420cd64u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                              0x20u, 0x34u, 0x2d3083cu, 0u);
                        return;
                    }
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x101e24d8u;
            const u32 res_13 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
            if (res_13 == 0u) {
                auto* child_14 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_15 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_14));
                if (flag_15) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x101e24fcu>("\346\275\234\346\260\264\347\247\273\345\213\225");
                    const u32 res_16 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (res_16 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                            rodataStr<0x101e24d0u>("\347\231\273\343\202\212");
                        const u32 res_17 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (!(res_17 == 0u)) {
                            botw::abi::call<void>(
                                0x02d2fce0u, self,
                                rodataStr<0x101e250cu>(
                                    "\343\202\270\343\203\243\343\203\263\343\203\227"),
                                0x0u);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x0420cbd8u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                              0x20u, 0x34u, 0x2d307a0u);
                        const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101e24c8u>("RailPtr");
                        botw::abi::call<void>(0x030ec604u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                              tmp_18, local_buf.ptr(), 0xbu, 0xffffffffu);
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101e24f0u>("FrontDir");
                        botw::abi::call<void>(
                            0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                            (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xffffffffu);
                        botw::abi::call<void>(0x02d2fce0u, self,
                                              rodataStr<0x101e24d0u>("\347\231\273\343\202\212"),
                                              reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u);
                        botw::abi::call<void>(0x0420cd64u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                              0x20u, 0x34u, 0x2d3083cu, 0u);
                        return;
                    }
                } else {
                    const bool flag_19 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_14));
                    if (!flag_19) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x101e24fcu>(
                            "\346\275\234\346\260\264\347\247\273\345\213\225");
                        const u32 res_20 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (res_20 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                rodataStr<0x101e24d0u>("\347\231\273\343\202\212");
                            const u32 res_21 = botw::abi::call<u32>(
                                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                            if (!(res_21 == 0u)) {
                                botw::abi::call<void>(
                                    0x02d2fce0u, self,
                                    rodataStr<0x101e250cu>(
                                        "\343\202\270\343\203\243\343\203\263\343\203\227"),
                                    0x0u);
                            }
                            return;
                        } else {
                            botw::abi::call<void>(0x0420cbd8u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  0x20u, 0x34u, 0x2d307a0u);
                            const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x101e24c8u>("RailPtr");
                            botw::abi::call<void>(0x030ec604u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  tmp_22, local_buf.ptr(), 0xbu, 0xffffffffu);
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x101e24f0u>("FrontDir");
                            botw::abi::call<void>(0x030ec7dcu,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  (reinterpret_cast<u8*>(self) + 0x4cu),
                                                  local_buf.ptr(), 0xffffffffu);
                            botw::abi::call<void>(
                                0x02d2fce0u, self,
                                rodataStr<0x101e24d0u>("\347\231\273\343\202\212"),
                                reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u);
                            botw::abi::call<void>(0x0420cd64u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  0x20u, 0x34u, 0x2d3083cu, 0u);
                            return;
                        }
                    }
                }
            } else {
                auto* tmp_23 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_28 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1238u),
                        0x0u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x58u))));
                const f32 ftmp_29 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1238u),
                        0x4u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu))));
                const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(self, 0x60u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_28);
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_29);
                const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                const f32 ftmp_35 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_23, 0x1240u))) -
                    static_cast<f64>(ftmp_30));
                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_32;
                fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_35);
                const u32 tmp_37 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_37;
                const u32 tmp_38 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                const f32 ftmp_43 = static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))))));
                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_38;
                void* ptr_val_45 = tmp_23;
                f32 fval_46 = 0.0f;
                if (!(!(static_cast<f64>(static_cast<f32>(
                            ((static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                     local_buf.ptr(), 0x2cu)))))))) > static_cast<f64>(0.0f)))) {
                    ptr_val_45 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    fval_46 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_43)))) *
                                 static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_43)))))) *
                             static_cast<f64>(ftmp_43)) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_43)))) *
                            static_cast<f64>(0.5f))));
                }
                if (!(static_cast<f64>(
                          static_cast<f32>(static_cast<f64>(fval_46) * static_cast<f64>(ftmp_43))) <
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(ptr_val_45, 0x1ae4u))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(ptr_val_45, 0x1b18u))))))) {
                    auto* child_47 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_48 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_47));
                    if (flag_48) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x101e24fcu>(
                            "\346\275\234\346\260\264\347\247\273\345\213\225");
                        const u32 res_49 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (res_49 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                rodataStr<0x101e24d0u>("\347\231\273\343\202\212");
                            const u32 res_50 = botw::abi::call<u32>(
                                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                            if (!(res_50 == 0u)) {
                                botw::abi::call<void>(
                                    0x02d2fce0u, self,
                                    rodataStr<0x101e250cu>(
                                        "\343\202\270\343\203\243\343\203\263\343\203\227"),
                                    0x0u);
                            }
                            return;
                        } else {
                            botw::abi::call<void>(0x0420cbd8u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  0x20u, 0x34u, 0x2d307a0u);
                            const u32 tmp_51 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x101e24c8u>("RailPtr");
                            botw::abi::call<void>(0x030ec604u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  tmp_51, local_buf.ptr(), 0xbu, 0xffffffffu);
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x101e24f0u>("FrontDir");
                            botw::abi::call<void>(0x030ec7dcu,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  (reinterpret_cast<u8*>(self) + 0x4cu),
                                                  local_buf.ptr(), 0xffffffffu);
                            botw::abi::call<void>(
                                0x02d2fce0u, self,
                                rodataStr<0x101e24d0u>("\347\231\273\343\202\212"),
                                reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u);
                            botw::abi::call<void>(0x0420cd64u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  0x20u, 0x34u, 0x2d3083cu, 0u);
                            return;
                        }
                    } else {
                        const bool flag_52 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_47));
                        if (!flag_52) {
                            return;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                rodataStr<0x101e24fcu>(
                                    "\346\275\234\346\260\264\347\247\273\345\213\225");
                            const u32 res_53 = botw::abi::call<u32>(
                                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                            if (res_53 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                    rodataStr<0x101e24d0u>("\347\231\273\343\202\212");
                                const u32 res_54 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                                if (!(res_54 == 0u)) {
                                    botw::abi::call<void>(
                                        0x02d2fce0u, self,
                                        rodataStr<0x101e250cu>(
                                            "\343\202\270\343\203\243\343\203\263\343\203\227"),
                                        0x0u);
                                }
                                return;
                            } else {
                                botw::abi::call<void>(
                                    0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    0x20u, 0x34u, 0x2d307a0u);
                                const u32 tmp_55 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                    rodataStr<0x101e24c8u>("RailPtr");
                                botw::abi::call<void>(
                                    0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    tmp_55, local_buf.ptr(), 0xbu, 0xffffffffu);
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                    rodataStr<0x101e24f0u>("FrontDir");
                                botw::abi::call<void>(
                                    0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(),
                                    0xffffffffu);
                                botw::abi::call<void>(
                                    0x02d2fce0u, self,
                                    rodataStr<0x101e24d0u>("\347\231\273\343\202\212"),
                                    reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u);
                                botw::abi::call<void>(
                                    0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    0x20u, 0x34u, 0x2d3083cu, 0u);
                                return;
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x0420cbd8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0x20u,
                                          0x34u, 0x2d307a0u);
                    const u32 tmp_56 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101e24c8u>("RailPtr");
                    botw::abi::call<void>(0x030ec604u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), tmp_56,
                                          local_buf.ptr(), 0xbu, 0xffffffffu);
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101e24f0u>("FrontDir");
                    botw::abi::call<void>(
                        0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                        (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xffffffffu);
                    botw::abi::call<void>(0x02d2fce0u, self,
                                          rodataStr<0x101e24d0u>("\347\231\273\343\202\212"),
                                          reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u);
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0x20u,
                                          0x34u, 0x2d3083cu, 0u);
                    return;
                }
            }
        }
    }
}

void calc_SunazarashiReturn_02907cac(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x6ccu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
            rodataStr<0x10160e7cu>("\345\276\205\346\251\237");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
        if (res_3 == 0u) {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        } else {
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                  0x20u, 0x34u, 0x2908068u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
            const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10160e8cu>("TargetPos");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                  tmp_4, local_buf.ptr(), 0xffffffffu);
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x10160e84u>("\347\247\273\345\213\225"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u)));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                  0x20u, 0x34u, 0x2908104u, 0u);
        }
    } else {
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
        rodataStr<0x10160e84u>("\347\247\273\345\213\225");
    const u32 res_5 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    u32 val_8 = 0u;
    if (!(res_5 == 0u)) {
        const bool flag_6 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_7 = 0u;
        if (!(!flag_6)) {
            val_7 = 1u;
        }
        val_8 = val_7;
    }
    if (!(val_8 == 0u)) {
        const u32 res_9 =
            botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(res_9 == 0u)) {
            botw::abi::call<void>(0x0344ae90u, res_9, 0x10549dd0u);
            botw::abi::call<void>(0x0344afc8u, res_9, 0x10549dd0u);
        }
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u), 0x20u,
                              0x34u, 0x2908068u);
        auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x6c8u) = 0u;
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(tmp_10, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_11;
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(tmp_10, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_12;
        const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(tmp_10, 0x8u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10160e8cu>("TargetPos");
        fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_13;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
        const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x44u));
        auto* tmp_15 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_14;
        const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu));
        const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x40u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_16;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_17;
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_15, 0x204u));
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_18);
        const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(tmp_15, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_23);
        const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(tmp_15, 0x224u));
        const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_25);
        const u32 tmp_29 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_22;
        const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_29;
        const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_30;
        const f32 ftmp_33 = static_cast<f32>(
            static_cast<f64>(ftmp_27) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))));
        const f32 ftmp_34 = static_cast<f32>(
            static_cast<f64>(ftmp_28) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_33);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_34);
        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_31)));
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_31))) *
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_31)))))))) >
                static_cast<f64>(0.0f)))) {
            const f32 ftmp_37 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))))))))))))) *
                         static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                                   static_cast<f64>(ftmp_31))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_31))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_31))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_31))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_38 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))))))))))))) *
                         static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                                   static_cast<f64>(ftmp_31))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_31))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_31))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_31))))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_39 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_20) -
                                                   static_cast<f64>(ftmp_31))))))))))))) *
                         static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                                   static_cast<f64>(ftmp_31))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_31))))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_31))) *
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_31))))))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_39);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_37);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_38);
        }
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10160e98u>("TargetFoward");
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u),
                              local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10160ea8u>("\345\274\267\345\210\266\345\276\251\345\270\260"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u), 0x20u,
                              0x34u, 0x2908104u, 0u);
    }
    return;
}

void calc_StalHeadLifted_028fb34c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    botw::abi::call<void>(0x0272da1cu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
        rodataStr<0x1015e6b8u>("\346\211\200\346\214\201");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    if (res_1 == 0u) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (flag_3) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x1015e6c0u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
            if (!(res_4 == 0u)) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            }
        } else {
            const bool flag_5 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!(!flag_5)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x1015e6c0u;
                const u32 res_6 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                if (!(res_6 == 0u)) {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                }
            }
        }
        return;
    } else {
        const u32 res_7 = botw::abi::call<u32>(
            0x02953498u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x47u, 0x0u, 0x0u, 0x0u);
        if (res_7 == 0u) {
            auto* child_8 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_9 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
            if (flag_9) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x1015e6c0u;
                const u32 res_10 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                if (!(res_10 == 0u)) {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                }
            } else {
                const bool flag_11 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
                if (!(!flag_11)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x1015e6c0u;
                    const u32 res_12 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (!(res_12 == 0u)) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                }
            }
            return;
        } else {
            auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x64u));
            const u32 tmp_14 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_14;
            const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(tmp_13, 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_15;
            const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(tmp_13, 0x8u));
            const f32 ftmp_19 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_16;
            if (static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                          static_cast<f64>(ftmp_19))))))) > static_cast<f64>(0.0f)) {
                const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                const f32 ftmp_31 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>((-(
                                (static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>((
                                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                   (static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                   static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_21) *
                                                         static_cast<f64>(ftmp_21)) +
                                                        static_cast<f64>(ftmp_19)))))))))) *
                                     static_cast<f64>((
                                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                   (static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                   static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_21) *
                                                         static_cast<f64>(ftmp_21)) +
                                                        static_cast<f64>(ftmp_19)))))))))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                      static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                                           static_cast<f64>(ftmp_19)))))))) -
                                static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                               ((static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                static_cast<f64>(static_cast<f32>(
                                                    ((static_cast<f64>(ftmp_21) *
                                                      static_cast<f64>(ftmp_21)) +
                                                     static_cast<f64>(ftmp_19)))))))))) *
                                static_cast<f64>(0.5f))))))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u))));
                const f32 ftmp_39 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>((-(
                                (static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>((
                                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                   (static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                   static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_21) *
                                                         static_cast<f64>(ftmp_21)) +
                                                        static_cast<f64>(ftmp_19)))))))))) *
                                     static_cast<f64>((
                                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                   (static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                   static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_21) *
                                                         static_cast<f64>(ftmp_21)) +
                                                        static_cast<f64>(ftmp_19)))))))))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                      static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                                           static_cast<f64>(ftmp_19)))))))) -
                                static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                               ((static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                static_cast<f64>(static_cast<f32>(
                                                    ((static_cast<f64>(ftmp_21) *
                                                      static_cast<f64>(ftmp_21)) +
                                                     static_cast<f64>(ftmp_19)))))))))) *
                                static_cast<f64>(0.5f))))))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u))));
                const f32 ftmp_40 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>((-(
                                (static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>((
                                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                   (static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                   static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_21) *
                                                         static_cast<f64>(ftmp_21)) +
                                                        static_cast<f64>(ftmp_19)))))))))) *
                                     static_cast<f64>((
                                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                   (static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                   static_cast<f64>(static_cast<f32>(
                                                       ((static_cast<f64>(ftmp_21) *
                                                         static_cast<f64>(ftmp_21)) +
                                                        static_cast<f64>(ftmp_19)))))))))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                      static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_21) * static_cast<f64>(ftmp_21)) +
                                           static_cast<f64>(ftmp_19)))))))) -
                                static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                               ((static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                static_cast<f64>(static_cast<f32>(
                                                    ((static_cast<f64>(ftmp_21) *
                                                      static_cast<f64>(ftmp_21)) +
                                                     static_cast<f64>(ftmp_19)))))))))) *
                                static_cast<f64>(0.5f))))))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_31);
                const u32 res_41 = botw::abi::call<u32>(0x03394380u, tmp_23);
                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = (res_41 ^ 0x80000000u);
                const f32 ftmp_46 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x28u))) -
                     static_cast<f64>(4503601774854144.0)));
                const f32 ftmp_48 = static_cast<f32>(
                    static_cast<f64>(ftmp_39) * static_cast<f64>(static_cast<f32>((
                                                    static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x28u))) -
                                                    static_cast<f64>(4503601774854144.0)))));
                const f32 ftmp_49 = static_cast<f32>(
                    static_cast<f64>(ftmp_40) * static_cast<f64>(static_cast<f32>((
                                                    static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x28u))) -
                                                    static_cast<f64>(4503601774854144.0)))));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_48);
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_49);
                const u32 tmp_50 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                const u32 tmp_51 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_51;
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_31) * static_cast<f64>(ftmp_46)));
                const u32 tmp_52 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_50;
                fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_52;
                botw::abi::call<void>(0x028fb140u, self,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u);
                return;
            } else {
                const u32 tmp_53 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                const f32 ftmp_59 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u))));
                const f32 ftmp_63 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u))));
                const f32 ftmp_64 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_59);
                const u32 res_65 = botw::abi::call<u32>(0x03394380u, tmp_53);
                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = (res_65 ^ 0x80000000u);
                const f32 ftmp_70 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x28u))) -
                     static_cast<f64>(4503601774854144.0)));
                const f32 ftmp_72 = static_cast<f32>(
                    static_cast<f64>(ftmp_63) * static_cast<f64>(static_cast<f32>((
                                                    static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x28u))) -
                                                    static_cast<f64>(4503601774854144.0)))));
                const f32 ftmp_73 = static_cast<f32>(
                    static_cast<f64>(ftmp_64) * static_cast<f64>(static_cast<f32>((
                                                    static_cast<f64>(static_cast<f64>(
                                                        fieldAt<be<f64>>(local_buf.ptr(), 0x28u))) -
                                                    static_cast<f64>(4503601774854144.0)))));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_72);
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_73);
                const u32 tmp_74 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                const u32 tmp_75 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_75;
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_59) * static_cast<f64>(ftmp_70)));
                const u32 tmp_76 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_74;
                fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_76;
                botw::abi::call<void>(0x028fb140u, self,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u);
                return;
            }
        }
    }
}

void calc_NPCHorseRideWait_027a56bc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    botw::abi::call<void>(0x027a50f4u, self);
    if (static_cast<u32>(fieldAt<u8>(self, 0xb1u)) == 0u) {
        auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 129u);
        const u32 res_2 =
            botw::abi::call<u32>(0x0378dbbcu, (reinterpret_cast<u8*>(ptr_res_1) + 0x8u),
                                 static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
        void* ptr_val_18 = nullptr;
        if (res_2 != 0u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012f29cu;
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            }
            ptr_val_18 = nullptr;
        } else {
            auto* ptr_res_5 =
                botw::abi::call<void*>(0x0378de50u, (reinterpret_cast<u8*>(ptr_res_1) + 0x8u), 0u,
                                       static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
            u32 val_7 = static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>());
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012f29cu;
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                val_7 = 1u;
            }
            void* ptr_val_16 = nullptr;
            if (ptr_res_5 == nullptr) {
                if (!(val_7 != 0u)) {
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012f29cu;
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                }
                ptr_val_16 = nullptr;
            } else {
                const u32 res_8 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_14 = nullptr;
                if (res_8 != 0u) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012f29cu;
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    }
                    ptr_val_14 = ptr_res_5;
                } else {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012f29cu;
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    }
                    ptr_val_14 = nullptr;
                }
                ptr_val_16 = ptr_val_14;
            }
            ptr_val_18 = ptr_val_16;
        }
        if (!(ptr_val_18 == nullptr)) {
            const u32 res_19 = virtualCall<u32>(ptr_val_18, 0xe8u, 0u, 0x10485cdcu);
            if (!(res_19 == 0u)) {
                botw::abi::call<void>(0x02b42ae4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      ptr_val_18);
            }
        }
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1012f310u;
    } else {
        botw::abi::call<void>(0x037b8798u, self, rodataStr<0x1012f320u>("Face_C_Detect"), 1u, 1u,
                              0u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1012f310u;
    }
    const u32 res_20 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    if (res_20 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x1012f318u;
        const u32 res_21 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        if (!(res_21 == 0u)) {
            auto* tmp_22 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_23 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(self, 0x64u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_23);
            const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(tmp_22, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_28);
            const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(tmp_22, 0x224u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_27;
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_30);
            const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_32;
            const u32 tmp_35 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
            const f32 ftmp_38 = static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_33) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(ftmp_33) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                         static_cast<f64>(ftmp_25))) *
                     static_cast<f64>(
                         static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                          static_cast<f64>(ftmp_25)))))));
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_35;
            f32 fval_44 = 0.0f;
            if (!(!(static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(ftmp_33) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(ftmp_33) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                 static_cast<f64>(ftmp_25))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) -
                                 static_cast<f64>(ftmp_25)))))))) > static_cast<f64>(0.0f)))) {
                fval_44 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_38)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_38)))))) *
                            static_cast<f64>(ftmp_38)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_38)))) *
                        static_cast<f64>(0.5f))));
            }
            if (!(static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(fval_44) * static_cast<f64>(ftmp_38))) <
                  static_cast<f64>(4.0f))) {
                botw::abi::call<void>(0x027a4d88u, self);
            }
        }
        if (!(static_cast<u32>(fieldAt<u8>(self, 0xb1u)) != 0u)) {
            const u32 res_45 = botw::abi::call<u32>(
                0x027a5274u, self, 3u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
            if (!(res_45 == 0u)) {
                fieldAt<u8>(self, 0xb1u) = static_cast<u8>(1u);
                botw::abi::call<void>(0x027a5548u, self,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
            }
        }
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0xb0u)) == 0u) {
            if (!(static_cast<u32>(fieldAt<u8>(self, 0xb1u)) != 0u)) {
                const u32 res_46 = botw::abi::call<u32>(
                    0x027a5274u, self, 3u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                if (!(res_46 == 0u)) {
                    fieldAt<u8>(self, 0xb1u) = static_cast<u8>(1u);
                    botw::abi::call<void>(0x027a5548u, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                }
            }
        } else {
            fieldAt<u8>(self, 0xb0u) = static_cast<u8>(0u);
            botw::abi::call<void>(0x027a4844u, self);
            botw::abi::call<void>(0x027a49b4u, self);
            if (static_cast<u32>(fieldAt<u8>(self, 0xb1u)) == 0u) {
                const u32 res_47 = botw::abi::call<u32>(
                    0x027a5274u, self, 3u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                if (!(res_47 == 0u)) {
                    fieldAt<u8>(self, 0xb1u) = static_cast<u8>(1u);
                    botw::abi::call<void>(0x027a5548u, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                }
            } else {
            }
        }
    }
    return;
}

void calc_TargetOnMovableNavmeshSelect_029282cc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (!(!flag_2)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10167a44u>(
            "\343\203\212\343\203\223\343\203\241\343\203\203\343\202\267\343\203\245\345\244\226");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        if (res_3 == 0u) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
            const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<u8>(local_buf.ptr(), 0x14u) = static_cast<u8>(0u);
            fieldAt<u8>(local_buf.ptr(), 0xcu) = static_cast<u8>(0u);
            auto* ptr_res_5 = botw::abi::call<void*>(0x0294bf4cu, tmp_4);
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x4u))) == -1) {
                botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      0u);
                const u32 res_6 = botw::abi::call<u32>(
                    0x030e3370u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                    static_cast<f32>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
                    static_cast<f32>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
                if (!(res_6 != 0u)) {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x10167a44u>("\343\203\212\343\203\223\343\203\241\343\203\203"
                                               "\343\202\267\343\203\245\345\244\226"),
                        nullptr);
                }
            } else {
                const u32 res_7 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x0u)));
                auto* ptr_res_8 = botw::abi::call<void*>(
                    0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x4u)),
                    static_cast<u32>(fieldAt<u8>(ptr_res_5, 0x8u)));
                if (!(ptr_res_8 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10167a04u;
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    }
                    const u32 res_11 = virtualCall<u32>(ptr_res_8, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_12 = ptr_res_8;
                    if (!(res_11 != 0u)) {
                        ptr_val_12 = nullptr;
                    }
                    botw::abi::call<void>(
                        0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), ptr_val_12);
                }
                if (res_7 == 0u) {
                    const u32 res_13 = botw::abi::call<u32>(
                        0x030e3370u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
                    if (!(res_13 != 0u)) {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x10167a44u>("\343\203\212\343\203\223\343\203\241\343\203"
                                                   "\203\343\202\267\343\203\245\345\244\226"),
                            nullptr);
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_7);
                    const u32 res_14 = botw::abi::call<u32>(
                        0x030e3370u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
                    if (res_14 == 0u) {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x10167a44u>("\343\203\212\343\203\223\343\203\241\343\203"
                                                   "\203\343\202\267\343\203\245\345\244\226"),
                            nullptr);
                    } else {
                    }
                }
            }
            botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
            fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
            auto* ptr_res_16 = botw::abi::call<void*>(0x0294bf4cu, tmp_15);
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_16, 0x4u))) == -1) {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                const u32 res_17 = botw::abi::call<u32>(
                    0x030e3370u, local_buf.ptr(), static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                    static_cast<f32>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
                    static_cast<f32>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
                if (!(res_17 == 0u)) {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x10167a5cu>("\343\203\212\343\203\223\343\203\241\343\203\203"
                                               "\343\202\267\343\203\245\345\206\205"),
                        nullptr);
                }
            } else {
                const u32 res_18 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_16, 0x0u)));
                auto* ptr_res_19 = botw::abi::call<void*>(
                    0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_16, 0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>(ptr_res_16, 0x4u)),
                    static_cast<u32>(fieldAt<u8>(ptr_res_16, 0x8u)));
                if (!(ptr_res_19 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10167a04u;
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    }
                    const u32 res_22 = virtualCall<u32>(ptr_res_19, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_23 = ptr_res_19;
                    if (!(res_22 != 0u)) {
                        ptr_val_23 = nullptr;
                    }
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_23);
                }
                if (res_18 == 0u) {
                    const u32 res_24 = botw::abi::call<u32>(
                        0x030e3370u, local_buf.ptr(),
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
                    if (!(res_24 == 0u)) {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x10167a5cu>("\343\203\212\343\203\223\343\203\241\343\203"
                                                   "\203\343\202\267\343\203\245\345\206\205"),
                            nullptr);
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_18);
                    const u32 res_25 = botw::abi::call<u32>(
                        0x030e3370u, local_buf.ptr(),
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
                        static_cast<f32>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
                    if (!(res_25 == 0u)) {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x10167a5cu>("\343\203\212\343\203\223\343\203\241\343\203"
                                                   "\203\343\202\267\343\203\245\345\206\205"),
                            nullptr);
                    }
                }
            }
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void calc_TurnForLookingAround_029449a4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x38u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1016c5c0u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        if (res_3 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                rodataStr<0x1016c5c8u>("\345\276\205\346\251\237");
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
            if (res_4 == 0u) {
                return;
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 1) {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 3) {
                        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) ==
                            2) {
                            botw::abi::call<void>(0x02944908u, self);
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    } else {
                        botw::abi::call<void>(0x02944958u, self);
                        return;
                    }
                } else {
                    const f32 fres_5 = botw::abi::call<f32>(
                        0x037cd910u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
                    if (!(static_cast<f64>(fres_5) > static_cast<f64>(1.57079637f))) {
                        botw::abi::call<void>(0x02944908u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x029448bcu, self);
                        return;
                    }
                }
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) == 4) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                botw::abi::call<void>(0x029448acu, self);
                return;
            }
        }
    } else {
        const bool flag_6 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_6) {
            const bool flag_7 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_7)) {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 2)) {
                    auto* tmp_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    const f32 ftmp_10 = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_10);
                    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x210u));
                    const f32 ftmp_14 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x210u))) *
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x210u))));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
                    const f32 ftmp_16 = static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x220u))) *
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x220u)))) +
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_10) * static_cast<f64>(ftmp_10)) +
                              static_cast<f64>(ftmp_14))))));
                    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x220u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
                    if (!(!(static_cast<f64>(static_cast<f32>(
                                ((static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x220u))) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x220u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(ftmp_10) * static_cast<f64>(ftmp_10)) +
                                      static_cast<f64>(ftmp_14))))))) > static_cast<f64>(0.0f)))) {
                        const f32 ftmp_20 = static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    (-((static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                (1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                                            static_cast<f64>(
                                                (1.0 / std::sqrt(static_cast<f64>(ftmp_16)))))) *
                                        static_cast<f64>(ftmp_16)) -
                                       static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                                    static_cast<f64>(0.5f))))));
                        const f32 ftmp_21 = static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    (-((static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                (1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                                            static_cast<f64>(
                                                (1.0 / std::sqrt(static_cast<f64>(ftmp_16)))))) *
                                        static_cast<f64>(ftmp_16)) -
                                       static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                                    static_cast<f64>(0.5f))))));
                        const f32 ftmp_22 = static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    (-((static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(
                                                (1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                                            static_cast<f64>(
                                                (1.0 / std::sqrt(static_cast<f64>(ftmp_16)))))) *
                                        static_cast<f64>(ftmp_16)) -
                                       static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_16)))) *
                                    static_cast<f64>(0.5f))))));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_22);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_20);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_21);
                    }
                    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
                    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_26;
                    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
                    auto* tmp_29 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_28;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_27;
                    botw::abi::call<void>(
                        0x037ce568u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                        static_cast<f32>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_29, 0x0u))))));
                    botw::abi::call<void>(0x03c6fc8cu, local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                local_buf.ptr(), 0x2cu))) < static_cast<f64>(0.0f)))) {
                        botw::abi::call<void>(0x02944908u, self);
                    }
                }
            }
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1016c5c0u;
            const u32 res_30 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            if (res_30 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                    rodataStr<0x1016c5c8u>("\345\276\205\346\251\237");
                const u32 res_31 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                if (res_31 == 0u) {
                    return;
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 1) {
                        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) !=
                            3) {
                            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) ==
                                2) {
                                botw::abi::call<void>(0x02944908u, self);
                                return;
                            } else {
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        } else {
                            botw::abi::call<void>(0x02944958u, self);
                            return;
                        }
                    } else {
                        const f32 fres_32 = botw::abi::call<f32>(
                            0x037cd910u, static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
                        if (!(static_cast<f64>(fres_32) > static_cast<f64>(1.57079637f))) {
                            botw::abi::call<void>(0x02944908u, self);
                            return;
                        } else {
                            botw::abi::call<void>(0x029448bcu, self);
                            return;
                        }
                    }
                }
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) == 4) {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    botw::abi::call<void>(0x029448acu, self);
                    return;
                }
            }
        }
    }
}

void calc_EnemyHideShootingBattle_025b5900(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ebee0u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_3 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x100ebed8u>("\346\210\246\351\227\230");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_4 == 0u) {
                return;
            } else {
                if (static_cast<u32>(fieldAt<u8>(self, 0x24u)) != 0u) {
                    auto* child_5 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_6 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_5));
                    if (!flag_6) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        botw::abi::call<void>(0x025b5814u, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x0294e288u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        } else {
            auto* child_7 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_8 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_7));
            if (flag_8) {
                botw::abi::call<void>(0x025b5814u, self);
                return;
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    } else {
        const bool flag_9 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_9) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100ebed8u>("\346\210\246\351\227\230");
            const u32 res_10 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (res_10 == 0u) {
                return;
            } else {
                const u32 res_11 = botw::abi::call<u32>(
                    0x02b67054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u);
                if (res_11 == 0u) {
                    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(15.0f);
                    fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(-1.0f);
                    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(15.0f);
                    return;
                } else {
                    fieldAt<u8>(self, 0x24u) = static_cast<u8>(1u);
                    auto* child_13 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_14 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
                    if (!flag_14) {
                        return;
                    } else {
                        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x28u));
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))) >
                            static_cast<f64>(1.1920929e-07f)) {
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    }
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ebee0u;
            const u32 res_15 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_15 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100ebed8u>("\346\210\246\351\227\230");
                const u32 res_16 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_16 == 0u) {
                    return;
                } else {
                    if (static_cast<u32>(fieldAt<u8>(self, 0x24u)) != 0u) {
                        auto* child_17 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                             ->vcallGetCurrentChild();
                        const bool flag_18 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_17));
                        if (!flag_18) {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            botw::abi::call<void>(0x025b5814u, self);
                            return;
                        }
                    } else {
                        botw::abi::call<void>(0x0294e288u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            } else {
                auto* child_19 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_20 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_19));
                if (flag_20) {
                    botw::abi::call<void>(0x025b5814u, self);
                    return;
                } else {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        }
    }
}

void enter_MotorcycleRoot_0276fae4(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    botw::abi::call<void>(0x026c0d10u, self, params);
    botw::abi::call<void>(0x0276f870u, self);
    const u32 tmp_1 = static_cast<u32>(fieldAt<u8>(self, 0x45u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 2u;
    fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 4u;
    fieldAt<be<u32>>(self, 0x3cu) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 5u;
    fieldAt<u8>(self, 0x45u) = static_cast<u8>((((tmp_1 & ~4u) & 0xefu) & ~0x20u));
    fieldAt<be<u32>>(self, 0x40u) = 0u;
    void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486d90u>()) != 0u)) {
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486d90u>() = 1u;
        botw::global_at<be<u32>, 0x10486d94u>() = 0x10129ab0u;
        ptr_val_7 = tmp_6;
    }
    if (!(ptr_val_7 == nullptr)) {
        const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u, 0x10486d94u);
        if (!(res_8 == 0u)) {
            if (!(ptr_val_7 == nullptr)) {
                const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x364u));
                fieldAt<u8>(ptr_val_7, 0xca4u) = static_cast<u8>(1u);
                fieldAt<be<u32>>(ptr_val_7, 0x364u) = (tmp_9 & 0xffffffdfu);
                fieldAt<be<f32>>(ptr_val_7, 0xca8u) = static_cast<f32>(0.0f);
                if (!(((static_cast<u32>(
                            fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
                                             0xd0u)) >>
                        7u) &
                       0x1u) != 0u)) {
                    const u32 res_10 =
                        virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 132u);
                    if (!(res_10 == 0u)) {
                        botw::abi::call<void>(0x0276fa44u, self, res_10);
                    }
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10129cd8u;
                    botw::abi::call<void>(0x0370dcf8u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                          local_buf.ptr(), 0u, 0u, 1u, -1.0f, 1.0f);
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x10129cd0u>("MatAnim");
                    botw::abi::call<void>(0x0370dcf8u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                          local_buf.ptr(), 3u, 0u, 1u, -1.0f, 1.0f);
                }
                if (!(rawPtr(botw::global_at<gptr<void>, 0x104637c0u>()) == nullptr)) {
                    auto* tmp_13 = rawPtr(botw::global_at<gptr<void>, 0x104637c0u>());
                    fieldAt<u8>(tmp_13, 0xffu) = static_cast<u8>(0u);
                }
                const u32 res_14 = botw::abi::call<u32>(
                    0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                    rodataStr<0x10129ce0u>("Body"), rodataStr<0x10129cfcu>("MotorcycleChassis"));
                if (!(res_14 == 0u)) {
                    botw::abi::call<void>(0x0348e0e0u, res_14, 0u);
                }
                const u32 res_15 = botw::abi::call<u32>(
                    0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                    rodataStr<0x10129ce0u>("Body"), rodataStr<0x10129d10u>("MotorcycleFrontWheel"));
                if (!(res_15 == 0u)) {
                    botw::abi::call<void>(0x0348e0e0u, res_15, 0u);
                }
                const u32 res_16 = botw::abi::call<u32>(
                    0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                    rodataStr<0x10129ce0u>("Body"), rodataStr<0x10129ce8u>("MotorcycleRearWheel"));
                if (!(res_16 == 0u)) {
                    botw::abi::call<void>(0x0348e0e0u, res_16, 0u);
                }
            }
        }
    }
    return;
}

void calc_AssassinMiddleAzitoNoMemberDemo_024fa748(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(self, 0x8cu)) == 0u) {
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x44u)) == 0u)) {
            fieldAt<u8>(self, 0x8cu) = static_cast<u8>(1u);
        }
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cffa0u;
    } else {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x80u),
                              static_cast<f32>(-1.0f));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cffa0u;
    }
    const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_3 == 0u) {
        auto* child_4 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_5 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
        if (flag_5) {
            const bool flag_6 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
            if (!flag_6) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        } else {
            const bool flag_7 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
            if (!flag_7) {
                const bool flag_8 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
                if (!(!flag_8)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100cff98u>("\345\276\205\346\251\237");
                    const u32 res_9 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (!(res_9 == 0u)) {
                        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x80u))) <
                                static_cast<f64>(0.0f)))) {
                            botw::abi::call<void>(0x024fa504u, self);
                        }
                    }
                }
                return;
            } else {
                const bool flag_10 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
                if (!flag_10) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        }
    } else {
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x90u))) <
              static_cast<f64>(0.0f))) {
            fieldAt<be<f32>>(self, 0x90u) = static_cast<f32>(-1.0f);
            auto* child_13 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_14 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
            if (flag_14) {
                const bool flag_15 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
                if (!flag_15) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            } else {
                const bool flag_16 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
                if (!flag_16) {
                    const bool flag_17 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
                    if (!(!flag_17)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                            rodataStr<0x100cff98u>("\345\276\205\346\251\237");
                        const u32 res_18 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (!(res_18 == 0u)) {
                            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        self, 0x80u))) < static_cast<f64>(0.0f)))) {
                                botw::abi::call<void>(0x024fa504u, self);
                            }
                        }
                    }
                    return;
                } else {
                    const bool flag_19 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
                    if (!flag_19) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            }
        } else {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0u,
                              static_cast<f32>(0.0f));
            auto* child_20 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_21 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
            if (flag_21) {
                const bool flag_22 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                if (!flag_22) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            } else {
                const bool flag_23 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                if (!flag_23) {
                    const bool flag_24 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                    if (!(!flag_24)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                            rodataStr<0x100cff98u>("\345\276\205\346\251\237");
                        const u32 res_25 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (!(res_25 == 0u)) {
                            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        self, 0x80u))) < static_cast<f64>(0.0f)))) {
                                botw::abi::call<void>(0x024fa504u, self);
                            }
                        }
                    }
                    return;
                } else {
                    const bool flag_26 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                    if (!flag_26) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            }
        }
    }
}

void calc_ForestGiantStoneShootBattle_02627b1c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100fa174u>("\346\210\246\351\227\230\346\272\226\345\202\231");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_7 = 0u;
    if (!(res_1 == 0u)) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        u32 val_6 = 0u;
        if (!(!flag_3)) {
            const u32 res_4 = botw::abi::call<u32>(0x02627ab0u, self);
            u32 val_5 = 0u;
            if (!(res_4 == 0u)) {
                val_5 = 1u;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    if (val_7 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
            rodataStr<0x100fa184u>("\350\277\221\346\216\245\346\224\273\346\222\203");
        const u32 res_8 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        u32 val_14 = 0u;
        if (!(res_8 == 0u)) {
            auto* child_9 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_10 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
            u32 val_13 = 0u;
            if (flag_10) {
                val_13 = 1u;
            } else {
                const bool flag_11 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
                u32 val_12 = 0u;
                if (!(!flag_11)) {
                    val_12 = 1u;
                }
                val_13 = val_12;
            }
            val_14 = val_13;
        }
        if (val_14 == 0u) {
            botw::abi::call<void>(0x02902458u, self);
            return;
        } else {
            auto* child_15 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_16 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_15));
            if (!flag_16) {
                botw::abi::call<void>(0x02596b9cu, self);
                virtualCall<void>(self, 0xcu, 36u);
                return;
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                              0x34u, 0x2627f9cu);
        const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x698u) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100fa168u;
        const u32 res_18 = botw::abi::call<u32>(0x0294e940u, tmp_17);
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), res_18,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x100fa184u>("\350\277\221\346\216\245\346\224\273\346\222\203"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                              0x34u, 0x2628038u, 0u);
        return;
    }
}

void calc_TargetAngerSelect_0291a21c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_15 = 0u;
    if (!(ptr_res_1 == nullptr)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        u32 val_14 = 0u;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            const u32 res_2 = botw::abi::call<u32>(0x02020c38u, local_buf.ptr(), 0x40u);
            u32 val_3 = 0u;
            if (!(res_2 == 0u)) {
                val_3 = 1u;
            }
            val_14 = val_3;
        } else {
            const u32 res_4 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
            auto* ptr_res_5 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u)),
                static_cast<u32>(fieldAt<u8>(ptr_res_1, 0x8u)));
            if (!(ptr_res_5 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x10164b58u;
                }
                const u32 res_7 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_8 = ptr_res_5;
                if (!(res_7 != 0u)) {
                    ptr_val_8 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
            }
            u32 val_13 = 0u;
            if (res_4 == 0u) {
                const u32 res_9 = botw::abi::call<u32>(0x02020c38u, local_buf.ptr(), 0x40u);
                u32 val_10 = 0u;
                if (!(res_9 == 0u)) {
                    val_10 = 1u;
                }
                val_13 = val_10;
            } else {
                botw::abi::call<void>(0x030bb69cu, res_4);
                const u32 res_11 = botw::abi::call<u32>(0x02020c38u, local_buf.ptr(), 0x40u);
                u32 val_12 = 0u;
                if (!(res_11 == 0u)) {
                    val_12 = 1u;
                }
                val_13 = val_12;
            }
            val_14 = val_13;
        }
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        val_15 = val_14;
    }
    auto* child_16 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_17 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_16));
    if (flag_17) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
            rodataStr<0x10164ba8u>("\346\200\222\343\202\212\347\247\273\350\241\214");
        const u32 res_18 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        if (!(res_18 == 0u)) {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x10164bb8u>("\345\257\276\350\261\241\346\200\222\343\202\212"),
                nullptr);
        }
    } else {
        const bool flag_19 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_16));
        if (!flag_19) {
            const bool flag_20 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_16));
            if (!(!flag_20)) {
                auto* child_21 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_22 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_21));
                if (!(!flag_22)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                        rodataStr<0x10164ba0u>("\351\200\232\345\270\270");
                    const u32 res_23 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                    if (res_23 == 0u) {
                        if (!(val_15 != 0u)) {
                            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                             rodataStr<0x10164ba0u>("\351\200\232\345\270\270"),
                                             nullptr);
                        }
                    } else {
                        if (!(val_15 == 0u)) {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x10164ba8u>(
                                    "\346\200\222\343\202\212\347\247\273\350\241\214"),
                                nullptr);
                        }
                    }
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                rodataStr<0x10164ba8u>("\346\200\222\343\202\212\347\247\273\350\241\214");
            const u32 res_24 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            if (!(res_24 == 0u)) {
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x10164bb8u>("\345\257\276\350\261\241\346\200\222\343\202\212"),
                    nullptr);
            }
        }
    }
    return;
}

void calc_PriestBossActorNormalRoot_0280b3c4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x6b8u>> local_buf;
    botw::abi::call<void>(0x0280c428u);
    const u32 res_1 = botw::abi::call<u32>(0x027fe888u, self);
    if (res_1 != 0u) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        if (res_2 != 0u) {
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x1013b3ecu>(
                "\346\224\273\346\222\203\345\244\211\346\233\264\343\201\256\351\226\223");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            if (res_3 == 0u) {
                auto* ptr_res_4 = botw::abi::call<void*>(0x027fe888u, self);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
                u32 val_29 = 0u;
                if (((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x64u)) & 0x1u) +
                        0xffffffffu)) +
                     (static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x64u)) & 0x1u) +
                     ((static_cast<u64>(
                           (static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x64u)) & 0x1u)) +
                       0xffffffffull) >>
                      32)) == 0u) {
                    auto* ptr_res_5 = botw::abi::call<void*>(0x027fe888u, self);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                    u32 val_13 = 0u;
                    if (((((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x64u)) & 0x1u) +
                              0xffffffffu)) +
                           (static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x64u)) & 0x1u) +
                           ((static_cast<u64>(
                                 (static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x64u)) & 0x1u)) +
                             0xffffffffull) >>
                            32)) ^
                          0x1u) &
                         0xffu) == 0u) {
                        val_13 = 0u;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x1013b3b4u>(
                            "\351\200\232\345\270\270\343\203\242\343\203\274\343\203\211");
                        const u32 res_11 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        u32 val_12 = 1u;
                        if (!(res_11 == 0u)) {
                            val_12 = 0u;
                        }
                        val_13 = val_12;
                    }
                    val_29 = val_13;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x1013b3c4u;
                    const u32 res_18 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    u32 val_28 = 1u;
                    if (!(res_18 == 0u)) {
                        auto* ptr_res_19 = botw::abi::call<void*>(0x027fe888u, self);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                        u32 val_27 = 0u;
                        if (((((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_19, 0x64u)) & 0x1u) +
                                  0xffffffffu)) +
                               (static_cast<u32>(fieldAt<be<u32>>(ptr_res_19, 0x64u)) & 0x1u) +
                               ((static_cast<u64>(
                                     (static_cast<u32>(fieldAt<be<u32>>(ptr_res_19, 0x64u)) &
                                      0x1u)) +
                                 0xffffffffull) >>
                                32)) ^
                              0x1u) &
                             0xffu) == 0u) {
                            val_27 = 0u;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x1013b3b4u>(
                                    "\351\200\232\345\270\270\343\203\242\343\203\274\343\203\211");
                            const u32 res_25 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                            u32 val_26 = 1u;
                            if (!(res_25 == 0u)) {
                                val_26 = 0u;
                            }
                            val_27 = val_26;
                        }
                        val_28 = val_27;
                    }
                    val_29 = val_28;
                }
                if (!(val_29 == 0u)) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x1013b3ecu>("\346\224\273\346\222\203\345\244\211"
                                                            "\346\233\264\343\201\256\351\226\223"),
                                     nullptr);
                }
                return;
            } else {
                auto* child_30 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_31 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_30));
                if (flag_31) {
                    botw::abi::call<void>(0x0280b05cu, self, 1u);
                    return;
                } else {
                    const bool flag_32 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_30));
                    if (!flag_32) {
                        return;
                    } else {
                        botw::abi::call<void>(0x0280b05cu, self, 1u);
                        return;
                    }
                }
            }
        }
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x1013b3b4u>("\351\200\232\345\270\270\343\203\242\343\203\274\343\203\211");
        const u32 res_33 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if ((res_33 ^ 0x1u) == 0u) {
            return;
        } else {
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                  0x20u, 0x34u, 0x280b89cu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x6b0u) = 0u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1013b3dcu;
            botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0xffffffffu);
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x1013b3b4u>(
                                 "\351\200\232\345\270\270\343\203\242\343\203\274\343\203\211"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u)));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                  0x20u, 0x34u, 0x280b938u, 0u);
            return;
        }
    }
}

void calc_PlayerBarrierBlow_02cfff20(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x037b84ecu, self);
    if (res_1 != 0u) {
        return;
    } else {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (flag_3) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101de504u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (res_4 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x101de4f4u>(
                    "\343\203\251\343\202\260\343\203\211\343\203\274\343\203\253");
                const u32 res_5 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_5 == 0u) {
                    return;
                } else {
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) >
                        static_cast<f64>(1.1920929e-07f)) {
                        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x24u));
                        return;
                    } else {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            } else {
                const f32 ftmp_7 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(-1.0f);
                fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_7);
                fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_7);
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      0x20u, 0x34u, 0x2d0042cu);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x698u) = 0u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101de514u>("IsAddImpulse");
                botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      0u, local_buf.ptr(), 0xffffffffu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101de524u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101de53cu;
                botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
                botw::abi::call<void>(0x02cffeb8u, self, 0x101de4f4u,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      0x20u, 0x34u, 0x2d004c8u, 0u);
                return;
            }
        } else {
            const bool flag_9 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!flag_9) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x101de4f4u>(
                    "\343\203\251\343\202\260\343\203\211\343\203\274\343\203\253");
                const u32 res_10 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_10 == 0u) {
                    return;
                } else {
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) >
                        static_cast<f64>(1.1920929e-07f)) {
                        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x24u));
                        return;
                    } else {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101de504u;
                const u32 res_11 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if (res_11 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x101de4f4u>(
                        "\343\203\251\343\202\260\343\203\211\343\203\274\343\203\253");
                    const u32 res_12 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (res_12 == 0u) {
                        return;
                    } else {
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) >
                            static_cast<f64>(1.1920929e-07f)) {
                            botw::abi::call<void>(0x037924b4u,
                                                  (reinterpret_cast<u8*>(self) + 0x24u));
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    }
                } else {
                    const f32 ftmp_14 = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(-1.0f);
                    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_14);
                    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_14);
                    botw::abi::call<void>(0x0420cbd8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                                          0x34u, 0x2d0042cu);
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x698u) = 0u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101de514u>("IsAddImpulse");
                    botw::abi::call<void>(0x030ec860u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0u,
                                          local_buf.ptr(), 0xffffffffu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101de524u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    botw::abi::call<void>(0x030ec75cu,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101de53cu;
                    botw::abi::call<void>(0x030ec75cu,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
                    botw::abi::call<void>(0x02cffeb8u, self, 0x101de4f4u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                                          0x34u, 0x2d004c8u, 0u);
                    return;
                }
            }
        }
    }
}

void calc_OctarockServiceHideWait_027de338(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10134c88u>("\345\276\205\346\251\237");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_3 != 0u) {
            botw::abi::call<void>(0x027ddbd8u, self);
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10134c9cu;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_4 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                    rodataStr<0x10134cacu>("\345\207\272\347\217\276\345\276\205\346\251\237");
                const u32 res_5 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                u32 val_8 = 1u;
                if (!(res_5 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10134c90u;
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    u32 val_7 = 1u;
                    if (!(res_6 != 0u)) {
                        val_7 = 0u;
                    }
                    val_8 = val_7;
                }
                if (val_8 == 0u) {
                    botw::abi::call<void>(0x027dda40u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x027ddcb8u, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x027ddc30u, self);
                return;
            }
        }
    } else {
        const bool flag_9 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_9) {
            const bool flag_10 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_10) {
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                    rodataStr<0x10134c88u>("\345\276\205\346\251\237");
                const u32 res_11 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                if (res_11 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                        rodataStr<0x10134cacu>("\345\207\272\347\217\276\345\276\205\346\251\237");
                    const u32 res_12 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                    if (!(res_12 == 0u)) {
                        const u32 res_13 = botw::abi::call<u32>(0x027ddde8u, self);
                        if (!(res_13 == 0u)) {
                            const u32 res_14 = botw::abi::call<u32>(
                                0x027ddf20u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                            if (!(res_14 == 0u)) {
                                botw::abi::call<void>(
                                    0x027de27cu, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                            }
                        }
                    }
                    return;
                } else {
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu))) >
                        static_cast<f64>(1.1920929e-07f)) {
                        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x3cu));
                        return;
                    } else {
                        const u32 res_15 = botw::abi::call<u32>(0x027ddd04u, self);
                        if (res_15 == 0u) {
                            return;
                        } else {
                            botw::abi::call<void>(0x027ddbd8u, self);
                            return;
                        }
                    }
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10134c88u>("\345\276\205\346\251\237");
            const u32 res_16 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_16 != 0u) {
                botw::abi::call<void>(0x027ddbd8u, self);
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10134c9cu;
                const u32 res_17 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_17 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                        rodataStr<0x10134cacu>("\345\207\272\347\217\276\345\276\205\346\251\237");
                    const u32 res_18 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    u32 val_21 = 1u;
                    if (!(res_18 != 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10134c90u;
                        const u32 res_19 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        u32 val_20 = 1u;
                        if (!(res_19 != 0u)) {
                            val_20 = 0u;
                        }
                        val_21 = val_20;
                    }
                    if (val_21 == 0u) {
                        botw::abi::call<void>(0x027dda40u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x027ddcb8u, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x027ddc30u, self);
                    return;
                }
            }
        }
    }
}

void enter_AirOctaBoardBurn_024c34dc(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6a4u>> local_buf;
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104872dcu>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
        botw::global_at<be<u32>, 0x104872dcu>() = 1u;
        botw::global_at<be<u32>, 0x104872f0u>() = 0x100c7c98u;
        ptr_val_5 = tmp_3;
    }
    void* ptr_val_8 = nullptr;
    if (ptr_val_5 == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x0u, 0u, 0x104872f0u);
        void* ptr_val_7 = ptr_val_5;
        if (!(res_6 != 0u)) {
            ptr_val_7 = nullptr;
        }
        ptr_val_8 = ptr_val_7;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    const u32 tmp_9 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    const u32 tmp_10 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_9;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    const u32 tmp_11 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_11;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
    if (ptr_val_8 == nullptr) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                              0x34u, 0x24c386cu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x14u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                                  0x20u, 0x34u, 0x24c386cu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
        } else {
            const u32 res_12 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x10u)));
            auto* ptr_res_13 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x10u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x14u)),
                static_cast<u32>(fieldAt<u8>(ptr_val_8, 0x18u)));
            u32 val_17 = 0u;
            if (!(ptr_res_13 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100c7c88u;
                }
                const u32 res_14 = virtualCall<u32>(ptr_res_13, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_15 = ptr_res_13;
                if (!(res_14 != 0u)) {
                    ptr_val_15 = nullptr;
                }
                const u32 res_16 = botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_15);
                val_17 = res_16;
            }
            if (res_12 == 0u) {
                if (!(val_17 == 0u)) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                        auto* ptr_res_18 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_18, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_19);
                        const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_18, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_21);
                        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_18, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_23);
                    }
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_12);
                if (!(val_17 == 0u)) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                        auto* ptr_res_25 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_26);
                        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_28);
                        const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_30);
                    }
                }
            }
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                                  0x20u, 0x34u, 0x24c386cu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100c7ca8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0xffffffffu);
    botw::abi::call<void>(0x0289849cu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x24c3908u, 0u);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void enter_CliffStopEnemyNormal_0254bff4(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x54u>> local_buf;
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
        ptr_val_2 = tmp_1;
    }
    fieldAt<u8>(self, 0x13cu) = static_cast<u8>(0xffffffffu);
    fieldAt<be<u32>>(self, 0x4cu) = 0u;
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x1fcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x20cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x21cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_5;
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_8);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_10;
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_13;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>((-(ftmp_11)));
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>((-(ftmp_16)));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>((-(ftmp_14)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_19;
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_18;
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_20;
    const f32 ftmp_21 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
        static_cast<f64>(7.0f));
    const f32 ftmp_22 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
        static_cast<f64>(7.0f));
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_21);
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_22);
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_23) * static_cast<f64>(7.0f)));
    const u32 tmp_29 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_27;
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_28;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_29;
    const u32 res_30 =
        botw::abi::call<u32>(0x02952c2cu, (reinterpret_cast<u8*>(self) + 0x4cu), ptr_val_2,
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u), 0u);
    if (!(res_30 == 0u)) {
        botw::abi::call<void>(0x02953000u, ptr_val_2,
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)),
                              static_cast<f32>(1.0f));
        auto* tmp_31 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
        const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
        fieldAt<be<u32>>(tmp_31, 0x0u) = tmp_32;
        fieldAt<u8>(self, 0x13cu) = static_cast<u8>(0u);
    }
    botw::abi::call<void>(0x02953114u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
    void* ptr_val_35 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_33 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100dc71cu;
        ptr_val_35 = tmp_33;
    }
    if (!(ptr_val_35 == nullptr)) {
        const u32 res_36 = virtualCall<u32>(ptr_val_35, 0xe8u, 0u, 0x104867b8u);
        if (!(res_36 == 0u)) {
            if (!(ptr_val_35 == nullptr)) {
                const u32 tmp_37 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_35, 0xa0cu)) | 0x10000u);
                fieldAt<be<u32>>(ptr_val_35, 0xa0cu) = tmp_37;
            }
        }
    }
    botw::abi::call<void>(0x0254bfb4u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(0.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100dc73cu;
    botw::abi::call<void>(0x03124a4cu, (reinterpret_cast<u8*>(self) + 0x50u), local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100dc744u;
    botw::abi::call<void>(0x03124a4cu, (reinterpret_cast<u8*>(self) + 0xc4u), local_buf.ptr());
    botw::abi::call<void>(0x0379888cu, ptr_val_2, (reinterpret_cast<u8*>(self) + 0x50u), 0u);
    botw::abi::call<void>(0x0379888cu, ptr_val_2, (reinterpret_cast<u8*>(self) + 0xc4u), 0u);
    fieldAt<be<f32>>(self, 0x138u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x0254bfe4u, self);
    return;
}

void enter_PriestBossCloneBananaMode_02812568(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_2;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_1;
    const u32 res_4 = botw::abi::call<u32>(0x027fe888u, self);
    const u32 res_5 = botw::abi::call<u32>(0x0378da88u, (res_4 + 0x18u));
    if (!(res_5 == 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0u);
        auto* ptr_res_6 = botw::abi::call<void*>(0x027fe888u, self);
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x1cu))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
            auto* ptr_res_7 = botw::abi::call<void*>(
                0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_7, 0xcu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_8);
            const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_7, 0x1cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_10);
            const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_7, 0x2cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_12);
        } else {
            const u32 res_14 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x18u)));
            auto* ptr_res_15 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x18u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x1cu)),
                static_cast<u32>(fieldAt<u8>(ptr_res_6, 0x20u)));
            if (!(ptr_res_15 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1013cb7cu;
                }
                const u32 res_16 = virtualCall<u32>(ptr_res_15, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_17 = ptr_res_15;
                if (!(res_16 != 0u)) {
                    ptr_val_17 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                      ptr_val_17);
            }
            if (res_14 == 0u) {
                auto* ptr_res_18 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_18, 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_19);
                const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_18, 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_21);
                const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_18, 0x2cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_23);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_14);
                auto* ptr_res_25 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_26);
                const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_28);
                const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_25, 0x2cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_30);
            }
        }
        botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 2u);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x2812cfcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013cbc8u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    const u32 res_32 = botw::abi::call<u32>(0x027fe888u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013cbbcu>("TargetActor");
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (res_32 + 0x18u), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1013cbacu>("\343\203\220\343\203\212\343\203\212\345\244\242\344\270\255"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    const u32 tmp_33 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
    fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_33);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x2812d98u, 0u);
    return;
}

void calc_DungeonRotateTagShuttle_0258aaa0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x30u>> local_buf;
    auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const u32 res_3 =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_5 = 1u;
    if (!(res_3 != 0u)) {
        u32 val_4 = 1u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x24u)) != 0u)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)),
                                                           0x0u))) > static_cast<f64>(0.0f)) {
        if ((val_5 & 0xffu) == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                rodataStr<0x100e68ccu>("\346\231\202\350\250\210\345\233\236\343\202\212\345\233"
                                       "\236\350\273\242\345\276\214\345\276\205\346\251\237");
            const u32 res_9 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            if (res_9 == 0u) {
                const bool flag_10 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                if (flag_10) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x100e68e8u>("\345\217\215\346\231\202\350\250\210\345\233\236"
                                               "\343\202\212\345\233\236\350\273\242");
                    const u32 res_11 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (res_11 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x100e6920u>("\346\231\202\350\250\210\345\233\236\343\202"
                                                   "\212\345\233\236\350\273\242");
                        const u32 res_12 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        if (!(res_12 == 0u)) {
                            botw::abi::call<void>(0x0258aa04u, self);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x0258aa14u, self);
                        return;
                    }
                } else {
                    const bool flag_13 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                    if (!flag_13) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x100e68e8u>("\345\217\215\346\231\202\350\250\210\345\233"
                                                   "\236\343\202\212\345\233\236\350\273\242");
                        const u32 res_14 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (res_14 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x100e6920u>("\346\231\202\350\250\210\345\233\236\343"
                                                       "\202\212\345\233\236\350\273\242");
                            const u32 res_15 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                            if (!(res_15 == 0u)) {
                                botw::abi::call<void>(0x0258aa04u, self);
                            }
                            return;
                        } else {
                            botw::abi::call<void>(0x0258aa14u, self);
                            return;
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x0258aa80u, self);
                return;
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x100e6900u;
            const u32 res_19 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (res_19 == 0u) {
                const bool flag_20 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                if (flag_20) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x100e68e8u>("\345\217\215\346\231\202\350\250\210\345\233\236"
                                               "\343\202\212\345\233\236\350\273\242");
                    const u32 res_21 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (res_21 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x100e6920u>("\346\231\202\350\250\210\345\233\236\343\202"
                                                   "\212\345\233\236\350\273\242");
                        const u32 res_22 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        if (!(res_22 == 0u)) {
                            botw::abi::call<void>(0x0258aa04u, self);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x0258aa14u, self);
                        return;
                    }
                } else {
                    const bool flag_23 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                    if (!flag_23) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x100e68e8u>("\345\217\215\346\231\202\350\250\210\345\233"
                                                   "\236\343\202\212\345\233\236\350\273\242");
                        const u32 res_24 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (res_24 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x100e6920u>("\346\231\202\350\250\210\345\233\236\343"
                                                       "\202\212\345\233\236\350\273\242");
                            const u32 res_25 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                            if (!(res_25 == 0u)) {
                                botw::abi::call<void>(0x0258aa04u, self);
                            }
                            return;
                        } else {
                            botw::abi::call<void>(0x0258aa14u, self);
                            return;
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x0258aa90u, self);
                return;
            }
        }
    } else {
        if ((val_5 & 0xffu) == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100e6900u;
            const u32 res_29 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_29 == 0u) {
                const bool flag_30 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                if (flag_30) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x100e68e8u>("\345\217\215\346\231\202\350\250\210\345\233\236"
                                               "\343\202\212\345\233\236\350\273\242");
                    const u32 res_31 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (res_31 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x100e6920u>("\346\231\202\350\250\210\345\233\236\343\202"
                                                   "\212\345\233\236\350\273\242");
                        const u32 res_32 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        if (!(res_32 == 0u)) {
                            botw::abi::call<void>(0x0258aa04u, self);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x0258aa14u, self);
                        return;
                    }
                } else {
                    const bool flag_33 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                    if (!flag_33) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x100e68e8u>("\345\217\215\346\231\202\350\250\210\345\233"
                                                   "\236\343\202\212\345\233\236\350\273\242");
                        const u32 res_34 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (res_34 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x100e6920u>("\346\231\202\350\250\210\345\233\236\343"
                                                       "\202\212\345\233\236\350\273\242");
                            const u32 res_35 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                            if (!(res_35 == 0u)) {
                                botw::abi::call<void>(0x0258aa04u, self);
                            }
                            return;
                        } else {
                            botw::abi::call<void>(0x0258aa14u, self);
                            return;
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x0258aa90u, self);
                return;
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x100e68ccu>("\346\231\202\350\250\210\345\233\236\343\202\212\345\233"
                                       "\236\350\273\242\345\276\214\345\276\205\346\251\237");
            const u32 res_39 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_39 == 0u) {
                const bool flag_40 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                if (flag_40) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x100e68e8u>("\345\217\215\346\231\202\350\250\210\345\233\236"
                                               "\343\202\212\345\233\236\350\273\242");
                    const u32 res_41 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (res_41 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x100e6920u>("\346\231\202\350\250\210\345\233\236\343\202"
                                                   "\212\345\233\236\350\273\242");
                        const u32 res_42 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        if (!(res_42 == 0u)) {
                            botw::abi::call<void>(0x0258aa04u, self);
                        }
                        return;
                    } else {
                        botw::abi::call<void>(0x0258aa14u, self);
                        return;
                    }
                } else {
                    const bool flag_43 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                    if (!flag_43) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x100e68e8u>("\345\217\215\346\231\202\350\250\210\345\233"
                                                   "\236\343\202\212\345\233\236\350\273\242");
                        const u32 res_44 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (res_44 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x100e6920u>("\346\231\202\350\250\210\345\233\236\343"
                                                       "\202\212\345\233\236\350\273\242");
                            const u32 res_45 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                            if (!(res_45 == 0u)) {
                                botw::abi::call<void>(0x0258aa04u, self);
                            }
                            return;
                        } else {
                            botw::abi::call<void>(0x0258aa14u, self);
                            return;
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x0258aa80u, self);
                return;
            }
        }
    }
}

void calc_GuardianMiniOnNoNavMesh_0268e964(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))) >
            static_cast<f64>(1.1920929e-07f)))) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x30u));
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1010a6fcu>("\343\203\212\343\203\223\343\203\241\343\203\203\343\202\267\343"
                               "\203\245\343\201\252\343\201\227");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_8 = 0u;
    if (!(res_1 == 0u)) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        u32 val_7 = 0u;
        if (!(!flag_3)) {
            u32 val_6 = 0u;
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))) >
                  static_cast<f64>(1.1920929e-07f))) {
                const u32 res_4 =
                    botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x24u));
                u32 val_5 = 0u;
                if (!(res_4 == 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            val_7 = val_6;
        }
        val_8 = val_7;
    }
    if (val_8 == 0u) {
        auto* child_9 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_10 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
        if (flag_10) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x1010a718u>("\343\202\242\343\202\244\343\202\271\343\203\241\343\203"
                                       "\274\343\202\253\343\203\274\344\270\212");
            const u32 res_11 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (!(res_11 == 0u)) {
                botw::abi::call<void>(0x0268e74cu, self);
            }
            auto* child_12 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_13 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_12));
            if (!flag_13) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        } else {
            const bool flag_14 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
            if (!flag_14) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x1010a718u>("\343\202\242\343\202\244\343\202\271\343\203\241\343"
                                           "\203\274\343\202\253\343\203\274\344\270\212");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                const u32 res_15 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (!(res_15 == 0u)) {
                    botw::abi::call<void>(0x0268e8c4u, self);
                }
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x1010a718u>("\343\202\242\343\202\244\343\202\271\343\203\241\343"
                                           "\203\274\343\202\253\343\203\274\344\270\212");
                const u32 res_16 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (!(res_16 == 0u)) {
                    botw::abi::call<void>(0x0268e74cu, self);
                }
                auto* child_17 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_18 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_17));
                if (!flag_18) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        }
    } else {
        botw::abi::call<void>(0x0268e690u, self);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x1010a718u>("\343\202\242\343\202\244\343\202\271\343\203\241\343\203\274"
                                   "\343\202\253\343\203\274\344\270\212");
        const u32 res_19 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (!(res_19 == 0u)) {
            botw::abi::call<void>(0x0268e8c4u, self);
        }
        return;
    }
}

void calc_WeatherReactionCheck_02974554(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0297428cu, self);
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x02974318u, self);
    }
    botw::abi::call<void>(0x029743f8u, self);
    auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_3 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
    if (flag_3) {
        u32 val_8 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) ==
              0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10171f3cu>("\351\200\232\345\270\270");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 != 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        if (val_8 == 0u) {
            const bool flag_9 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!flag_9) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        } else {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x10171f3cu>("\351\200\232\345\270\270"), nullptr);
            return;
        }
    } else {
        const bool flag_10 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (!flag_10) {
            const bool flag_11 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!flag_11) {
                return;
            } else {
                const u32 res_12 = botw::abi::call<u32>(0x02974438u, self);
                if (res_12 == 0u) {
                    return;
                } else {
                    const u32 tmp_13 = (static_cast<u32>(fieldAt<u8>(self, 0x34u)) & 0xfffffffeu);
                    fieldAt<u8>(self, 0x34u) = static_cast<u8>(tmp_13);
                    const u32 res_14 = botw::abi::call<u32>(0x0297446cu, self);
                    if (res_14 == 0u) {
                        const u32 res_15 = botw::abi::call<u32>(0x029744e0u, self);
                        if (!(res_15 == 0u)) {
                            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                             rodataStr<0x10171f38u>("\351\233\252"), nullptr);
                        }
                        return;
                    } else {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x10171f34u>("\351\233\250"), nullptr);
                        return;
                    }
                }
            }
        } else {
            u32 val_20 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) ==
                  0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x10171f3cu>("\351\200\232\345\270\270");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                const u32 res_18 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_19 = 0u;
                if (!(res_18 != 0u)) {
                    val_19 = 1u;
                }
                val_20 = val_19;
            }
            if (val_20 == 0u) {
                const bool flag_21 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                if (!flag_21) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            } else {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x10171f3cu>("\351\200\232\345\270\270"), nullptr);
                return;
            }
        }
    }
}

void enter_DragonItemRoot_025756c4(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    botw::abi::call<void>(0x026dc578u, self);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
    fieldAt<be<u32>>(self, 0x98u) = tmp_2;
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_6;
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_14;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(self, 0xa0u) = static_cast<f32>(ftmp_15);
    fieldAt<be<f32>>(self, 0xa4u) = static_cast<f32>(ftmp_17);
    fieldAt<be<f32>>(self, 0x9cu) = static_cast<f32>(ftmp_12);
    fieldAt<be<f32>>(self, 0xa8u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0xacu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0xb0u) = static_cast<f32>(0.0f);
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = (tmp_19 ^ 0x80000000u);
    const u32 tmp_20 = (static_cast<u32>(fieldAt<u8>(self, 0xb8u)) & 0xd0u);
    const f32 ftmp_26 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x10u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<u8>(self, 0xb8u) = static_cast<u8>(tmp_20);
    auto* tmp_28 = rawPtr(fieldAt<gptr<void>>(self, 0x90u));
    fieldAt<be<f32>>(self, 0xb4u) = static_cast<f32>(ftmp_26);
    fieldAt<be<f32>>(self, 0xbcu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0xc0u) = static_cast<f32>(0.0f);
    void* ptr_val_55 = nullptr;
    if (static_cast<u32>(fieldAt<u8>(tmp_28, 0x0u)) != 0u) {
        ptr_val_55 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    } else {
        auto* ptr_res_29 = botw::abi::call<void*>(
            0x0378de50u, (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x4b4u), 0u, 0u);
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x100e3820u;
        }
        void* ptr_val_34 = nullptr;
        if (ptr_res_29 == nullptr) {
            ptr_val_34 = nullptr;
        } else {
            const u32 res_32 = virtualCall<u32>(ptr_res_29, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_33 = ptr_res_29;
            if (!(res_32 != 0u)) {
                ptr_val_33 = nullptr;
            }
            ptr_val_34 = ptr_val_33;
        }
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
            botw::global_at<be<u32>, 0x104867c4u>() = 1u;
            botw::global_at<be<u32>, 0x104867c0u>() = 0x100e3860u;
        }
        void* ptr_val_54 = nullptr;
        if (ptr_val_34 == nullptr) {
            ptr_val_54 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        } else {
            const u32 res_36 = virtualCall<u32>(ptr_val_34, 0xe8u, 0u, 0x104867c0u);
            void* ptr_val_53 = nullptr;
            if (res_36 == 0u) {
                ptr_val_53 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            } else {
                void* ptr_val_52 = nullptr;
                if (ptr_val_34 == nullptr) {
                    ptr_val_52 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                } else {
                    void* ptr_val_51 = nullptr;
                    if ((((static_cast<u32>(std::countl_zero(
                               (static_cast<u32>(fieldAt<be<u32>>(ptr_val_34, 0x16dcu)) ^ 0x3u)))
                           << 27u) |
                          (static_cast<u32>(std::countl_zero(
                               (static_cast<u32>(fieldAt<be<u32>>(ptr_val_34, 0x16dcu)) ^ 0x3u))) >>
                           5u)) &
                         0x7ffffffu) == 0u) {
                        auto* tmp_40 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const u32 tmp_41 =
                            (static_cast<u32>(fieldAt<u8>(self, 0xb8u)) & 0xfffffffeu);
                        fieldAt<u8>(self, 0xb8u) = static_cast<u8>(tmp_41);
                        void* ptr_val_43 = tmp_40;
                        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_40, 0x328u)) != 0u)) {
                            botw::abi::call<void>(0x0378b094u, tmp_1, ptr_val_34, 0u);
                            const u32 tmp_42 = (static_cast<u32>(fieldAt<u8>(self, 0xb8u)) | 0x8u);
                            fieldAt<u8>(self, 0xb8u) = static_cast<u8>(tmp_42);
                            ptr_val_43 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        }
                        ptr_val_51 = ptr_val_43;
                    } else {
                        auto* tmp_47 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const u32 tmp_48 = (static_cast<u32>(fieldAt<u8>(self, 0xb8u)) | 0x1u);
                        fieldAt<u8>(self, 0xb8u) = static_cast<u8>(tmp_48);
                        void* ptr_val_50 = nullptr;
                        if (static_cast<u32>(fieldAt<be<u32>>(tmp_47, 0x328u)) == 0u) {
                            botw::abi::call<void>(0x0378b094u, tmp_1, ptr_val_34, 0u);
                            const u32 tmp_49 = (static_cast<u32>(fieldAt<u8>(self, 0xb8u)) | 0x8u);
                            fieldAt<u8>(self, 0xb8u) = static_cast<u8>(tmp_49);
                            ptr_val_50 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        } else {
                            ptr_val_50 = tmp_47;
                        }
                        ptr_val_51 = ptr_val_50;
                    }
                    ptr_val_52 = ptr_val_51;
                }
                ptr_val_53 = ptr_val_52;
            }
            ptr_val_54 = ptr_val_53;
        }
        ptr_val_55 = ptr_val_54;
    }
    fieldAt<u8>(ptr_val_55, 0x431u) = static_cast<u8>(1u);
    return;
}

void enter_SunazarashiReturn_02907a88(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6bcu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0344ae90u, res_1, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res_1, 0x10549dd0u);
    }
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10160e48u>("\345\276\205\346\251\237"), nullptr);
        return;
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0x20u,
                              0x34u, 0x2908068u);
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x6b8u) = 0u;
        botw::abi::call<void>(0x0379864cu, tmp_2, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10160e50u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_6;
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_7);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_12);
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_14);
        const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
        const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_16;
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_11;
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_17;
        const f32 ftmp_24 = static_cast<f32>(
            static_cast<f64>(ftmp_9) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
        const f32 ftmp_25 = static_cast<f32>(
            static_cast<f64>(ftmp_10) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_24);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_25);
        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_18)));
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_18))) *
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_20) -
                                                           static_cast<f64>(ftmp_18)))))))) >
                static_cast<f64>(0.0f)))) {
            const f32 ftmp_30 = static_cast<f32>(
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
            const f32 ftmp_31 = static_cast<f32>(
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
            const f32 ftmp_32 = static_cast<f32>(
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
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_32);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_30);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_31);
        }
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10160e5cu;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                              local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10160e6cu>("\345\274\267\345\210\266\345\276\251\345\270\260"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 0x20u,
                              0x34u, 0x2908104u, 0u);
        return;
    }
}

void calc_EnemyShootAttackExplosives_025f3fa0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2484u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_6 = 1u;
        if (!(res_3 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100f2494u;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_5 = 1u;
            if (!(res_4 != 0u)) {
                val_5 = 0u;
            }
            val_6 = val_5;
        }
        if (val_6 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100f2474u>("\351\200\203\350\265\260");
            const u32 res_7 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (res_7 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                    rodataStr<0x100f247cu>("\345\233\236\350\273\242");
                const u32 res_8 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                if (res_8 == 0u) {
                    botw::abi::call<void>(0x02590b28u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025909e4u, self);
                    return;
                }
            } else {
                const u32 res_9 = botw::abi::call<u32>(0x025f3d90u, self);
                if (res_9 == 0u) {
                    botw::abi::call<void>(0x025909e4u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025f3ef8u, self);
                    return;
                }
            }
        } else {
            const u32 res_10 = botw::abi::call<u32>(0x025f3874u, self);
            if (res_10 == 0u) {
                const u32 res_11 = botw::abi::call<u32>(0x025f3948u, self);
                if (res_11 == 0u) {
                    botw::abi::call<void>(0x025f3c10u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025f3b68u, self);
                    return;
                }
            } else {
                virtualCall<void>(self, 0xcu, 34u);
                return;
            }
        }
    } else {
        const bool flag_12 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_12) {
            botw::abi::call<void>(0x02590b28u, self);
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2484u;
            const u32 res_13 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_16 = 1u;
            if (!(res_13 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100f2494u;
                const u32 res_14 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_15 = 1u;
                if (!(res_14 != 0u)) {
                    val_15 = 0u;
                }
                val_16 = val_15;
            }
            if (val_16 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                    rodataStr<0x100f2474u>("\351\200\203\350\265\260");
                const u32 res_17 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if (res_17 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                        rodataStr<0x100f247cu>("\345\233\236\350\273\242");
                    const u32 res_18 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    if (res_18 == 0u) {
                        botw::abi::call<void>(0x02590b28u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x025909e4u, self);
                        return;
                    }
                } else {
                    const u32 res_19 = botw::abi::call<u32>(0x025f3d90u, self);
                    if (res_19 == 0u) {
                        botw::abi::call<void>(0x025909e4u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x025f3ef8u, self);
                        return;
                    }
                }
            } else {
                const u32 res_20 = botw::abi::call<u32>(0x025f3874u, self);
                if (res_20 == 0u) {
                    const u32 res_21 = botw::abi::call<u32>(0x025f3948u, self);
                    if (res_21 == 0u) {
                        botw::abi::call<void>(0x025f3c10u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x025f3b68u, self);
                        return;
                    }
                } else {
                    virtualCall<void>(self, 0xcu, 34u);
                    return;
                }
            }
        }
    }
}

void calc_KeeseRoam_026e3130(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
            rodataStr<0x101166fcu>("\345\276\205\346\251\237");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        if (res_3 == 0u) {
            const u32 res_4 = botw::abi::call<u32>(
                0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                ((((res_4 << 23u) | (res_4 >> 9u)) & 0x7fffffu) | 0x3f800000u);
            if (!(static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                      static_cast<f64>(1.0f))) <
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) {
                fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
                botw::abi::call<void>(0x026e3034u, self);
                return;
            } else {
                const u32 res_10 = botw::abi::call<u32>(0x026e30b0u, self, 2u);
                if (res_10 != 0u) {
                    return;
                } else {
                    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
                    botw::abi::call<void>(0x026e3034u, self);
                    return;
                }
            }
        } else {
            const u32 res_11 = botw::abi::call<u32>(0x026e30b0u, self, 2u);
            if (res_11 != 0u) {
                return;
            } else {
                fieldAt<u8>(self, 0x3cu) = static_cast<u8>(1u);
                fieldAt<be<u32>>(self, 0x40u) = 8u;
                botw::abi::call<void>(0x026e3034u, self);
                return;
            }
        }
    } else {
        const bool flag_12 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_12) {
            const bool flag_13 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_13) {
                return;
            } else {
                u32 val_17 = 0u;
                if (!(static_cast<u32>(fieldAt<u8>(self, 0x3cu)) == 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                        rodataStr<0x101166fcu>("\345\276\205\346\251\237");
                    const u32 res_15 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    u32 val_16 = 0u;
                    if (!(res_15 == 0u)) {
                        val_16 = 1u;
                    }
                    val_17 = val_16;
                }
                if (val_17 == 0u) {
                    return;
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x40u))) > 0) {
                        fieldAt<be<u32>>(self, 0x40u) =
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) + 0xffffffffu);
                        return;
                    } else {
                        botw::abi::call<void>(0x026e30b0u, self, 1u);
                        return;
                    }
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                rodataStr<0x101166fcu>("\345\276\205\346\251\237");
            const u32 res_19 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            if (res_19 == 0u) {
                const u32 res_20 = botw::abi::call<u32>(
                    0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                    ((((res_20 << 23u) | (res_20 >> 9u)) & 0x7fffffu) | 0x3f800000u);
                if (!(static_cast<f64>(
                          static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                           static_cast<f64>(1.0f))) <
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) {
                    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
                    botw::abi::call<void>(0x026e3034u, self);
                    return;
                } else {
                    const u32 res_26 = botw::abi::call<u32>(0x026e30b0u, self, 2u);
                    if (res_26 != 0u) {
                        return;
                    } else {
                        fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
                        botw::abi::call<void>(0x026e3034u, self);
                        return;
                    }
                }
            } else {
                const u32 res_27 = botw::abi::call<u32>(0x026e30b0u, self, 2u);
                if (res_27 != 0u) {
                    return;
                } else {
                    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(1u);
                    fieldAt<be<u32>>(self, 0x40u) = 8u;
                    botw::abi::call<void>(0x026e3034u, self);
                    return;
                }
            }
        }
    }
}

void enter_TargetTypeSelector_029327b0(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<u8>(tmp_1, 0x0u) = static_cast<u8>(0u);
    auto* ptr_res_2 =
        botw::abi::call<void*>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_2 != nullptr) {
        const u32 res_3 = botw::abi::call<u32>(0x03396390u, ptr_res_2);
        if (res_3 == 0u) {
            const u32 res_4 = botw::abi::call<u32>(0x03396670u, ptr_res_2);
            if (res_4 == 0u) {
                const u32 res_5 = botw::abi::call<u32>(0x0339822cu, ptr_res_2);
                if (res_5 != 0u) {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x10169994u>("\345\257\276\350\261\241\347\215\262\347\211\251"),
                        nullptr);
                } else {
                    const u32 res_6 = botw::abi::call<u32>(0x0339488cu, ptr_res_2, 0xd75d5f92u);
                    if (res_6 == 0u) {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x10169980u>("\345\257\276\350\261\241\343\201\235\343\202"
                                                   "\214\344\273\245\345\244\226"),
                            nullptr);
                    } else {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x10169994u>(
                                             "\345\257\276\350\261\241\347\215\262\347\211\251"),
                                         nullptr);
                    }
                }
            } else {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x10169974u>("\345\257\276\350\261\241NPC"), nullptr);
            }
        } else {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x1016995cu>("\345\257\276\350\261\241\343\203\227\343\203"
                                                    "\254\343\202\244\343\203\244\343\203\274"),
                             nullptr);
        }
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            const u32 res_7 = botw::abi::call<u32>(0x030e08e8u, local_buf.ptr());
            fieldAt<be<u32>>(self, 0x24u) = res_7;
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_8 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)));
            auto* ptr_res_9 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)),
                static_cast<u32>(fieldAt<u8>(ptr_res_2, 0x8u)));
            if (!(ptr_res_9 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1016994cu;
                }
                const u32 res_12 = virtualCall<u32>(ptr_res_9, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_13 = ptr_res_9;
                if (!(res_12 != 0u)) {
                    ptr_val_13 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_13);
            }
            if (res_8 == 0u) {
                const u32 res_14 = botw::abi::call<u32>(0x030e08e8u, local_buf.ptr());
                fieldAt<be<u32>>(self, 0x24u) = res_14;
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_8);
                const u32 res_15 = botw::abi::call<u32>(0x030e08e8u, local_buf.ptr());
                fieldAt<be<u32>>(self, 0x24u) = res_15;
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
        return;
    } else {
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x10169980u>(
                "\345\257\276\350\261\241\343\201\235\343\202\214\344\273\245\345\244\226"),
            nullptr);
        return;
    }
}

void calc_GanonBeastWait_0263b1e4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    if (static_cast<u32>(fieldAt<u8>(self, 0x25u)) != 0u) {
        const bool flag_2 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (flag_2) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd3f8u;
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_6 = 1u;
            if (!(res_3 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100fd3e8u>("\345\276\251\345\270\260");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_5 = 1u;
                if (!(res_4 != 0u)) {
                    val_5 = 0u;
                }
                val_6 = val_5;
            }
            if (!(val_6 == 0u)) {
                botw::abi::call<void>(0x0263afa8u, self);
            }
            botw::abi::call<void>(0x0263b020u, self);
            return;
        } else {
            const bool flag_7 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_7) {
                const bool flag_8 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!(!flag_8)) {
                    const u32 res_9 = virtualCall<u32>(self, 0xcu, 33u);
                    if (!(res_9 != 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                            rodataStr<0x100fd3f0u>("\345\276\205\346\251\237");
                        const u32 res_10 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                        if (!(res_10 == 0u)) {
                            const u32 res_11 = botw::abi::call<u32>(0x0263b090u, self);
                            if (!(res_11 == 0u)) {
                                botw::abi::call<void>(0x0263b134u, self);
                            }
                        }
                    }
                }
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd3f8u;
                const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_15 = 1u;
                if (!(res_12 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100fd3e8u>("\345\276\251\345\270\260");
                    const u32 res_13 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    u32 val_14 = 1u;
                    if (!(res_13 != 0u)) {
                        val_14 = 0u;
                    }
                    val_15 = val_14;
                }
                if (!(val_15 == 0u)) {
                    botw::abi::call<void>(0x0263afa8u, self);
                }
                botw::abi::call<void>(0x0263b020u, self);
                return;
            }
        }
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x24u)) ==
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) {
            const bool flag_16 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_16) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd3f8u;
                const u32 res_17 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_20 = 1u;
                if (!(res_17 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100fd3e8u>("\345\276\251\345\270\260");
                    const u32 res_18 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    u32 val_19 = 1u;
                    if (!(res_18 != 0u)) {
                        val_19 = 0u;
                    }
                    val_20 = val_19;
                }
                if (!(val_20 == 0u)) {
                    botw::abi::call<void>(0x0263afa8u, self);
                }
                botw::abi::call<void>(0x0263b020u, self);
                return;
            } else {
                const bool flag_21 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!flag_21) {
                    const bool flag_22 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (!(!flag_22)) {
                        const u32 res_23 = virtualCall<u32>(self, 0xcu, 33u);
                        if (!(res_23 != 0u)) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                                rodataStr<0x100fd3f0u>("\345\276\205\346\251\237");
                            const u32 res_24 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                            if (!(res_24 == 0u)) {
                                const u32 res_25 = botw::abi::call<u32>(0x0263b090u, self);
                                if (!(res_25 == 0u)) {
                                    botw::abi::call<void>(0x0263b134u, self);
                                }
                            }
                        }
                    }
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd3f8u;
                    const u32 res_26 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    u32 val_29 = 1u;
                    if (!(res_26 != 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                            rodataStr<0x100fd3e8u>("\345\276\251\345\270\260");
                        const u32 res_27 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        u32 val_28 = 1u;
                        if (!(res_27 != 0u)) {
                            val_28 = 0u;
                        }
                        val_29 = val_28;
                    }
                    if (!(val_29 == 0u)) {
                        botw::abi::call<void>(0x0263afa8u, self);
                    }
                    botw::abi::call<void>(0x0263b020u, self);
                    return;
                }
            }
        } else {
            if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
                0u) {
                botw::abi::call<void>(0x0263b080u, self);
                const u32 tmp_31 =
                    static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                fieldAt<u8>(self, 0x24u) = static_cast<u8>(tmp_31);
                return;
            } else {
                botw::abi::call<void>(0x0263b070u, self);
                const u32 tmp_33 =
                    static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                fieldAt<u8>(self, 0x24u) = static_cast<u8>(tmp_33);
                return;
            }
        }
    }
}

void enter_TargetActorGrabAdapter_02918944(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6acu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u), 0x20u,
                          0x34u, 0x29190bcu);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a4u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x8000001u;
        auto* receiver = botw::abi::call<void*>(0x030e0414u, local_buf.ptr());
        botw::abi::call<void>(0x030e9a28u, self, receiver,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_4 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)),
                                   static_cast<u32>(fieldAt<u8>(tmp_1, 0x8u)));
        if (!(ptr_res_4 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x101647e8u;
            }
            const u32 res_5 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_6 = ptr_res_4;
            if (!(res_5 != 0u)) {
                ptr_val_6 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_6);
        }
        if (res_3 == 0u) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x8000001u;
            auto* receiver = botw::abi::call<void*>(0x030e0414u, local_buf.ptr());
            botw::abi::call<void>(0x030e9a28u, self, receiver,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        } else {
            botw::abi::call<void>(0x030bb69cu, res_3);
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x8000001u;
            auto* receiver = botw::abi::call<void*>(0x030e0414u, local_buf.ptr());
            botw::abi::call<void>(0x030e9a28u, self, receiver,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
    }
    auto* ptr_res_9 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_9, 0xcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_9, 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_13);
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_9, 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10164800u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_15);
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u), tmp_10,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1016480cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101647f8u>("\350\241\214\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u)));
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u), 0x20u,
                          0x34u, 0x2919158u, 0u);
    return;
}

void calc_FlyInsectRoam_0261a658(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x4cu));
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f7fc8u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_3 == 0u) {
            const bool flag_4 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_4)) {
                fieldAt<u8>(self, 0x5cu) = static_cast<u8>(1u);
            }
            botw::abi::call<void>(0x02619c98u, self);
            return;
        } else {
            fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(30.0f);
            fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(-1.0f);
            fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(30.0f);
            botw::abi::call<void>(0x02619c98u, self);
            return;
        }
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_5) {
            const bool flag_6 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_6)) {
                u32 val_11 = 0u;
                if (!(static_cast<u32>(
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) == 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100f7fd0u;
                    const u32 res_9 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    u32 val_10 = 0u;
                    if (!(res_9 == 0u)) {
                        val_10 = 1u;
                    }
                    val_11 = val_10;
                }
                if (!(val_11 == 0u)) {
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4cu))) >
                          static_cast<f64>(1.1920929e-07f))) {
                        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                        const u32 res_13 = botw::abi::call<u32>(
                            0x02c1b5c4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                        if (res_13 != 0u) {
                            fieldAt<u8>(self, 0x5cu) = static_cast<u8>(1u);
                            botw::abi::call<void>(0x0261a648u, self);
                        } else {
                            const u32 res_14 = botw::abi::call<u32>(0x02c1b6c0u, tmp_12, 0u);
                            if (res_14 != 0u) {
                                fieldAt<u8>(self, 0x5cu) = static_cast<u8>(1u);
                                botw::abi::call<void>(0x0261a648u, self);
                            } else {
                                const u32 res_15 = botw::abi::call<u32>(0x0261a578u, self);
                                if (!(res_15 == 0u)) {
                                    fieldAt<u8>(self, 0x5cu) = static_cast<u8>(1u);
                                    botw::abi::call<void>(0x0261a648u, self);
                                }
                            }
                        }
                    }
                }
            }
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f7fc8u;
            const u32 res_16 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_16 == 0u) {
                const bool flag_17 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!(!flag_17)) {
                    fieldAt<u8>(self, 0x5cu) = static_cast<u8>(1u);
                }
                botw::abi::call<void>(0x02619c98u, self);
                return;
            } else {
                fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(30.0f);
                fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(-1.0f);
                fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(30.0f);
                botw::abi::call<void>(0x02619c98u, self);
                return;
            }
        }
    }
}

void enter_MasquaradeSubTargetSelect_0275e01c(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_3 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(
            0x02498f18u, res_1, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), 8u, 0u);
        val_3 = res_2;
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x275e600u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10126400u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), tmp_4,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
        auto* ptr_res_6 =
            botw::abi::call<void*>(0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_9);
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x2cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_11);
    } else {
        const u32 res_13 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x0u)));
        auto* ptr_res_14 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x4u)),
                                   static_cast<u32>(fieldAt<u8>(tmp_5, 0x8u)));
        if (!(ptr_res_14 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x101263f0u;
            }
            const u32 res_17 = virtualCall<u32>(ptr_res_14, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_18 = ptr_res_14;
            if (!(res_17 != 0u)) {
                ptr_val_18 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  ptr_val_18);
        }
        if (res_13 == 0u) {
            auto* ptr_res_19 = botw::abi::call<void*>(
                0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0xcu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_20);
            const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x1cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_22);
            const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x2cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_24);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_13);
            auto* ptr_res_26 = botw::abi::call<void*>(
                0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_26, 0xcu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_27);
            const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_26, 0x1cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_29);
            const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_26, 0x2cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_31);
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10126428u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    const char* child_name_33 =
        rodataStr<0x1012640cu>("\343\203\236\343\202\271\343\202\257\343\201\247\343\201\257\343"
                               "\201\252\343\201\213\343\201\243\343\201\237");
    if (!(val_3 == 0u)) {
        child_name_33 = rodataStr<0x10126434u>(
            "\343\203\236\343\202\271\343\202\257\343\201\240\343\201\243\343\201\237");
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_33,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 2u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x275e69cu, 0u);
    return;
}

void calc_BeeSwarmNormal_0250e680(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100d3cc4u>("\346\255\273\344\272\241");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        u32 val_10 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x2c4u)) == 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x100d3cccu>("\350\253\246\343\202\201");
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_9 = 0u;
            if (!(res_3 == 0u)) {
                auto* child_4 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_5 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
                u32 val_8 = 0u;
                if (flag_5) {
                    val_8 = 1u;
                } else {
                    const bool flag_6 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
                    u32 val_7 = 0u;
                    if (!(!flag_6)) {
                        val_7 = 1u;
                    }
                    val_8 = val_7;
                }
                val_9 = val_8;
            }
            val_10 = val_9;
        }
        if (val_10 == 0u) {
            botw::abi::call<void>(0x025c6a20u, self);
            u32 val_14 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x2c4u)) == 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d3cd4u;
                const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_13 = 0u;
                if (!(res_12 == 0u)) {
                    val_13 = 1u;
                }
                val_14 = val_13;
            }
            if (!(val_14 == 0u)) {
                auto* tmp_15 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::abi::call<void>(0x02b62e04u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
                const u32 tmp_17 =
                    ((static_cast<u32>(fieldAt<be<u32>>(tmp_15, 0x364u)) & 0xfcffffffu) |
                     0x4000000u);
                fieldAt<be<u32>>(tmp_15, 0x364u) = tmp_17;
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x100d3cc4u>("\346\255\273\344\272\241"), nullptr);
            }
        } else {
            auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::abi::call<void>(0x02b62e04u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
            const u32 tmp_21 =
                ((static_cast<u32>(fieldAt<be<u32>>(tmp_18, 0x364u)) & 0xfcffffffu) | 0x4000000u);
            fieldAt<be<u32>>(tmp_18, 0x364u) = tmp_21;
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x100d3cc4u>("\346\255\273\344\272\241"), nullptr);
        }
        return;
    } else {
        auto* child_22 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_23 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_22));
        if (flag_23) {
            botw::abi::call<void>(0x03797a04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u,
                                  0x0u, 0x0u);
            return;
        } else {
            const bool flag_24 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_22));
            if (!flag_24) {
                return;
            } else {
                botw::abi::call<void>(0x03797a04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      1u, 0x0u, 0x0u);
                return;
            }
        }
    }
}

void calc_RemainsWaterWeakPointRoot_0286c500(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10149da0u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10149da8u>("\346\240\274\347\264\215\344\270\255");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_8 = 0u;
        if (!(res_3 == 0u)) {
            const bool flag_4 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            u32 val_7 = 0u;
            if (flag_4) {
                val_7 = 1u;
            } else {
                const bool flag_5 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                u32 val_6 = 0u;
                if (!(!flag_5)) {
                    val_6 = 1u;
                }
                val_7 = val_6;
            }
            val_8 = val_7;
        }
        if (val_8 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10149db4u;
            const u32 res_9 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_16 = 0u;
            if (!(res_9 == 0u)) {
                const bool flag_10 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                u32 val_15 = 0u;
                if (flag_10) {
                    val_15 = 1u;
                } else {
                    const bool flag_11 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                    u32 val_14 = 0u;
                    if (flag_11) {
                        val_14 = 1u;
                    } else {
                        const bool flag_12 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                        u32 val_13 = 0u;
                        if (!(!flag_12)) {
                            val_13 = 1u;
                        }
                        val_14 = val_13;
                    }
                    val_15 = val_14;
                }
                val_16 = val_15;
            }
            if (!(val_16 == 0u)) {
                const u32 res_17 = botw::abi::call<u32>(0x0286bf9cu, self);
                if (!(res_17 == 0u)) {
                    const u32 res_18 = botw::abi::call<u32>(0x0286c1d8u, self);
                    if (!(res_18 == 0u)) {
                        botw::abi::call<void>(0x0286c2b0u, self);
                        botw::abi::call<void>(0x0286c4bcu, self);
                    }
                }
            }
            return;
        } else {
            botw::abi::call<void>(0x0286be44u, self);
            return;
        }
    } else {
        const u32 res_19 = botw::abi::call<u32>(0x0286be54u);
        if (res_19 == 0u) {
            auto* child_20 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10149da8u>("\346\240\274\347\264\215\344\270\255");
            const u32 res_21 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_26 = 0u;
            if (!(res_21 == 0u)) {
                const bool flag_22 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                u32 val_25 = 0u;
                if (flag_22) {
                    val_25 = 1u;
                } else {
                    const bool flag_23 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                    u32 val_24 = 0u;
                    if (!(!flag_23)) {
                        val_24 = 1u;
                    }
                    val_25 = val_24;
                }
                val_26 = val_25;
            }
            if (val_26 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10149db4u;
                const u32 res_27 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_34 = 0u;
                if (!(res_27 == 0u)) {
                    const bool flag_28 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                    u32 val_33 = 0u;
                    if (flag_28) {
                        val_33 = 1u;
                    } else {
                        const bool flag_29 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                        u32 val_32 = 0u;
                        if (flag_29) {
                            val_32 = 1u;
                        } else {
                            const bool flag_30 = aiIsChildFailed(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                            u32 val_31 = 0u;
                            if (!(!flag_30)) {
                                val_31 = 1u;
                            }
                            val_32 = val_31;
                        }
                        val_33 = val_32;
                    }
                    val_34 = val_33;
                }
                if (!(val_34 == 0u)) {
                    const u32 res_35 = botw::abi::call<u32>(0x0286bf9cu, self);
                    if (!(res_35 == 0u)) {
                        const u32 res_36 = botw::abi::call<u32>(0x0286c1d8u, self);
                        if (!(res_36 == 0u)) {
                            botw::abi::call<void>(0x0286c2b0u, self);
                            botw::abi::call<void>(0x0286c4bcu, self);
                        }
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x0286be44u, self);
                return;
            }
        } else {
            botw::abi::call<void>(0x0286be5cu, self);
            return;
        }
    }
}

void enter_TargetIsEquipItemSelector_029232e4(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6a4u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x2923a48u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_2 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x2cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_7);
    } else {
        const u32 res_9 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_10 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)),
                                   static_cast<u32>(fieldAt<u8>(tmp_1, 0x8u)));
        if (!(ptr_res_10 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10166a6cu;
            }
            const u32 res_11 = virtualCall<u32>(ptr_res_10, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_12 = ptr_res_10;
            if (!(res_11 != 0u)) {
                ptr_val_12 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_12);
        }
        if (res_9 == 0u) {
            auto* ptr_res_13 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0xcu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_14);
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x1cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x2cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_18);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_9);
            auto* ptr_res_20 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0xcu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_21);
            const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x1cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_23);
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_20, 0x2cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_25);
        }
    }
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10166a7cu;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), tmp_27,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10166a88u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    const u32 res_28 = botw::abi::call<u32>(0x0339761cu, local_buf.ptr());
    const char* child_name_29 =
        rodataStr<0x10166aa0u>("\351\235\236\346\255\246\345\231\250\346\227\217");
    if (!(res_28 == 0u)) {
        child_name_29 = rodataStr<0x10166a94u>("\346\255\246\345\231\250\346\227\217");
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_29,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x2923ae4u, 0u);
    return;
}

void calc_GuardianRoam_026a0f64(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    botw::abi::call<void>(0x02674a84u);
    auto* ptr_res_1 = botw::abi::call<void*>(0x02674b2cu, self);
    if (ptr_res_1 != nullptr) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
            rodataStr<0x1010c808u>("\350\246\213\345\233\236\343\201\231");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
        if (res_2 != 0u) {
            auto* child_9 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_10 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
            if (flag_10) {
                if (res_2 == 0u) {
                    botw::abi::call<void>(0x02674e00u, self, 1u);
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x1010c808u>("\350\246\213\345\233\236\343\201\231"),
                                     nullptr);
                    botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x2cu),
                                          static_cast<f32>(1.0f));
                    return;
                } else {
                    botw::abi::call<void>(0x026a0cf4u, self, local_buf.ptr());
                    return;
                }
            } else {
                const bool flag_11 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
                if (!flag_11) {
                    if (!(res_2 != 0u)) {
                        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x2cu),
                                              static_cast<f32>(1.0f));
                    }
                    return;
                } else {
                    if (res_2 == 0u) {
                        botw::abi::call<void>(0x02674e00u, self, 1u);
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x1010c808u>("\350\246\213\345\233\236\343\201\231"),
                            nullptr);
                        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x2cu),
                                              static_cast<f32>(1.0f));
                        return;
                    } else {
                        botw::abi::call<void>(0x026a0cf4u, self, local_buf.ptr());
                        return;
                    }
                }
            }
        } else {
            const u32 tmp_13 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = (tmp_13 ^ 0x80000000u);
            if (!(static_cast<f64>(static_cast<f32>((
                      static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                      static_cast<f64>(4503601774854144.0)))) <
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))))) {
                auto* child_14 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_15 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_14));
                if (flag_15) {
                    if (res_2 == 0u) {
                        botw::abi::call<void>(0x02674e00u, self, 1u);
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x1010c808u>("\350\246\213\345\233\236\343\201\231"),
                            nullptr);
                        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x2cu),
                                              static_cast<f32>(1.0f));
                        return;
                    } else {
                        botw::abi::call<void>(0x026a0cf4u, self, local_buf.ptr());
                        return;
                    }
                } else {
                    const bool flag_16 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_14));
                    if (!flag_16) {
                        if (!(res_2 != 0u)) {
                            botw::abi::call<void>(0x0379241cu,
                                                  (reinterpret_cast<u8*>(self) + 0x2cu),
                                                  static_cast<f32>(1.0f));
                        }
                        return;
                    } else {
                        if (res_2 == 0u) {
                            botw::abi::call<void>(0x02674e00u, self, 1u);
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x1010c808u>("\350\246\213\345\233\236\343\201\231"),
                                nullptr);
                            botw::abi::call<void>(0x0379241cu,
                                                  (reinterpret_cast<u8*>(self) + 0x2cu),
                                                  static_cast<f32>(1.0f));
                            return;
                        } else {
                            botw::abi::call<void>(0x026a0cf4u, self, local_buf.ptr());
                            return;
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x02674e00u, self, 1u);
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x1010c808u>("\350\246\213\345\233\236\343\201\231"),
                                 nullptr);
                return;
            }
        }
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void enter_HorseGoToEatAI_032d7550(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x32d7c9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x102a9f54u>("TargetActor");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x102a9f60u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x102a9f4cu>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(0.0f);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    u32 val_16 = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
        u32 val_4 = 0xffffffffu;
        if (!(0u == 0u)) {
            const u32 res_3 =
                botw::abi::call<u32>(0x030e08e8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            val_4 = res_3;
        }
        val_16 = val_4;
    } else {
        const u32 res_5 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x0u)));
        auto* ptr_res_6 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x4u)),
                                   static_cast<u32>(fieldAt<u8>(tmp_2, 0x8u)));
        u32 val_10 = 0u;
        if (!(ptr_res_6 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x102a9f28u;
            }
            const u32 res_7 = virtualCall<u32>(ptr_res_6, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_8 = ptr_res_6;
            if (!(res_7 != 0u)) {
                ptr_val_8 = nullptr;
            }
            const u32 res_9 = botw::abi::call<u32>(
                0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), ptr_val_8);
            val_10 = res_9;
        }
        u32 val_15 = 0u;
        if (res_5 == 0u) {
            u32 val_12 = 0xffffffffu;
            if (!(val_10 == 0u)) {
                const u32 res_11 = botw::abi::call<u32>(
                    0x030e08e8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                val_12 = res_11;
            }
            val_15 = val_12;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_5);
            u32 val_14 = 0xffffffffu;
            if (!(val_10 == 0u)) {
                const u32 res_13 = botw::abi::call<u32>(
                    0x030e08e8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                val_14 = res_13;
            }
            val_15 = val_14;
        }
        val_16 = val_15;
    }
    fieldAt<be<u32>>(self, 0x2cu) = val_16;
    botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 2u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x32d7d38u, 0u);
    return;
}

void calc_DungeonMoveTag_025836a0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_3 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
    if (flag_3) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x100e5108u>("\347\247\273\345\213\225");
        const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_4 == 0u) {
            return;
        } else {
            if (static_cast<u32>(static_cast<s32>(
                    static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x28u))))) == 2u) {
                fieldAt<u8>(self, 0x28u) = static_cast<u8>(1u);
                botw::abi::call<void>(0x02583578u, self);
                return;
            } else {
                if (static_cast<u32>(static_cast<s32>(
                        static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x28u))))) == 3u) {
                    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0u);
                    botw::abi::call<void>(0x02583578u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x02583578u, self);
                    return;
                }
            }
        }
    } else {
        const bool flag_7 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (!flag_7) {
            const bool flag_8 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!(!flag_8)) {
                const u32 res_9 = botw::abi::call<u32>(0x0339a0d0u, tmp_1);
                if (!((static_cast<u32>(fieldAt<u8>(self, 0x29u)) ^ res_9) == 0u)) {
                    const u32 res_10 = botw::abi::call<u32>(0x0339a0d0u, tmp_1);
                    auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                    const u32 tmp_12 = static_cast<u32>(fieldAt<u8>(self, 0x28u));
                    fieldAt<u8>(self, 0x29u) = static_cast<u8>(res_10);
                    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(tmp_12))) == 0u) {
                        const f32 ftmp_15 = (-(static_cast<f32>(fieldAt<be<f32>>(tmp_11, 0x0u))));
                        fieldAt<u8>(self, 0x28u) = static_cast<u8>(2u);
                        botw::abi::call<void>(0x03c6fe5cu, (tmp_1 + 0x22cu),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        botw::abi::call<void>(
                            0x025835dcu, self,
                            static_cast<f32>(static_cast<f32>(
                                static_cast<f64>(ftmp_15) +
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))));
                    } else {
                        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(tmp_12))) < 3u) {
                            const f32 ftmp_19 =
                                (-(static_cast<f32>(fieldAt<be<f32>>(tmp_11, 0x0u))));
                            fieldAt<u8>(self, 0x28u) = static_cast<u8>(3u);
                            botw::abi::call<void>(0x025835dcu, self, static_cast<f32>(ftmp_19));
                        } else {
                            if (static_cast<u32>(static_cast<s32>(static_cast<s8>(tmp_12))) != 3u) {
                                botw::abi::call<void>(0x025835dcu, self,
                                                      static_cast<f32>((-(static_cast<f32>(
                                                          fieldAt<be<f32>>(tmp_11, 0x0u))))));
                            } else {
                                const f32 ftmp_25 =
                                    (-(static_cast<f32>(fieldAt<be<f32>>(tmp_11, 0x0u))));
                                fieldAt<u8>(self, 0x28u) = static_cast<u8>(2u);
                                botw::abi::call<void>(
                                    0x03c6fe5cu, (tmp_1 + 0x22cu),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                                botw::abi::call<void>(
                                    0x025835dcu, self,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(ftmp_25) +
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))));
                            }
                        }
                    }
                }
            }
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x100e5108u>("\347\247\273\345\213\225");
            const u32 res_27 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_27 == 0u) {
                return;
            } else {
                if (static_cast<u32>(static_cast<s32>(
                        static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x28u))))) == 2u) {
                    fieldAt<u8>(self, 0x28u) = static_cast<u8>(1u);
                    botw::abi::call<void>(0x02583578u, self);
                    return;
                } else {
                    if (static_cast<u32>(static_cast<s32>(
                            static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x28u))))) == 3u) {
                        fieldAt<u8>(self, 0x28u) = static_cast<u8>(0u);
                        botw::abi::call<void>(0x02583578u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x02583578u, self);
                        return;
                    }
                }
            }
        }
    }
}

void calc_KorokPinWheelRoot_026ed28c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x70u>> local_buf;
    botw::abi::call<void>(0x03793fccu, (reinterpret_cast<u8*>(self) + 0x28u));
    auto* ptr_res_1 = botw::abi::call<void*>(0x02b62a40u);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = tmp_8;
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_5;
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_11;
    const f32 ftmp_14 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))) -
                         static_cast<f64>(ftmp_12));
    const f32 ftmp_15 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x4u))) -
                         static_cast<f64>(ftmp_13));
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_15);
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
    const f32 ftmp_20 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_18;
    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_20);
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_19;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_26;
    if (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0xf4u)) == 0u) {
        return;
    } else {
        if (!(static_cast<f64>(static_cast<f32>(
                  ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                   static_cast<f64>(static_cast<f32>(
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))))) >
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))))) {
            botw::abi::call<void>(0x03489868u, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0xf4u)),
                                  0x10549dd0u, 1.1920929e-07f);
            return;
        } else {
            const u32 tmp_28 = static_cast<u32>(botw::global_at<be<u32>, 0x10549de8u>());
            const u32 tmp_29 = static_cast<u32>(botw::global_at<be<u32>, 0x10549decu>());
            const u32 tmp_30 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df0u>());
            const u32 tmp_31 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0xf4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_28;
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_30;
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_29;
            botw::abi::call<void>(0x03488a84u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                  tmp_31);
            const u32 tmp_45 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_46);
            const f32 ftmp_48 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
            const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x60u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_48);
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_50);
            botw::abi::call<void>(0x02b7f8a0u, (reinterpret_cast<u8*>(self) + 0x34u), tmp_45);
            if (!(!(static_cast<f64>(static_cast<f32>(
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
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      local_buf.ptr(), 0x4u))))))))))) > static_cast<f64>(0.0f)))) {
                const f32 ftmp_54 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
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
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_55 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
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
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_58 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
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
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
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
                            static_cast<f64>(0.5f))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_58);
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_54);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_55);
            }
            botw::abi::call<void>(
                0x02b7fe28u, (reinterpret_cast<u8*>(self) + 0x34u), local_buf.ptr(),
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 1u, static_cast<f32>(0.159999996f),
                static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))),
                static_cast<f32>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))) /
                    static_cast<f64>(10.0f))));
            botw::abi::call<void>(0x02b814f8u, (reinterpret_cast<u8*>(self) + 0x34u), tmp_31);
            return;
        }
    }
}

void loadParams_LynelRoot_027529b8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x025e83dcu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101241ecu;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x130u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10124248u>("BoneStandAddRatio");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x134u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124280u;
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x138u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012425cu;
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x140u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101241f4u>("BreathActorName");
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x148u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10124204u>("BreathPartsKey0");
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x150u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124214u;
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x158u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10124224u>("BreathPartsKey2");
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x160u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124270u;
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x168u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10124294u>("LynelAIFlags");
    botw::abi::call<void>(0x030ea164u, self, (reinterpret_cast<u8*>(self) + 0x170u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124234u;
    botw::abi::call<void>(0x030ea164u, self, (reinterpret_cast<u8*>(self) + 0x174u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x101242a4u>("LynelBodyControlUnit");
    botw::abi::call<void>(0x030ea284u, self, (reinterpret_cast<u8*>(self) + 0x178u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101242bcu;
    botw::abi::call<void>(0x030ea284u, self, (reinterpret_cast<u8*>(self) + 0x17cu),
                          local_buf.ptr());
    botw::abi::call<void>(0x02b3b838u, (reinterpret_cast<u8*>(self) + 0x180u), self);
    return;
}

void enter_GuideBeamAttackEnemyBattle_026a4be4(ksys::act::ai::Ai* self,
                                               ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x50u>> local_buf;
    botw::abi::call<void>(0x0252e298u, self, params);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1010d1e4u;
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    if (!(res_1 == 0u)) {
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u)) ==
              0u)) {
            const u32 res_2 = virtualCall<u32>(self, 0xcu, 44u);
            void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x1010d178u;
                ptr_val_4 = tmp_3;
            }
            if (!(ptr_val_4 == nullptr)) {
                virtualCall<void>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
            }
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x1010d1bcu;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x40u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x1010d1b0u>("Laser");
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = 0x1010d1c4u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x38u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) =
                rodataStr<0x1010d1f4u>("BeamSightLocking");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x3cu) =
                rodataStr<0x1010d1d4u>("BeamSightLocked");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x1010d1b8u>("");
            const u32 res_6 = botw::abi::call<u32>(0x0294e940u, tmp_5);
            auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x60u));
            auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x68u));
            const f32 ftmp_9 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = (res_2 ^ 0x80000000u);
            const f64 ftmp_11 =
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x48u))) -
                 static_cast<f64>(4503601774854144.0));
            const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_7, 0x0u));
            const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_8, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_6;
            fieldAt<gptr<void>>(local_buf.ptr(), 0x4u) = (reinterpret_cast<u8*>(self) + 0x6cu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10549dd0u;
            botw::abi::call<void>(0x02b12268u, (reinterpret_cast<u8*>(self) + 0x88u), tmp_5,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                  static_cast<f32>(ftmp_15), static_cast<f32>(ftmp_9),
                                  static_cast<f32>(static_cast<f32>(ftmp_11)),
                                  static_cast<f32>(ftmp_17));
        }
        botw::abi::call<void>(0x026a4af0u, self);
    }
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x78u)), 0x0u)) == 0u)) {
        botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 4u,
                              (reinterpret_cast<u8*>(self) + 0x12cu));
    }
    return;
}

bool isFinishedPlayerGrab_02d05888(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x101df490u>("\346\212\225\343\201\222");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_6 = 1u;
        if (!(res_3 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x101df4a0u>(
                "\347\253\213\343\201\241\344\270\212\343\201\214\343\202\212");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_5 = 1u;
            if (!(res_4 != 0u)) {
                val_5 = 0u;
            }
            val_6 = val_5;
        }
        if (val_6 != 0u) {
            return true;
        } else {
            auto* child_7 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_8 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_7));
            if (!flag_8) {
                auto* child_9 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_10 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
                if (!flag_10) {
                    return false;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x101df4b0u>("\346\214\201\344\270\212\343\201\222");
                    const u32 res_11 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (res_11 == 0u) {
                        return false;
                    } else {
                        return true;
                    }
                }
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101df498u;
                const u32 res_12 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                u32 val_15 = 1u;
                if (!(res_12 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                        rodataStr<0x101df4b0u>("\346\214\201\344\270\212\343\201\222");
                    const u32 res_13 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    u32 val_14 = 1u;
                    if (!(res_13 != 0u)) {
                        val_14 = 0u;
                    }
                    val_15 = val_14;
                }
                if (val_15 != 0u) {
                    return true;
                } else {
                    return false;
                }
            }
        }
    } else {
        const bool flag_16 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_16) {
            return false;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x101df490u>("\346\212\225\343\201\222");
            const u32 res_17 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_20 = 1u;
            if (!(res_17 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x101df4a0u>(
                    "\347\253\213\343\201\241\344\270\212\343\201\214\343\202\212");
                const u32 res_18 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_19 = 1u;
                if (!(res_18 != 0u)) {
                    val_19 = 0u;
                }
                val_20 = val_19;
            }
            if (val_20 != 0u) {
                return true;
            } else {
                auto* child_21 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_22 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_21));
                if (!flag_22) {
                    auto* child_23 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_24 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_23));
                    if (!flag_24) {
                        return false;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x101df4b0u>("\346\214\201\344\270\212\343\201\222");
                        const u32 res_25 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (res_25 == 0u) {
                            return false;
                        } else {
                            return true;
                        }
                    }
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101df498u;
                    const u32 res_26 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    u32 val_29 = 1u;
                    if (!(res_26 != 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                            rodataStr<0x101df4b0u>("\346\214\201\344\270\212\343\201\222");
                        const u32 res_27 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        u32 val_28 = 1u;
                        if (!(res_27 != 0u)) {
                            val_28 = 0u;
                        }
                        val_29 = val_28;
                    }
                    if (val_29 != 0u) {
                        return true;
                    } else {
                        return false;
                    }
                }
            }
        }
    }
}

void calc_EscapeOppositeToTargetInWater_02607d40(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    const bool flag_1 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    if (flag_1) {
        return;
    } else {
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        if (flag_2) {
            return;
        } else {
            auto* child_3 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            if (child_3 != nullptr) {
                const bool flag_4 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
                if (flag_4) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x100f58acu>("\347\247\273\345\213\225");
                    const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    if (res_5 != 0u) {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x100f58b4u>("\345\276\205\346\251\237"),
                                         nullptr);
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x100f58b4u>("\345\276\205\346\251\237");
                        const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                        if (res_6 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                                rodataStr<0x100f58acu>("\347\247\273\345\213\225");
                            const u32 res_7 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                            if (!(res_7 == 0u)) {
                                auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                auto* tmp_9 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                                const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
                                const u32 tmp_12 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                                const f32 ftmp_13 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_8, 0x214u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_13);
                                const u32 tmp_15 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                                const f32 ftmp_16 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_8, 0x224u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
                                    static_cast<f32>(ftmp_16);
                                const u32 tmp_18 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_15;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_18;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_12;
                                const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x0u));
                                const f32 fres_21 = botw::abi::call<f32>(
                                    0x03c6fcc8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                    (reinterpret_cast<u8*>(self) + 0x40u));
                                if (!(!(static_cast<f64>(fres_21) >
                                        static_cast<f64>(
                                            static_cast<f32>(static_cast<f64>(ftmp_19) *
                                                             static_cast<f64>(ftmp_19)))))) {
                                    aiChangeChildRaw(
                                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                                        rodataStr<0x100f58b4u>("\345\276\205\346\251\237"),
                                        nullptr);
                                }
                            }
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    }
                } else {
                    const bool flag_22 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
                    if (!flag_22) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                            rodataStr<0x100f58acu>("\347\247\273\345\213\225");
                        const u32 res_23 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                        if (!(res_23 == 0u)) {
                            auto* tmp_24 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            auto* tmp_25 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                            const f32 ftmp_26 = static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_26);
                            const u32 tmp_28 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                            const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x214u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_29);
                            const u32 tmp_31 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                            const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(tmp_24, 0x224u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_32);
                            const u32 tmp_34 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_31;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_34;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_28;
                            const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(tmp_25, 0x0u));
                            const f32 fres_37 = botw::abi::call<f32>(
                                0x03c6fcc8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                (reinterpret_cast<u8*>(self) + 0x40u));
                            if (!(!(static_cast<f64>(fres_37) >
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)))))) {
                                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                                 rodataStr<0x100f58b4u>("\345\276\205\346\251\237"),
                                                 nullptr);
                            }
                        }
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x100f58acu>("\347\247\273\345\213\225");
                        const u32 res_38 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                        if (res_38 != 0u) {
                            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                             rodataStr<0x100f58b4u>("\345\276\205\346\251\237"),
                                             nullptr);
                            return;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x100f58b4u>("\345\276\205\346\251\237");
                            const u32 res_39 =
                                botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                            if (res_39 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                                    rodataStr<0x100f58acu>("\347\247\273\345\213\225");
                                const u32 res_40 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                                if (!(res_40 == 0u)) {
                                    auto* tmp_41 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    auto* tmp_42 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                                    const f32 ftmp_43 = static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                                        static_cast<f32>(ftmp_43);
                                    const u32 tmp_45 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                                    const f32 ftmp_46 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_41, 0x214u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
                                        static_cast<f32>(ftmp_46);
                                    const u32 tmp_48 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                                    const f32 ftmp_49 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_41, 0x224u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
                                        static_cast<f32>(ftmp_49);
                                    const u32 tmp_51 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_48;
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_51;
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_45;
                                    const f32 ftmp_52 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_42, 0x0u));
                                    const f32 fres_54 = botw::abi::call<f32>(
                                        0x03c6fcc8u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                        (reinterpret_cast<u8*>(self) + 0x40u));
                                    if (!(!(static_cast<f64>(fres_54) >
                                            static_cast<f64>(
                                                static_cast<f32>(static_cast<f64>(ftmp_52) *
                                                                 static_cast<f64>(ftmp_52)))))) {
                                        aiChangeChildRaw(
                                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                                            rodataStr<0x100f58b4u>("\345\276\205\346\251\237"),
                                            nullptr);
                                    }
                                }
                                return;
                            } else {
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        }
                    }
                }
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void calc_FreezeInWaterSelect_026290f4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fa974u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x100fa96cu>("\346\260\264\344\270\212");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_2 == 0u) {
            botw::abi::call<void>(0x026d8500u, self);
            return;
        } else {
            if (((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                    0xffffffffu)) +
                 static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                 ((static_cast<u64>(static_cast<u32>(
                       fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
                   0xffffffffull) >>
                  32)) != 0u) {
                if (!(static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))) >
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
                    botw::abi::call<void>(0x026d8500u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x0262907cu, self);
                    return;
                }
            } else {
                if (!(static_cast<f64>(0.0f) >
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
                    botw::abi::call<void>(0x026d8500u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x0262907cu, self);
                    return;
                }
            }
        }
    } else {
        auto* child_3 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_4 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
        if (flag_4) {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            const bool flag_5 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
            if (flag_5) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x38u));
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x38u))) >
                    static_cast<f64>(1.1920929e-07f)) {
                    return;
                } else {
                    void* ptr_val_10 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486330u>()) != 0u)) {
                        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        botw::global_at<be<u32>, 0x10486330u>() = 1u;
                        botw::global_at<be<u32>, 0x10486334u>() = 0x100fa928u;
                        ptr_val_10 = tmp_6;
                    }
                    if (!(ptr_val_10 == nullptr)) {
                        const u32 res_11 = virtualCall<u32>(ptr_val_10, 0xe8u, 0u, 0x10486334u);
                        if (!(res_11 == 0u)) {
                            if (!(ptr_val_10 == nullptr)) {
                                virtualCall<void>(ptr_val_10, 0xe8u, 148u, 3u);
                            }
                        }
                    }
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        }
    }
}

void calc_GuardianMini2ndBattle_0267c660(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10107d5cu>("\345\217\215\346\222\203\347\265\202\344\272\206");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10107d5cu>("\345\217\215\346\222\203\347\265\202\344\272\206");
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        auto* child_10 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_11 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
        u32 val_14 = 0u;
        if (!(!flag_11)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x10107d54u>("\345\217\215\346\222\203");
            const u32 res_12 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_13 = 0u;
            if (!(res_12 == 0u)) {
                val_13 = 1u;
            }
            val_14 = val_13;
        }
        if (val_14 == 0u) {
            botw::abi::call<void>(0x026807d4u, self);
            return;
        } else {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x108u)), 0x0u))) <= 0) {
                return;
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x110u))) <
                    static_cast<s32>(static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x108u)), 0x0u)))) {
                    return;
                } else {
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x118u))) >
                          static_cast<f64>(1.1920929e-07f))) {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x10107d5cu>(
                                             "\345\217\215\346\222\203\347\265\202\344\272\206"),
                                         nullptr);
                        return;
                    } else {
                        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x118u));
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x118u))) >
                            static_cast<f64>(1.1920929e-07f)) {
                            return;
                        } else {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x10107d5cu>(
                                    "\345\217\215\346\222\203\347\265\202\344\272\206"),
                                nullptr);
                            return;
                        }
                    }
                }
            }
        }
    } else {
        botw::abi::call<void>(0x02596b9cu, self);
        virtualCall<void>(self, 0xcu, 36u);
        return;
    }
}

void calc_KeepBackSelect_026deb24(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
        rodataStr<0x10115d24u>("\350\247\222\345\272\246\345\206\205");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    if (res_1 == 0u) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (flag_3) {
            botw::abi::call<void>(0x026de410u, self, 0u);
            return;
        } else {
            const bool flag_4 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!flag_4) {
                const bool flag_5 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                if (!(!flag_5)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                        rodataStr<0x10115d24u>("\350\247\222\345\272\246\345\206\205");
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if (!(res_6 == 0u)) {
                        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu))) >
                              static_cast<f64>(0.0f))) {
                            botw::abi::call<void>(0x026deb14u, self, 0u);
                        }
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x026de410u, self, 0u);
                return;
            }
        }
    } else {
        const u32 res_7 = botw::abi::call<u32>(0x026de5f0u, self);
        if (res_7 == 0u) {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)) !=
                static_cast<u32>(fieldAt<be<u32>>(self, 0x64u))) {
                const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(self, 0x60u));
                const u32 tmp_9 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) -
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)));
                const u32 res_10 = botw::abi::call<u32>(
                    0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
                    ((static_cast<u32>((static_cast<u64>(res_10) * static_cast<u64>(tmp_9)) >> 32) +
                      tmp_8) ^
                     0x80000000u);
                const f32 ftmp_11 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)));
                fieldAt<be<f32>>(self, 0x5cu) = static_cast<f32>(ftmp_11);
            } else {
                const u32 tmp_17 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)) ^ 0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_17;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                const f32 ftmp_18 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)));
                fieldAt<be<f32>>(self, 0x5cu) = static_cast<f32>(ftmp_18);
            }
            auto* child_22 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_23 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_22));
            if (flag_23) {
                botw::abi::call<void>(0x026de410u, self, 0u);
                return;
            } else {
                const bool flag_24 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_22));
                if (!flag_24) {
                    const bool flag_25 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_22));
                    if (!(!flag_25)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                            rodataStr<0x10115d24u>("\350\247\222\345\272\246\345\206\205");
                        const u32 res_26 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                        if (!(res_26 == 0u)) {
                            if (!(static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(self, 0x5cu))) > static_cast<f64>(0.0f))) {
                                botw::abi::call<void>(0x026deb14u, self, 0u);
                            }
                        }
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x026de410u, self, 0u);
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x5cu),
                                  static_cast<f32>(-1.0f));
            auto* child_27 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_28 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_27));
            if (flag_28) {
                botw::abi::call<void>(0x026de410u, self, 0u);
                return;
            } else {
                const bool flag_29 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_27));
                if (!flag_29) {
                    const bool flag_30 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_27));
                    if (!(!flag_30)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                            rodataStr<0x10115d24u>("\350\247\222\345\272\246\345\206\205");
                        const u32 res_31 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                        if (!(res_31 == 0u)) {
                            if (!(static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(self, 0x5cu))) > static_cast<f64>(0.0f))) {
                                botw::abi::call<void>(0x026deb14u, self, 0u);
                            }
                        }
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x026de410u, self, 0u);
                    return;
                }
            }
        }
    }
}

void calc_EnemyPursuingBattle_025d5f04(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ef874u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ef874u;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        auto* child_10 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_11 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
        u32 val_16 = 0u;
        if (!(!flag_11)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x100ef884u>("\346\210\246\351\227\230\346\272\226\345\202\231");
            const u32 res_12 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_15 = 0u;
            if (!(res_12 == 0u)) {
                const u32 res_13 = botw::abi::call<u32>(0x025d5804u, self);
                u32 val_14 = 0u;
                if (!(res_13 == 0u)) {
                    val_14 = 1u;
                }
                val_15 = val_14;
            }
            val_16 = val_15;
        }
        if (val_16 == 0u) {
            botw::abi::call<void>(0x02596facu, self);
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100ef884u>("\346\210\246\351\227\230\346\272\226\345\202\231");
            const u32 res_17 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (!(res_17 == 0u)) {
                if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x58u))) >
                        static_cast<f64>(1.1920929e-07f)))) {
                    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x58u));
                }
            }
            return;
        } else {
            botw::abi::call<void>(0x025d5b68u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x02596b9cu, self);
        virtualCall<void>(self, 0xcu, 36u);
        return;
    }
}

void enter_DungeonEntranceRoot_02582f04(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) ==
          0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* ptr_res_2 = botw::abi::call<void*>(
            0x0313bb50u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
        if (!(ptr_res_2 == nullptr)) {
            void* ptr_val_3 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                   rawPtr(botw::global_at<gptr<void>, 0x1047c318u>()), 0x11cu))) +
                               0x2d0u);
            if (!(static_cast<u32>(fieldAt<be<u16>>(ptr_res_2, 0x4u)) >= 0x1770u)) {
                ptr_val_3 =
                    (reinterpret_cast<u8*>(
                         (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                              rawPtr(botw::global_at<gptr<void>, 0x1047c318u>()), 0x11cu))) +
                          0x2d0u)) +
                     static_cast<u32>(
                         static_cast<s32>(static_cast<u32>(fieldAt<be<u16>>(ptr_res_2, 0x4u))) *
                         292));
            }
            if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x0u)) & 0x40000u) == 0u)) {
                const u32 res_4 = botw::abi::call<u32>(0x0313abccu, ptr_res_2, 0x12u);
                if (!(res_4 != 0u)) {
                    const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x364u)) | 0x20u);
                    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_5;
                }
            }
        }
        ptr_val_6 = tmp_1;
    }
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u) {
        const u32 res_7 =
            botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_7 == 0u) {
            botw::abi::call<void>(0x02582ef4u, self);
            auto* ptr_res_8 = botw::abi::call<void*>(0x02c1961cu);
            virtualCall<void>(ptr_res_8, 0x4u, 2u);
            const u32 res_9 = botw::abi::call<u32>(
                0x037a7f44u, ptr_val_6, static_cast<u32>(fieldAt<be<u32>>(ptr_res_8, 0x0u)),
                rodataStr<0x100e4f60u>("EntitySensorBody"));
            if (!(res_9 == 0u)) {
                botw::abi::call<void>(0x03485e4cu, res_9);
            }
        } else {
            botw::abi::call<void>(0x02582ee4u, self);
            auto* ptr_res_10 = botw::abi::call<void*>(0x02c1961cu);
            virtualCall<void>(ptr_res_10, 0x4u, 2u);
            const u32 res_11 = botw::abi::call<u32>(
                0x037a7f44u, ptr_val_6, static_cast<u32>(fieldAt<be<u32>>(ptr_res_10, 0x0u)),
                rodataStr<0x100e4f60u>("EntitySensorBody"));
            if (!(res_11 == 0u)) {
                botw::abi::call<void>(0x03485e4cu, res_11);
            }
        }
    } else {
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_6, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_12);
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_6, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_6, 0x224u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263a00u;
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
        const u32 res_18 = botw::abi::call<u32>(
            0x0307dff0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), local_buf.ptr(), 5.0f);
        if (res_18 == 0u) {
            auto* ptr_res_19 = botw::abi::call<void*>(0x02c1961cu);
            virtualCall<void>(ptr_res_19, 0x4u, 2u);
            const u32 res_20 = botw::abi::call<u32>(
                0x037a7f44u, ptr_val_6, static_cast<u32>(fieldAt<be<u32>>(ptr_res_19, 0x0u)),
                rodataStr<0x100e4f60u>("EntitySensorBody"));
            if (!(res_20 == 0u)) {
                botw::abi::call<void>(0x03485e4cu, res_20);
            }
        } else {
            const u32 res_21 = botw::abi::call<u32>(
                0x02e1ccfcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u);
            if (res_21 == 0u) {
                const u32 res_22 = botw::abi::call<u32>(
                    0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (res_22 == 0u) {
                    botw::abi::call<void>(0x02582ef4u, self);
                    auto* ptr_res_23 = botw::abi::call<void*>(0x02c1961cu);
                    virtualCall<void>(ptr_res_23, 0x4u, 2u);
                    const u32 res_24 =
                        botw::abi::call<u32>(0x037a7f44u, ptr_val_6,
                                             static_cast<u32>(fieldAt<be<u32>>(ptr_res_23, 0x0u)),
                                             rodataStr<0x100e4f60u>("EntitySensorBody"));
                    if (!(res_24 == 0u)) {
                        botw::abi::call<void>(0x03485e4cu, res_24);
                    }
                } else {
                    botw::abi::call<void>(0x02582ee4u, self);
                    auto* ptr_res_25 = botw::abi::call<void*>(0x02c1961cu);
                    virtualCall<void>(ptr_res_25, 0x4u, 2u);
                    const u32 res_26 =
                        botw::abi::call<u32>(0x037a7f44u, ptr_val_6,
                                             static_cast<u32>(fieldAt<be<u32>>(ptr_res_25, 0x0u)),
                                             rodataStr<0x100e4f60u>("EntitySensorBody"));
                    if (!(res_26 == 0u)) {
                        botw::abi::call<void>(0x03485e4cu, res_26);
                    }
                }
            } else {
                botw::abi::call<void>(0x02582ed4u, self);
                auto* ptr_res_27 = botw::abi::call<void*>(0x02c1961cu);
                virtualCall<void>(ptr_res_27, 0x4u, 2u);
                const u32 res_28 = botw::abi::call<u32>(
                    0x037a7f44u, ptr_val_6, static_cast<u32>(fieldAt<be<u32>>(ptr_res_27, 0x0u)),
                    rodataStr<0x100e4f60u>("EntitySensorBody"));
                if (!(res_28 == 0u)) {
                    botw::abi::call<void>(0x03485e4cu, res_28);
                }
            }
        }
    }
    return;
}

void calc_EnemyPursuingArrowBattle_025d409c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ef40cu;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ef40cu;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        auto* child_10 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_11 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
        u32 val_16 = 0u;
        if (!(!flag_11)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x100ef404u>("\345\276\205\346\251\237");
            const u32 res_12 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_15 = 0u;
            if (!(res_12 == 0u)) {
                const u32 res_13 = botw::abi::call<u32>(0x025d3e44u, self);
                u32 val_14 = 0u;
                if (!(res_13 == 0u)) {
                    val_14 = 1u;
                }
                val_15 = val_14;
            }
            val_16 = val_15;
        }
        if (val_16 == 0u) {
            botw::abi::call<void>(0x02519a24u, self);
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100ef404u>("\345\276\205\346\251\237");
            const u32 res_17 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (!(res_17 == 0u)) {
                if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0xc8u))) >
                        static_cast<f64>(1.1920929e-07f)))) {
                    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0xc8u));
                }
            }
            return;
        } else {
            botw::abi::call<void>(0x025d3f30u, self);
            return;
        }
    } else {
        botw::abi::call<void>(0x025190c8u, self);
        return;
    }
}

void leave_SiteBossReaction_028c0d88(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025a1dd8u, self);
    if (static_cast<u32>(fieldAt<u8>(self, 0x40u)) == 0u) {
    } else {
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
                    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(
                        rawPtr(fieldAt<gptr<void>>(
                            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                       0x3a0u)),
                            0x7cu)),
                        0x10u));
                    fieldAt<be<f32>>(tmp_4, 0x28u) = static_cast<f32>(1.0f);
                }
            }
        }
    }
    void* ptr_val_15 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
        auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
        botw::global_at<be<u32>, 0x10485ce4u>() = 0x10157504u;
        ptr_val_15 = tmp_11;
    }
    if (!(ptr_val_15 == nullptr)) {
        const u32 res_16 = virtualCall<u32>(ptr_val_15, 0xe8u, 0u, 0x10485ce4u);
        if (!(res_16 == 0u)) {
            if (!(ptr_val_15 == nullptr)) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_val_15, 0x550u)) == 0u)) {
                    const u32 res_17 = botw::abi::call<u32>(
                        0x02b0caf0u, static_cast<u32>(fieldAt<be<u32>>(ptr_val_15, 0x550u)));
                    if (!(res_17 == 0u)) {
                        botw::abi::call<void>(0x02af4174u, ptr_val_15, 0x1u);
                    }
                }
            }
        }
    }
    void* ptr_val_21 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x10157534u;
        ptr_val_21 = tmp_18;
    }
    if (!(ptr_val_21 == nullptr)) {
        const u32 res_22 = virtualCall<u32>(ptr_val_21, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_22 == 0u)) {
            if (!(ptr_val_21 == nullptr)) {
                u32 val_25 = static_cast<u32>(fieldAt<be<u16>>(ptr_val_21, 0xea4u));
                if (!(static_cast<u32>(fieldAt<u8>(ptr_val_21, 0x1904u)) == 0u)) {
                    const u32 tmp_23 = static_cast<u32>(fieldAt<be<u16>>(ptr_val_21, 0xea4u));
                    const u32 tmp_24 = static_cast<u32>(fieldAt<u8>(ptr_val_21, 0x1907u));
                    fieldAt<u8>(ptr_val_21, 0x1904u) = static_cast<u8>(0u);
                    fieldAt<u8>(ptr_val_21, 0x1906u) = static_cast<u8>(tmp_24);
                    val_25 = tmp_23;
                }
                u32 val_27 = val_25;
                if (!(((val_25 >> 9u) & 0x1u) == 0u)) {
                    fieldAt<be<u16>>(ptr_val_21, 0xea4u) = static_cast<u16>((val_25 & 0xfffffdffu));
                    botw::abi::call<void>(0x037b8798u, self, rodataStr<0x101576ccu>("Wait_Battle"),
                                          0u, 2u, 0u);
                    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u16>>(ptr_val_21, 0xea4u));
                    fieldAt<be<u32>>(ptr_val_21, 0xec4u) = 0u;
                    val_27 = tmp_26;
                }
                if (!(((val_27 >> 1u) & 0x1u) == 0u)) {
                    fieldAt<be<u16>>(ptr_val_21, 0xea4u) = static_cast<u16>((val_27 & 0xffffffdfu));
                }
            }
        }
    }
    return;
}

void calc_PipeDrawing_027e8714(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10136de0u>("\345\276\205\346\251\237");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_3 == 0u) {
            botw::abi::call<void>(0x027e8240u, self);
            return;
        } else {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        }
    } else {
        const bool flag_4 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_4) {
            const bool flag_5 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_5) {
                return;
            } else {
                void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
                    auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    botw::global_at<be<u32>, 0x10486440u>() = 1u;
                    botw::global_at<be<u32>, 0x104864a4u>() = 0x10136d64u;
                    ptr_val_7 = tmp_6;
                }
                void* ptr_val_10 = nullptr;
                if (ptr_val_7 == nullptr) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    ptr_val_10 = nullptr;
                } else {
                    const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u, 0x104864a4u);
                    void* ptr_val_9 = nullptr;
                    if (res_8 != 0u) {
                        if (!(ptr_val_7 != nullptr)) {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        }
                        ptr_val_9 = ptr_val_7;
                    } else {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        ptr_val_9 = nullptr;
                    }
                    ptr_val_10 = ptr_val_9;
                }
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10136de8u;
                const u32 res_11 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_11 == 0u) {
                    if (!(static_cast<s32>(
                              static_cast<u32>(fieldAt<be<u32>>(ptr_val_10, 0x768u))) != 1)) {
                        botw::abi::call<void>(0x027e84acu, self);
                    }
                    return;
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_10, 0x768u))) ==
                        1) {
                        return;
                    } else {
                        botw::abi::call<void>(0x027e8240u, self);
                        return;
                    }
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10136de0u>("\345\276\205\346\251\237");
            const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_12 == 0u) {
                botw::abi::call<void>(0x027e8240u, self);
                return;
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void calc_SandwormRoam_0288851c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1014df28u>("\343\202\270\343\203\243\343\203\263\343\203\227");
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res_2 ^ 0x1u) == 0u) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (flag_3) {
            botw::abi::call<void>(0x02888280u, self);
        } else {
            const bool flag_4 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_4)) {
                botw::abi::call<void>(0x02888280u, self);
            }
        }
        return;
    } else {
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))) >
                static_cast<f64>(1.1920929e-07f)))) {
            botw::abi::call<void>(0x03125264u, (reinterpret_cast<u8*>(self) + 0x2cu));
        }
        const bool flag_5 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_5) {
            const bool flag_6 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            u32 val_11 = 0u;
            if (!(!flag_6)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x1014df38u>("\345\276\205\343\201\241\344\274\217\343\201\233");
                const u32 res_7 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_10 = 0u;
                if (!(res_7 == 0u)) {
                    const u32 res_8 = botw::abi::call<u32>(0x028881ecu, self);
                    u32 val_9 = 0u;
                    if (!(res_8 == 0u)) {
                        val_9 = 1u;
                    }
                    val_10 = val_9;
                }
                val_11 = val_10;
            }
            if (val_11 == 0u) {
                const bool flag_12 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (flag_12) {
                    botw::abi::call<void>(0x02888280u, self);
                } else {
                    const bool flag_13 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (!(!flag_13)) {
                        botw::abi::call<void>(0x02888280u, self);
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x02888260u, self);
                return;
            }
        } else {
            const u32 res_14 = botw::abi::call<u32>(0x02888318u, self);
            if (res_14 == 0u) {
                const bool flag_15 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                u32 val_20 = 0u;
                if (!(!flag_15)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x1014df38u>("\345\276\205\343\201\241\344\274\217\343\201\233");
                    const u32 res_16 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    u32 val_19 = 0u;
                    if (!(res_16 == 0u)) {
                        const u32 res_17 = botw::abi::call<u32>(0x028881ecu, self);
                        u32 val_18 = 0u;
                        if (!(res_17 == 0u)) {
                            val_18 = 1u;
                        }
                        val_19 = val_18;
                    }
                    val_20 = val_19;
                }
                if (val_20 == 0u) {
                    const bool flag_21 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (flag_21) {
                        botw::abi::call<void>(0x02888280u, self);
                    } else {
                        const bool flag_22 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                        if (!(!flag_22)) {
                            botw::abi::call<void>(0x02888280u, self);
                        }
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x02888260u, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x02888410u, self);
                return;
            }
        }
    }
}

void loadParams_GanonBeastRoot_02638994(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fccacu>("GrudeInterval3");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x80u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fccbcu>("GrudeInterval4");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x84u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fccccu>("GrudeInterval5");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x88u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fccdcu;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x8cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fcc3cu;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x90u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fcc4cu>("GrudePlayerDist");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x94u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fccecu;
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x98u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fcc84u>("GrudeCenterOffset");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x9cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100fcc5cu>("InitWeakPointASName");
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0xa0u),
                          local_buf.ptr());
    botw::abi::call<void>(0x02638910u, (reinterpret_cast<u8*>(self) + 0x2cu), self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fccfcu>("WeakPointAliveFlag");
    botw::abi::call<void>(0x030ea284u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fcc70u;
    botw::abi::call<void>(0x030ea284u, self, (reinterpret_cast<u8*>(self) + 0x28u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fcc98u;
    botw::abi::call<void>(0x030ea23cu, self, (reinterpret_cast<u8*>(self) + 0x20u),
                          local_buf.ptr());
    return;
}

void enter_LumberjackFallenTree_02732d74(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(botw::global_at<be<u32>, 0x10549de8u>());
    fieldAt<be<u32>>(self, 0x1a4u) = tmp_1;
    const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549decu>());
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x1a8u) = tmp_2;
    const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df0u>());
    fieldAt<be<u32>>(self, 0x1acu) = tmp_4;
    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0xf4u)) == 0u)) {
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0xf4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(-3.40282347e+38f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(-3.40282347e+38f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(-3.40282347e+38f);
        botw::abi::call<void>(0x0348c6c4u, tmp_5, local_buf.ptr());
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x6cu));
        const f32 ftmp_7 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
        const u32 tmp_11 = static_cast<u32>(fieldAt<u8>(tmp_6, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_11;
        const f32 ftmp_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(ftmp_7) * static_cast<f64>(0.5f))) +
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(ftmp_7) * static_cast<f64>(0.5f))))) *
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                 static_cast<f64>(4503599627370496.0)))));
        fieldAt<be<f32>>(self, 0x1b0u) = static_cast<f32>(ftmp_14);
        fieldAt<be<f32>>(self, 0x194u) = static_cast<f32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) * static_cast<f64>(0.5f))) +
            static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) * static_cast<f64>(0.5f)))));
    }
    botw::abi::call<void>(0x027328b4u, self);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x10120340u;
    }
    const bool is_type = virtualCall<bool>(tmp_3, 0xe8u, 0u, 0x104864bcu);
    const bool is_ready = is_type && tmp_3 != nullptr && virtualCall<bool>(tmp_3, 0xe8u, 184u);
    if (!is_ready && fieldAt<be<u32>>(tmp_3, 0x4fcu) == 0u) {
        botw::abi::call<void>(0x02732934u, self, true);
        botw::abi::call<void>(0x02732d04u, self);
    } else {
        botw::abi::call<void>(0x02732934u, self, false);
        botw::abi::call<void>(0x02732c08u, self);
    }
    const auto* position = rawPtr(fieldAt<gptr<sead::Vector3f>>(self, 0x78u));
    fieldAt<sead::Vector3f>(self, 0x198u) = *position;
}

void calc_DrawnSwordBowSelect_0258146c(ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (flag_3) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x02581364u, self);
            const u32 res_5 = botw::abi::call<u32>(0x025813ccu, self);
            if (res_4 != res_5) {
                if (res_4 < 1u) {
                    botw::abi::call<void>(0x02581228u, self, 0u);
                    return;
                } else {
                    if (res_4 == 1u) {
                        botw::abi::call<void>(0x025812acu, self, 0u);
                        return;
                    } else {
                        if (res_4 == 2u) {
                            botw::abi::call<void>(0x025812bcu, self, 0u);
                            return;
                        } else {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    }
                }
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    } else {
        const bool flag_6 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_6) {
            const bool flag_7 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_7) {
                return;
            } else {
                const u32 res_8 = botw::abi::call<u32>(0x02581364u, self);
                const u32 res_9 = botw::abi::call<u32>(0x025813ccu, self);
                if (res_8 == res_9) {
                    return;
                } else {
                    if (res_8 < 1u) {
                        botw::abi::call<void>(0x02581228u, self, 0u);
                        return;
                    } else {
                        if (res_8 == 1u) {
                            botw::abi::call<void>(0x025812acu, self, 0u);
                            return;
                        } else {
                            if (res_8 == 2u) {
                                botw::abi::call<void>(0x025812bcu, self, 0u);
                                return;
                            } else {
                                return;
                            }
                        }
                    }
                }
            }
        } else {
            const bool flag_10 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_10) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                const u32 res_11 = botw::abi::call<u32>(0x02581364u, self);
                const u32 res_12 = botw::abi::call<u32>(0x025813ccu, self);
                if (res_11 != res_12) {
                    if (res_11 < 1u) {
                        botw::abi::call<void>(0x02581228u, self, 0u);
                        return;
                    } else {
                        if (res_11 == 1u) {
                            botw::abi::call<void>(0x025812acu, self, 0u);
                            return;
                        } else {
                            if (res_11 == 2u) {
                                botw::abi::call<void>(0x025812bcu, self, 0u);
                                return;
                            } else {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        }
                    }
                } else {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        }
    }
}

void calc_EquipShieldEnemySearchWeapon_02605038(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f5094u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f5094u;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        if (static_cast<u32>(fieldAt<u8>(self, 0x5c4u)) != 0u) {
            auto* child_10 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_11 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
            u32 val_18 = 0u;
            if (flag_11) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100f50a0u;
                const u32 res_12 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_13 = 0u;
                if (!(res_12 == 0u)) {
                    val_13 = 1u;
                }
                val_18 = val_13;
            } else {
                const bool flag_14 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
                u32 val_17 = 0u;
                if (!(!flag_14)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100f50a0u;
                    const u32 res_15 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    u32 val_16 = 0u;
                    if (!(res_15 == 0u)) {
                        val_16 = 1u;
                    }
                    val_17 = val_16;
                }
                val_18 = val_17;
            }
            if (!(val_18 == 0u)) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            }
            return;
        } else {
            botw::abi::call<void>(0x025eb7dcu, self);
            return;
        }
    } else {
        virtualCall<void>(self, 0xcu, 44u);
        return;
    }
}

void calc_ItemConductor_026db29c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (!flag_2) {
        void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486328u>()) != 0u)) {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10486328u>() = 1u;
            botw::global_at<be<u32>, 0x1048632cu>() = 0x101151bcu;
            ptr_val_6 = tmp_4;
        }
        if (!(ptr_val_6 == nullptr)) {
            const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u, 0x1048632cu);
            if (!(res_7 == 0u)) {
                if (!(ptr_val_6 == nullptr)) {
                    if (!(static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(
                              fieldAt<u8>((reinterpret_cast<u8*>(ptr_val_6) + 0x594u), 0x0u))))) !=
                          0u)) {
                        botw::abi::call<void>(0x026db0f0u, self);
                        fieldAt<u8>((reinterpret_cast<u8*>(ptr_val_6) + 0x594u), 0x0u) =
                            static_cast<u8>(0xffffffffu);
                    }
                }
            }
        }
        const u32 res_8 = botw::abi::call<u32>(0x026db140u);
        if (!(res_8 == 0u)) {
            fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
        }
        return;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x101152bcu>("\351\200\232\345\270\270");
        const u32 res_9 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_9 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x101152c4u>("\346\214\201\343\201\237\343\202\214\343\202\213");
            const u32 res_10 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_10 == 0u) {
                void* ptr_val_14 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486328u>()) != 0u)) {
                    auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    botw::global_at<be<u32>, 0x10486328u>() = 1u;
                    botw::global_at<be<u32>, 0x1048632cu>() = 0x101151bcu;
                    ptr_val_14 = tmp_11;
                }
                if (!(ptr_val_14 == nullptr)) {
                    const u32 res_15 = virtualCall<u32>(ptr_val_14, 0xe8u, 0u, 0x1048632cu);
                    if (!(res_15 == 0u)) {
                        if (!(ptr_val_14 == nullptr)) {
                            if (!(static_cast<u32>(
                                      static_cast<s32>(static_cast<s8>(static_cast<u32>(fieldAt<u8>(
                                          (reinterpret_cast<u8*>(ptr_val_14) + 0x594u), 0x0u))))) !=
                                  0u)) {
                                botw::abi::call<void>(0x026db0f0u, self);
                                fieldAt<u8>((reinterpret_cast<u8*>(ptr_val_14) + 0x594u), 0x0u) =
                                    static_cast<u8>(0xffffffffu);
                            }
                        }
                    }
                }
                const u32 res_16 = botw::abi::call<u32>(0x026db140u);
                if (!(res_16 == 0u)) {
                    fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
                }
                return;
            } else {
                const u32 res_17 = botw::abi::call<u32>(0x026da458u, self);
                if (res_17 != 0u) {
                    const u32 res_18 = botw::abi::call<u32>(0x026dafc0u, self);
                    if (!(res_18 == 0u)) {
                        botw::abi::call<void>(0x026da3a8u, self);
                    }
                    void* ptr_val_22 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486328u>()) != 0u)) {
                        auto* tmp_19 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        botw::global_at<be<u32>, 0x10486328u>() = 1u;
                        botw::global_at<be<u32>, 0x1048632cu>() = 0x101151bcu;
                        ptr_val_22 = tmp_19;
                    }
                    if (!(ptr_val_22 == nullptr)) {
                        const u32 res_23 = virtualCall<u32>(ptr_val_22, 0xe8u, 0u, 0x1048632cu);
                        if (!(res_23 == 0u)) {
                            if (!(ptr_val_22 == nullptr)) {
                                if (!(static_cast<u32>(static_cast<s32>(
                                          static_cast<s8>(static_cast<u32>(fieldAt<u8>(
                                              (reinterpret_cast<u8*>(ptr_val_22) + 0x594u),
                                              0x0u))))) != 0u)) {
                                    botw::abi::call<void>(0x026db0f0u, self);
                                    fieldAt<u8>((reinterpret_cast<u8*>(ptr_val_22) + 0x594u),
                                                0x0u) = static_cast<u8>(0xffffffffu);
                                }
                            }
                        }
                    }
                    const u32 res_24 = botw::abi::call<u32>(0x026db140u);
                    if (!(res_24 == 0u)) {
                        fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x026dab10u, self);
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x026dad14u, self);
            botw::abi::call<void>(0x026da3a8u, self);
            const u32 res_25 = botw::abi::call<u32>(0x026da458u, self);
            if (res_25 == 0u) {
                void* ptr_val_29 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486328u>()) != 0u)) {
                    auto* tmp_26 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    botw::global_at<be<u32>, 0x10486328u>() = 1u;
                    botw::global_at<be<u32>, 0x1048632cu>() = 0x101151bcu;
                    ptr_val_29 = tmp_26;
                }
                if (!(ptr_val_29 == nullptr)) {
                    const u32 res_30 = virtualCall<u32>(ptr_val_29, 0xe8u, 0u, 0x1048632cu);
                    if (!(res_30 == 0u)) {
                        if (!(ptr_val_29 == nullptr)) {
                            if (!(static_cast<u32>(
                                      static_cast<s32>(static_cast<s8>(static_cast<u32>(fieldAt<u8>(
                                          (reinterpret_cast<u8*>(ptr_val_29) + 0x594u), 0x0u))))) !=
                                  0u)) {
                                botw::abi::call<void>(0x026db0f0u, self);
                                fieldAt<u8>((reinterpret_cast<u8*>(ptr_val_29) + 0x594u), 0x0u) =
                                    static_cast<u8>(0xffffffffu);
                            }
                        }
                    }
                }
                const u32 res_31 = botw::abi::call<u32>(0x026db140u);
                if (!(res_31 == 0u)) {
                    fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
                }
                return;
            } else {
                botw::abi::call<void>(0x026da940u, self);
                return;
            }
        }
    }
}

void calc_MiniGolemLifted_02768154(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const bool flag_1 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    if (flag_1) {
        return;
    } else {
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        if (flag_2) {
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10128690u>("\350\220\275\344\270\213");
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_3 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10128698u;
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_4 == 0u) {
                    botw::abi::call<void>(0x025b7ebcu, self);
                    return;
                } else {
                    auto* ptr_res_5 = botw::abi::call<void*>(
                        0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10128668u;
                    }
                    void* ptr_val_10 = nullptr;
                    if (ptr_res_5 == nullptr) {
                        ptr_val_10 = nullptr;
                    } else {
                        const u32 res_8 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u, 0x10485cdcu);
                        void* ptr_val_9 = ptr_res_5;
                        if (!(res_8 != 0u)) {
                            ptr_val_9 = nullptr;
                        }
                        ptr_val_10 = ptr_val_9;
                    }
                    if (ptr_val_10 == nullptr) {
                        botw::abi::call<void>(0x02768144u, self);
                        return;
                    } else {
                        if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_10, 0x364u)) >> 6u) &
                             0x1u) == 0u) {
                            botw::abi::call<void>(0x025b7ebcu, self);
                            return;
                        } else {
                            botw::abi::call<void>(0x02768144u, self);
                            return;
                        }
                    }
                }
            } else {
                auto* child_11 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_12 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_11));
                if (flag_12) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    const bool flag_13 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_11));
                    if (!flag_13) {
                        return;
                    } else {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            }
        }
    }
}

void calc_AssassinMiddleAzitoRoot_024fb700(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    virtualCall<void>(self, 0xcu, 25u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d045cu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        fieldAt<u8>(self, 0x3b8u) = static_cast<u8>(0u);
    } else {
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x3b8u)) != 0u)) {
            void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x100d01e4u;
                ptr_val_4 = tmp_3;
            }
            void* ptr_val_7 = nullptr;
            if (ptr_val_4 == nullptr) {
                ptr_val_7 = nullptr;
            } else {
                const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
                void* ptr_val_6 = ptr_val_4;
                if (!(res_5 != 0u)) {
                    ptr_val_6 = nullptr;
                }
                ptr_val_7 = ptr_val_6;
            }
            if (!(((static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) >>
                    25u) &
                   0x1u) == 0u)) {
                if (!(ptr_val_7 == nullptr)) {
                    if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0xa0cu)) >> 9u) & 0x1u) ==
                          0u)) {
                        const u32 res_8 = botw::abi::call<u32>(0x024fb2e0u, self, 0u);
                        fieldAt<u8>(self, 0x3b8u) = static_cast<u8>(res_8);
                    }
                }
            }
        }
    }
    auto* child_9 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_10 =
        aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
    if (!(!flag_10)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100d044cu;
        const u32 res_11 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_14 = 1u;
        if (!(res_11 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100d0474u>("\345\245\275\347\211\251\347\231\272\350\246\213");
            const u32 res_12 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_13 = 1u;
            if (!(res_12 != 0u)) {
                val_13 = 0u;
            }
            val_14 = val_13;
        }
        if (!(val_14 == 0u)) {
            botw::abi::call<void>(0x024fb644u, self, (reinterpret_cast<u8*>(self) + 0x2c0u));
        }
    }
    botw::abi::call<void>(0x0267307cu, self);
    return;
}

void calc_LinkTagCheck_027309dc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x02730764u, self);
    if (res_1 == 0u) {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u) {
            botw::abi::call<void>(0x027307ccu, self);
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x1011fd30u>("\343\202\252\343\203\225");
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (res_4 == 0u) {
                botw::abi::call<void>(0x027307ccu, self);
                return;
            } else {
                botw::abi::call<void>(0x027308dcu, self);
                return;
            }
        }
    } else {
        const u32 res_5 = botw::abi::call<u32>(0x02730798u, self);
        u32 val_11 = 1u;
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) ==
              0u)) {
            auto* child_6 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_7 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
            u32 val_10 = 1u;
            if (!(flag_7)) {
                const bool flag_8 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
                u32 val_9 = 1u;
                if (!(flag_8)) {
                    val_9 = 0u;
                }
                val_10 = val_9;
            }
            val_11 = (val_10 & 0xffu);
        }
        u32 val_15 = 0u;
        if (!(res_5 == 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x1011fd30u>("\343\202\252\343\203\225");
            const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_14 = 0u;
            if (!(res_12 == 0u)) {
                u32 val_13 = 0u;
                if (!(val_11 == 0u)) {
                    val_13 = 1u;
                }
                val_14 = val_13;
            }
            val_15 = val_14;
        }
        if (val_15 != 0u) {
            botw::abi::call<void>(0x027308dcu, self);
            return;
        } else {
            u32 val_19 = 0u;
            if (!(res_5 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x1011fd38u>("\343\202\252\343\203\263");
                const u32 res_16 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_18 = 0u;
                if (!(res_16 == 0u)) {
                    u32 val_17 = 0u;
                    if (!(val_11 == 0u)) {
                        val_17 = 1u;
                    }
                    val_18 = val_17;
                }
                val_19 = val_18;
            }
            if (val_19 == 0u) {
                botw::abi::call<void>(0x027307ccu, self);
                return;
            } else {
                botw::abi::call<void>(0x0273091cu, self);
                return;
            }
        }
    }
}

bool handleMessage_StalEnemyRoot_028f4c6c(ksys::act::ai::Ai* self, const ksys::Message* message) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1015d96cu>("\346\211\200\346\214\201");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res_1 ^ 0x1u) == 0u) {
        void* ptr_val_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        u32 val_12 = 0u;
        if (!(((static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) >>
                30u) &
               0x1u) != 0u)) {
            void* ptr_val_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            u32 val_10 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0xe0u)) != 0u)) {
                auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1015d974u>("Grab");
                const u32 res_7 = botw::abi::call<u32>(0x03397df8u, tmp_2, local_buf.ptr());
                u32 val_8 = 0u;
                if (!(res_7 == 0u)) {
                    val_8 = 1u;
                }
                ptr_val_9 = tmp_4;
                val_10 = val_8;
            }
            ptr_val_11 = ptr_val_9;
            val_12 = val_10;
        }
        if (val_12 == 0u) {
            auto* ptr_res_13 = virtualCall<void*>(message, 0x0u, 3u);
            if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_13, 0x0u)) != 0x3000007u) {
                return false;
            } else {
                fieldAt<u8>(self, 0x20cu) = static_cast<u8>(1u);
                return true;
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x1015d96cu>("\346\211\200\346\214\201");
            const u32 res_15 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_18 = 0u;
            if (!(res_15 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1015d97cu;
                const u32 res_16 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                u32 val_17 = 0u;
                if (!(res_16 != 0u)) {
                    val_17 = 1u;
                }
                val_18 = val_17;
            }
            if (val_18 == 0u) {
                auto* ptr_res_19 = virtualCall<void*>(message, 0x0u, 3u);
                if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_19, 0x0u)) != 0x3000007u) {
                    return false;
                } else {
                    fieldAt<u8>(self, 0x20cu) = static_cast<u8>(1u);
                    return true;
                }
            } else {
                const u32 res_21 = botw::abi::call<u32>(
                    0x02b35f3cu, (reinterpret_cast<u8*>(self) + 0xc4u), message);
                if (res_21 == 0u) {
                    auto* ptr_res_22 = virtualCall<void*>(message, 0x0u, 3u);
                    if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_22, 0x0u)) != 0x3000007u) {
                        return false;
                    } else {
                        fieldAt<u8>(self, 0x20cu) = static_cast<u8>(1u);
                        return true;
                    }
                } else {
                    botw::abi::call<void>(0x02b36050u, (reinterpret_cast<u8*>(self) + 0xc4u),
                                          ptr_val_11);
                    return true;
                }
            }
        }
    } else {
        const u32 res_25 =
            botw::abi::call<u32>(0x02b3809cu, (reinterpret_cast<u8*>(self) + 0x90u), message);
        if (res_25 == 0u) {
            void* ptr_val_35 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            u32 val_36 = 0u;
            if (!(((static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) >>
                    30u) &
                   0x1u) != 0u)) {
                void* ptr_val_33 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                u32 val_34 = 0u;
                if (!(static_cast<u32>(fieldAt<u8>(self, 0xe0u)) != 0u)) {
                    auto* tmp_26 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    auto* tmp_27 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x1015d974u>("Grab");
                    const u32 res_31 = botw::abi::call<u32>(0x03397df8u, tmp_26, local_buf.ptr());
                    u32 val_32 = 0u;
                    if (!(res_31 == 0u)) {
                        val_32 = 1u;
                    }
                    ptr_val_33 = tmp_27;
                    val_34 = val_32;
                }
                ptr_val_35 = ptr_val_33;
                val_36 = val_34;
            }
            if (val_36 == 0u) {
                auto* ptr_res_37 = virtualCall<void*>(message, 0x0u, 3u);
                if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_37, 0x0u)) != 0x3000007u) {
                    return false;
                } else {
                    fieldAt<u8>(self, 0x20cu) = static_cast<u8>(1u);
                    return true;
                }
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x1015d96cu>("\346\211\200\346\214\201");
                const u32 res_39 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_42 = 0u;
                if (!(res_39 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1015d97cu;
                    const u32 res_40 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    u32 val_41 = 0u;
                    if (!(res_40 != 0u)) {
                        val_41 = 1u;
                    }
                    val_42 = val_41;
                }
                if (val_42 == 0u) {
                    auto* ptr_res_43 = virtualCall<void*>(message, 0x0u, 3u);
                    if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_43, 0x0u)) != 0x3000007u) {
                        return false;
                    } else {
                        fieldAt<u8>(self, 0x20cu) = static_cast<u8>(1u);
                        return true;
                    }
                } else {
                    const u32 res_45 = botw::abi::call<u32>(
                        0x02b35f3cu, (reinterpret_cast<u8*>(self) + 0xc4u), message);
                    if (res_45 == 0u) {
                        auto* ptr_res_46 = virtualCall<void*>(message, 0x0u, 3u);
                        if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_46, 0x0u)) != 0x3000007u) {
                            return false;
                        } else {
                            fieldAt<u8>(self, 0x20cu) = static_cast<u8>(1u);
                            return true;
                        }
                    } else {
                        botw::abi::call<void>(0x02b36050u, (reinterpret_cast<u8*>(self) + 0xc4u),
                                              ptr_val_35);
                        return true;
                    }
                }
            }
        } else {
            return true;
        }
    }
}

void calc_WolfLinkGoToTarget_029937cc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    const bool flag_1 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    if (flag_1) {
        return;
    } else {
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        if (flag_2) {
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10175b8cu>("\345\264\226\343\201\247\343\201\202\343\202\213");
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_6 = 0u;
            if (!(res_3 != 0u)) {
                const u32 res_4 = botw::abi::call<u32>(
                    0x02b83794u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)), static_cast<f32>(-1.0f));
                u32 val_5 = 0u;
                if (!(res_4 != 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            if (val_6 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x10175b8cu>("\345\264\226\343\201\247\343\201\202\343\202\213");
                const u32 res_7 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_7 == 0u) {
                    botw::abi::call<void>(0x026b3ad4u, self);
                    return;
                } else {
                    auto* child_8 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    if (child_8 == nullptr) {
                        return;
                    } else {
                        const bool flag_9 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
                        if (flag_9) {
                            const bool flag_10 = aiIsChildFailed(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
                            if (!flag_10) {
                                botw::abi::call<void>(0x026b3ad4u, self);
                                return;
                            } else {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        } else {
                            const bool flag_11 = aiIsChildFailed(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
                            if (!flag_11) {
                                return;
                            } else {
                                const bool flag_12 = aiIsChildFailed(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
                                if (!flag_12) {
                                    botw::abi::call<void>(0x026b3ad4u, self);
                                    return;
                                } else {
                                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    return;
                                }
                            }
                        }
                    }
                }
            } else {
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x10175b8cu>("\345\264\226\343\201\247\343\201\202\343\202\213"),
                    nullptr);
                return;
            }
        }
    }
}

void dtor_BeeSwarmRoot_02510064(ksys::act::ai::Ai* self, u32 delete_flags) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x100d4270u>("");
        const u32 res_2 = botw::abi::call<u32>(
            0x0378da88u, (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4b4u));
        if (!(res_2 == 0u)) {
            fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                    (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4b4u),
                    0x4u))) == -1) {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x300000du;
                const u32 msg_9 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x03799f3cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      msg_9, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u,
                                      0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                const u32 res_4 = botw::abi::call<u32>(
                    0x0378d87cu,
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4b4u),
                        0x0u)));
                auto* ptr_res_5 = botw::abi::call<void*>(
                    0x0378d8dcu,
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4b4u),
                        0x0u)),
                    static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4b4u),
                        0x4u)),
                    static_cast<u32>(fieldAt<u8>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4b4u),
                        0x8u)));
                if (!(ptr_res_5 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d41c8u;
                    }
                    const u32 res_8 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_9 = ptr_res_5;
                    if (!(res_8 != 0u)) {
                        ptr_val_9 = nullptr;
                    }
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_9);
                }
                if (res_4 == 0u) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x300000du;
                    const u32 msg_10 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                    botw::abi::call<void>(0x03799f3cu,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), msg_10,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0u);
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_4);
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x300000du;
                    const u32 msg_11 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                    botw::abi::call<void>(0x03799f3cu,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), msg_11,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0u);
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                }
            }
        }
        botw::abi::call<void>(0x0290e164u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_GanonBeastReaction_02637934(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x100fc998u>("\345\274\261\347\202\271\343\203\222\343\203\203\343\203\210");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_3 == 0u) {
            return;
        } else {
            auto* ptr_res_4 =
                botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (ptr_res_4 == nullptr) {
                return;
            } else {
                const u32 res_5 = virtualCall<u32>(ptr_res_4, 0x1cu, 3u);
                if (static_cast<s32>(res_5) <= 0) {
                    return;
                } else {
                    const u32 res_6 = botw::abi::call<u32>(
                        0x02b2b3f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (res_6 == 0u) {
                        botw::abi::call<void>(0x02637890u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x02637880u, self);
                        return;
                    }
                }
            }
        }
    } else {
        const bool flag_7 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_7) {
            const bool flag_8 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_8) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fc998u>(
                    "\345\274\261\347\202\271\343\203\222\343\203\203\343\203\210");
                const u32 res_9 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (res_9 == 0u) {
                    return;
                } else {
                    auto* ptr_res_10 = botw::abi::call<void*>(
                        0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (ptr_res_10 == nullptr) {
                        return;
                    } else {
                        const u32 res_11 = virtualCall<u32>(ptr_res_10, 0x1cu, 3u);
                        if (static_cast<s32>(res_11) <= 0) {
                            return;
                        } else {
                            const u32 res_12 = botw::abi::call<u32>(
                                0x02b2b3f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                            if (res_12 == 0u) {
                                botw::abi::call<void>(0x02637890u, self);
                                return;
                            } else {
                                botw::abi::call<void>(0x02637880u, self);
                                return;
                            }
                        }
                    }
                }
            } else {
                const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100fc990u;
                const u32 res_14 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_17 = 0u;
                if (!(res_14 != 0u)) {
                    const u32 res_15 = botw::abi::call<u32>(0x02b29d70u, tmp_13);
                    u32 val_16 = 0u;
                    if (!(res_15 == 0u)) {
                        val_16 = 1u;
                    }
                    val_17 = val_16;
                }
                if (val_17 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fc998u>(
                        "\345\274\261\347\202\271\343\203\222\343\203\203\343\203\210");
                    const u32 res_18 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    if (res_18 == 0u) {
                        return;
                    } else {
                        auto* ptr_res_19 = botw::abi::call<void*>(
                            0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        if (ptr_res_19 == nullptr) {
                            return;
                        } else {
                            const u32 res_20 = virtualCall<u32>(ptr_res_19, 0x1cu, 3u);
                            if (static_cast<s32>(res_20) <= 0) {
                                return;
                            } else {
                                const u32 res_21 = botw::abi::call<u32>(
                                    0x02b2b3f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                                if (res_21 == 0u) {
                                    botw::abi::call<void>(0x02637890u, self);
                                    return;
                                } else {
                                    botw::abi::call<void>(0x02637880u, self);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x026376f0u, self);
                    return;
                }
            }
        } else {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fc998u>(
                "\345\274\261\347\202\271\343\203\222\343\203\203\343\203\210");
            const u32 res_22 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_22 == 0u) {
                return;
            } else {
                auto* ptr_res_23 = botw::abi::call<void*>(
                    0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (ptr_res_23 == nullptr) {
                    return;
                } else {
                    const u32 res_24 = virtualCall<u32>(ptr_res_23, 0x1cu, 3u);
                    if (static_cast<s32>(res_24) <= 0) {
                        return;
                    } else {
                        const u32 res_25 = botw::abi::call<u32>(
                            0x02b2b3f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        if (res_25 == 0u) {
                            botw::abi::call<void>(0x02637890u, self);
                            return;
                        } else {
                            botw::abi::call<void>(0x02637880u, self);
                            return;
                        }
                    }
                }
            }
        }
    }
}

void enter_WolfLinkSeqAttack_0299e684(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x848u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x844u)));
        auto* ptr_res_3 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x844u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x848u)),
                                   static_cast<u32>(fieldAt<u8>(tmp_1, 0x84cu)));
        u32 val_9 = 0u;
        if (!(ptr_res_3 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10176c7cu;
            }
            const u32 res_6 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_7 = ptr_res_3;
            if (!(res_6 != 0u)) {
                ptr_val_7 = nullptr;
            }
            const u32 res_8 = botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
            val_9 = res_8;
        }
        if (res_2 == 0u) {
            if (val_9 == 0u) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                const u32 res_10 =
                    virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
                const u32 res_11 = botw::abi::call<u32>(0x030e16f8u, local_buf.ptr());
                if (res_10 != 0u) {
                    if (res_11 == 0u) {
                        fieldAt<u8>(self, 0x39u) = static_cast<u8>(0u);
                        botw::abi::call<void>(0x0299e5d8u, self);
                    } else {
                        botw::abi::call<void>(0x03471444u, res_10, res_11);
                        fieldAt<u8>(self, 0x39u) = static_cast<u8>(1u);
                        botw::abi::call<void>(0x0299e5d8u, self);
                    }
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                } else {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                }
            }
        } else {
            botw::abi::call<void>(0x030bb69cu, res_2);
            if (val_9 == 0u) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                const u32 res_12 =
                    virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
                const u32 res_13 = botw::abi::call<u32>(0x030e16f8u, local_buf.ptr());
                if (res_12 != 0u) {
                    if (res_13 == 0u) {
                        fieldAt<u8>(self, 0x39u) = static_cast<u8>(0u);
                        botw::abi::call<void>(0x0299e5d8u, self);
                    } else {
                        botw::abi::call<void>(0x03471444u, res_12, res_13);
                        fieldAt<u8>(self, 0x39u) = static_cast<u8>(1u);
                        botw::abi::call<void>(0x0299e5d8u, self);
                    }
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                } else {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                }
            }
        }
    }
    return;
}

void calc_GuardianMiniRecognizeTarget_02692e28(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010b1bcu;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010b1bcu;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        auto* child_10 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_11 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
        u32 val_18 = 0u;
        if (flag_11) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x1010b1b4u>("\347\231\272\350\246\213");
            const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_13 = 0u;
            if (!(res_12 == 0u)) {
                val_13 = 1u;
            }
            val_18 = val_13;
        } else {
            const bool flag_14 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
            u32 val_17 = 0u;
            if (!(!flag_14)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x1010b1b4u>("\347\231\272\350\246\213");
                const u32 res_15 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_16 = 0u;
                if (!(res_15 == 0u)) {
                    val_16 = 1u;
                }
                val_17 = val_16;
            }
            val_18 = val_17;
        }
        if (val_18 == 0u) {
            return;
        } else {
            auto* child_19 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_20 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_19));
            if (!flag_20) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    } else {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1010b1b4u>("\347\231\272\350\246\213"), nullptr);
        return;
    }
}

bool init_HiddenKorokRoot_026a8f50(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x1010dfacu;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104868f8u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 tmp_4 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xb34u)) | 0x20000000u);
                fieldAt<be<u32>>(ptr_val_2, 0xb34u) = tmp_4;
            }
        }
    }
    auto* ptr_res_5 = botw::abi::call<void*>(
        0x034ceae8u, heap, (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x4u));
    fieldAt<gptr<void>>(self, 0x40u) = ptr_res_5;
    if (!(ptr_res_5 == (reinterpret_cast<u8*>(ptr_res_5) + 0x8u))) {
        void* loop_ptr_6 = ptr_res_5;
        while (true) {
            fieldAt<be<u32>>(loop_ptr_6, 0x0u) = 0u;
            if ((reinterpret_cast<u8*>(loop_ptr_6) + 0x4u) !=
                (reinterpret_cast<u8*>(ptr_res_5) + 0x8u)) {
                loop_ptr_6 = (reinterpret_cast<u8*>(loop_ptr_6) + 0x4u);
                continue;
            } else {
                loop_ptr_6 = (reinterpret_cast<u8*>(loop_ptr_6) + 0x4u);
                break;
            }
        }
    }
    auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x40u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
    const u32 res_8 = botw::abi::call<u32>(0x0332ec0cu, local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    const u32 res_9 =
        botw::abi::call<u32>(0x0332ebe4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    void* ptr_val_10 = tmp_7;
    if (!(res_9 >= 2u)) {
        ptr_val_10 =
            (reinterpret_cast<u8*>(tmp_7) + (((res_9 << 2u) | (res_9 >> 30u)) & 0xfffffffcu));
    }
    const u32 tmp_11 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_10, 0x0u)) | res_8);
    fieldAt<be<u32>>(ptr_val_10, 0x0u) = tmp_11;
    auto* tmp_12 = rawPtr(fieldAt<gptr<void>>(self, 0x40u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 1u;
    const u32 res_13 =
        botw::abi::call<u32>(0x0332ec0cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 1u;
    const u32 res_14 =
        botw::abi::call<u32>(0x0332ebe4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    void* ptr_val_15 = tmp_12;
    if (!(res_14 >= 2u)) {
        ptr_val_15 =
            (reinterpret_cast<u8*>(tmp_12) + (((res_14 << 2u) | (res_14 >> 30u)) & 0xfffffffcu));
    }
    const u32 tmp_16 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_15, 0x0u)) | res_13);
    fieldAt<be<u32>>(ptr_val_15, 0x0u) = tmp_16;
    auto* tmp_17 = rawPtr(fieldAt<gptr<void>>(self, 0x40u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 2u;
    const u32 res_18 =
        botw::abi::call<u32>(0x0332ec0cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 2u;
    const u32 res_19 =
        botw::abi::call<u32>(0x0332ebe4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    void* ptr_val_20 = tmp_17;
    if (!(res_19 >= 2u)) {
        ptr_val_20 =
            (reinterpret_cast<u8*>(tmp_17) + (((res_19 << 2u) | (res_19 >> 30u)) & 0xfffffffcu));
    }
    const u32 tmp_21 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_20, 0x0u)) | res_18);
    fieldAt<be<u32>>(ptr_val_20, 0x0u) = tmp_21;
    return true;
}

void calc_InvincibleHiddenOctarock_026d5744(ksys::act::ai::Ai* self) {
    auto* node =
        botw::abi::call<void*>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (botw::global_at<be<u32>, 0x10485cd8u>() == 0u) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10114244u;
    }
    if (node != nullptr && virtualCall<u32>(node, 0xe8u, 0u, 0x10485cdcu) == 0u)
        node = nullptr;

    if (botw::abi::call<bool>(0x02c19808u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u))) ||
        (node != nullptr && botw::abi::call<bool>(0x02c19808u, node))) {
        botw::abi::call<void>(0x026d5734u, self, 0u);
        return;
    }

    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        virtualCall<void>(child, 0xcu, 5u);
        return;
    }
    if (aiIsCurrentChildRaw(self, rodataStr<0x10114270u>("\345\276\205\346\251\237")))
        aiSetFinished(self);
    else
        botw::abi::call<void>(0x026d56b0u, self, 0u);
}

void enter_RideHorseAI_032dcacc(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    const u32 res_2 = botw::abi::call<u32>(0x0330c3acu, tmp_1, local_buf.ptr());
    if (res_2 != 0u) {
        auto* ptr_res_3 = botw::abi::call<void*>(0x030e13c4u, local_buf.ptr());
        if (ptr_res_3 == nullptr) {
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x32dd340u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                rodataStr<0x102aab3cu>("HasToPlayRidingOnAS");
            botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  static_cast<u32>(fieldAt<u8>(tmp_4, 0x0u)),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x102aab34u>("\344\271\227\343\202\213"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  0x20u, 0x34u, 0x32dd3dcu, 0u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            if (((static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x100u)) >> 10u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x32dd340u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
                auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                    rodataStr<0x102aab3cu>("HasToPlayRidingOnAS");
                botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      static_cast<u32>(fieldAt<u8>(tmp_5, 0x0u)),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x102aab34u>("\344\271\227\343\202\213"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x32dd3dcu, 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x32dd340u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
                auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                    rodataStr<0x102aab3cu>("HasToPlayRidingOnAS");
                botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      static_cast<u32>(fieldAt<u8>(tmp_6, 0x0u)),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x102aab50u>("\343\201\252\343\201\240\343\202\201\343\202\213"),
                    reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                      0x20u, 0x34u, 0x32dd3dcu, 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    }
    return;
}

void enter_EnemyShieldSearchOrBattle_025f28d8(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x02b5d704u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_5 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_4 = 0u;
        if (static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) < 0) {
            val_4 = 1u;
        } else {
            const u32 res_2 = botw::abi::call<u32>(
                0x0294d734u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
            u32 val_3 = 0u;
            if (!(res_2 != 0u)) {
                val_3 = 1u;
            }
            val_4 = val_3;
        }
        val_5 = val_4;
    }
    fieldAt<u8>(self, 0x48u) = static_cast<u8>(val_5);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
    if (static_cast<u32>(fieldAt<u8>(self, 0x48u)) != 0u) {
        botw::abi::call<void>(0x0378dca0u, local_buf.ptr());
        const u32 res_6 = botw::abi::call<u32>(0x025f20fcu, self, local_buf.ptr());
        if (res_6 == 0u) {
            botw::abi::call<void>(0x025f2054u, self);
            botw::abi::call<void>(0x0378da14u, local_buf.ptr());
        } else {
            const u32 res_7 = botw::abi::call<u32>(0x025f22ecu, self);
            if (res_7 == 0u) {
                const u32 res_8 = botw::abi::call<u32>(0x025f24acu, self, 0u);
                if (res_8 == 0u) {
                    botw::abi::call<void>(0x025f2054u, self);
                    botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                } else {
                    botw::abi::call<void>(0x025f2398u, self);
                    botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                }
            } else {
                auto* ptr_res_9 = botw::abi::call<void*>(0x0378de50u, local_buf.ptr(), 0u, 0u);
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10486440u>() = 1u;
                    botw::global_at<be<u32>, 0x104864a4u>() = 0x100f21c4u;
                }
                void* ptr_val_14 = nullptr;
                if (ptr_res_9 == nullptr) {
                    ptr_val_14 = nullptr;
                } else {
                    const u32 res_12 = virtualCall<u32>(ptr_res_9, 0xe8u, 0u, 0x104864a4u);
                    void* ptr_val_13 = ptr_res_9;
                    if (!(res_12 != 0u)) {
                        ptr_val_13 = nullptr;
                    }
                    ptr_val_14 = ptr_val_13;
                }
                const u32 res_15 = botw::abi::call<u32>(0x025f2378u, self, ptr_val_14);
                if (res_15 == 0u) {
                    const u32 res_16 = botw::abi::call<u32>(0x025f24acu, self, 0u);
                    if (res_16 == 0u) {
                        botw::abi::call<void>(0x025f2054u, self);
                        botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                    } else {
                        botw::abi::call<void>(0x025f2398u, self);
                        botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                    }
                } else {
                    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x3cu),
                                          local_buf.ptr());
                    botw::abi::call<void>(0x025f2398u, self);
                    botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                }
            }
        }
        return;
    } else {
        botw::abi::call<void>(0x025f2054u, self);
        return;
    }
}

void calc_SeqTwoAction_02898520(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 34u);
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x101514d4u>("\345\205\210\350\241\214\345\213\225");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    if (val_5 != 0u) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x101514e0u>("\345\276\214\350\241\214\345\213\225"), nullptr);
        return;
    } else {
        const u32 res_6 = virtualCall<u32>(self, 0xcu, 33u);
        if (res_6 != 0u) {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            const bool flag_7 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_7) {
                const bool flag_8 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!flag_8) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x101514d4u>("\345\205\210\350\241\214\345\213\225");
                    const u32 res_9 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (res_9 == 0u) {
                        const bool flag_10 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                        if (!flag_10) {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    } else {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x101514e0u>("\345\276\214\350\241\214\345\213\225"),
                            nullptr);
                        return;
                    }
                } else {
                    if (static_cast<u32>(
                            fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) != 0u) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                            rodataStr<0x101514d4u>("\345\205\210\350\241\214\345\213\225");
                        const u32 res_13 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (res_13 == 0u) {
                            const bool flag_14 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                            if (!flag_14) {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            } else {
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        } else {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x101514e0u>("\345\276\214\350\241\214\345\213\225"),
                                nullptr);
                            return;
                        }
                    }
                }
            } else {
                const bool flag_15 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!flag_15) {
                    return;
                } else {
                    const bool flag_16 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (!flag_16) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                            rodataStr<0x101514d4u>("\345\205\210\350\241\214\345\213\225");
                        const u32 res_17 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (res_17 == 0u) {
                            const bool flag_18 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                            if (!flag_18) {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            } else {
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        } else {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x101514e0u>("\345\276\214\350\241\214\345\213\225"),
                                nullptr);
                            return;
                        }
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)),
                                                         0x0u)) != 0u) {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                rodataStr<0x101514d4u>("\345\205\210\350\241\214\345\213\225");
                            const u32 res_21 = botw::abi::call<u32>(
                                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                            if (res_21 == 0u) {
                                const bool flag_22 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                                if (!flag_22) {
                                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    return;
                                } else {
                                    aiSetFinished(
                                        reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    return;
                                }
                            } else {
                                aiChangeChildRaw(
                                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                                    rodataStr<0x101514e0u>("\345\276\214\350\241\214\345\213\225"),
                                    nullptr);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}

void calc_TerminalEnduranceWarpRoot_02933b28(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10169f40u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_7 = 0u;
    if (!(res_2 != 0u)) {
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_6 = 0u;
        if (flag_3) {
            val_6 = 1u;
        } else {
            const bool flag_4 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            u32 val_5 = 0u;
            if (!(!flag_4)) {
                val_5 = 1u;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    if (val_7 == 0u) {
        return;
    } else {
        const u32 res_8 =
            botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_8 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                rodataStr<0x10169f54u>("On\345\276\205\346\251\237");
            const u32 res_9 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            if (!(res_9 == 0u)) {
                botw::abi::call<void>(0x029339f0u, self);
            }
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x10169f54u>("On\345\276\205\346\251\237");
            const u32 res_10 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_10 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10169f48u;
                const u32 res_11 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if (res_11 == 0u) {
                    return;
                } else {
                    botw::abi::call<void>(0x02933988u, self);
                    return;
                }
            } else {
                if (static_cast<u32>(fieldAt<u8>(self, 0x3cu)) == 0u) {
                    return;
                } else {
                    botw::abi::call<void>(0x02933ab8u, self);
                    return;
                }
            }
        }
    }
}

void enter_PriestBossActorEnemyRoot_028003fc(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x02b51b88u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x168u) = static_cast<u8>(res_1);
    const u32 res_2 = botw::abi::call<u32>(0x02b50b8cu);
    if (!(res_2 != 0u)) {
        botw::abi::call<void>(0x025e754cu, self, params);
        void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x1013a318u;
            ptr_val_6 = tmp_3;
        }
        void* ptr_val_9 = nullptr;
        if (ptr_val_6 == nullptr) {
            ptr_val_9 = nullptr;
        } else {
            const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u, 0x104867b8u);
            void* ptr_val_8 = ptr_val_6;
            if (!(res_7 != 0u)) {
                ptr_val_8 = nullptr;
            }
            ptr_val_9 = ptr_val_8;
        }
        fieldAt<be<u32>>(ptr_val_9, 0xa18u) = 1u;
        auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::abi::call<void>(0x0339bd58u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        botw::abi::call<void>(0x02c1a75cu, tmp_10);
        const u32 res_11 =
            botw::abi::call<u32>(0x03395e80u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u);
        u32 val_12 = 0u;
        if (res_11 != 0u) {
            botw::abi::call<void>(0x037ad824u, tmp_10, 4u);
            val_12 =
                ((static_cast<u32>(fieldAt<be<u32>>(tmp_10, 0x364u)) & 0xfffeffffu) | 0x1000000u);
        } else {
            val_12 = (static_cast<u32>(fieldAt<be<u32>>(tmp_10, 0x364u)) | 0x1000000u);
        }
        fieldAt<be<u32>>(tmp_10, 0x364u) = ((val_12 | 0x2000000u) & 0xfbffffffu);
        auto* ptr_res_13 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(ptr_res_13) + 0x34u));
        fieldAt<be<u32>>(ptr_res_13, 0x2cu) = 0x1050ba84u;
        botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(ptr_res_13) + 0x34u));
        botw::abi::call<void>(0x027ffab4u, self);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013a338u;
        botw::abi::call<void>(
            0x0370dcf8u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            local_buf.ptr(), static_cast<u32>(botw::global_at<u8, 0x104632dcu>()), 0u, 1u, -1.0f,
            -1.0f);
    }
    return;
}

void enter_EnemySearchShieldItemFindPlayer_025f111c(ksys::act::ai::Ai* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x026f7c30u, self, params);
    const u32 res_1 =
        botw::abi::call<u32>(0x02b5d704u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x150u) = static_cast<u8>(res_1);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x138u));
    if (static_cast<u32>(fieldAt<u8>(self, 0x150u)) != 0u) {
        const u32 res_2 = botw::abi::call<u32>(0x025f0abcu, self);
        if (!(res_2 != 0u)) {
            botw::abi::call<void>(0x0378dca0u, local_buf.ptr());
            const u32 res_3 = botw::abi::call<u32>(0x025f0b34u, self, local_buf.ptr());
            if (res_3 == 0u) {
                botw::abi::call<void>(0x026f7c30u, self, params);
                botw::abi::call<void>(0x0378da14u, local_buf.ptr());
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x025f0d24u, self);
                if (res_4 == 0u) {
                    const u32 res_5 = botw::abi::call<u32>(0x025f0eccu, self);
                    if (res_5 == 0u) {
                        botw::abi::call<void>(0x026f7c30u, self, params);
                        botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                    } else {
                        botw::abi::call<void>(0x025f0db8u, self);
                        botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                    }
                } else {
                    auto* ptr_res_6 = botw::abi::call<void*>(0x0378de50u, local_buf.ptr(), 0u, 0u);
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10486440u>() = 1u;
                        botw::global_at<be<u32>, 0x104864a4u>() = 0x100f1e8cu;
                    }
                    void* ptr_val_10 = nullptr;
                    if (ptr_res_6 == nullptr) {
                        ptr_val_10 = nullptr;
                    } else {
                        const u32 res_8 = virtualCall<u32>(ptr_res_6, 0xe8u, 0u, 0x104864a4u);
                        void* ptr_val_9 = ptr_res_6;
                        if (!(res_8 != 0u)) {
                            ptr_val_9 = nullptr;
                        }
                        ptr_val_10 = ptr_val_9;
                    }
                    const u32 res_11 = botw::abi::call<u32>(0x025f0d98u, self, ptr_val_10);
                    if (res_11 == 0u) {
                        const u32 res_12 = botw::abi::call<u32>(0x025f0eccu, self);
                        if (res_12 == 0u) {
                            botw::abi::call<void>(0x026f7c30u, self, params);
                            botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                        } else {
                            botw::abi::call<void>(0x025f0db8u, self);
                            botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                        }
                    } else {
                        botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x138u),
                                              local_buf.ptr());
                        botw::abi::call<void>(0x025f0db8u, self);
                        botw::abi::call<void>(0x0378da14u, local_buf.ptr());
                    }
                }
            }
        }
        return;
    } else {
        botw::abi::call<void>(0x026f7c30u, self, params);
        return;
    }
}

bool isFinishedGanonShockRoot_02645984(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x100fec8cu>("\343\202\267\343\203\247\343\203\203\343\202\257");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_5 = 0u;
        if (!(res_3 == 0u)) {
            u32 val_4 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
                  0u)) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        if (val_5 == 0u) {
            return true;
        } else {
            void* ptr_val_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
                auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x10488f34u>() = 1u;
                botw::global_at<be<u32>, 0x10488f38u>() = 0x100fec7cu;
                ptr_val_9 = tmp_6;
            }
            if (ptr_val_9 == nullptr) {
                return true;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_9, 0xe8u, 0u, 0x10488f38u);
                if (res_10 == 0u) {
                    return true;
                } else {
                    if (ptr_val_9 == nullptr) {
                        return true;
                    } else {
                        if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_9, 0xea4u)) >> 1u) &
                             0x1u) == 0u) {
                            return true;
                        } else {
                            auto* ptr_res_11 = virtualCall<void*>(ptr_val_9, 0xe8u, 86u);
                            if (ptr_res_11 == nullptr) {
                                return false;
                            } else {
                                if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_11, 0x0u)) == 0u) {
                                    return true;
                                } else {
                                    return false;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        const bool flag_12 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_12) {
            return ((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u);
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x100fec8cu>("\343\202\267\343\203\247\343\203\203\343\202\257");
            const u32 res_13 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_15 = 0u;
            if (!(res_13 == 0u)) {
                u32 val_14 = 0u;
                if (!(static_cast<u32>(
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u)) {
                    val_14 = 1u;
                }
                val_15 = val_14;
            }
            if (val_15 == 0u) {
                return true;
            } else {
                void* ptr_val_19 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
                    auto* tmp_16 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    botw::global_at<be<u32>, 0x10488f34u>() = 1u;
                    botw::global_at<be<u32>, 0x10488f38u>() = 0x100fec7cu;
                    ptr_val_19 = tmp_16;
                }
                if (ptr_val_19 == nullptr) {
                    return true;
                } else {
                    const u32 res_20 = virtualCall<u32>(ptr_val_19, 0xe8u, 0u, 0x10488f38u);
                    if (res_20 == 0u) {
                        return true;
                    } else {
                        if (ptr_val_19 == nullptr) {
                            return true;
                        } else {
                            if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_19, 0xea4u)) >> 1u) &
                                 0x1u) == 0u) {
                                return true;
                            } else {
                                auto* ptr_res_21 = virtualCall<void*>(ptr_val_19, 0xe8u, 86u);
                                if (ptr_res_21 == nullptr) {
                                    return false;
                                } else {
                                    if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_21, 0x0u)) ==
                                        0u) {
                                        return true;
                                    } else {
                                        return false;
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

void calc_MimicCliffStopEnemyNormal_0276458c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10127b28u>("\346\223\254\346\205\213\350\247\243\351\231\244");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10127b28u>("\346\223\254\346\205\213\350\247\243\351\231\244");
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        auto* child_10 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_11 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
        u32 val_14 = 0u;
        if (!(!flag_11)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x10127b28u>("\346\223\254\346\205\213\350\247\243\351\231\244");
            const u32 res_12 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_13 = 0u;
            if (!(res_12 != 0u)) {
                val_13 = 1u;
            }
            val_14 = val_13;
        }
        if (val_14 == 0u) {
            botw::abi::call<void>(0x0254cce0u, self);
            return;
        } else {
            const u32 res_15 =
                botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_15 == 0u) {
                const u32 res_16 = botw::abi::call<u32>(0x02764400u, self);
                if (res_16 == 0u) {
                    botw::abi::call<void>(0x0254cce0u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x0276416cu, self, 1u);
                    return;
                }
            } else {
                botw::abi::call<void>(0x0276416cu, self, 0u);
                return;
            }
        }
    } else {
        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void enter_EnemyFindShootable_025ab864(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    void* ptr_val_34 = nullptr;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_2 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0xcu));
        fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x1cu));
        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x2cu));
        fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_7);
        const u32 res_9 = botw::abi::call<u32>(0x030e44e4u, local_buf.ptr(), 0x1eu);
        auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<u8>(self, 0x44u) = static_cast<u8>(res_9);
        ptr_val_34 = tmp_10;
    } else {
        const u32 res_11 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_12 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)),
                                   static_cast<u32>(fieldAt<u8>(tmp_1, 0x8u)));
        if (!(ptr_res_12 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ead58u;
            }
            const u32 res_13 = virtualCall<u32>(ptr_res_12, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_14 = ptr_res_12;
            if (!(res_13 != 0u)) {
                ptr_val_14 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_14);
        }
        void* ptr_val_33 = nullptr;
        if (res_11 == 0u) {
            auto* ptr_res_15 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0xcu));
            fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_16);
            const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x1cu));
            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_18);
            const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_15, 0x2cu));
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_20);
            const u32 res_22 = botw::abi::call<u32>(0x030e44e4u, local_buf.ptr(), 0x1eu);
            auto* tmp_23 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<u8>(self, 0x44u) = static_cast<u8>(res_22);
            ptr_val_33 = tmp_23;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_11);
            auto* ptr_res_24 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0xcu));
            fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_25);
            const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0x1cu));
            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_27);
            const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0x2cu));
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_29);
            const u32 res_31 = botw::abi::call<u32>(0x030e44e4u, local_buf.ptr(), 0x1eu);
            auto* tmp_32 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<u8>(self, 0x44u) = static_cast<u8>(res_31);
            ptr_val_33 = tmp_32;
        }
        ptr_val_34 = ptr_val_33;
    }
    const u32 tmp_35 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_34, 0x364u)) | 0x2000000u);
    fieldAt<be<u32>>(ptr_val_34, 0x364u) = tmp_35;
    auto* tmp_36 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_37 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    fieldAt<be<u32>>(tmp_36, 0x364u) = tmp_37;
    botw::abi::call<void>(0x025ab7bcu, self);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void dtor_AirOctaState_024c67d4(ksys::act::ai::Ai* self, u32 delete_flags) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(self == nullptr)) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100c8854u;
        const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x15cu));
        if (!(res_1 == 0u)) {
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x160u));
            fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
            if (static_cast<s32>(tmp_2) == -1) {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                const u32 res_3 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x15cu)));
                auto* ptr_res_4 = botw::abi::call<void*>(
                    0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x15cu)),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x160u)),
                    static_cast<u32>(fieldAt<u8>(self, 0x164u)));
                u32 val_9 = 0u;
                if (!(ptr_res_4 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100c85ecu;
                    }
                    const u32 res_6 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_7 = ptr_res_4;
                    if (!(res_6 != 0u)) {
                        ptr_val_7 = nullptr;
                    }
                    const u32 res_8 = botw::abi::call<u32>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
                    val_9 = res_8;
                }
                if (res_3 == 0u) {
                    if (!(val_9 == 0u)) {
                        botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_3);
                    if (!(val_9 == 0u)) {
                        botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    }
                }
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x168u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x15cu));
        botw::abi::call<void>(0x025e7324u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_GuardianMiniChangeWeapon_026898fc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    botw::abi::call<void>(0x026895ecu, self);
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010985cu;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010985cu;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        auto* child_10 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_11 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
        u32 val_18 = 0u;
        if (flag_11) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1010986cu;
            const u32 res_12 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_13 = 0u;
            if (!(res_12 == 0u)) {
                val_13 = 1u;
            }
            val_18 = val_13;
        } else {
            const bool flag_14 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
            u32 val_17 = 0u;
            if (!(!flag_14)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1010986cu;
                const u32 res_15 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_16 = 0u;
                if (!(res_15 == 0u)) {
                    val_16 = 1u;
                }
                val_17 = val_16;
            }
            val_18 = val_17;
        }
        if (!(val_18 == 0u)) {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        }
        return;
    } else {
        botw::abi::call<void>(0x02689800u, self);
        return;
    }
}

void calc_TargetLostCheck_02926834(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x02926780u, self);
    if (res_1 == 0u) {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) !=
            static_cast<u32>(fieldAt<be<u32>>(self, 0x34u))) {
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
            const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) -
                               static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
            const u32 res_4 = botw::abi::call<u32>(
                0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
                ((static_cast<u32>((static_cast<u64>(res_4) * static_cast<u64>(tmp_3)) >> 32) +
                  tmp_2) ^
                 0x80000000u);
            const f32 ftmp_7 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_7);
        } else {
            const u32 tmp_10 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) ^ 0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_10;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            const f32 ftmp_13 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_13);
        }
        auto* child_16 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_17 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_16));
        if (!(flag_17)) {
            const bool flag_18 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_16));
            if (!(flag_18)) {
                const bool flag_19 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_16));
                if (!(!flag_19)) {
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) >
                          static_cast<f64>(0.0f))) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                }
            }
        }
    } else {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x2cu),
                              static_cast<f32>(-1.0f));
        auto* child_20 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_21 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
        if (!(flag_21)) {
            const bool flag_22 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
            if (!(flag_22)) {
                const bool flag_23 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_20));
                if (!(!flag_23)) {
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) >
                          static_cast<f64>(0.0f))) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                }
            }
        }
    }
    return;
}

void calc_GanonBeastStairState_02639bac(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x02b29ba0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)))) {
        fieldAt<be<u32>>(self, 0x20u) = res_1;
        if (res_1 < 1u) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x100fcee4u>("\346\256\265\351\232\216\357\274\221");
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if ((res_3 ^ 0x1u) != 0u) {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x100fcee4u>("\346\256\265\351\232\216\357\274\221"),
                                 nullptr);
            } else {
            }
        } else {
            if (res_1 == 1u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100fcef0u>("\346\256\265\351\232\216\357\274\222");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (!((res_4 ^ 0x1u) == 0u)) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x100fcef0u>("\346\256\265\351\232\216\357\274\222"),
                                     nullptr);
                }
            } else {
                if (res_1 < 3u) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                        rodataStr<0x100fcefcu>("\346\256\265\351\232\216\357\274\223");
                    const u32 res_5 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if (!((res_5 ^ 0x1u) == 0u)) {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x100fcefcu>("\346\256\265\351\232\216\357\274\223"),
                            nullptr);
                    }
                } else {
                    if (res_1 == 3u) {
                        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x10263910u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                            rodataStr<0x100fcf08u>("\346\256\265\351\232\216\357\274\224");
                        const u32 res_6 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        if (!((res_6 ^ 0x1u) == 0u)) {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x100fcf08u>("\346\256\265\351\232\216\357\274\224"),
                                nullptr);
                        }
                    } else {
                        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10263910u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x100fcee4u>("\346\256\265\351\232\216\357\274\221");
                        const u32 res_7 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (!((res_7 ^ 0x1u) == 0u)) {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x100fcee4u>("\346\256\265\351\232\216\357\274\221"),
                                nullptr);
                        }
                    }
                }
            }
        }
    }
    const u32 res_8 =
        botw::abi::call<u32>(0x02b29ba0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(self, 0x20u) = res_8;
    return;
}

void enter_Horse_026b0004(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26b2abcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1010f07cu>("ChildSelectAtFirst");
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1010f070u>("\351\235\236\351\250\216\344\271\227"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    const u32 tmp_1 = (static_cast<u32>(fieldAt<u8>(self, 0x28u)) & 0x4u);
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(tmp_1);
    botw::abi::call<void>(0x026afae4u, self);
    if (!((((static_cast<u32>(fieldAt<u8>(self, 0x28u)) >> 2u) & 0x1u) ^ 0x1u) == 0u)) {
        void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048688cu>()) != 0u)) {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x1048688cu>() = 1u;
            botw::global_at<be<u32>, 0x104868f0u>() = 0x1010f000u;
            ptr_val_7 = tmp_4;
        }
        if (!(ptr_val_7 == nullptr)) {
            const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u, 0x104868f0u);
            if (!(res_8 == 0u)) {
                if (!(ptr_val_7 == nullptr)) {
                    if (!(static_cast<u32>(
                              fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x838u)), 0x0u)) ==
                          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
                        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 130u);
                        if (!(res_9 == 0u)) {
                            botw::abi::call<void>(0x032fe034u, (res_9 + 0x8u), 0x1054d6f8u, 0u);
                        }
                    }
                }
            }
        }
        const u32 tmp_10 = (static_cast<u32>(fieldAt<u8>(self, 0x28u)) | 0x4u);
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(tmp_10);
    }
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26b2b58u, 0u);
    return;
}

void enter_TargetOnMovableNavmeshSelect_02928148(ksys::act::ai::Ai* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    auto* ptr_res_2 = botw::abi::call<void*>(0x0294bf4cu, tmp_1);
    const char* child_name_15 = nullptr;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        const u32 res_3 = botw::abi::call<u32>(
            0x030e3370u, local_buf.ptr(), static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            static_cast<f32>(
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
            static_cast<f32>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        const char* child_name_4 = rodataStr<0x10167a2cu>(
            "\343\203\212\343\203\223\343\203\241\343\203\203\343\202\267\343\203\245\345\244\226");
        if (!(res_3 == 0u)) {
            child_name_4 = rodataStr<0x10167a14u>("\343\203\212\343\203\223\343\203\241\343\203\203"
                                                  "\343\202\267\343\203\245\345\206\205");
        }
        child_name_15 = child_name_4;
    } else {
        const u32 res_5 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)));
        auto* ptr_res_6 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)),
                                   static_cast<u32>(fieldAt<u8>(ptr_res_2, 0x8u)));
        if (!(ptr_res_6 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10167a04u;
            }
            const u32 res_8 = virtualCall<u32>(ptr_res_6, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_9 = ptr_res_6;
            if (!(res_8 != 0u)) {
                ptr_val_9 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_9);
        }
        const char* child_name_14 = nullptr;
        if (res_5 == 0u) {
            const u32 res_10 = botw::abi::call<u32>(
                0x030e3370u, local_buf.ptr(), static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                static_cast<f32>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
                static_cast<f32>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
            const char* child_name_11 =
                rodataStr<0x10167a2cu>("\343\203\212\343\203\223\343\203\241\343\203\203\343\202"
                                       "\267\343\203\245\345\244\226");
            if (!(res_10 == 0u)) {
                child_name_11 =
                    rodataStr<0x10167a14u>("\343\203\212\343\203\223\343\203\241\343\203\203\343"
                                           "\202\267\343\203\245\345\206\205");
            }
            child_name_14 = child_name_11;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_5);
            const u32 res_12 = botw::abi::call<u32>(
                0x030e3370u, local_buf.ptr(), static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                static_cast<f32>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))),
                static_cast<f32>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
            const char* child_name_13 =
                rodataStr<0x10167a2cu>("\343\203\212\343\203\223\343\203\241\343\203\203\343\202"
                                       "\267\343\203\245\345\244\226");
            if (!(res_12 == 0u)) {
                child_name_13 =
                    rodataStr<0x10167a14u>("\343\203\212\343\203\223\343\203\241\343\203\203\343"
                                           "\202\267\343\203\245\345\206\205");
            }
            child_name_14 = child_name_13;
        }
        child_name_15 = child_name_14;
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_15,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void calc_EarthReleaseAttack_0258cfcc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x44u));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x44u));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) != 0u)) {
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x48u)) != 0u)) {
            botw::abi::call<void>(0x0258cb70u, self);
        }
    }
    const bool flag_2 = aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
    if (flag_2) {
        return;
    } else {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        if (flag_3) {
            return;
        } else {
            auto* child_4 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            if (child_4 == nullptr) {
                return;
            } else {
                const bool flag_5 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
                if (flag_5) {
                    virtualCall<void>(child_4, 0xcu, 3u);
                    u32 val_10 = 0u;
                    if (!(static_cast<u32>(
                              fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) == 0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e71d0u;
                        const u32 res_8 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                        u32 val_9 = 0u;
                        if (!(res_8 == 0u)) {
                            val_9 = 1u;
                        }
                        val_10 = val_9;
                    }
                    if (val_10 == 0u) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        botw::abi::call<void>(0x0258ce68u, self);
                        return;
                    }
                } else {
                    const bool flag_11 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
                    if (!flag_11) {
                        return;
                    } else {
                        virtualCall<void>(child_4, 0xcu, 3u);
                        u32 val_16 = 0u;
                        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u)) == 0u)) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e71d0u;
                            const u32 res_14 =
                                botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                            u32 val_15 = 0u;
                            if (!(res_14 == 0u)) {
                                val_15 = 1u;
                            }
                            val_16 = val_15;
                        }
                        if (val_16 == 0u) {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            botw::abi::call<void>(0x0258ce68u, self);
                            return;
                        }
                    }
                }
            }
        }
    }
}

void calc_ForestGiantBattleMove_0261dccc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100f88a4u>("\345\276\205\346\251\237");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) !=
            static_cast<u32>(fieldAt<be<u32>>(self, 0x48u))) {
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x44u));
            const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) -
                               static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)));
            const u32 res_4 = botw::abi::call<u32>(
                0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                ((static_cast<u32>((static_cast<u64>(res_4) * static_cast<u64>(tmp_3)) >> 32) +
                  tmp_2) ^
                 0x80000000u);
            const f32 ftmp_5 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_5);
        } else {
            const u32 tmp_10 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) ^ 0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_10;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
            const f32 ftmp_11 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_11);
        }
    } else {
        const u32 res_15 = botw::abi::call<u32>(0x0261dc84u, self);
        if (res_15 == 0u) {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) !=
                static_cast<u32>(fieldAt<be<u32>>(self, 0x48u))) {
                const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(self, 0x44u));
                const u32 tmp_17 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) -
                                    static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)));
                const u32 res_18 = botw::abi::call<u32>(
                    0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                    ((static_cast<u32>((static_cast<u64>(res_18) * static_cast<u64>(tmp_17)) >>
                                       32) +
                      tmp_16) ^
                     0x80000000u);
                const f32 ftmp_19 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
                     static_cast<f64>(4503601774854144.0)));
                fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_19);
            } else {
                const u32 tmp_24 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) ^ 0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_24;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
                const f32 ftmp_25 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
                     static_cast<f64>(4503601774854144.0)));
                fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_25);
            }
        } else {
            botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x40u),
                                  static_cast<f32>(-1.0f));
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100f88a4u>("\345\276\205\346\251\237");
    const u32 res_29 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_34 = 0u;
    if (!(res_29 == 0u)) {
        u32 val_33 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) >
              static_cast<f64>(0.0f))) {
            auto* child_30 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_31 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_30));
            u32 val_32 = 0u;
            if (!(!flag_31)) {
                val_32 = 1u;
            }
            val_33 = val_32;
        }
        val_34 = val_33;
    }
    if (val_34 == 0u) {
        botw::abi::call<void>(0x029666c8u, self);
        return;
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void calc_GuardianMiniRangeKeepMove_0268f0f0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_5 = 0u;
    if (!(!flag_2)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x1010a920u>("\346\210\246\351\227\230\346\255\251\350\241\214");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    if (val_5 == 0u) {
        auto* child_6 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_7 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
        u32 val_10 = 0u;
        if (!(!flag_7)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x1010a920u>("\346\210\246\351\227\230\346\255\251\350\241\214");
            const u32 res_8 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_9 = 0u;
            if (!(res_8 == 0u)) {
                val_9 = 1u;
            }
            val_10 = val_9;
        }
        if (val_10 == 0u) {
            botw::abi::call<void>(0x025da06cu, self);
            return;
        } else {
            const u32 res_11 = botw::abi::call<u32>(0x025db280u, self);
            if (res_11 == 0u) {
                botw::abi::call<void>(0x025da06cu, self);
                return;
            } else {
                const u32 res_12 = botw::abi::call<u32>(0x025d9f98u, self);
                if (res_12 == 0u) {
                    botw::abi::call<void>(0x025da06cu, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025d940cu, self);
                    return;
                }
            }
        }
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void calc_ItemRoot_026dc754(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x026dc6b4u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)) == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u));
        const u32 res_3 =
            botw::abi::call<u32>(0x0348609cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xf4u)));
        if (!(res_3 == 0u)) {
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
                const u32 res_4 = botw::abi::call<u32>(0x03487148u, tmp_2);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_4;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = res_4;
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) ==
                      19)) {
                    botw::abi::call<void>(0x03489294u, tmp_2, 0u);
                    auto* ptr_res_6 = botw::abi::call<void*>(0x02c1974cu, tmp_1, 0u);
                    if (!(ptr_res_6 == nullptr)) {
                        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) == 0u)) {
                            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu));
                            const f32 fres_8 = botw::abi::call<f32>(
                                0x037c692cu,
                                static_cast<u32>(botw::global_at<be<u32>, 0x1047c318u>()),
                                static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)));
                            fieldAt<be<f32>>(tmp_1, 0x284u) = static_cast<f32>(static_cast<f32>(
                                static_cast<f64>(fres_8) * static_cast<f64>(fres_8)));
                            botw::abi::call<void>(0x0313bb18u, tmp_7, 0x11u, 0x1u);
                        }
                        botw::abi::call<void>(0x0339a080u, tmp_1);
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
                            botw::global_at<be<u32>, 0x10485ce4u>() = 0x1011565cu;
                        }
                        const u32 res_11 = virtualCall<u32>(tmp_1, 0xe8u, 0u, 0x10485ce4u);
                        if (!(res_11 == 0u)) {
                            if (!(tmp_1 == nullptr)) {
                                const f32 ftmp_13 = static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x84u))) *
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
                                const f32 ftmp_14 = static_cast<f32>(
                                    static_cast<f64>(
                                        static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x88u))) *
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
                                const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_13);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
                                const u32 tmp_17 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                                const u32 tmp_18 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                                const f32 ftmp_19 =
                                    static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                         fieldAt<be<f32>>(ptr_res_6, 0x8cu))) *
                                                     static_cast<f64>(ftmp_15));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_18;
                                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_19);
                                const u32 tmp_21 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_17;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_21;
                                botw::abi::call<void>(
                                    0x02b6ff38u, tmp_1,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), ptr_res_6,
                                    ptr_res_6);
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

void calc_JustAvoidFinishWait_026dd7e0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    if (child_1 == nullptr) {
        return;
    } else {
        const bool flag_2 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!(!flag_2)) {
            const u32 tmp_3 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
            fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_3);
        }
        const bool flag_4 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (flag_4) {
            const u32 res_5 = botw::abi::call<u32>(0x026dd7dcu);
            if (res_5 != 0u) {
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101159a0u;
                const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_8 = 0u;
                if (!(res_6 == 0u)) {
                    u32 val_7 = 0u;
                    if (!(static_cast<u32>(
                              fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u)) {
                        val_7 = 1u;
                    }
                    val_8 = val_7;
                }
                if (val_8 == 0u) {
                    const bool flag_9 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (!flag_9) {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                } else {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x10115998u>("\345\276\205\346\251\237"), nullptr);
                    return;
                }
            }
        } else {
            const bool flag_10 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_10) {
                return;
            } else {
                const u32 res_11 = botw::abi::call<u32>(0x026dd7dcu);
                if (res_11 != 0u) {
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101159a0u;
                    const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    u32 val_14 = 0u;
                    if (!(res_12 == 0u)) {
                        u32 val_13 = 0u;
                        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)),
                                                           0x0u)) == 0u)) {
                            val_13 = 1u;
                        }
                        val_14 = val_13;
                    }
                    if (val_14 == 0u) {
                        const bool flag_15 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                        if (!flag_15) {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    } else {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x10115998u>("\345\276\205\346\251\237"),
                                         nullptr);
                        return;
                    }
                }
            }
        }
    }
}

void loadParams_CapturedActorRoot_02534b3c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d8298u>("InvalidTgtTimerVal");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x38u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100d8270u>("InvalidEscapeTimerVal");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x3cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d82acu;
    botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x40u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d8288u;
    botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x44u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d8244u;
    botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x48u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d82c0u>("IsDeadWhenDrop");
    botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x4cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d8264u>("IsPlayerPut");
    botw::abi::call<void>(0x030ea0ccu, self, (reinterpret_cast<u8*>(self) + 0x50u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d8254u>("IsLocatorCreate");
    botw::abi::call<void>(0x030ea0ccu, self, (reinterpret_cast<u8*>(self) + 0x54u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d82d0u>("IsCreateDead");
    botw::abi::call<void>(0x030ea0ccu, self, (reinterpret_cast<u8*>(self) + 0x58u),
                          local_buf.ptr());
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d823cu;
    botw::abi::call<void>(0x0315be34u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x390u)),
                          (reinterpret_cast<u8*>(self) + 0x5cu), local_buf.ptr());
    return;
}

void calc_DungeonRotateTagInOrder_0258a598(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_2 =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_7 = 0u;
    if (!((static_cast<u32>(fieldAt<u8>(self, 0x20u)) ^ res_2) == 0u)) {
        const u32 res_3 =
            botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        fieldAt<u8>(self, 0x20u) = static_cast<u8>(res_3);
        u32 val_6 = 1u;
        if (!(static_cast<u32>(fieldAt<u8>(tmp_4, 0x0u)) == 0u)) {
            const u32 res_5 =
                botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            val_6 = res_5;
        }
        val_7 = val_6;
    }
    auto* child_8 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_9 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
    if (flag_9) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x100e66f8u>("\345\233\236\350\273\242");
        const u32 res_10 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_10 == 0u) {
            return;
        } else {
            botw::abi::call<void>(0x0258a528u, self);
            return;
        }
    } else {
        const bool flag_11 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
        if (!flag_11) {
            const bool flag_12 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
            if (!(!flag_12)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100e6700u;
                const u32 res_13 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (!(res_13 == 0u)) {
                    if (!(val_7 == 0u)) {
                        botw::abi::call<void>(0x0258a518u, self);
                    }
                }
            }
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x100e66f8u>("\345\233\236\350\273\242");
            const u32 res_14 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_14 == 0u) {
                return;
            } else {
                botw::abi::call<void>(0x0258a528u, self);
                return;
            }
        }
    }
}

void calc_GerudoHeroSoulGiftRoot_0264dbdc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100ffd60u>("\345\276\205\346\251\237");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x026a890cu, self);
    }
    botw::abi::call<void>(0x026a80e8u, self);
    u32 val_4 = static_cast<u32>(fieldAt<u8>(self, 0x6du));
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x68u))) <= 0)) {
        const u32 tmp_3 = static_cast<u32>(fieldAt<u8>(self, 0x6du));
        fieldAt<be<u32>>(self, 0x68u) =
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x68u)) + 0xffffffffu);
        val_4 = tmp_3;
    }
    u32 val_7 = val_4;
    if (!(val_4 != 0u)) {
        const u32 res_6 = botw::abi::call<u32>(
            0x02953498u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x47u, 0x0u, 0x0u, 0x0u);
        fieldAt<u8>(self, 0x6du) = static_cast<u8>(res_6);
        val_7 = res_6;
    }
    u32 val_14 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x6cu)) == 0u)) {
        u32 val_13 = 0u;
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x68u))) > 0)) {
            u32 val_12 = 0u;
            if (!(val_7 == 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x100ffd68u>("\347\231\272\345\213\225");
                const u32 res_10 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_11 = 0u;
                if (!(res_10 == 0u)) {
                    val_11 = 1u;
                }
                val_12 = val_11;
            }
            val_13 = val_12;
        }
        val_14 = val_13;
    }
    if (!(val_14 == 0u)) {
        botw::abi::call<void>(0x0264d8b8u, self);
        fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0u);
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100ffd60u>("\345\276\205\346\251\237");
    const u32 res_15 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_15 == 0u)) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        botw::abi::call<void>(0x02d41c94u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu)) == 0u)) {
            const u32 res_16 =
                botw::abi::call<u32>(0x02d3fe64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (!(res_16 != 0u)) {
                const u32 res_17 = botw::abi::call<u32>(
                    0x02d3cf74u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (!(res_17 != 0u)) {
                    botw::abi::call<void>(0x026a80bcu, self);
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 2u);
    }
    return;
}

void enter_MoonAI_02769eb8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        const u32 tmp_2 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10128fa0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        botw::abi::call<void>(0x0370dcf8u, tmp_2, local_buf.ptr(), 0u, 0u, 1u, -1.0f, -1.0f);
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10128f58u>());
        const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10128f5cu>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_3;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
        botw::abi::call<void>(0x0370e720u, tmp_2, 0u, 0u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0.0f);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10128fa8u>("Change");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        botw::abi::call<void>(0x0370dcf8u, tmp_2, local_buf.ptr(), 1u, 0u, 1u, -1.0f, -1.0f);
        const u32 tmp_5 = static_cast<u32>(botw::global_at<be<u32>, 0x10128f58u>());
        const u32 tmp_6 = static_cast<u32>(botw::global_at<be<u32>, 0x10128f5cu>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_5;
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_6;
        botw::abi::call<void>(0x0370e720u, tmp_2, 1u, 0u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0.0f);
    }
    botw::abi::call<void>(
        0x033ee718u, static_cast<u32>(botw::global_at<be<u32>, 0x1046f37cu>()),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)));
    botw::abi::call<void>(
        0x033ee8d0u, static_cast<u32>(botw::global_at<be<u32>, 0x1046f37cu>()),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)), 0u);
    botw::abi::call<void>(0x02769ea8u, self);
    return;
}

void dtor_SiteBossSwordIronPileRoot_028e13e8(ksys::act::ai::Ai* self, u32 delete_flags) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x1015add4u>("");
        const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x74u));
        if (!(res_1 == 0u)) {
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x78u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
            fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
            if (static_cast<s32>(tmp_2) == -1) {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                const u32 res_3 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x74u)));
                auto* ptr_res_4 = botw::abi::call<void*>(
                    0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x74u)),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)),
                    static_cast<u32>(fieldAt<u8>(self, 0x7cu)));
                if (!(ptr_res_4 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1015aca0u;
                    }
                    const u32 res_6 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_7 = ptr_res_4;
                    if (!(res_6 != 0u)) {
                        ptr_val_7 = nullptr;
                    }
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
                }
                if (res_3 == 0u) {
                    botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_3);
                    botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                }
            }
        }
        botw::abi::call<void>(0x028e13a4u, self);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x74u));
        botw::abi::call<void>(0x037b7d90u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_OnCliffSurfaceSelect_027e298c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x101355f4u;
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    if (res_1 == 0u) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        u32 val_10 = 0u;
        if (flag_3) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10135604u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
            u32 val_5 = 0u;
            if (!(res_4 == 0u)) {
                val_5 = 1u;
            }
            val_10 = val_5;
        } else {
            const bool flag_6 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            u32 val_9 = 0u;
            if (!(!flag_6)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10135604u;
                const u32 res_7 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                u32 val_8 = 0u;
                if (!(res_7 == 0u)) {
                    val_8 = 1u;
                }
                val_9 = val_8;
            }
            val_10 = val_9;
        }
        if (!(val_10 == 0u)) {
            botw::abi::call<void>(0x027e2470u, self);
        }
        return;
    } else {
        const u32 tmp_11 = static_cast<u32>(botw::global_at<be<u32>, 0x1047c318u>());
        auto* tmp_12 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_13 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
        const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_12, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
        const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(tmp_12, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_19);
        const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_18;
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_15;
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_21;
        const u32 res_22 = botw::abi::call<u32>(
            0x037c25f0u, tmp_11, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x0u);
        if (res_22 == 0u) {
            return;
        } else {
            botw::abi::call<void>(0x027e254cu, self, 0u);
            return;
        }
    }
}

void enter_TargetLastAttacker_02924de8(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x29254e8u);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10166f7cu;
    }
    if (tmp_2 == nullptr) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10166f94u>("TargetActor");
        const u32 res_3 = botw::abi::call<u32>(0x037b4dd0u);
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_3,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10166f8cu>("\350\241\214\345\213\225"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2925584u, 0u);
    } else {
        const u32 res_4 = virtualCall<u32>(tmp_2, 0xe8u, 0u, 0x104867b8u);
        if (res_4 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x10166f94u>("TargetActor");
            const u32 res_5 = botw::abi::call<u32>(0x037b4dd0u);
            botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  res_5, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0xffffffffu);
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x10166f8cu>("\350\241\214\345\213\225"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  0x20u, 0x34u, 0x2925584u, 0u);
        } else {
            if (tmp_2 == nullptr) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x10166f94u>("TargetActor");
                const u32 res_6 = botw::abi::call<u32>(0x037b4dd0u);
                botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      res_6, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                      0xffffffffu);
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x10166f8cu>("\350\241\214\345\213\225"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x2925584u, 0u);
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x10166f94u>("TargetActor");
                botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      (reinterpret_cast<u8*>(tmp_2) + 0x998u), local_buf.ptr(),
                                      0xffffffffu);
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x10166f8cu>("\350\241\214\345\213\225"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x2925584u, 0u);
            }
        }
    }
    return;
}

void dtor_GolemPartRoot_0265d1cc(ksys::act::ai::Ai* self, u32 delete_flags) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(self == nullptr)) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x78u));
        fieldAt<be<u32>>(self, 0xcu) = 0x10102bbcu;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_1) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                const u32 res_2 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                if (!(res_2 == 0u)) {
                    botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                }
            }
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x74u)));
            auto* ptr_res_4 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x74u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)),
                                       static_cast<u32>(fieldAt<u8>(self, 0x7cu)));
            if (!(ptr_res_4 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x10102ad0u;
                }
                const u32 res_6 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_7 = ptr_res_4;
                if (!(res_6 != 0u)) {
                    ptr_val_7 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
            }
            if (res_3 == 0u) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                    const u32 res_8 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                    if (!(res_8 == 0u)) {
                        botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    }
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_3);
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                    const u32 res_9 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                    if (!(res_9 == 0u)) {
                        botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    }
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x74u));
        botw::abi::call<void>(0x02874bc8u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_MiniGolemRoot_02768c6c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x1d4u)) == 0u)) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x1d8u));
        const u32 tmp_2 =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x1d0u)), 0x0u)) ^
             0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_2;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d8u))) <
              static_cast<f64>(static_cast<f32>(
                  (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(4503601774854144.0)))))) {
            auto* ptr_res_4 =
                virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
            if (!(ptr_res_4 == nullptr)) {
                fieldAt<be<u32>>(ptr_res_4, 0x0u) = 0u;
            }
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            const u32 tmp_5 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
            const u32 tmp_6 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x1d0u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_6 ^ 0x80000000u);
            if (!(static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                    fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                static_cast<f64>(4503601774854144.0)))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d8u))))) /
                      static_cast<f64>(static_cast<f32>(
                          (static_cast<f64>(
                               static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                           static_cast<f64>(4503601774854144.0)))))) < static_cast<f64>(0.0f))) {
                f32 fval_7 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(4503601774854144.0)))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1d8u))))) /
                    static_cast<f64>(
                        static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                              fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                          static_cast<f64>(4503601774854144.0)))));
                if (!(!(static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    (static_cast<f64>(static_cast<f64>(
                                         fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                     static_cast<f64>(4503601774854144.0)))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1d8u))))) /
                            static_cast<f64>(
                                static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                      fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                  static_cast<f64>(4503601774854144.0)))))) >
                        static_cast<f64>(1.0f)))) {
                    fval_7 = 1.0f;
                }
                botw::abi::call<void>(0x0370e53cu, tmp_5, static_cast<f32>(fval_7));
                botw::abi::call<void>(0x0383eb84u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x1du, 0u, static_cast<f32>(fval_7));
            } else {
                botw::abi::call<void>(0x0370e53cu, tmp_5, static_cast<f32>(0.0f));
                botw::abi::call<void>(0x0383eb84u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x1du, 0u, static_cast<f32>(0.0f));
            }
        }
    }
    botw::abi::call<void>(0x0266396cu, self);
    botw::abi::call<void>(0x025e7848u, self, 0x0u);
    return;
}

void calc_LeaderDistanceSelector_0272918c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_3) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        }
    } else {
        const bool flag_4 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_4) {
            const f32 fres_5 = botw::abi::call<f32>(0x02728e08u, self);
            const bool flag_6 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_6)) {
                if (!(static_cast<f64>(fres_5) <
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))))) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x1011e724u>("\345\244\226\345\201\264");
                    const u32 res_9 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    if (!((res_9 ^ 0x1u) == 0u)) {
                        botw::abi::call<void>(0x02728facu, self);
                    }
                }
            }
            return;
        } else {
            const bool flag_10 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_10) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void enter_TargetAngerSelect_0291a0b0(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_1 == nullptr) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10164b88u>("\351\200\232\345\270\270"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        const char* child_name_14 = nullptr;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            const u32 res_2 = botw::abi::call<u32>(0x02020c38u, local_buf.ptr(), 0x40u);
            const char* child_name_3 = rodataStr<0x10164b88u>("\351\200\232\345\270\270");
            if (!(res_2 == 0u)) {
                child_name_3 =
                    rodataStr<0x10164b90u>("\345\257\276\350\261\241\346\200\222\343\202\212");
            }
            child_name_14 = child_name_3;
        } else {
            const u32 res_4 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)));
            auto* ptr_res_5 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u)),
                static_cast<u32>(fieldAt<u8>(ptr_res_1, 0x8u)));
            if (!(ptr_res_5 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x10164b58u;
                }
                const u32 res_7 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_8 = ptr_res_5;
                if (!(res_7 != 0u)) {
                    ptr_val_8 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
            }
            const char* child_name_13 = nullptr;
            if (res_4 == 0u) {
                const u32 res_9 = botw::abi::call<u32>(0x02020c38u, local_buf.ptr(), 0x40u);
                const char* child_name_10 = rodataStr<0x10164b88u>("\351\200\232\345\270\270");
                if (!(res_9 == 0u)) {
                    child_name_10 =
                        rodataStr<0x10164b90u>("\345\257\276\350\261\241\346\200\222\343\202\212");
                }
                child_name_13 = child_name_10;
            } else {
                botw::abi::call<void>(0x030bb69cu, res_4);
                const u32 res_11 = botw::abi::call<u32>(0x02020c38u, local_buf.ptr(), 0x40u);
                const char* child_name_12 = rodataStr<0x10164b88u>("\351\200\232\345\270\270");
                if (!(res_11 == 0u)) {
                    child_name_12 =
                        rodataStr<0x10164b90u>("\345\257\276\350\261\241\346\200\222\343\202\212");
                }
                child_name_13 = child_name_12;
            }
            child_name_14 = child_name_13;
        }
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_14,
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        return;
    }
}

void enter_CannonBallRoot_02532858(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(
        0x0378da88u, (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x4b4u));
    if (!(res_2 == 0u)) {
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4b8u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x3a0u)) == 0u)) {
                    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x3a0u));
                    const u32 res_4 = botw::abi::call<u32>(0x030e2cb4u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x034c44a4u, tmp_3, res_4);
                }
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(
                0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4b4u)));
            auto* ptr_res_6 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4b4u)),
                static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4b8u)),
                static_cast<u32>(fieldAt<u8>(tmp_1, 0x4bcu)));
            if (!(ptr_res_6 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d7a28u;
                }
                const u32 res_8 = virtualCall<u32>(ptr_res_6, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_9 = ptr_res_6;
                if (!(res_8 != 0u)) {
                    ptr_val_9 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_9);
            }
            if (res_5 == 0u) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x3a0u)) == 0u)) {
                        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x3a0u));
                        const u32 res_11 = botw::abi::call<u32>(0x030e2cb4u, local_buf.ptr(), 0u);
                        botw::abi::call<void>(0x034c44a4u, tmp_10, res_11);
                    }
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_5);
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x3a0u)) == 0u)) {
                        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x3a0u));
                        const u32 res_13 = botw::abi::call<u32>(0x030e2cb4u, local_buf.ptr(), 0u);
                        botw::abi::call<void>(0x034c44a4u, tmp_12, res_13);
                    }
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100d7a38u>("\351\200\232\345\270\270"), nullptr);
    return;
}

void calc_PriestBossIAIAttack_02824130(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    u32 val_10 = 0u;
    if (!(child_1 == nullptr)) {
        const bool flag_2 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_9 = 0u;
        if (flag_2) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013f45cu;
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_4 = 0u;
            if (!(res_3 == 0u)) {
                val_4 = 1u;
            }
            val_9 = val_4;
        } else {
            const bool flag_5 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            u32 val_8 = 0u;
            if (!(!flag_5)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013f45cu;
                const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        }
        val_10 = val_9;
    }
    if (val_10 == 0u) {
        botw::abi::call<void>(0x026ca0ecu, self);
        return;
    } else {
        botw::abi::call<void>(0x026c9ef0u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        const u32 res_11 =
            virtualCall<u32>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_11 != 0u) {
            botw::abi::call<void>(0x026ca0ecu, self);
            return;
        } else {
            const u32 res_12 = botw::abi::call<u32>(
                0x02c1b5c4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
            if (res_12 != 0u) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                virtualCall<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                return;
            }
        }
    }
}

void enter_SiteBossLswordAttackRoot_028b7720(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x8cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0xa0u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x9cu) = static_cast<f32>(0.0f);
    fieldAt<u8>(self, 0x51u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x90u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0x98u) = static_cast<f32>(0.0f);
    fieldAt<u8>(self, 0x50u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x028b6890u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101560ccu;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101562d0u>("WearFlame");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        const u32 res_6 = botw::abi::call<u32>(0x02488de4u, tmp_5, local_buf.ptr());
        if (res_6 == 0u) {
            botw::abi::call<void>(0x028b6c38u, self,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
            return;
        } else {
            botw::abi::call<void>(0x028b7320u, self);
            return;
        }
    } else {
        const u32 res_7 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10487aa0u);
        if (res_7 == 0u) {
            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101562d0u>("WearFlame");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            const u32 res_9 = botw::abi::call<u32>(0x02488de4u, tmp_8, local_buf.ptr());
            if (res_9 == 0u) {
                botw::abi::call<void>(0x028b6c38u, self,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
                return;
            } else {
                botw::abi::call<void>(0x028b7320u, self);
                return;
            }
        } else {
            if (ptr_val_4 == nullptr) {
                const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101562d0u>("WearFlame");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                const u32 res_11 = botw::abi::call<u32>(0x02488de4u, tmp_10, local_buf.ptr());
                if (res_11 == 0u) {
                    botw::abi::call<void>(0x028b6c38u, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
                    return;
                } else {
                    botw::abi::call<void>(0x028b7320u, self);
                    return;
                }
            } else {
                const u32 tmp_12 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) & 0xfffffff7u);
                fieldAt<be<u32>>(ptr_val_4, 0xf00u) = tmp_12;
                if ((((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) & 0xfffffff7u) >>
                      21u) &
                     0x1u) == 0u) {
                    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101562d0u>("WearFlame");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    const u32 res_15 = botw::abi::call<u32>(0x02488de4u, tmp_14, local_buf.ptr());
                    if (res_15 == 0u) {
                        botw::abi::call<void>(0x028b6c38u, self,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
                        return;
                    } else {
                        botw::abi::call<void>(0x028b7320u, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x028b6944u, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1u);
                    const u32 tmp_16 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) & 0xffbfffffu);
                    fieldAt<be<u32>>(ptr_val_4, 0xf00u) = tmp_16;
                    return;
                }
            }
        }
    }
}

void enter_SiteBossSwordRoot_028e34a8(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028c573cu, self);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1015b0f0u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_16 = nullptr;
    if (ptr_val_4 == nullptr) {
        botw::abi::call<void>(0x024884fcu, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
            auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
            botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015b100u;
            ptr_val_7 = tmp_5;
        }
        ptr_val_16 = ptr_val_7;
    } else {
        const u32 res_8 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
        void* ptr_val_15 = nullptr;
        if (res_8 == 0u) {
            botw::abi::call<void>(0x024884fcu, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            void* ptr_val_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
                auto* tmp_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
                botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015b100u;
                ptr_val_11 = tmp_9;
            }
            ptr_val_15 = ptr_val_11;
        } else {
            botw::abi::call<void>(0x024884fcu, ptr_val_4,
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            void* ptr_val_14 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
                auto* tmp_12 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
                botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015b100u;
                ptr_val_14 = tmp_12;
            }
            ptr_val_15 = ptr_val_14;
        }
        ptr_val_16 = ptr_val_15;
    }
    if (!(ptr_val_16 == nullptr)) {
        const u32 res_17 = virtualCall<u32>(ptr_val_16, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_17 == 0u)) {
            if (!(ptr_val_16 == nullptr)) {
                const u32 res_18 = botw::abi::call<u32>(
                    0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xd459613au);
                if (res_18 == 0u) {
                    u32 val_19 = 6u;
                    if (!(static_cast<u32>(
                              fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) == 0u)) {
                        val_19 = 2u;
                    }
                    fieldAt<be<u32>>(ptr_val_16, 0xedcu) = val_19;
                } else {
                    fieldAt<be<u32>>(ptr_val_16, 0xedcu) = 0xau;
                }
                const u32 tmp_23 = (static_cast<u32>(fieldAt<be<u16>>(ptr_val_16, 0xea4u)) | 0x50u);
                fieldAt<be<u16>>(ptr_val_16, 0xea4u) = static_cast<u16>(tmp_23);
            }
        }
    }
    return;
}

void calc_GolemClimbedSelect_02659dc8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!(flag_3)) {
            const bool flag_4 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_4)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x10101e34u>("\345\257\276\350\261\241\351\200\232\345\270\270");
                const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (res_5 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10101e1cu;
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (!(res_6 == 0u)) {
                        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) >
                              static_cast<f64>(0.0f))) {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x10101e34u>(
                                    "\345\257\276\350\261\241\351\200\232\345\270\270"),
                                nullptr);
                        }
                    }
                } else {
                    const u32 tmp_8 = static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x43300000u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = (tmp_8 ^ 0x80000000u);
                    if (!(!(static_cast<f64>(static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) >
                            static_cast<f64>(
                                static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                      fieldAt<be<f64>>(local_buf.ptr(), 0x10u))) -
                                                  static_cast<f64>(4503601774854144.0))))))) {
                        botw::abi::call<void>(0x037b8284u, self, 0x10101e1cu, 0u);
                    }
                }
            }
        }
    }
    return;
}

void calc_GyroActivateTerminal_026a5e2c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    virtualCall<void>(self, 0xcu, 25u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
        rodataStr<0x1010d4dcu>("\345\276\205\346\251\237");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x1010d4e4u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
        if (res_2 == 0u) {
            return;
        } else {
            if (static_cast<u32>(fieldAt<u8>(self, 0x4cu)) != 0u) {
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
                const u32 res_3 = botw::abi::call<u32>(0x02d3e634u, local_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                if (!(res_3 != 0u)) {
                    botw::abi::call<void>(0x026a5cc0u, self);
                }
                return;
            } else {
                fieldAt<u8>(local_buf.ptr(), 0x14u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0xcu) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
                botw::abi::call<void>(0x02d41c94u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                const u32 res_4 = botw::abi::call<u32>(
                    0x02d3e634u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      2u);
                if (res_4 == 0u) {
                    return;
                } else {
                    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(1u);
                    return;
                }
            }
        }
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x3cu)) == 0u) {
            return;
        } else {
            botw::abi::call<void>(0x026a5d90u, self);
            return;
        }
    }
}

void calc_ChemicalExplode_0253cf38(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100d97b8u>("\347\210\206\347\240\264");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res_1 ^ 0x1u) == 0u) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (flag_3) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x100d97c0u>("\347\210\206\347\240\264\344\272\210\347\264\204");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_4 == 0u) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        } else {
            const bool flag_5 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!flag_5) {
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100d97c0u>("\347\210\206\347\240\264\344\272\210\347\264\204");
                const u32 res_6 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_6 == 0u) {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        }
    } else {
        auto* ptr_res_7 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
        if (ptr_res_7 == nullptr) {
            auto* child_8 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_9 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
            if (flag_9) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100d97c0u>("\347\210\206\347\240\264\344\272\210\347\264\204");
                const u32 res_10 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_10 == 0u) {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            } else {
                const bool flag_11 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
                if (!flag_11) {
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100d97c0u>("\347\210\206\347\240\264\344\272\210\347\264\204");
                    const u32 res_12 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (res_12 == 0u) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<u8>(ptr_res_7, 0x88u))) != 4) {
                auto* child_13 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_14 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
                if (flag_14) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100d97c0u>("\347\210\206\347\240\264\344\272\210\347\264\204");
                    const u32 res_15 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (res_15 == 0u) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    } else {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                } else {
                    const bool flag_16 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
                    if (!flag_16) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x100d97c0u>(
                            "\347\210\206\347\240\264\344\272\210\347\264\204");
                        const u32 res_17 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (res_17 == 0u) {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    }
                }
            } else {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x100d97b8u>("\347\210\206\347\240\264"), nullptr);
                return;
            }
        }
    }
}

void calc_EnemyRandomRepeatSideStep_025d71b8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100efad0u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100efad0u;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        return;
    } else {
        const u32 res_10 = botw::abi::call<u32>(0x025d7078u, self);
        if (res_10 != 0u) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            fieldAt<u8>(self, 0x40u) = static_cast<u8>(static_cast<u32>(static_cast<s32>(
                static_cast<s8>((static_cast<u32>(fieldAt<u8>(self, 0x40u)) + 0xffffffffu)))));
            if (static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(
                    (static_cast<u32>(fieldAt<u8>(self, 0x40u)) + 0xffffffffu))))) > 0) {
                const u32 res_11 = botw::abi::call<u32>(
                    0x025d6620u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_11 == 0u) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    botw::abi::call<void>(0x025d6eccu, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    return;
                }
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void enter_VehicleSelector_0295c1f0(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(
        0x0378de50u, (static_cast<u32>(botw::global_at<be<u32>, 0x10463f38u>()) + 0x40u), 0u, 0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1016dc3cu;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u, 0x10485cdcu);
        void* ptr_val_5 = ptr_res_1;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    if (ptr_val_6 == nullptr) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1016dc4cu>("\344\271\227\343\202\212\347\211\251\343\201\247"
                                                "\343\201\257\343\201\252\343\201\204"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        return;
    } else {
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_6);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        const u32 res_7 = botw::abi::call<u32>(0x03394870u, ptr_val_6, 0xffb635e5u);
        if (res_7 == 0u) {
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x1016dc4cu>("\344\271\227\343\202\212\347\211\251\343\201"
                                                    "\247\343\201\257\343\201\252\343\201\204"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
            return;
        } else {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x1016dc64u>(
                    "\344\271\227\343\202\212\347\211\251\343\201\247\343\201\202\343\202\213"),
                reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            return;
        }
    }
}

void enter_WeakPointRoot_0296df70(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101709dcu;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_2, 0xa18u) = 1u;
            }
        }
    }
    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_6 = static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<u8>(self, 0x54u) = static_cast<u8>(tmp_6);
    const u32 tmp_9 = static_cast<u32>(fieldAt<u8>(
        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(tmp_5, 0x39cu)), 0x90u)), 0x518u));
    fieldAt<u8>(self, 0x55u) = static_cast<u8>(tmp_9);
    auto* ptr_res_10 = virtualCall<void*>(tmp_5, 0xe8u, 126u);
    if (!(ptr_res_10 == nullptr)) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486254u>() = 1u;
            botw::global_at<be<u32>, 0x10486510u>() = 0x101709acu;
        }
        const u32 res_12 = virtualCall<u32>(ptr_res_10, 0x1cu, 0u, 0x10486510u);
        if (!(res_12 == 0u)) {
            if (!(ptr_res_10 == nullptr)) {
                virtualCall<void>(ptr_res_10, 0x1cu, 10u, 0u,
                                  (reinterpret_cast<u8*>(self) + 0x40u));
            }
        }
    }
    fieldAt<u8>(self, 0x58u) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x59u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0296df60u, self);
    return;
}

void calc_NavMoveTargetWithJumpWater_02785340(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    botw::abi::call<void>(0x02782b4cu, self);
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!(flag_3)) {
            const bool flag_4 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_4)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012bf5cu;
                const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_8 = 1u;
                if (!(res_5 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x1012bf64u>("\347\233\264\351\200\262");
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    u32 val_7 = 1u;
                    if (!(res_6 != 0u)) {
                        val_7 = 0u;
                    }
                    val_8 = val_7;
                }
                if (!(val_8 == 0u)) {
                    botw::abi::call<void>(0x02784bb0u, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    const u32 res_9 = botw::abi::call<u32>(
                        0x02785194u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if (!(res_9 == 0u)) {
                        botw::abi::call<void>(
                            0x027847f4u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                            static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x26cu)), 0x0u))));
                        botw::abi::call<void>(0x0278528cu, self,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                    }
                }
            }
        }
    }
    return;
}

void enter_PriestBossActorNormalRoot_0280b278(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    botw::abi::call<void>(0x0280c424u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1013b358u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 res_4 = botw::abi::call<u32>(0x02b62ba8u);
                const u32 res_5 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
                const u32 res_6 = botw::abi::call<u32>(0x030e3b74u, local_buf.ptr());
                botw::abi::call<void>(0x024984f8u, (reinterpret_cast<u8*>(ptr_val_2) + 0x840u),
                                      res_4, res_5, res_6);
                fieldAt<be<u32>>(ptr_val_2, 0x8b0u) = 5u;
            }
        }
    }
    const u32 tmp_7 = static_cast<u32>(fieldAt<u8>(self, 0x4cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
    if (!((((tmp_7 & 0x1u) == 0u) ? 1u : 0u) == 0u)) {
        auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        fieldAt<be<u32>>(tmp_8, 0x0u) = 0xffffffffu;
        const u32 tmp_9 = static_cast<u32>(fieldAt<u8>(self, 0x4cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
        fieldAt<u8>(self, 0x4cu) = static_cast<u8>((tmp_9 | 0x1u));
    }
    botw::abi::call<void>(0x0280b05cu, self, 0u);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void enter_WeaponEquipedAI_0327878c(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    const u32 res_1 = botw::abi::call<u32>(0x032776b0u, self);
    if (res_1 == 0u) {
        botw::abi::call<void>(0x03277c88u, self);
        fieldAt<u8>(self, 0x21u) = static_cast<u8>(0u);
        const u32 res_2 = botw::abi::call<u32>(0x03277f04u, self);
        if (!(res_2 == 0u)) {
            botw::abi::call<void>(0x03277fccu, self, 0u);
            botw::abi::call<void>(0x032785e8u, self);
        }
    } else {
        botw::abi::call<void>(0x03277a88u, self);
        fieldAt<u8>(self, 0x21u) = static_cast<u8>(0u);
        const u32 res_3 = botw::abi::call<u32>(0x03277f04u, self);
        if (!(res_3 == 0u)) {
            botw::abi::call<void>(0x03277fccu, self, 0u);
            botw::abi::call<void>(0x032785e8u, self);
        }
    }
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029da30u;
        ptr_val_5 = tmp_4;
    }
    if (ptr_val_5 == nullptr) {
        fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(self, 0x24u) = 0xffffffffu;
        return;
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u, 0x104864bcu);
        if (res_6 == 0u) {
            fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
            fieldAt<be<u32>>(self, 0x24u) = 0xffffffffu;
            return;
        } else {
            fieldAt<be<u32>>(self, 0x24u) = 0xffffffffu;
            if (ptr_val_5 != nullptr) {
                const u32 res_7 = virtualCall<u32>(ptr_val_5, 0xe8u, 156u);
                if (!(res_7 == 0u)) {
                    fieldAt<be<u32>>(self, 0x24u) = 0u;
                }
            } else {
            }
            fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
            return;
        }
    }
}

void calc_PriestBossEyeBeamThird_0281a6c8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    botw::abi::call<void>(0x02815b88u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
        rodataStr<0x1013dc14u>("\347\205\247\346\272\226");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x1013dc24u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    if (val_4 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x1013dc1cu;
        const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
        if (!(res_5 == 0u)) {
            auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x70u));
            const f32 ftmp_8 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
            const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_11);
            const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x224u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_10;
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_13);
            const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
            const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_15;
            fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_16;
            fieldAt<be<f32>>(tmp_7, 0x0u) = static_cast<f32>(ftmp_17);
            const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
            fieldAt<be<f32>>(tmp_7, 0x4u) = static_cast<f32>(ftmp_19);
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
            fieldAt<be<f32>>(tmp_7, 0x8u) = static_cast<f32>(ftmp_21);
        }
        return;
    } else {
        botw::abi::call<void>(
            0x0281a00cu, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)),
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)));
        return;
    }
}

bool isFinishedPlayerSwim_02d2c41c(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101e203cu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 != 0u) {
        return false;
    } else {
        if (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x8dcu)) >>
              1u) &
             0x1u) != 0u) {
            const u32 res_2 =
                botw::abi::call<u32>(0x02d82148u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
            if (res_2 == 0u) {
                return false;
            } else {
                return true;
            }
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x037966a8u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
            if (res_3 != 0u) {
                botw::abi::call<void>(0x0344c0b8u, res_3,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1afcu))) >
                    static_cast<f64>(
                        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) +
                                             static_cast<f64>(1.39999998f))) +
                                         static_cast<f64>(0.0500000007f)))) {
                    return false;
                } else {
                    if (static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1afcu))) <
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x123cu)))) {
                        return true;
                    } else {
                        const u32 res_4 = botw::abi::call<u32>(
                            0x02d82148u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
                        if (res_4 == 0u) {
                            return false;
                        } else {
                            const u32 res_5 = botw::abi::call<u32>(
                                0x02da1f18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                            if (res_5 == 0u) {
                                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1afcu))) <
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x123cu))) +
                                          static_cast<f64>(1.39999998f))))) {
                                    return false;
                                } else {
                                    return true;
                                }
                            } else {
                                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1ae4u))) ==
                                      static_cast<f64>(0.0f))) {
                                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1afcu))) <
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                  0x123cu))) +
                                              static_cast<f64>(1.39999998f))))) {
                                        return false;
                                    } else {
                                        return true;
                                    }
                                } else {
                                    return false;
                                }
                            }
                        }
                    }
                }
            } else {
                if (!(static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1afcu))) <
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x123cu))))) {
                    const u32 res_6 =
                        botw::abi::call<u32>(0x02d82148u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
                    if (res_6 == 0u) {
                        return false;
                    } else {
                        const u32 res_7 = botw::abi::call<u32>(
                            0x02da1f18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        if (res_7 == 0u) {
                            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1afcu))) <
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x123cu))) +
                                      static_cast<f64>(1.39999998f))))) {
                                return false;
                            } else {
                                return true;
                            }
                        } else {
                            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1ae4u))) ==
                                  static_cast<f64>(0.0f))) {
                                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1afcu))) <
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x123cu))) +
                                          static_cast<f64>(1.39999998f))))) {
                                    return false;
                                } else {
                                    return true;
                                }
                            } else {
                                return false;
                            }
                        }
                    }
                } else {
                    return true;
                }
            }
        }
    }
}

void enter_LandHumEnemyFindPlayer_026f7c30(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<u8>(self, 0x118u) = static_cast<u8>(0u);
    if (static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) != 0u) {
        fieldAt<be<f32>>(self, 0x110u) = static_cast<f32>(1.0f);
        const u32 target = virtualCall<u32>(self, 0xcu, 52u);
        const u32 res_5 = botw::abi::call<u32>(0x0294fcecu, tmp_1, target);
        fieldAt<u8>(self, 0x119u) = static_cast<u8>(res_5);
        const u32 res_6 = botw::abi::call<u32>(0x026f7280u, self);
        if (res_6 != 0u) {
            const u32 res_7 =
                botw::abi::call<u32>(0x033969b8u, (reinterpret_cast<u8*>(self) + 0x104u));
            botw::abi::call<void>(0x02591abcu, self);
            if (res_7 == 0u) {
                botw::abi::call<void>(0x026f7b54u, self);
                return;
            } else {
                botw::abi::call<void>(0x026f7a78u, self);
                return;
            }
        } else {
            botw::abi::call<void>(0x02592a30u, self, params);
            return;
        }
    } else {
        const u32 res_8 =
            botw::abi::call<u32>(0x0294e62cu, tmp_1,
                                 static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0xe4u)), 0x0u))));
        if (res_8 == 0u) {
            fieldAt<be<f32>>(self, 0x110u) = static_cast<f32>(0.0f);
            const u32 target = virtualCall<u32>(self, 0xcu, 52u);
            const u32 res_11 = botw::abi::call<u32>(0x0294fcecu, tmp_1, target);
            fieldAt<u8>(self, 0x119u) = static_cast<u8>(res_11);
            const u32 res_12 = botw::abi::call<u32>(0x026f7280u, self);
            if (res_12 == 0u) {
                botw::abi::call<void>(0x02592a30u, self, params);
                return;
            } else {
                const u32 res_13 =
                    botw::abi::call<u32>(0x033969b8u, (reinterpret_cast<u8*>(self) + 0x104u));
                botw::abi::call<void>(0x02591abcu, self);
                if (res_13 == 0u) {
                    botw::abi::call<void>(0x026f7b54u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x026f7a78u, self);
                    return;
                }
            }
        } else {
            fieldAt<be<f32>>(self, 0x110u) = static_cast<f32>(1.0f);
            const u32 target = virtualCall<u32>(self, 0xcu, 52u);
            const u32 res_16 = botw::abi::call<u32>(0x0294fcecu, tmp_1, target);
            fieldAt<u8>(self, 0x119u) = static_cast<u8>(res_16);
            const u32 res_17 = botw::abi::call<u32>(0x026f7280u, self);
            if (res_17 != 0u) {
                const u32 res_18 =
                    botw::abi::call<u32>(0x033969b8u, (reinterpret_cast<u8*>(self) + 0x104u));
                botw::abi::call<void>(0x02591abcu, self);
                if (res_18 == 0u) {
                    botw::abi::call<void>(0x026f7b54u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x026f7a78u, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x02592a30u, self, params);
                return;
            }
        }
    }
}

void calc_WindGenerator_0297bbb8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const u32 res_3 =
        botw::abi::call<u32>(0x0339a0e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_3 == 0u) {
        return;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172fa8u;
        const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_9 = 0u;
        if (!(res_4 == 0u)) {
            const bool flag_5 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            u32 val_8 = 0u;
            if (!(!flag_5)) {
                const u32 res_6 = botw::abi::call<u32>(
                    0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                u32 val_7 = 0u;
                if (!(res_6 == 0u)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        }
        if (val_9 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x10172fb0u>("\351\242\250\345\210\266\345\276\241");
            const u32 res_10 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_13 = 0u;
            if (!(res_10 == 0u)) {
                const bool flag_11 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                u32 val_12 = 0u;
                if (!(!flag_11)) {
                    val_12 = 1u;
                }
                val_13 = val_12;
            }
            if (!(val_13 == 0u)) {
                virtualCall<void>(self, 0xcu, 33u);
            }
            return;
        } else {
            virtualCall<void>(self, 0xcu, 34u);
            return;
        }
    }
}

void leave_AssassinMiddleDlcGrabAdapter_024ff6fc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    botw::abi::call<void>(0x02918e64u);
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) != 0u)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1046d5b0u>()) == 0u)) {
                    botw::abi::call<void>(0x032002d4u,
                                          static_cast<u32>(botw::global_at<be<u32>, 0x1046d5b0u>()),
                                          1u, 0x104cda1cu);
                }
            }
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
            auto* ptr_res_3 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                       static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)),
                                       static_cast<u32>(fieldAt<u8>(tmp_1, 0x8u)));
            if (!(ptr_res_3 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d0df0u;
                }
                const u32 res_6 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_7 = ptr_res_3;
                if (!(res_6 != 0u)) {
                    ptr_val_7 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
            }
            if (res_2 == 0u) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) != 0u)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1046d5b0u>()) == 0u)) {
                        botw::abi::call<void>(
                            0x032002d4u, static_cast<u32>(botw::global_at<be<u32>, 0x1046d5b0u>()),
                            1u, 0x104cda1cu);
                    }
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_2);
                if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1046d5b0u>()) == 0u)) {
                        botw::abi::call<void>(
                            0x032002d4u, static_cast<u32>(botw::global_at<be<u32>, 0x1046d5b0u>()),
                            1u, 0x104cda1cu);
                    }
                } else {
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    }
    return;
}

void enter_NPCTalkBalloon_027c98ec(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<u8>(self, 0x34u) = static_cast<u8>(0u);
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    const f32 ftmp_4 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)))) *
        static_cast<f64>(30.0f));
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(-1.0f);
    const u32 tmp_7 = (static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0x0u)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_7;
    const f64 ftmp_8 =
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263a00u>("");
    fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(static_cast<f32>(ftmp_8));
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(static_cast<f32>(ftmp_8));
    fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x50u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    void* ptr_val_13 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486a90u>()) != 0u)) {
        auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486a90u>() = 1u;
        botw::global_at<be<u32>, 0x10486a94u>() = 0x10132338u;
        ptr_val_13 = tmp_11;
    }
    if (!(ptr_val_13 == nullptr)) {
        const u32 res_14 = virtualCall<u32>(ptr_val_13, 0xe8u, 0u, 0x10486a94u);
        if (!(res_14 == 0u)) {
            if (!(ptr_val_13 == nullptr)) {
                botw::abi::call<void>(0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x50u),
                                      (reinterpret_cast<u8*>(ptr_val_13) + 0x898u));
            }
        }
    }
    botw::abi::call<void>(0x027c96f8u, self);
    return;
}

void calc_BasicStatusRoot_032714f8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const u32 res_2 =
        botw::abi::call<u32>(0x0339a280u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_2 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1029c708u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_3 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1029c700u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (!((res_4 ^ 0x1u) == 0u)) {
                botw::abi::call<void>(0x03271464u, self);
            }
        } else {
            const bool flag_5 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_5) {
                botw::abi::call<void>(0x03271464u, self);
            } else {
                const bool flag_6 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (flag_6) {
                    botw::abi::call<void>(0x03271464u, self);
                } else {
                }
            }
        }
        return;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1029c6f8u;
        const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if ((res_7 ^ 0x1u) == 0u) {
            return;
        } else {
            botw::abi::call<void>(0x03271444u, self);
            return;
        }
    }
}

void calc_SignalFlowchartRootAI_032756f0(ksys::act::ai::Ai* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 == 0u) {
        botw::abi::call<void>(0x03274cd8u, self, 0x0u);
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) != 0u)) {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        }
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x1f0u)) != 0u) {
            if (static_cast<u32>(fieldAt<u8>(self, 0x1edu)) == 0u) {
                u32 val_3 = 0u;
                if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1e8u)) == 0u)) {
                    u32 val_2 = 0u;
                    if (!(static_cast<u32>(fieldAt<u8>(self, 0x1ecu)) != 0u)) {
                        val_2 = 1u;
                    }
                    val_3 = val_2;
                }
                if ((val_3 & 0xffu) == 0u) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) != 0u)) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                } else {
                    fieldAt<u8>(self, 0x1ecu) = static_cast<u8>(1u);
                    if (static_cast<u32>(fieldAt<u8>(self, 0x1edu)) == 0u) {
                        botw::abi::call<void>(0x03c5be5cu);
                        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) != 0u)) {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        }
                    } else {
                        botw::abi::call<void>(0x03c5b4d4u, (reinterpret_cast<u8*>(self) + 0x1d4u));
                        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) != 0u)) {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        }
                    }
                }
            } else {
                u32 val_8 = 0u;
                if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1dcu)) == 0u)) {
                    u32 val_7 = 0u;
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x1e0u))) < 0)) {
                        u32 val_6 = 0u;
                        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1e8u)) == 0u)) {
                            u32 val_5 = 0u;
                            if (!(static_cast<u32>(fieldAt<u8>(self, 0x1ecu)) != 0u)) {
                                val_5 = 1u;
                            }
                            val_6 = val_5;
                        }
                        val_7 = val_6;
                    }
                    val_8 = val_7;
                }
                if ((val_8 & 0xffu) != 0u) {
                    fieldAt<u8>(self, 0x1ecu) = static_cast<u8>(1u);
                    if (static_cast<u32>(fieldAt<u8>(self, 0x1edu)) == 0u) {
                        botw::abi::call<void>(0x03c5be5cu);
                        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) != 0u)) {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        }
                    } else {
                        botw::abi::call<void>(0x03c5b4d4u, (reinterpret_cast<u8*>(self) + 0x1d4u));
                        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) != 0u)) {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        }
                    }
                } else {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) != 0u)) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                }
            }
        } else {
            botw::abi::call<void>(0x03c6048cu, (reinterpret_cast<u8*>(self) + 0x38u), 0x0u);
            fieldAt<u8>(self, 0x1f0u) = static_cast<u8>(1u);
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) != 0u)) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            }
        }
    }
    return;
}

void leave_AssassinBossRootBase_024f68d4(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025e83d8u, self);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100cf1d0u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_2, 0xa18u) = 1u;
            }
        }
    }
    botw::abi::call<void>(0x024f68c4u, self);
    const u32 res_4 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_4 == 0u) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
              0u)) {
            const u32 tmp_5 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
            botw::abi::call<void>(
                0x02b73b54u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                static_cast<f32>(0.0f));
            botw::abi::call<void>(0x02b745b4u, tmp_5, static_cast<f32>(0.0f));
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u)) == 0u)) {
            botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(self) + 0x19cu));
        }
    } else {
        botw::abi::call<void>(0x02b73a54u, res_4, static_cast<f32>(0.0f));
        botw::abi::call<void>(0x02b744a0u, res_4, static_cast<f32>(0.0f));
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u)) == 0u)) {
            botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(self) + 0x19cu));
        }
    }
    return;
}

void leave_WolfLinkChainAttack_029903fc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)) == 0u)) {
        botw::abi::call<void>(0x024b8204u, static_cast<u32>(fieldAt<be<u32>>(self, 0x84u)));
    }
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x84u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x1014u)) &
         0xfffffdffu);
    fieldAt<be<u16>>(tmp_1, 0x1014u) = static_cast<u16>(tmp_2);
    const u32 res_3 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_3 == 0u)) {
        botw::abi::call<void>(0x0344bafcu, res_3);
        botw::abi::call<void>(0x0344eb70u, res_3, static_cast<f32>(1.0f));
    }
    auto* ptr_res_4 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 131u);
    fieldAt<be<f32>>(ptr_res_4, 0xdcu) = static_cast<f32>(1.0f);
    const u32 tmp_5 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_5 ^ 0x80000000u);
    const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) ^ 0x80000000u);
    const f32 ftmp_11 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_6;
    if (!(static_cast<f64>(static_cast<f32>(
              (-((static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(100.0f) / static_cast<f64>(ftmp_11))) *
                  static_cast<f64>(static_cast<f32>(
                      (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                       static_cast<f64>(4503601774854144.0))))) -
                 static_cast<f64>(static_cast<f32>(
                     fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x1004u))))))) <
          static_cast<f64>(0.0f))) {
        f32 fval_13 = static_cast<f32>(
            (-((static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(100.0f) / static_cast<f64>(ftmp_11))) *
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0))))) -
               static_cast<f64>(static_cast<f32>(
                   fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x1004u))))));
        if (!(!(static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(static_cast<f64>(100.0f) /
                                                          static_cast<f64>(ftmp_11))) *
                        static_cast<f64>(
                            static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(4503601774854144.0))))) -
                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                           rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x1004u))))))) >
                static_cast<f64>(100.0f)))) {
            fval_13 = 100.0f;
        }
        auto* tmp_14 = rawPtr(fieldAt<gptr<void>>(self, 0x84u));
        fieldAt<be<f32>>(tmp_14, 0x1004u) = static_cast<f32>(fval_13);
    } else {
        auto* tmp_19 = rawPtr(fieldAt<gptr<void>>(self, 0x84u));
        fieldAt<be<f32>>(tmp_19, 0x1004u) = static_cast<f32>(0.0f);
    }
    return;
}

bool isFinishedCloseSmallAttack_0254ed1c(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    u32 val_7 = 1u;
    if (!((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u)) {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 34u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_1;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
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
    u32 val_14 = 1u;
    if (!((val_7 & 0xffu) != 0u)) {
        const u32 res_8 = virtualCall<u32>(self, 0xcu, 34u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_8;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        const u32 res_9 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_13 = 0u;
        if (res_9 == 0u) {
            val_13 = 0u;
        } else {
            auto* child_10 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_11 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_10));
            u32 val_12 = 1u;
            if (!(flag_11)) {
                val_12 = 0u;
            }
            val_13 = val_12;
        }
        val_14 = val_13;
    }
    return ((val_14 & 0xffu) != 0u);
}

void leave_AncientNecklaceBall_024cd45c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100c9258u>("\345\220\212\343\202\213\343\201\231");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 == 0u)) {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10486440u>() = 1u;
            botw::global_at<be<u32>, 0x104864a4u>() = 0x100c9174u;
            ptr_val_4 = tmp_3;
        }
        if (!(ptr_val_4 == nullptr)) {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104864a4u);
            if (!(res_5 == 0u)) {
                if (!(ptr_val_4 == nullptr)) {
                    virtualCall<void>(ptr_val_4, 0xe8u, 174u, 0x10549dd0u, 0u, 0u, 0u, 0u);
                    virtualCall<void>(ptr_val_4, 0xe8u, 198u);
                    botw::abi::call<void>(0x024ccde0u, self, 1u);
                }
            }
        }
    }
    botw::abi::call<void>(0x027e9030u, self);
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xa4u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        botw::abi::call<void>(0x02e1cb18u, 0u, (reinterpret_cast<u8*>(self) + 0xa4u), 0x0u);
    }
    return;
}

void enter_ChuchuNavMoveTarget_02543b34(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02782028u, self);
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x26cu)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    if (!(!(static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)))) *
                static_cast<f64>(0.5f))) > static_cast<f64>(0.0f)))) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x26cu));
        const f32 ftmp_8 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(0.5f));
        fieldAt<be<f32>>(self, 0x2f4u) = static_cast<f32>(ftmp_8);
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_10 ^ 0x80000000u);
    }
    if (static_cast<f64>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)))) > static_cast<f64>(0.0f)) {
        const f32 ftmp_11 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x2f8u) = static_cast<f32>(ftmp_11);
        fieldAt<be<f32>>(self, 0x2e8u) = static_cast<f32>(ftmp_11);
        fieldAt<be<f32>>(self, 0x2f0u) = static_cast<f32>(0.0f);
        fieldAt<u8>(self, 0x2fcu) = static_cast<u8>(0u);
        fieldAt<be<f32>>(self, 0x304u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x308u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x310u) = static_cast<f32>(-3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x314u) = static_cast<f32>(-3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x300u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x30cu) = static_cast<f32>(-3.40282347e+38f);
        fieldAt<be<u32>>(self, 0x2ecu) = 0u;
    } else {
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(self, 0x2f8u));
        fieldAt<u8>(self, 0x2fcu) = static_cast<u8>(0u);
        fieldAt<be<f32>>(self, 0x2e8u) = static_cast<f32>(ftmp_13);
        fieldAt<be<f32>>(self, 0x2f0u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(self, 0x304u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<u32>>(self, 0x2ecu) = 0u;
        fieldAt<be<f32>>(self, 0x308u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x310u) = static_cast<f32>(-3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x300u) = static_cast<f32>(3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x30cu) = static_cast<f32>(-3.40282347e+38f);
        fieldAt<be<f32>>(self, 0x314u) = static_cast<f32>(-3.40282347e+38f);
    }
    return;
}

void calc_DungeonRotateTag4WaterApp_02588bec(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const u32 res_2 = botw::abi::call<u32>(0x03079a24u, 0x17u);
    if (res_2 == 0u) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (flag_3) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x100e5fa0u>("\345\233\236\350\273\242");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (!(res_4 == 0u)) {
                botw::abi::call<void>(0x02588af8u, self);
            }
        } else {
            const bool flag_5 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_5)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100e5fa0u>("\345\233\236\350\273\242");
                const u32 res_6 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (!(res_6 == 0u)) {
                    botw::abi::call<void>(0x02588af8u, self);
                }
            }
        }
        return;
    } else {
        const u32 res_7 = botw::abi::call<u32>(0x0307b7f4u);
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) == res_7) {
            const bool flag_8 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_8) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100e5fa0u>("\345\233\236\350\273\242");
                const u32 res_9 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (!(res_9 == 0u)) {
                    botw::abi::call<void>(0x02588af8u, self);
                }
            } else {
                const bool flag_10 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!(!flag_10)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100e5fa0u>("\345\233\236\350\273\242");
                    const u32 res_11 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (!(res_11 == 0u)) {
                        botw::abi::call<void>(0x02588af8u, self);
                    }
                }
            }
            return;
        } else {
            botw::abi::call<void>(0x0258898cu, self);
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x100e5fa0u>("\345\233\236\350\273\242");
            const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if ((res_12 ^ 0x1u) == 0u) {
                return;
            } else {
                botw::abi::call<void>(0x02588bdcu, self);
                return;
            }
        }
    }
}

void calc_EnemyConfuse_0259e08c(ksys::act::ai::Ai* self) {
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) >
            static_cast<f64>(0.0f)))) {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x24u),
                              static_cast<f32>(-1.0f));
    }
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (flag_3) {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        }
    } else {
        const bool flag_4 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_4) {
            const bool flag_5 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_5)) {
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) >
                      static_cast<f64>(0.0f))) {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                }
            }
            return;
        } else {
            const bool flag_6 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_6) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void calc_GolemNormal_0265b6d0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    botw::abi::call<void>(0x025c6a20u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10102610u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_8 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x10102634u>("\346\224\273\346\222\203\345\217\215\345\277\234");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_7 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x10102608u>("\346\200\222\343\202\212");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_6 = 1u;
            if (!(res_3 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                    rodataStr<0x10102628u>("\350\246\213\345\244\261\343\201\204");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                u32 val_5 = 1u;
                if (!(res_4 != 0u)) {
                    val_5 = 0u;
                }
                val_6 = val_5;
            }
            val_7 = val_6;
        }
        val_8 = val_7;
    }
    if (val_8 == 0u) {
        botw::abi::call<void>(0x0265b5c0u, self);
        return;
    } else {
        const u32 res_9 = botw::abi::call<u32>(0x0265b5b8u, self);
        if (res_9 != 0u) {
            botw::abi::call<void>(0x0265b5c0u, self);
            return;
        } else {
            botw::abi::call<void>(0x0265b648u, self);
            return;
        }
    }
}

void calc_GuardianMiniBeam_02682a30(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_9 = 0u;
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10108a48u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_3 == 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        const bool flag_5 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_8 = 0u;
        if (!(!flag_5)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10108a48u;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_7 = 0u;
            if (!(res_6 == 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10108a54u;
        const u32 res_10 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (!(res_10 == 0u)) {
            botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
        }
        return;
    } else {
        virtualCall<void>(self, 0xcu, 33u);
        return;
    }
}

void enter_NavMeshTurnAwayFromHitPos_0277dcb0(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u, params);
    if (ptr_res_1 != nullptr) {
        if (!(!(static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549dd0u>())) ==
                static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549dd0u>()))))) {
            if (!(!(static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549dd4u>())) ==
                    static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549dd4u>()))))) {
                if (!(!(static_cast<f64>(
                            static_cast<f32>(botw::global_at<be<f32>, 0x10549dd8u>())) ==
                        static_cast<f64>(
                            static_cast<f32>(botw::global_at<be<f32>, 0x10549dd8u>()))))) {
                    const f32 ftmp_2 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dd0u>());
                    const f32 ftmp_4 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dd4u>());
                    const f32 ftmp_6 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dd8u>());
                    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(ptr_res_1) + 0x198u));
                    fieldAt<be<f32>>(ptr_res_1, 0x23cu) = static_cast<f32>(ftmp_4);
                    fieldAt<be<f32>>(ptr_res_1, 0x240u) = static_cast<f32>(ftmp_6);
                    fieldAt<be<f32>>(ptr_res_1, 0x238u) = static_cast<f32>(ftmp_2);
                    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(ptr_res_1) + 0x198u));
                }
            }
        }
        botw::abi::call<void>(0x0277d6b8u, self);
        botw::abi::call<void>(0x0277dc08u, self);
        return;
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void calc_SunazarashiTowing_0290a1f0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10161440u>("\347\211\275\345\274\225\351\226\213\345\247\213");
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
    if (val_5 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x10161440u>("\347\211\275\345\274\225\351\226\213\345\247\213");
        const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_11 = 0u;
        if (!(res_6 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10161450u;
            const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_10 = 0u;
            if (!(res_7 != 0u)) {
                const bool flag_8 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                u32 val_9 = 0u;
                if (!(!flag_8)) {
                    val_9 = 1u;
                }
                val_10 = val_9;
            }
            val_11 = val_10;
        }
        if (!(val_11 == 0u)) {
            botw::abi::call<void>(0x0290a1e0u, self);
        }
        return;
    } else {
        botw::abi::call<void>(0x0290a0bcu, self);
        return;
    }
}

void enter_LynelRodeo_027509e8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x80000000u);
    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_4 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    fieldAt<be<u32>>(tmp_3, 0x364u) = tmp_4;
    void* ptr_val_8 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10123eb8u;
        ptr_val_8 = tmp_6;
    }
    if (!(ptr_val_8 == nullptr)) {
        const u32 res_9 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u, 0x104867b8u);
        if (!(res_9 == 0u)) {
            if (!(ptr_val_8 == nullptr)) {
                const u32 tmp_10 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0xa0cu)) | 0x2u);
                fieldAt<be<u32>>(ptr_val_8, 0xa0cu) = tmp_10;
            }
        }
    }
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    const u32 res_11 = botw::abi::call<u32>(0x02b62ba8u);
    const u32 res_12 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
    const u32 res_13 = botw::abi::call<u32>(0x030e3b74u, local_buf.ptr());
    botw::abi::call<void>(0x0294e1d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_11,
                          res_12, res_13);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10123ec8u>("\346\232\264\343\202\214\343\202\213"), nullptr);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void leave_SiteBossSwordApproachRoot_028dab84(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02c1a484u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02950904u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015a134u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                if (!(((static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xea4u)) >> 1u) & 0x1u) ==
                      0u)) {
                    if (!(((static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xea4u)) >> 2u) & 0x1u) ==
                          0u)) {
                        botw::abi::call<void>(0x02488680u, ptr_val_4,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    }
                }
            }
        }
    }
    const u32 res_6 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_6 == 0u)) {
        botw::abi::call<void>(0x0344ae90u, res_6, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res_6, 0x10549dd0u);
    }
    auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1015a1a4u>("LockOn");
    const u32 res_8 = botw::abi::call<u32>(
        0x03171cd8u, static_cast<u32>(fieldAt<be<u32>>(tmp_7, 0x3d0u)), local_buf.ptr());
    if (!(res_8 == 0u)) {
        botw::abi::call<void>(0x031707ccu, res_8);
    }
    return;
}

void calc_PreyStun_027fe254(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_3) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10139d7cu;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (!(res_4 == 0u)) {
                if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) >
                        static_cast<f64>(1.1920929e-07f)))) {
                    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x24u));
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) >
                          static_cast<f64>(1.1920929e-07f))) {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x10139d74u>("\345\276\251\345\270\260"),
                                         nullptr);
                    }
                }
            }
            return;
        } else {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        }
    }
}

void loadParams_ChuchuRoot_02545230(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x025e83dcu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100db110u>("SubASSlot");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x130u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100db11cu>("ChemicalScaleTime");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x134u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100db130u;
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x138u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100db144u;
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x13cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100db100u;
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x140u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100db158u>("ChemicalFieldKey");
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x148u),
                          local_buf.ptr());
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100db108u;
    botw::abi::call<void>(0x0315be34u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x390u)),
                          (reinterpret_cast<u8*>(self) + 0x150u), local_buf.ptr());
    return;
}

void enter_EnemyNoticeLimit_025ce748(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 == 0u) {
        botw::abi::call<void>(0x025ce698u, self);
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<u8>(local_buf.ptr(), 0x1cu) = static_cast<u8>(0u);
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
        botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), tmp_2,
                              0x0u);
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_4 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_9;
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_6;
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_12;
        const u32 res_13 = botw::abi::call<u32>(0x0294e940u, tmp_3);
        const f32 fres_14 = botw::abi::call<f32>(
            0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), res_13);
        auto* tmp_15 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
        const u32 tmp_16 = static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>());
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(fres_14);
        const u32 res_17 = botw::abi::call<u32>(0x02a264fcu, (tmp_16 + 0x3d0u),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                                static_cast<u32>(fieldAt<be<u32>>(tmp_15, 0x0u)));
        if (res_17 == 0u) {
            botw::abi::call<void>(0x025ce698u, self);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            return;
        } else {
            botw::abi::call<void>(0x025ce5e8u, self);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            return;
        }
    }
}

void enter_BackAttackEnemyBattle_025088b4(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100d28dcu;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (res_3 == 0u) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            if (ptr_val_2 != nullptr) {
                const u32 res_4 = botw::abi::call<u32>(0x02508744u, self);
                if (res_4 == 0u) {
                    botw::abi::call<void>(0x02596638u, self, params);
                    return;
                } else {
                    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                                       0x2000000u);
                    fieldAt<be<u32>>(tmp_5, 0x364u) = tmp_6;
                    auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                                       0xfeffffffu);
                    fieldAt<be<u32>>(tmp_7, 0x364u) = tmp_8;
                    botw::abi::call<void>(0x025087f4u, self);
                    return;
                }
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

bool init_FishGoToAndNibble_0260b040(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 =
        botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x100f6410u>("Body"), rodataStr<0x100f6458u>("FoodMover"));
    fieldAt<be<u32>>(self, 0x88u) = res_1;
    if (res_1 != 0u) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x34cu));
        fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x350u));
        fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x354u));
        fieldAt<be<f32>>(self, 0x74u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x358u));
        fieldAt<be<f32>>(self, 0x78u) = static_cast<f32>(ftmp_9);
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x35cu));
        fieldAt<be<f32>>(self, 0x7cu) = static_cast<f32>(ftmp_11);
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x360u));
        const f32 ftmp_15 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x360u))) -
                             static_cast<f64>(ftmp_7));
        fieldAt<be<f32>>(self, 0x80u) = static_cast<f32>(ftmp_13);
        const f32 ftmp_17 = static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_3) +
                                                                   static_cast<f64>(ftmp_9))) *
                                 static_cast<f64>(0.5f))) -
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(ftmp_9) - static_cast<f64>(ftmp_3))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x274u))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_21 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x27cu))) *
                             static_cast<f64>(0.5f));
        const f32 ftmp_23 = static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_3) +
                                                                   static_cast<f64>(ftmp_9))) *
                                 static_cast<f64>(0.5f))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(ftmp_9) - static_cast<f64>(ftmp_3))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x274u))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_25 = static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_5) +
                                                                   static_cast<f64>(ftmp_11))) *
                                 static_cast<f64>(0.5f))) -
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_5))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x278u))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_27 = static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_5))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x278u))) *
                static_cast<f64>(0.5f))));
        fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(ftmp_25);
        fieldAt<be<f32>>(self, 0x78u) = static_cast<f32>(ftmp_23);
        fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_17);
        fieldAt<be<f32>>(self, 0x7cu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_5) +
                                                                   static_cast<f64>(ftmp_11))) *
                                 static_cast<f64>(0.5f))) +
                             static_cast<f64>(ftmp_27)));
        fieldAt<be<f32>>(self, 0x74u) = static_cast<f32>(static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) +
                                                                   static_cast<f64>(ftmp_13))) *
                                 static_cast<f64>(0.5f))) -
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_21)))));
        fieldAt<be<f32>>(self, 0x80u) = static_cast<f32>(static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) +
                                                                   static_cast<f64>(ftmp_13))) *
                                 static_cast<f64>(0.5f))) +
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_21)))));
        return true;
    } else {
        return false;
    }
}

void enter_LOSFurthestHitPointFinder_02731b04(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_14);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_10;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_16;
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_13;
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(self, 0x28u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_6) + static_cast<f64>(ftmp_17)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_6) + static_cast<f64>(ftmp_17)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_19) + static_cast<f64>(ftmp_21)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_20) + static_cast<f64>(ftmp_22)));
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_25);
    fieldAt<be<f32>>(self, 0x20u) = static_cast<f32>(ftmp_23);
    botw::abi::call<void>(0x02731790u, self, (reinterpret_cast<u8*>(self) + 0x20u));
    const u32 res_27 = botw::abi::call<u32>(0x02731984u, self);
    if (res_27 == 0u) {
        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_28);
        const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_30);
        fieldAt<be<f32>>(self, 0x20u) = static_cast<f32>(ftmp_32);
        botw::abi::call<void>(0x02731a5cu, self);
        const u32 tmp_34 = static_cast<u32>(fieldAt<u8>(self, 0x3cu));
        fieldAt<u8>(self, 0x3du) = static_cast<u8>(0u);
        fieldAt<u8>(self, 0x3cu) = static_cast<u8>((tmp_34 + 0x1u));
        return;
    } else {
        botw::abi::call<void>(0x02731a5cu, self);
        fieldAt<u8>(self, 0x3du) = static_cast<u8>(1u);
        return;
    }
}

void enter_BowEquiped_02524174(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    void* ptr_val_8 = nullptr;
    if (res_1 == 0u) {
        botw::abi::call<void>(0x02524160u, self);
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10486440u>() = 1u;
            botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
            ptr_val_4 = tmp_3;
        }
        ptr_val_8 = ptr_val_4;
    } else {
        botw::abi::call<void>(0x02524104u, self);
        void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
            auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10486440u>() = 1u;
            botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
            ptr_val_7 = tmp_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (ptr_val_8 == nullptr) {
        fieldAt<u8>(self, 0x29u) = static_cast<u8>(0u);
        return;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u, 0x104864a4u);
        if (res_9 == 0u) {
            fieldAt<u8>(self, 0x29u) = static_cast<u8>(0u);
            return;
        } else {
            u32 val_12 = 0u;
            if (!(ptr_val_8 == nullptr)) {
                const u32 res_10 = virtualCall<u32>(ptr_val_8, 0xe8u, 152u);
                u32 val_11 = 0u;
                if (!(res_10 == 0u)) {
                    val_11 = 1u;
                }
                val_12 = val_11;
            }
            fieldAt<u8>(self, 0x29u) = static_cast<u8>(val_12);
            return;
        }
    }
}

void enter_CollaborationShootingStarRoot_0254fa40(ksys::act::ai::Ai* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x03638aacu, (reinterpret_cast<u8*>(self) + 0x24u));
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x036397a0u, res_1);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    const char* child_name_5 =
        rodataStr<0x100dd034u>("\351\243\233\343\202\223\343\201\247\343\201\204\343\201\217");
    if (!((val_4 & 0xffu) == 0u)) {
        child_name_5 = rodataStr<0x100dd044u>(
            "\345\205\211\343\201\256\346\237\261\343\202\222\345\207\272\343\201\231");
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_5, nullptr);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    if (!((val_4 & 0xffu) != 0u)) {
        const u32 res_6 = botw::abi::call<u32>(0x02d41c94u, local_buf.ptr());
        if (!(res_6 == 0u)) {
            const u32 res_7 = botw::abi::call<u32>(0x030e2934u, local_buf.ptr());
            u32 val_10 = 0u;
            if (!(res_7 == 0u)) {
                const u32 res_8 = botw::abi::call<u32>(0x02d3f130u, local_buf.ptr());
                u32 val_9 = 0u;
                if (!(res_8 == 0u)) {
                    val_9 = 1u;
                }
                val_10 = val_9;
            }
            const u32 res_11 = botw::abi::call<u32>(0x02d3ef30u, local_buf.ptr());
            if (!(((val_10 & 0xffu) | res_11) == 0u)) {
                if (!(res_1 == 0u)) {
                    botw::abi::call<void>(0x036399dcu, res_1);
                }
                botw::abi::call<void>(0x0254fa04u, self);
            }
        }
    }
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

bool isFinishedGanonThrowActorRoot_02647618(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff090u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x100ff080u>("\345\274\276\346\266\210\343\201\210\345\276\205\343\201\241");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_2 == 0u) {
            return false;
        } else {
            const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
            if (res_3 == 0u) {
                return false;
            } else {
                return true;
            }
        }
    } else {
        auto* child_4 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_5 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
        if (flag_5) {
            if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) ==
                0u) {
                return true;
            } else {
                return false;
            }
        } else {
            const bool flag_6 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_4));
            if (!flag_6) {
                return false;
            } else {
                if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) ==
                    0u) {
                    return true;
                } else {
                    return false;
                }
            }
        }
    }
}

void enter_SandwormFindTarget_02882d14(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;

    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_4 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(self, 0x3cu) = tmp_1;
    fieldAt<be<u32>>(self, 0x38u) = tmp_4;
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    auto* ptr_res_9 = botw::abi::call<void*>(0x0294e940u, tmp_2);
    if (static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_9, 0x0u))) -
                  static_cast<f64>(ftmp_5))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_9, 0x0u))) -
                  static_cast<f64>(ftmp_5)))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_9, 0x8u))) -
                     static_cast<f64>(ftmp_7))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_9, 0x8u))) -
                     static_cast<f64>(ftmp_7)))))))) >
        static_cast<f64>(static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))) *
                                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) {
        botw::abi::call<void>(0x028828b8u, self);
        botw::abi::call<void>(0x02c1a75cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    } else {
        const u32 res_10 = botw::abi::call<u32>(0x0288280cu, self);
        if (res_10 != 0u) {
            const u32 res_11 = botw::abi::call<u32>(0x02882a38u, self);
            if (res_11 == 0u) {
                botw::abi::call<void>(0x02882c4cu, self);
                botw::abi::call<void>(0x02c1a75cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            } else {
                botw::abi::call<void>(0x02882b84u, self);
                botw::abi::call<void>(0x02c1a75cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            }
        } else {
            botw::abi::call<void>(0x028828b8u, self);
            botw::abi::call<void>(0x02c1a75cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
    }
    return;
}

void enter_SeqTimeredTwoAction_0289750c(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 33u, params);
    fieldAt<u8>(self, 0x44u) = static_cast<u8>((((0u - res_1) & ~res_1) >> 31u));
    const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_3 ^ 0x80000000u);
    const f32 ftmp_7 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_7);
    fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_7);
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(-1.0f);
    const u32 res_9 = virtualCall<u32>(self, 0xcu, 35u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_9 ^ 0x80000000u);
    const f32 ftmp_10 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_10);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_10);
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(-1.0f);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1015110cu>("\345\205\210\350\241\214\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    return;
}

void calc_SiteBossSwordRoot_028e3610(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028c5f84u, self);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015b100u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 4u) & 0x1u) != 0u) {
                    botw::abi::call<void>(0x024877dcu, ptr_val_2);
                    if (((static_cast<u32>(fieldAt<be<u16>>(ptr_val_2, 0xea4u)) >> 2u) & 0x1u) !=
                        0u) {
                        botw::abi::call<void>(0x024876c4u, ptr_val_2);
                        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 4u) &
                               0x1u) != 0u)) {
                            botw::abi::call<void>(0x024873c4u, ptr_val_2, 0u);
                            botw::abi::call<void>(0x024873e8u, ptr_val_2, 0u);
                        }
                    } else {
                        botw::abi::call<void>(0x0248777cu, ptr_val_2);
                        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 4u) &
                               0x1u) != 0u)) {
                            botw::abi::call<void>(0x024873c4u, ptr_val_2, 0u);
                            botw::abi::call<void>(0x024873e8u, ptr_val_2, 0u);
                        }
                    }
                } else {
                    if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 5u) & 0x1u) ==
                        0u) {
                        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 1u) &
                               0x1u) == 0u)) {
                            botw::abi::call<void>(0x02487808u, ptr_val_2);
                        }
                        if (((static_cast<u32>(fieldAt<be<u16>>(ptr_val_2, 0xea4u)) >> 2u) &
                             0x1u) != 0u) {
                            botw::abi::call<void>(0x024876c4u, ptr_val_2);
                            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 4u) &
                                   0x1u) != 0u)) {
                                botw::abi::call<void>(0x024873c4u, ptr_val_2, 0u);
                                botw::abi::call<void>(0x024873e8u, ptr_val_2, 0u);
                            }
                        } else {
                            botw::abi::call<void>(0x0248777cu, ptr_val_2);
                            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 4u) &
                                   0x1u) != 0u)) {
                                botw::abi::call<void>(0x024873c4u, ptr_val_2, 0u);
                                botw::abi::call<void>(0x024873e8u, ptr_val_2, 0u);
                            }
                        }
                    } else {
                        botw::abi::call<void>(0x024877dcu, ptr_val_2);
                        if (((static_cast<u32>(fieldAt<be<u16>>(ptr_val_2, 0xea4u)) >> 2u) &
                             0x1u) != 0u) {
                            botw::abi::call<void>(0x024876c4u, ptr_val_2);
                            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 4u) &
                                   0x1u) != 0u)) {
                                botw::abi::call<void>(0x024873c4u, ptr_val_2, 0u);
                                botw::abi::call<void>(0x024873e8u, ptr_val_2, 0u);
                            }
                        } else {
                            botw::abi::call<void>(0x0248777cu, ptr_val_2);
                            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xf00u)) >> 4u) &
                                   0x1u) != 0u)) {
                                botw::abi::call<void>(0x024873c4u, ptr_val_2, 0u);
                                botw::abi::call<void>(0x024873e8u, ptr_val_2, 0u);
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

void enter_StalPartNormal_028fd150(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
        const u32 tmp_5 =
            (((~((static_cast<u32>(fieldAt<be<u32>>(
                      rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                      0x50u)) &
                  0x2000000u) +
                 0xffffffffu)) +
              (static_cast<u32>(fieldAt<be<u32>>(
                   rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                   0x50u)) &
               0x2000000u) +
              ((static_cast<u64>((
                    static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                        0x50u)) &
                    0x2000000u)) +
                0xffffffffull) >>
               32)) ^
             0x1u);
        fieldAt<u8>(self, 0x9cu) = static_cast<u8>(tmp_5);
        botw::abi::call<void>(0x0348e0e0u, tmp_1, 0u);
    }
    fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0x90u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0x98u) = static_cast<f32>(0.0f);
    const u32 res_7 = botw::abi::call<u32>(0x030e9a80u, self, 0u);
    if (res_7 == 0u) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
        const u32 res_8 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x30u));
        if (res_8 == 0u) {
            const u32 res_9 = botw::abi::call<u32>(0x030e9a80u, self, 0u);
            if (res_9 == 0u) {
                botw::abi::call<void>(0x028fd00cu, self);
                botw::abi::call<void>(0x028fd050u, self, 1u);
            } else {
                botw::abi::call<void>(0x028fcfc0u, self);
                botw::abi::call<void>(0x028fd050u, self, 1u);
            }
        } else {
            botw::abi::call<void>(0x02b74a10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(self) + 0x30u));
            botw::abi::call<void>(0x028fcde8u, self);
            botw::abi::call<void>(0x028fd050u, self, 1u);
        }
    } else {
        botw::abi::call<void>(0x028fcb90u, self);
        const u32 res_10 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x30u));
        if (res_10 == 0u) {
            const u32 res_11 = botw::abi::call<u32>(0x030e9a80u, self, 0u);
            if (res_11 == 0u) {
                botw::abi::call<void>(0x028fd00cu, self);
                botw::abi::call<void>(0x028fd050u, self, 1u);
            } else {
                botw::abi::call<void>(0x028fcfc0u, self);
                botw::abi::call<void>(0x028fd050u, self, 1u);
            }
        } else {
            botw::abi::call<void>(0x02b74a10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(self) + 0x30u));
            botw::abi::call<void>(0x028fcde8u, self);
            botw::abi::call<void>(0x028fd050u, self, 1u);
        }
    }
    return;
}

void leave_EnemyMimicrySelect_025bbcdc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100ecb94u>("\346\223\254\346\205\213");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 == 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
        fieldAt<u8>(tmp_2, 0x0u) = static_cast<u8>(1u);
    }
    botw::abi::call<void>(0x02953114u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u);
    botw::abi::call<void>(0x029530a0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ecb40u;
        ptr_val_6 = tmp_4;
    }
    if (!(ptr_val_6 == nullptr)) {
        const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u, 0x104867b8u);
        if (!(res_7 == 0u)) {
            if (!(ptr_val_6 == nullptr)) {
                const u32 res_8 = virtualCall<u32>(ptr_val_6, 0xe8u, 150u, 3u);
                if (!(res_8 != 0u)) {
                    const u32 tmp_9 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0xa0cu)) & 0xfffeffffu);
                    fieldAt<be<u32>>(ptr_val_6, 0xa0cu) = tmp_9;
                }
            }
        }
    }
    botw::abi::call<void>(0x025bb744u, self);
    botw::abi::call<void>(0x025bb960u, self);
    return;
}

void calc_GolemClimbedTimeSelect_0265a2f8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!(flag_3)) {
            const bool flag_4 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_4)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x10101fd4u>("\346\231\202\351\226\223\345\206\205");
                const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (!(res_5 == 0u)) {
                    const u32 tmp_7 = static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_7 ^ 0x80000000u);
                    if (!(!(static_cast<f64>(static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) >
                            static_cast<f64>(
                                static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                      fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
                                                  static_cast<f64>(4503601774854144.0))))))) {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x10101fe0u>(
                                             "\346\231\202\351\226\223\350\266\205\351\201\216"),
                                         nullptr);
                    }
                }
            }
        }
    }
    return;
}

void enter_StalPartRoot_028fef48(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1015ef5cu;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xa18u));
                fieldAt<be<u32>>(self, 0x4cu) = tmp_6;
                botw::abi::call<void>(0x028fec9cu, self);
                botw::abi::call<void>(0x02c1a484u, ptr_val_4);
                botw::abi::call<void>(0x02c1a75cu, ptr_val_4);
                botw::abi::call<void>(0x02b7b744u, ptr_val_4);
            }
        }
    }
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_8 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
        fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(ftmp_8);
        fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(ftmp_8);
        fieldAt<be<f32>>(self, 0x58u) = static_cast<f32>(-1.0f);
        botw::abi::call<void>(0x028fed24u, self, 1u);
    }
    const u32 tmp_10 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
    fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_10);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1015ef74u>("\351\200\232\345\270\270"), nullptr);
    return;
}

void dtor_KokkoAngry_026e5a48(ksys::act::ai::Ai* self, u32 delete_flags) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x10117098u>("");
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10117014u;
            ptr_val_4 = tmp_2;
        }
        if (!(ptr_val_4 == nullptr)) {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
            if (!(res_5 == 0u)) {
                if (!(ptr_val_4 == nullptr)) {
                    if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xa0cu)) >> 6u) & 0x1u) ==
                          0u)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10117044u;
                        botw::abi::call<void>(0x02e1cb18u, 0u, local_buf.ptr(), 0x0u);
                        const u32 res_7 = botw::abi::call<u32>(0x035195f0u);
                        if (!(res_7 == 0u)) {
                            botw::abi::call<void>(0x03517470u, res_7, 0u);
                        }
                    }
                }
            }
        }
        botw::abi::call<void>(0x02558558u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_SeqAnimalAttack_0288d744(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<u8>(self, 0x34u) = static_cast<u8>(0u);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1014ee24u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (res_3 == 0u) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            if (ptr_val_2 == nullptr) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                const u32 res_4 =
                    botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(ptr_val_2) + 0x844u));
                if (res_4 == 0u) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x850u));
                    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_5);
                    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x854u));
                    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_7);
                    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x858u));
                    fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_9);
                    botw::abi::call<void>(0x0288d69cu, self);
                    const u32 res_11 = botw::abi::call<u32>(
                        0x02b757a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (res_11 == 0u) {
                        return;
                    } else {
                        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.699999988f);
                        botw::abi::call<void>(0x0318f55cu, res_11, local_buf.ptr());
                        return;
                    }
                }
            }
        }
    }
}

void calc_SiteBossLswordRoot_028bc0f0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x028c5f84u, self);
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x10156918u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x10487aa0u);
        if (res_4 == 0u) {
            return;
        } else {
            if (ptr_val_3 == nullptr) {
                return;
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)) == 0u) {
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156ae0u;
                    const u32 res_6 = botw::abi::call<u32>(0x02488de4u, ptr_val_3, local_buf.ptr());
                    if (res_6 == 0u) {
                        const u32 res_7 = botw::abi::call<u32>(
                            0x03485c18u, static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)));
                        if (!(res_7 == 0u)) {
                            botw::abi::call<void>(0x03485f68u,
                                                  static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)));
                        }
                        return;
                    } else {
                        const u32 res_8 = botw::abi::call<u32>(
                            0x03485c18u, static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)));
                        if (res_8 != 0u) {
                            return;
                        } else {
                            botw::abi::call<void>(0x03485e4cu,
                                                  static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)));
                            return;
                        }
                    }
                }
            }
        }
    }
}

void calc_KorokFlowerRoot_026ea678(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011803cu>(
        "\343\202\263\343\203\255\343\202\260\350\212\261\346\266\210\346\273\205");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const bool flag_2 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        u32 val_3 = 0u;
        if (!(!flag_2)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    if (!(val_4 == 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10118050u;
        const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_5 != 0u) {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x10118064u>(
                    "\343\202\263\343\203\255\343\202\260\350\212\261\345\276\205\346\251\237"),
                nullptr);
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10118064u>(
                "\343\202\263\343\203\255\343\202\260\350\212\261\345\276\205\346\251\237");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            const u32 res_6 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (!(res_6 == 0u)) {
                botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x10118034u, 0x2u, (reinterpret_cast<u8*>(self) + 0x28u));
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x1011803cu>(
                        "\343\202\263\343\203\255\343\202\260\350\212\261\346\266\210\346\273\205"),
                    nullptr);
            }
        }
    }
    return;
}

void enter_SiteBossBlowOff_028abfc4(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0359c098u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1au, 0x1u);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x10154ef8u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10487aa0u);
        if (res_5 == 0u) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            if (ptr_val_4 != nullptr) {
                if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
                    0u) {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x10154f1cu>("\343\201\265\343\201\243\343\201\250\343\201\263"),
                        nullptr);
                    return;
                } else {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x10154f0cu>(
                            "\345\244\247\343\203\200\343\203\241\343\203\274\343\202\270"),
                        nullptr);
                    return;
                }
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void leave_EnemyCutRope_0259f76c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)));
        auto* ptr_res_3 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u)),
                                   static_cast<u32>(fieldAt<u8>(tmp_1, 0x8u)));
        if (!(ptr_res_3 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100e955cu;
            }
            const u32 res_6 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u, 0x10485cdcu);
            void* ptr_val_7 = ptr_res_3;
            if (!(res_6 != 0u)) {
                ptr_val_7 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_7);
        }
        if (res_2 == 0u) {
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_2);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

bool isFinishedEnemyNoticeSoundSensitiveTimer_025d098c(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    u32 val_7 = 1u;
    if (!((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eebd0u;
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
    u32 val_12 = 1u;
    if (!((val_7 & 0xffu) != 0u)) {
        auto* child_8 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_9 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_8));
        u32 val_11 = 0u;
        if (!flag_9) {
            val_11 = 0u;
        } else {
            u32 val_10 = 1u;
            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u))) >
                    static_cast<f64>(0.0f)))) {
                val_10 = 0u;
            }
            val_11 = val_10;
        }
        val_12 = val_11;
    }
    return ((val_12 & 0xffu) != 0u);
}

void enter_HomePosDistanceSelector_026af6b8(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x0379864cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_6;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_11;
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_23 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) -
              static_cast<f64>(ftmp_12))) *
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) -
              static_cast<f64>(ftmp_12)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_4) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_4) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_14;
    f32 fval_25 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) -
                      static_cast<f64>(ftmp_12))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) -
                      static_cast<f64>(ftmp_12)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_4) -
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(ftmp_4) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             local_buf.ptr(), 0x14u)))))))))) > static_cast<f64>(0.0f)))) {
        fval_25 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))))) *
                    static_cast<f64>(ftmp_23)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))) *
                                 static_cast<f64>(0.5f))));
    }
    const char* child_name_26 =
        rodataStr<0x1010ee0cu>("\343\203\254\343\203\263\343\202\270\345\244\226");
    if (!(!(static_cast<f64>(
                static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(ftmp_23))) <
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))))) {
        child_name_26 = rodataStr<0x1010edfcu>("\343\203\254\343\203\263\343\202\270\345\206\205");
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_26,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    return;
}

void leave_TowingPlayer_0293b7a0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x1016b3ccu>("Atk");
    auto* ptr_res_2 =
        botw::abi::call<void*>(0x034bcbbcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x3a0u)),
                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    if (!(ptr_res_2 == nullptr)) {
        u32 val_3 = 0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0xcu)) == 0u)) {
            val_3 = static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(ptr_res_2, 0x14u)), 0x0u));
        }
        if (!(val_3 == 0u)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x35u;
            botw::abi::call<void>(0x03487360u, val_3, local_buf.ptr());
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u16>>(
              rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
              0x16u)) == 0u)) {
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x5du)) != 0u)) {
            const u32 res_5 = botw::abi::call<u32>(0x02b62ba8u);
            botw::abi::call<void>(0x02b38a6cu, (reinterpret_cast<u8*>(self) + 0x90u), res_5, 1u);
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)) ==
              0u)) {
            botw::abi::call<void>(0x03171e44u,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)));
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x1016b3d0u>("Hang");
            botw::abi::call<void>(0x0339bd38u, tmp_6,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        }
        botw::abi::call<void>(0x0293a0a0u, self);
    }
    return;
}

void enter_AssassinShooterBattle_02501fe4(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x030e9a80u, self, 1u);
    if (!(res_1 != 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x030e9a80u, self, 0u);
        if (!(res_2 != 0u)) {
            const u32 result = botw::abi::call<u32>(0x02501f10u, self);
            botw::abi::call<void>(0x02501eb8u, self, result);
        }
    }
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, 0x44u))) {
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
        const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) -
                           static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)));
        const u32 res_6 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_6) * static_cast<u64>(tmp_5)) >> 32) + tmp_4) ^
             0x80000000u);
        const f32 ftmp_9 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_9);
        botw::abi::call<void>(0x02501f34u, self);
    } else {
        const u32 tmp_13 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_13;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_16 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_16);
        botw::abi::call<void>(0x02501f34u, self);
    }
    return;
}

void dtor_EarthReleaseAttack_0258ca78(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x100e7258u>("");
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) != 0u) {
            botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x44u));
        } else {
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x48u)) == 0u)) {
                botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x44u));
            }
        }
        void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100e7168u;
            ptr_val_5 = tmp_3;
        }
        if (!(ptr_val_5 == nullptr)) {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u, 0x104867b8u);
            if (!(res_6 == 0u)) {
                if (!(ptr_val_5 == nullptr)) {
                    botw::abi::call<void>(0x03126cb0u, (reinterpret_cast<u8*>(ptr_val_5) + 0xbf0u),
                                          (reinterpret_cast<u8*>(self) + 0x3cu));
                }
            }
        }
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x44u));
        botw::abi::call<void>(0x037b7d90u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_GetItemNormal_02651434(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x101004ccu>("\343\202\262\343\203\203\343\203\210");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res_1 ^ 0x1u) == 0u) {
        return;
    } else {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
        if (res_3 == 0u) {
            return;
        } else {
            const u32 res_4 = virtualCall<u32>(self, 0xcu, 34u);
            const u32 res_5 = botw::abi::call<u32>(0x02b783a0u, tmp_2, res_4,
                                                   static_cast<u32>(fieldAt<u8>(self, 0x20u)));
            if (res_5 == 0u) {
                botw::abi::call<void>(0x026513d4u, self);
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x101004d8u>("NoticeDo");
                botw::abi::call<void>(0x0339bd38u, tmp_2,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
                return;
            }
        }
    }
}

void enter_HorseRideDamagedSelector_026c4240(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u, params);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486254u>() = 1u;
        botw::global_at<be<u32>, 0x10486510u>() = 0x101112ccu;
    }
    if (ptr_res_1 == nullptr) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x101112e4u>("\343\201\235\343\202\214\344\273\245\345\244\226"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u, 0x10486510u);
        if (res_4 == 0u) {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x101112e4u>("\343\201\235\343\202\214\344\273\245\345\244\226"),
                reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        } else {
            if (ptr_res_1 == nullptr) {
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x101112e4u>("\343\201\235\343\202\214\344\273\245\345\244\226"),
                    reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
            } else {
                const u32 res_5 = virtualCall<u32>(ptr_res_1, 0x1cu, 8u, 0x11u);
                if (res_5 == 0u) {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x101112e4u>("\343\201\235\343\202\214\344\273\245\345\244\226"),
                        reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                } else {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x101112dcu>("\351\250\216\344\271\227"),
                                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                }
            }
        }
    }
    return;
}

bool handleMessage_RemainsFireDroneNormal_02860e4c(ksys::act::ai::Ai* self,
                                                   const ksys::Message* message) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x101487c8u>("\350\255\246\345\240\261");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res_1 ^ 0x1u) == 0u) {
        auto* ptr_res_2 = virtualCall<void*>(message, 0x0u, 3u);
        if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)) != 0x8000046u) {
            return false;
        } else {
            fieldAt<u8>(self, 0x15cu) = static_cast<u8>(1u);
            auto* ptr_res_4 = virtualCall<void*>(message, 0x0u, 1u);
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x0u));
            fieldAt<be<u32>>(self, 0x14cu) = tmp_5;
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x4u));
            fieldAt<be<u32>>(self, 0x150u) = tmp_6;
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x8u));
            fieldAt<be<u32>>(self, 0x154u) = tmp_7;
            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0xcu));
            fieldAt<be<u32>>(self, 0x158u) = tmp_8;
            return true;
        }
    } else {
        const u32 res_9 =
            botw::abi::call<u32>(0x02b33a1cu, (reinterpret_cast<u8*>(self) + 0xe8u), message);
        if (res_9 != 0u) {
            return true;
        } else {
            return false;
        }
    }
}

bool init_SandwormRoot_02888d10(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x025e7548u, self, heap);
    if (res_1 != 0u) {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10488d50u>() = 1u;
            botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014e1a8u;
            ptr_val_4 = tmp_3;
        }
        if (!(ptr_val_4 == nullptr)) {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x1048a3b0u);
            if (!(res_5 == 0u)) {
                if (!(ptr_val_4 == nullptr)) {
                    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                    auto* ptr_res_7 = botw::abi::call<void*>(0x02c19614u);
                    virtualCall<void>(ptr_res_7, 0x4u, 2u);
                    const u32 res_8 = botw::abi::call<u32>(
                        0x037a7f44u, tmp_6, static_cast<u32>(fieldAt<be<u32>>(ptr_res_7, 0x0u)),
                        rodataStr<0x1014e1f8u>("Spine_1"));
                    fieldAt<be<u32>>(ptr_val_4, 0xfa8u) = res_8;
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

bool init_SandwormRRoot_0288a998(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x025e7548u, self, heap);
    if (res_1 != 0u) {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10488d50u>() = 1u;
            botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014e530u;
            ptr_val_4 = tmp_3;
        }
        if (!(ptr_val_4 == nullptr)) {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x1048a3b0u);
            if (!(res_5 == 0u)) {
                if (!(ptr_val_4 == nullptr)) {
                    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                    auto* ptr_res_7 = botw::abi::call<void*>(0x02c19614u);
                    virtualCall<void>(ptr_res_7, 0x4u, 2u);
                    const u32 res_8 = botw::abi::call<u32>(
                        0x037a7f44u, tmp_6, static_cast<u32>(fieldAt<be<u32>>(ptr_res_7, 0x0u)),
                        rodataStr<0x1014e57cu>("Spine_1"));
                    fieldAt<be<u32>>(ptr_val_4, 0xfa8u) = res_8;
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

void leave_EnemyHideGrass_025b535c(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0u) {
        return;
    } else {
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))) >
              static_cast<f64>(0.0f))) {
            const u32 tmp_1 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            botw::abi::call<void>(
                0x0317f7bcu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0u);
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) >
                  static_cast<f64>(0.0f))) {
                botw::abi::call<void>(0x0317f7bcu, tmp_1, 1u);
                return;
            } else {
                botw::abi::call<void>(0x0317f700u, tmp_1, 1u);
                botw::abi::call<void>(0x0317f9b4u, tmp_1, 1u,
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu)));
                return;
            }
        } else {
            const u32 tmp_2 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            botw::abi::call<void>(
                0x0317f700u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0u);
            botw::abi::call<void>(0x0317f9b4u, tmp_2, 0u,
                                  static_cast<f32>(fieldAt<be<f32>>(self, 0x28u)));
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) >
                  static_cast<f64>(0.0f))) {
                botw::abi::call<void>(0x0317f7bcu, tmp_2, 1u);
                return;
            } else {
                botw::abi::call<void>(0x0317f700u, tmp_2, 1u);
                botw::abi::call<void>(0x0317f9b4u, tmp_2, 1u,
                                      static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu)));
                return;
            }
        }
    }
}

bool init_GanonBeastRoot_02638030(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100fcb90u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return false;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
        if (res_4 == 0u) {
            return false;
        } else {
            if (ptr_val_3 != nullptr) {
                fieldAt<u8>(self, 0xbcu) = static_cast<u8>(0u);
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1046f37cu>()) == 0u)) {
                    botw::abi::call<void>(0x033ee718u,
                                          static_cast<u32>(botw::global_at<be<u32>, 0x1046f37cu>()),
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)));
                }
                botw::abi::call<void>(0x02b3cb24u, (reinterpret_cast<u8*>(self) + 0x2cu), heap,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x8cu)), 0x0u)));
                return true;
            } else {
                return false;
            }
        }
    }
}

void enter_GolemChemicalResetSelect_026593e0(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        botw::global_at<be<u32>, 0x10488914u>() = 1u;
        botw::global_at<be<u32>, 0x10488918u>() = 0x10101ab4u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10101ac4u>("\351\200\232\345\270\270"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0x0u, 0u, 0x10488918u);
        if (res_5 == 0u) {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x10101ac4u>("\351\200\232\345\270\270"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        } else {
            if (ptr_val_4 == nullptr) {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x10101ac4u>("\351\200\232\345\270\270"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x4u))) <= 0) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x10101ac4u>("\351\200\232\345\270\270"),
                                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                } else {
                    void* ptr_val_6 = nullptr;
                    if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0x4u)) == 0u)) {
                        ptr_val_6 = rawPtr(fieldAt<gptr<void>>(ptr_val_4, 0x8u));
                    }
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0x64u))) !=
                        4) {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x10101ac4u>("\351\200\232\345\270\270"),
                                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                    } else {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x10101accu>("\343\202\261\343\203\237\343\202\253\343\203"
                                                   "\253\345\276\251\345\270\260"),
                            reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                    }
                }
            }
        }
    }
    return;
}

void enter_LastAttackerSelect_027160a8(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_1 == 0u) {
        botw::abi::call<void>(0x02715f44u, self);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0378da88u, res_1);
        if (res_2 == 0u) {
            botw::abi::call<void>(0x02715f44u, self);
            return;
        } else {
            void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x1011be50u;
                ptr_val_5 = tmp_4;
            }
            if (ptr_val_5 == nullptr) {
                botw::abi::call<void>(0x02715f44u, self);
                return;
            } else {
                const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u, 0x104867b8u);
                if (res_6 == 0u) {
                    botw::abi::call<void>(0x02715f44u, self);
                    return;
                } else {
                    if (ptr_val_5 == nullptr) {
                        botw::abi::call<void>(0x02715f44u, self);
                        return;
                    } else {
                        const u32 res_7 = botw::abi::call<u32>(
                            0x0378daccu, (reinterpret_cast<u8*>(ptr_val_5) + 0x998u), res_1);
                        if (res_7 == 0u) {
                            botw::abi::call<void>(0x02715f44u, self);
                            return;
                        } else {
                            botw::abi::call<void>(0x02715de0u, self);
                            return;
                        }
                    }
                }
            }
        }
    }
}

void enter_PreyStun_027fe160(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(-1.0f);
    void* ptr_val_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10139d40u;
        ptr_val_9 = tmp_6;
    }
    if (!(ptr_val_9 == nullptr)) {
        const u32 res_10 = virtualCall<u32>(ptr_val_9, 0xe8u, 0u, 0x104867b8u);
        if (!(res_10 == 0u)) {
            if (!(ptr_val_9 == nullptr)) {
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_9, 0xa0cu)) >> 3u) & 0x1u) !=
                      0u)) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                }
            }
        }
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10139d64u>("\346\260\227\347\265\266\344\270\255"), nullptr);
    return;
}

void calc_EventTagRootAI_0327235c(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x03271cbcu, self);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x03271d90u, self);
    if (res_2 == 0u) {
        const u32 res_3 = botw::abi::call<u32>(0x0339a0d0u, tmp_1);
        if (!(res_3 == static_cast<u32>(fieldAt<u8>(self, 0x48u)))) {
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
            fieldAt<be<u32>>(self, 0x28u) = 0u;
            fieldAt<be<u32>>(self, 0x20u) = tmp_5;
            fieldAt<be<u32>>(self, 0x24u) = 0u;
            botw::abi::call<void>(0x03271decu, self);
        }
        botw::abi::call<void>(0x03272260u, self);
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) == 1) {
            virtualCall<void>(tmp_1, 0xe8u, 106u);
        } else {
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 2)) {
                virtualCall<void>(tmp_1, 0xe8u, 106u);
            }
        }
    } else {
        const u32 res_6 = botw::abi::call<u32>(0x0339a0d0u, tmp_1);
        if (res_6 == static_cast<u32>(fieldAt<u8>(self, 0x48u))) {
            botw::abi::call<void>(0x03272260u, self);
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) == 1) {
                virtualCall<void>(tmp_1, 0xe8u, 106u);
            } else {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 2)) {
                    virtualCall<void>(tmp_1, 0xe8u, 106u);
                }
            }
        } else {
            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
            fieldAt<be<u32>>(self, 0x24u) = 1u;
            fieldAt<be<u32>>(self, 0x28u) = 0u;
            fieldAt<be<u32>>(self, 0x20u) = tmp_8;
            botw::abi::call<void>(0x03272260u, self);
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 1) {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 2)) {
                    virtualCall<void>(tmp_1, 0xe8u, 106u);
                }
            } else {
                virtualCall<void>(tmp_1, 0xe8u, 106u);
            }
        }
    }
    botw::abi::call<void>(0x03271c88u, self);
    return;
}

void calc_AssassinFieldShooterBattle_024f8c60(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x025024b4u, self);
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!(flag_3)) {
            const bool flag_4 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_4)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cf90cu;
                const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                u32 val_8 = 0u;
                if (!(res_5 == 0u)) {
                    const u32 res_6 = botw::abi::call<u32>(0x02502adcu, self);
                    u32 val_7 = 0u;
                    if (!(res_6 == 0u)) {
                        val_7 = 1u;
                    }
                    val_8 = val_7;
                }
                if (!(val_8 == 0u)) {
                    botw::abi::call<void>(0x024f8bb0u, self);
                }
            }
        }
    }
    return;
}

void enter_GanonShockRoot_02645b1c(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fec9cu>("\343\202\267\343\203\247\343\203\203\343\202\257"),
                     nullptr);
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fec7cu;
        ptr_val_3 = tmp_1;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x10488f38u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xea4u)) >> 1u) & 0x1u) ==
                      0u)) {
                    u32 val_5 = 0x400u;
                    if (!(static_cast<u32>(
                              fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u)) {
                        val_5 = 0x800u;
                    }
                    u32 val_6 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xea4u)) | val_5);
                    if (!((((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xea4u)) | val_5) >> 2u) &
                           0x1u) == 0u)) {
                        val_6 = ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xea4u)) | val_5) &
                                 0xfffffffbu);
                    }
                    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u16>>(ptr_val_3, 0xec8u));
                    fieldAt<be<u32>>(ptr_val_3, 0xea4u) = val_6;
                    fieldAt<be<u16>>(ptr_val_3, 0xec8u) = static_cast<u16>((tmp_10 & 0xfffffffeu));
                    botw::abi::call<void>(0x02476628u, ptr_val_3);
                }
            }
        }
    }
    const u32 tmp_11 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0xfffffffbu);
    fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_11);
    return;
}

void calc_RitoHeroSoulGiftRoot_02875728(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014b3a4u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!((res_1 ^ 0x1u) == 0u)) {
        botw::abi::call<void>(0x028754bcu, self);
    }
    botw::abi::call<void>(0x026a80e8u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1014b3acu>("\345\276\205\346\251\237");
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        botw::abi::call<void>(0x02d41c94u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        const u32 res_3 =
            botw::abi::call<u32>(0x02d3ee34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 2u);
        u32 val_4 = 0u;
        if (!(res_3 != 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    if (!(val_5 == 0u)) {
        botw::abi::call<void>(0x026a80bcu, self);
    }
    return;
}

void leave_SandwormStun_0288c878(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == nullptr) {
        botw::abi::call<void>(0x0294e288u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        return;
    } else {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        const u32 res_3 =
            botw::abi::call<u32>(0x0294e3b8u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b18dcu;
        botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        if (!(res_3 == 0u)) {
            botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  res_3);
        }
        if (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x1c4u)) == 0u) {
            botw::abi::call<void>(0x0294e288u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        } else {
            const u32 res_4 = botw::abi::call<u32>(
                0x03180344u,
                static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(tmp_2) + 0x1c4u), 0x0u)),
                local_buf.ptr());
            if (!(res_4 != 0u)) {
                botw::abi::call<void>(0x0294e288u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            }
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
        return;
    }
}

void dtor_SiteBossSpearThrow_028d8808(ksys::act::ai::Ai* self, u32 delete_flags) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x10159fa8u>("");
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10159e58u;
            ptr_val_4 = tmp_2;
        }
        if (!(ptr_val_4 == nullptr)) {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
            if (!(res_5 == 0u)) {
                if (!(ptr_val_4 == nullptr)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10159e7cu;
                    botw::abi::call<void>(0x03126cb0u, (reinterpret_cast<u8*>(ptr_val_4) + 0xbf0u),
                                          local_buf.ptr());
                }
            }
        }
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x38u));
        botw::abi::call<void>(0x037b7d90u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

bool isFinishedSiteBossSwordApproachRoot_028da374(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1015a148u>("\347\247\273\345\213\225\351\226\213\345\247\213");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res_1 ^ 0x1u) == 0u) {
        return ((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u);
    } else {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        if (child_2 == nullptr) {
            return ((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u);
        } else {
            auto* child_3 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_4 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
            if (flag_4) {
                return (((static_cast<u32>(fieldAt<u8>(self, 0x54u)) ^ 0x1u) & 0xffu) != 0u);
            } else {
                const bool flag_5 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
                if (!flag_5) {
                    return ((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u);
                } else {
                    return (((static_cast<u32>(fieldAt<u8>(self, 0x54u)) ^ 0x1u) & 0xffu) != 0u);
                }
            }
        }
    }
}

void leave_GanonApproachOnFloorRoot_0262e534(ksys::act::ai::Ai* self) {
    u32 loop_val_1 = 5u;
    u32 loop_val_2 = 0u;
    while (true) {
        if (loop_val_2 >= 5u) {
            if (!(static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u)) ==
                  0u)) {
                if (loop_val_2 >= 5u) {
                    const u32 res_3 = botw::abi::call<u32>(
                        0x034cc364u, static_cast<u32>(fieldAt<be<u32>>(
                                         (reinterpret_cast<u8*>(self) + 0x94u), 0x0u)));
                    if (!(res_3 != 0u)) {
                        if (loop_val_2 >= 5u) {
                            botw::abi::call<void>(
                                0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(
                                                 (reinterpret_cast<u8*>(self) + 0x94u), 0x0u)));
                            if (loop_val_2 >= 5u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            }
                        } else {
                            botw::abi::call<void>(
                                0x034cc350u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u)));
                            if (loop_val_2 < 5u) {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u) = 0u;
                            }
                        }
                    }
                } else {
                    const u32 res_4 = botw::abi::call<u32>(
                        0x034cc364u,
                        static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                             (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                            0x0u)));
                    if (!(res_4 != 0u)) {
                        if (loop_val_2 >= 5u) {
                            botw::abi::call<void>(
                                0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(
                                                 (reinterpret_cast<u8*>(self) + 0x94u), 0x0u)));
                            if (loop_val_2 >= 5u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            }
                        } else {
                            botw::abi::call<void>(
                                0x034cc350u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u)));
                            if (loop_val_2 < 5u) {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u) = 0u;
                            }
                        }
                    }
                }
            }
        } else {
            if (!(static_cast<u32>(fieldAt<be<u32>>(
                      (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                       (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                      0x0u)) == 0u)) {
                if (loop_val_2 >= 5u) {
                    const u32 res_5 = botw::abi::call<u32>(
                        0x034cc364u, static_cast<u32>(fieldAt<be<u32>>(
                                         (reinterpret_cast<u8*>(self) + 0x94u), 0x0u)));
                    if (!(res_5 != 0u)) {
                        if (loop_val_2 >= 5u) {
                            botw::abi::call<void>(
                                0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(
                                                 (reinterpret_cast<u8*>(self) + 0x94u), 0x0u)));
                            if (loop_val_2 >= 5u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            }
                        } else {
                            botw::abi::call<void>(
                                0x034cc350u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u)));
                            if (loop_val_2 < 5u) {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u) = 0u;
                            }
                        }
                    }
                } else {
                    const u32 res_6 = botw::abi::call<u32>(
                        0x034cc364u,
                        static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                             (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                            0x0u)));
                    if (!(res_6 != 0u)) {
                        if (loop_val_2 >= 5u) {
                            botw::abi::call<void>(
                                0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(
                                                 (reinterpret_cast<u8*>(self) + 0x94u), 0x0u)));
                            if (loop_val_2 >= 5u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            }
                        } else {
                            botw::abi::call<void>(
                                0x034cc350u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u)));
                            if (loop_val_2 < 5u) {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u) = 0u;
                            }
                        }
                    }
                }
            }
        }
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
    return;
}

void leave_GolemSleepNormal_02664ed0(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028e8524u, self);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b78u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486b78u>() = 1u;
        botw::global_at<be<u32>, 0x10486b7cu>() = 0x10103ca4u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10486b7cu);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_4, 0xa18u) = 4u;
                fieldAt<u8>(ptr_val_4, 0xeecu) = static_cast<u8>(0u);
            }
        }
    }
    auto* ptr_res_6 =
        botw::abi::call<void*>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(ptr_res_6 == nullptr)) {
        const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0xe8u)) & 0xfffff3ffu);
        fieldAt<be<u32>>(ptr_res_6, 0xe8u) = tmp_8;
    }
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_9 = botw::abi::call<u32>(0x030ea310u, self);
    if (!(res_9 != 0u)) {
        botw::abi::call<void>(0x02664df0u, self);
    }
    botw::abi::call<void>(0x02b3277cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          static_cast<f32>(200.0f));
    return;
}

void leave_SiteBossApproachRoot_028a8a78(ksys::act::ai::Ai* self) {
    u32 loop_val_1 = 5u;
    u32 loop_val_2 = 0u;
    while (true) {
        if (loop_val_2 >= 5u) {
            if (!(static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u)) ==
                  0u)) {
                if (loop_val_2 >= 5u) {
                    const u32 res_3 = botw::abi::call<u32>(
                        0x034cc364u, static_cast<u32>(fieldAt<be<u32>>(
                                         (reinterpret_cast<u8*>(self) + 0x64u), 0x0u)));
                    if (!(res_3 != 0u)) {
                        if (loop_val_2 >= 5u) {
                            botw::abi::call<void>(
                                0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(
                                                 (reinterpret_cast<u8*>(self) + 0x64u), 0x0u)));
                            if (loop_val_2 >= 5u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            }
                        } else {
                            botw::abi::call<void>(
                                0x034cc350u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u)));
                            if (loop_val_2 < 5u) {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u) = 0u;
                            }
                        }
                    }
                } else {
                    const u32 res_4 = botw::abi::call<u32>(
                        0x034cc364u,
                        static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                             (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                            0x0u)));
                    if (!(res_4 != 0u)) {
                        if (loop_val_2 >= 5u) {
                            botw::abi::call<void>(
                                0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(
                                                 (reinterpret_cast<u8*>(self) + 0x64u), 0x0u)));
                            if (loop_val_2 >= 5u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            }
                        } else {
                            botw::abi::call<void>(
                                0x034cc350u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u)));
                            if (loop_val_2 < 5u) {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u) = 0u;
                            }
                        }
                    }
                }
            }
        } else {
            if (!(static_cast<u32>(fieldAt<be<u32>>(
                      (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                       (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                      0x0u)) == 0u)) {
                if (loop_val_2 >= 5u) {
                    const u32 res_5 = botw::abi::call<u32>(
                        0x034cc364u, static_cast<u32>(fieldAt<be<u32>>(
                                         (reinterpret_cast<u8*>(self) + 0x64u), 0x0u)));
                    if (!(res_5 != 0u)) {
                        if (loop_val_2 >= 5u) {
                            botw::abi::call<void>(
                                0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(
                                                 (reinterpret_cast<u8*>(self) + 0x64u), 0x0u)));
                            if (loop_val_2 >= 5u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            }
                        } else {
                            botw::abi::call<void>(
                                0x034cc350u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u)));
                            if (loop_val_2 < 5u) {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u) = 0u;
                            }
                        }
                    }
                } else {
                    const u32 res_6 = botw::abi::call<u32>(
                        0x034cc364u,
                        static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                             (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                            0x0u)));
                    if (!(res_6 != 0u)) {
                        if (loop_val_2 >= 5u) {
                            botw::abi::call<void>(
                                0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(
                                                 (reinterpret_cast<u8*>(self) + 0x64u), 0x0u)));
                            if (loop_val_2 >= 5u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            }
                        } else {
                            botw::abi::call<void>(
                                0x034cc350u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u)));
                            if (loop_val_2 < 5u) {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                     (((loop_val_2 << 2u) | (loop_val_2 >> 30u)) & 0xfffffffcu)),
                                    0x0u) = 0u;
                            } else {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u) = 0u;
                            }
                        }
                    }
                }
            }
        }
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
    return;
}

void calc_StoneOctarockGuardNearTarget_02900fc0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x68u)) == 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
            rodataStr<0x1015f838u>("\343\202\254\343\203\274\343\203\211\351\226\213\345\247\213");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_6 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1015f848u;
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            u32 val_4 = 1u;
            if (!(res_3 != 0u)) {
                val_4 = 0u;
            }
            val_6 = val_4;
        }
        if (val_6 == 0u) {
            fieldAt<u8>(self, 0x48u) = static_cast<u8>(1u);
        } else {
            const u32 res_7 = botw::abi::call<u32>(0x02b62774u);
            u32 val_10 = 1u;
            if (!(res_7 != 0u)) {
                const u32 res_8 = botw::abi::call<u32>(
                    0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                u32 val_9 = 1u;
                if (!(res_8 == 0u)) {
                    val_9 = 0u;
                }
                val_10 = val_9;
            }
            fieldAt<u8>(self, 0x48u) = static_cast<u8>((val_10 ^ 0x1u));
        }
    }
    botw::abi::call<void>(0x026d5ce0u, self);
    return;
}

void enter_GanonBattleOnWallRoot_02632c38(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(ptr_res_1 == nullptr)) {
        const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x40u));
        fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_2);
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x44u));
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(self, 0x28u));
        const f32 ftmp_8 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x44u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x44u))));
        fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_4);
        const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x48u));
        const f32 ftmp_12 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x48u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x48u)))) +
             static_cast<f64>(
                 static_cast<f32>(((static_cast<f64>(ftmp_6) * static_cast<f64>(ftmp_6)) +
                                   static_cast<f64>(ftmp_8))))));
        fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_10);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x48u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x48u)))) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_6) * static_cast<f64>(ftmp_6)) +
                          static_cast<f64>(ftmp_8))))))) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_14 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))))) *
                            static_cast<f64>(ftmp_12)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_15 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))))) *
                            static_cast<f64>(ftmp_12)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_18 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))))) *
                            static_cast<f64>(ftmp_12)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_12)))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_18);
            fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_14);
            fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_15);
        }
    }
    auto* tmp_22 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x34u) = 0u;
    fieldAt<be<u32>>(self, 0x38u) = 0u;
    auto* ptr_res_23 = virtualCall<void*>(tmp_22, 0xe8u, 86u);
    u32 val_24 = 1u;
    if (!(ptr_res_23 == nullptr)) {
        val_24 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_23, 0x0u));
    }
    fieldAt<be<u32>>(self, 0x3cu) = val_24;
    botw::abi::call<void>(0x02632b90u, self);
    return;
}

void calc_InsectEscape_026d2388(ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
    } else {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (flag_3) {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        } else {
            virtualCall<void>(child_1, 0xcu, 5u);
            if (((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                    0xffffffffu)) +
                 static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                 ((static_cast<u64>(static_cast<u32>(
                       fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
                   0xffffffffull) >>
                  32)) != 0u) {
                if (!(static_cast<u32>(
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) == 0u)) {
                    if (!(!(static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))) <
                            static_cast<f64>(0.100000001f)))) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                }
            } else {
                if (!(static_cast<u32>(
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) == 0u)) {
                    if (!(!(static_cast<f64>(0.0f) < static_cast<f64>(0.100000001f)))) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                }
            }
        }
    }
    return;
}

void enter_OnRagdollSelect_027e44cc(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
        botw::global_at<be<u32>, 0x10485ce4u>() = 0x10135e30u;
        ptr_val_2 = tmp_1;
    }
    const char* child_name_17 = nullptr;
    if (ptr_val_2 == nullptr) {
        const u32 res_3 =
            botw::abi::call<u32>(0x03798de0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const char* child_name_4 = rodataStr<0x10135e40u>("\351\200\232\345\270\270");
        if (!(res_3 == 0u)) {
            child_name_4 = rodataStr<0x10135e48u>(
                "\343\203\251\343\202\260\343\203\211\343\203\274\343\203\253\344\270\255");
        }
        child_name_17 = child_name_4;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10485ce4u);
        const char* child_name_16 = nullptr;
        if (res_5 == 0u) {
            const u32 res_6 =
                botw::abi::call<u32>(0x03798de0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const char* child_name_7 = rodataStr<0x10135e40u>("\351\200\232\345\270\270");
            if (!(res_6 == 0u)) {
                child_name_7 = rodataStr<0x10135e48u>(
                    "\343\203\251\343\202\260\343\203\211\343\203\274\343\203\253\344\270\255");
            }
            child_name_16 = child_name_7;
        } else {
            const char* child_name_15 = nullptr;
            if (ptr_val_2 == nullptr) {
                const u32 res_8 = botw::abi::call<u32>(
                    0x03798de0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                const char* child_name_9 = rodataStr<0x10135e40u>("\351\200\232\345\270\270");
                if (!(res_8 == 0u)) {
                    child_name_9 = rodataStr<0x10135e48u>(
                        "\343\203\251\343\202\260\343\203\211\343\203\274\343\203\253\344\270\255");
                }
                child_name_15 = child_name_9;
            } else {
                const char* child_name_14 = nullptr;
                if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x550u)) == 0u) {
                    const u32 res_10 = botw::abi::call<u32>(
                        0x03798de0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    const char* child_name_11 = rodataStr<0x10135e40u>("\351\200\232\345\270\270");
                    if (!(res_10 == 0u)) {
                        child_name_11 =
                            rodataStr<0x10135e48u>("\343\203\251\343\202\260\343\203\211\343\203"
                                                   "\274\343\203\253\344\270\255");
                    }
                    child_name_14 = child_name_11;
                } else {
                    const u32 res_12 = botw::abi::call<u32>(
                        0x02b0bd8cu, static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x550u)));
                    const char* child_name_13 = rodataStr<0x10135e40u>("\351\200\232\345\270\270");
                    if (!(res_12 == 0u)) {
                        child_name_13 =
                            rodataStr<0x10135e48u>("\343\203\251\343\202\260\343\203\211\343\203"
                                                   "\274\343\203\253\344\270\255");
                    }
                    child_name_14 = child_name_13;
                }
                child_name_15 = child_name_14;
            }
            child_name_16 = child_name_15;
        }
        child_name_17 = child_name_16;
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_17,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    return;
}

void calc_SeqRandomRepeat_02895414(ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0xffffffffu);
        fieldAt<be<u32>>(self, 0x2cu) = tmp_3;
        if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0xffffffffu)) > 0) {
            botw::abi::call<void>(0x02895364u, self, 0u);
            return;
        } else {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) > 0) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                fieldAt<be<u32>>(self, 0x2cu) = 0u;
                botw::abi::call<void>(0x02895364u, self, 0u);
                return;
            }
        }
    } else {
        const bool flag_6 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_6) {
            return;
        } else {
            const u32 tmp_7 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0xffffffffu);
            fieldAt<be<u32>>(self, 0x2cu) = tmp_7;
            if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0xffffffffu)) >
                0) {
                botw::abi::call<void>(0x02895364u, self, 0u);
                return;
            } else {
                if (static_cast<s32>(static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) > 0) {
                    aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    fieldAt<be<u32>>(self, 0x2cu) = 0u;
                    botw::abi::call<void>(0x02895364u, self, 0u);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x026a376c, &calc_GuardianTargetLost_026a376c);
BOTW_EXPORT(0x0261f8d4, &enter_ForestGiantClosestAttackSelect_0261f8d4);
BOTW_EXPORT(0x0259b62c, &calc_EnemyChaseTargetAndAction_0259b62c);
BOTW_EXPORT(0x02d30038, &calc_PlayerWaterFall_02d30038);
BOTW_EXPORT(0x02907cac, &calc_SunazarashiReturn_02907cac);
BOTW_EXPORT(0x028fb34c, &calc_StalHeadLifted_028fb34c);
BOTW_EXPORT(0x027a56bc, &calc_NPCHorseRideWait_027a56bc);
BOTW_EXPORT(0x029282cc, &calc_TargetOnMovableNavmeshSelect_029282cc);
BOTW_EXPORT(0x029449a4, &calc_TurnForLookingAround_029449a4);
BOTW_EXPORT(0x025b5900, &calc_EnemyHideShootingBattle_025b5900);
BOTW_EXPORT(0x0276fae4, &enter_MotorcycleRoot_0276fae4);
BOTW_EXPORT(0x024fa748, &calc_AssassinMiddleAzitoNoMemberDemo_024fa748);
BOTW_EXPORT(0x02627b1c, &calc_ForestGiantStoneShootBattle_02627b1c);
BOTW_EXPORT(0x0291a21c, &calc_TargetAngerSelect_0291a21c);
BOTW_EXPORT(0x0280b3c4, &calc_PriestBossActorNormalRoot_0280b3c4);
BOTW_EXPORT(0x02cfff20, &calc_PlayerBarrierBlow_02cfff20);
BOTW_EXPORT(0x027de338, &calc_OctarockServiceHideWait_027de338);
BOTW_EXPORT(0x024c34dc, &enter_AirOctaBoardBurn_024c34dc);
BOTW_EXPORT(0x0254bff4, &enter_CliffStopEnemyNormal_0254bff4);
BOTW_EXPORT(0x02812568, &enter_PriestBossCloneBananaMode_02812568);
BOTW_EXPORT(0x0258aaa0, &calc_DungeonRotateTagShuttle_0258aaa0);
BOTW_EXPORT(0x0268e964, &calc_GuardianMiniOnNoNavMesh_0268e964);
BOTW_EXPORT(0x02974554, &calc_WeatherReactionCheck_02974554);
BOTW_EXPORT(0x025756c4, &enter_DragonItemRoot_025756c4);
BOTW_EXPORT(0x02907a88, &enter_SunazarashiReturn_02907a88);
BOTW_EXPORT(0x025f3fa0, &calc_EnemyShootAttackExplosives_025f3fa0);
BOTW_EXPORT(0x026e3130, &calc_KeeseRoam_026e3130);
BOTW_EXPORT(0x029327b0, &enter_TargetTypeSelector_029327b0);
BOTW_EXPORT(0x0263b1e4, &calc_GanonBeastWait_0263b1e4);
BOTW_EXPORT(0x02918944, &enter_TargetActorGrabAdapter_02918944);
BOTW_EXPORT(0x0261a658, &calc_FlyInsectRoam_0261a658);
BOTW_EXPORT(0x0275e01c, &enter_MasquaradeSubTargetSelect_0275e01c);
BOTW_EXPORT(0x0250e680, &calc_BeeSwarmNormal_0250e680);
BOTW_EXPORT(0x0286c500, &calc_RemainsWaterWeakPointRoot_0286c500);
BOTW_EXPORT(0x029232e4, &enter_TargetIsEquipItemSelector_029232e4);
BOTW_EXPORT(0x026a0f64, &calc_GuardianRoam_026a0f64);
BOTW_EXPORT(0x032d7550, &enter_HorseGoToEatAI_032d7550);
BOTW_EXPORT(0x025836a0, &calc_DungeonMoveTag_025836a0);
BOTW_EXPORT(0x026ed28c, &calc_KorokPinWheelRoot_026ed28c);
BOTW_EXPORT(0x027529b8, &loadParams_LynelRoot_027529b8);
BOTW_EXPORT(0x026a4be4, &enter_GuideBeamAttackEnemyBattle_026a4be4);
BOTW_EXPORT(0x02d05888, &isFinishedPlayerGrab_02d05888);
BOTW_EXPORT(0x02607d40, &calc_EscapeOppositeToTargetInWater_02607d40);
BOTW_EXPORT(0x026290f4, &calc_FreezeInWaterSelect_026290f4);
BOTW_EXPORT(0x0267c660, &calc_GuardianMini2ndBattle_0267c660);
BOTW_EXPORT(0x026deb24, &calc_KeepBackSelect_026deb24);
BOTW_EXPORT(0x025d5f04, &calc_EnemyPursuingBattle_025d5f04);
BOTW_EXPORT(0x02582f04, &enter_DungeonEntranceRoot_02582f04);
BOTW_EXPORT(0x025d409c, &calc_EnemyPursuingArrowBattle_025d409c);
BOTW_EXPORT(0x028c0d88, &leave_SiteBossReaction_028c0d88);
BOTW_EXPORT(0x027e8714, &calc_PipeDrawing_027e8714);
BOTW_EXPORT(0x0288851c, &calc_SandwormRoam_0288851c);
BOTW_EXPORT(0x02638994, &loadParams_GanonBeastRoot_02638994);
BOTW_EXPORT(0x02732d74, &enter_LumberjackFallenTree_02732d74);
BOTW_EXPORT(0x0258146c, &calc_DrawnSwordBowSelect_0258146c);
BOTW_EXPORT(0x02605038, &calc_EquipShieldEnemySearchWeapon_02605038);
BOTW_EXPORT(0x026db29c, &calc_ItemConductor_026db29c);
BOTW_EXPORT(0x02768154, &calc_MiniGolemLifted_02768154);
BOTW_EXPORT(0x024fb700, &calc_AssassinMiddleAzitoRoot_024fb700);
BOTW_EXPORT(0x027309dc, &calc_LinkTagCheck_027309dc);
BOTW_EXPORT(0x028f4c6c, &handleMessage_StalEnemyRoot_028f4c6c);
BOTW_EXPORT(0x029937cc, &calc_WolfLinkGoToTarget_029937cc);
BOTW_EXPORT(0x02510064, &dtor_BeeSwarmRoot_02510064);
BOTW_EXPORT(0x02637934, &calc_GanonBeastReaction_02637934);
BOTW_EXPORT(0x0299e684, &enter_WolfLinkSeqAttack_0299e684);
BOTW_EXPORT(0x02692e28, &calc_GuardianMiniRecognizeTarget_02692e28);
BOTW_EXPORT(0x026a8f50, &init_HiddenKorokRoot_026a8f50);
BOTW_EXPORT(0x026d5744, &calc_InvincibleHiddenOctarock_026d5744);
BOTW_EXPORT(0x032dcacc, &enter_RideHorseAI_032dcacc);
BOTW_EXPORT(0x025f28d8, &enter_EnemyShieldSearchOrBattle_025f28d8);
BOTW_EXPORT(0x02898520, &calc_SeqTwoAction_02898520);
BOTW_EXPORT(0x02933b28, &calc_TerminalEnduranceWarpRoot_02933b28);
BOTW_EXPORT(0x028003fc, &enter_PriestBossActorEnemyRoot_028003fc);
BOTW_EXPORT(0x025f111c, &enter_EnemySearchShieldItemFindPlayer_025f111c);
BOTW_EXPORT(0x02645984, &isFinishedGanonShockRoot_02645984);
BOTW_EXPORT(0x0276458c, &calc_MimicCliffStopEnemyNormal_0276458c);
BOTW_EXPORT(0x025ab864, &enter_EnemyFindShootable_025ab864);
BOTW_EXPORT(0x024c67d4, &dtor_AirOctaState_024c67d4);
BOTW_EXPORT(0x026898fc, &calc_GuardianMiniChangeWeapon_026898fc);
BOTW_EXPORT(0x02926834, &calc_TargetLostCheck_02926834);
BOTW_EXPORT(0x02639bac, &calc_GanonBeastStairState_02639bac);
BOTW_EXPORT(0x026b0004, &enter_Horse_026b0004);
BOTW_EXPORT(0x02928148, &enter_TargetOnMovableNavmeshSelect_02928148);
BOTW_EXPORT(0x0258cfcc, &calc_EarthReleaseAttack_0258cfcc);
BOTW_EXPORT(0x0261dccc, &calc_ForestGiantBattleMove_0261dccc);
BOTW_EXPORT(0x0268f0f0, &calc_GuardianMiniRangeKeepMove_0268f0f0);
BOTW_EXPORT(0x026dc754, &calc_ItemRoot_026dc754);
BOTW_EXPORT(0x026dd7e0, &calc_JustAvoidFinishWait_026dd7e0);
BOTW_EXPORT(0x02534b3c, &loadParams_CapturedActorRoot_02534b3c);
BOTW_EXPORT(0x0258a598, &calc_DungeonRotateTagInOrder_0258a598);
BOTW_EXPORT(0x0264dbdc, &calc_GerudoHeroSoulGiftRoot_0264dbdc);
BOTW_EXPORT(0x02769eb8, &enter_MoonAI_02769eb8);
BOTW_EXPORT(0x028e13e8, &dtor_SiteBossSwordIronPileRoot_028e13e8);
BOTW_EXPORT(0x027e298c, &calc_OnCliffSurfaceSelect_027e298c);
BOTW_EXPORT(0x02924de8, &enter_TargetLastAttacker_02924de8);
BOTW_EXPORT(0x0265d1cc, &dtor_GolemPartRoot_0265d1cc);
BOTW_EXPORT(0x02768c6c, &calc_MiniGolemRoot_02768c6c);
BOTW_EXPORT(0x0272918c, &calc_LeaderDistanceSelector_0272918c);
BOTW_EXPORT(0x0291a0b0, &enter_TargetAngerSelect_0291a0b0);
BOTW_EXPORT(0x02532858, &enter_CannonBallRoot_02532858);
BOTW_EXPORT(0x02824130, &calc_PriestBossIAIAttack_02824130);
BOTW_EXPORT(0x028b7720, &enter_SiteBossLswordAttackRoot_028b7720);
BOTW_EXPORT(0x028e34a8, &enter_SiteBossSwordRoot_028e34a8);
BOTW_EXPORT(0x02659dc8, &calc_GolemClimbedSelect_02659dc8);
BOTW_EXPORT(0x026a5e2c, &calc_GyroActivateTerminal_026a5e2c);
BOTW_EXPORT(0x0253cf38, &calc_ChemicalExplode_0253cf38);
BOTW_EXPORT(0x025d71b8, &calc_EnemyRandomRepeatSideStep_025d71b8);
BOTW_EXPORT(0x0295c1f0, &enter_VehicleSelector_0295c1f0);
BOTW_EXPORT(0x0296df70, &enter_WeakPointRoot_0296df70);
BOTW_EXPORT(0x02785340, &calc_NavMoveTargetWithJumpWater_02785340);
BOTW_EXPORT(0x0280b278, &enter_PriestBossActorNormalRoot_0280b278);
BOTW_EXPORT(0x0327878c, &enter_WeaponEquipedAI_0327878c);
BOTW_EXPORT(0x0281a6c8, &calc_PriestBossEyeBeamThird_0281a6c8);
BOTW_EXPORT(0x02d2c41c, &isFinishedPlayerSwim_02d2c41c);
BOTW_EXPORT(0x026f7c30, &enter_LandHumEnemyFindPlayer_026f7c30);
BOTW_EXPORT(0x0297bbb8, &calc_WindGenerator_0297bbb8);
BOTW_EXPORT(0x024ff6fc, &leave_AssassinMiddleDlcGrabAdapter_024ff6fc);
BOTW_EXPORT(0x027c98ec, &enter_NPCTalkBalloon_027c98ec);
BOTW_EXPORT(0x032714f8, &calc_BasicStatusRoot_032714f8);
BOTW_EXPORT(0x032756f0, &calc_SignalFlowchartRootAI_032756f0);
BOTW_EXPORT(0x024f68d4, &leave_AssassinBossRootBase_024f68d4);
BOTW_EXPORT(0x029903fc, &leave_WolfLinkChainAttack_029903fc);
BOTW_EXPORT(0x0254ed1c, &isFinishedCloseSmallAttack_0254ed1c);
BOTW_EXPORT(0x024cd45c, &leave_AncientNecklaceBall_024cd45c);
BOTW_EXPORT(0x02543b34, &enter_ChuchuNavMoveTarget_02543b34);
BOTW_EXPORT(0x02588bec, &calc_DungeonRotateTag4WaterApp_02588bec);
BOTW_EXPORT(0x0259e08c, &calc_EnemyConfuse_0259e08c);
BOTW_EXPORT(0x0265b6d0, &calc_GolemNormal_0265b6d0);
BOTW_EXPORT(0x02682a30, &calc_GuardianMiniBeam_02682a30);
BOTW_EXPORT(0x0277dcb0, &enter_NavMeshTurnAwayFromHitPos_0277dcb0);
BOTW_EXPORT(0x0290a1f0, &calc_SunazarashiTowing_0290a1f0);
BOTW_EXPORT(0x027509e8, &enter_LynelRodeo_027509e8);
BOTW_EXPORT(0x028dab84, &leave_SiteBossSwordApproachRoot_028dab84);
BOTW_EXPORT(0x027fe254, &calc_PreyStun_027fe254);
BOTW_EXPORT(0x02545230, &loadParams_ChuchuRoot_02545230);
BOTW_EXPORT(0x025ce748, &enter_EnemyNoticeLimit_025ce748);
BOTW_EXPORT(0x025088b4, &enter_BackAttackEnemyBattle_025088b4);
BOTW_EXPORT(0x0260b040, &init_FishGoToAndNibble_0260b040);
BOTW_EXPORT(0x02731b04, &enter_LOSFurthestHitPointFinder_02731b04);
BOTW_EXPORT(0x02524174, &enter_BowEquiped_02524174);
BOTW_EXPORT(0x0254fa40, &enter_CollaborationShootingStarRoot_0254fa40);
BOTW_EXPORT(0x02647618, &isFinishedGanonThrowActorRoot_02647618);
BOTW_EXPORT(0x02882d14, &enter_SandwormFindTarget_02882d14);
BOTW_EXPORT(0x0289750c, &enter_SeqTimeredTwoAction_0289750c);
BOTW_EXPORT(0x028e3610, &calc_SiteBossSwordRoot_028e3610);
BOTW_EXPORT(0x028fd150, &enter_StalPartNormal_028fd150);
BOTW_EXPORT(0x025bbcdc, &leave_EnemyMimicrySelect_025bbcdc);
BOTW_EXPORT(0x0265a2f8, &calc_GolemClimbedTimeSelect_0265a2f8);
BOTW_EXPORT(0x028fef48, &enter_StalPartRoot_028fef48);
BOTW_EXPORT(0x026e5a48, &dtor_KokkoAngry_026e5a48);
BOTW_EXPORT(0x0288d744, &enter_SeqAnimalAttack_0288d744);
BOTW_EXPORT(0x028bc0f0, &calc_SiteBossLswordRoot_028bc0f0);
BOTW_EXPORT(0x026ea678, &calc_KorokFlowerRoot_026ea678);
BOTW_EXPORT(0x028abfc4, &enter_SiteBossBlowOff_028abfc4);
BOTW_EXPORT(0x0259f76c, &leave_EnemyCutRope_0259f76c);
BOTW_EXPORT(0x025d098c, &isFinishedEnemyNoticeSoundSensitiveTimer_025d098c);
BOTW_EXPORT(0x026af6b8, &enter_HomePosDistanceSelector_026af6b8);
BOTW_EXPORT(0x0293b7a0, &leave_TowingPlayer_0293b7a0);
BOTW_EXPORT(0x02501fe4, &enter_AssassinShooterBattle_02501fe4);
BOTW_EXPORT(0x0258ca78, &dtor_EarthReleaseAttack_0258ca78);
BOTW_EXPORT(0x02651434, &calc_GetItemNormal_02651434);
BOTW_EXPORT(0x026c4240, &enter_HorseRideDamagedSelector_026c4240);
BOTW_EXPORT(0x02860e4c, &handleMessage_RemainsFireDroneNormal_02860e4c);
BOTW_EXPORT(0x02888d10, &init_SandwormRoot_02888d10);
BOTW_EXPORT(0x0288a998, &init_SandwormRRoot_0288a998);
BOTW_EXPORT(0x025b535c, &leave_EnemyHideGrass_025b535c);
BOTW_EXPORT(0x02638030, &init_GanonBeastRoot_02638030);
BOTW_EXPORT(0x026593e0, &enter_GolemChemicalResetSelect_026593e0);
BOTW_EXPORT(0x027160a8, &enter_LastAttackerSelect_027160a8);
BOTW_EXPORT(0x027fe160, &enter_PreyStun_027fe160);
BOTW_EXPORT(0x0327235c, &calc_EventTagRootAI_0327235c);
BOTW_EXPORT(0x024f8c60, &calc_AssassinFieldShooterBattle_024f8c60);
BOTW_EXPORT(0x02645b1c, &enter_GanonShockRoot_02645b1c);
BOTW_EXPORT(0x02875728, &calc_RitoHeroSoulGiftRoot_02875728);
BOTW_EXPORT(0x0288c878, &leave_SandwormStun_0288c878);
BOTW_EXPORT(0x028d8808, &dtor_SiteBossSpearThrow_028d8808);
BOTW_EXPORT(0x028da374, &isFinishedSiteBossSwordApproachRoot_028da374);
BOTW_EXPORT(0x0262e534, &leave_GanonApproachOnFloorRoot_0262e534);
BOTW_EXPORT(0x02664ed0, &leave_GolemSleepNormal_02664ed0);
BOTW_EXPORT(0x028a8a78, &leave_SiteBossApproachRoot_028a8a78);
BOTW_EXPORT(0x02900fc0, &calc_StoneOctarockGuardNearTarget_02900fc0);
BOTW_EXPORT(0x02632c38, &enter_GanonBattleOnWallRoot_02632c38);
BOTW_EXPORT(0x026d2388, &calc_InsectEscape_026d2388);
BOTW_EXPORT(0x027e44cc, &enter_OnRagdollSelect_027e44cc);
BOTW_EXPORT(0x02895414, &calc_SeqRandomRepeat_02895414);

} // namespace uking::ai
