// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_ai_02859454(void* self) {
    botw::GuestLocal<LocalStorage<0x710u>> local_buf;
    auto* tmp_1 = rawPtr(botw::global_at<gptr<void>, 0x10463f38u>());
    const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_2;
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_3;
    if (!(rawPtr(botw::global_at<gptr<void>, 0x10463f38u>()) == nullptr)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x2cu) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x34u) = static_cast<u8>(0u);
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x38u))) == -1) {
            botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                                  0u);
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u)) == 0u)) {
                auto* ptr_res_5 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
                const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_5, 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_6);
                const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_5, 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_8);
                const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_5, 0x2cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_10);
            }
        } else {
            const u32 res_12 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x34u)));
            auto* ptr_res_13 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x34u)),
                static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x38u)),
                static_cast<u32>(fieldAt<u8>(tmp_1, 0x3cu)));
            if (!(ptr_res_13 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                }
                const u32 res_15 =
                    virtualCall<u32>(ptr_res_13, 0xe8u, 0u, 0x10485cdcu,
                                     rawPtr(fieldAt<gptr<void>>(ptr_res_13, 0xe8u)),
                                     static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(ptr_res_13, 0xe8u)), 0xcu)));
                void* ptr_val_16 = ptr_res_13;
                if (!(res_15 != 0u)) {
                    ptr_val_16 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                                      ptr_val_16);
            }
            if (res_12 == 0u) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u)) == 0u)) {
                    auto* ptr_res_17 = botw::abi::call<void*>(
                        0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
                    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_17, 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_18);
                    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_17, 0x1cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_20);
                    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_17, 0x2cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_22);
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_12);
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u)) == 0u)) {
                    auto* ptr_res_24 = botw::abi::call<void*>(
                        0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
                    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_25);
                    const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0x1cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_27);
                    const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0x2cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_29);
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 2u);
    }
    const u32 tmp_31 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    const u32 tmp_32 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    const u32 tmp_33 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_32;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_33;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_31;
    const u32 res_34 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
    if (!(res_34 == 0u)) {
        const u32 tmp_35 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x40u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x38u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_35) == -1) {
            botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                                  0u);
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu)) == 0u)) {
                auto* ptr_res_36 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
                const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_36, 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_37);
                const f32 ftmp_39 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_36, 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_39);
                const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_36, 0x2cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_41);
            }
        } else {
            const u32 res_43 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
            auto* ptr_res_44 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                                       static_cast<u32>(fieldAt<u8>(self, 0x28u)));
            if (!(ptr_res_44 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                }
                const u32 res_47 = virtualCall<u32>(ptr_res_44, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_48 = ptr_res_44;
                if (!(res_47 != 0u)) {
                    ptr_val_48 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u),
                                      ptr_val_48);
            }
            if (res_43 == 0u) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu)) == 0u)) {
                    auto* ptr_res_49 = botw::abi::call<void*>(
                        0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
                    const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_49, 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_50);
                    const f32 ftmp_52 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_49, 0x1cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_52);
                    const f32 ftmp_54 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_49, 0x2cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_54);
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_43);
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu)) == 0u)) {
                    auto* ptr_res_56 = botw::abi::call<void*>(
                        0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
                    const f32 ftmp_57 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_56, 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_57);
                    const f32 ftmp_59 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_56, 0x1cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_59);
                    const f32 ftmp_61 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_56, 0x2cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_61);
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u), 2u);
    }
    const u32 tmp_63 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    const u32 tmp_64 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_63;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_64;
    auto* tmp_65 = rawPtr(botw::global_at<gptr<void>, 0x1046d6d8u>());
    const u32 tmp_66 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_66;
    u32 val_336 = 0u;
    if (rawPtr(botw::global_at<gptr<void>, 0x1046d6d8u>()) == nullptr) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
        const u32 res_67 = botw::abi::call<u32>(0x02859044u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
        if (res_67 == 0u) {
            const f32 ftmp_68 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
            const f32 ftmp_70 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
            const f32 ftmp_72 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_70);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_72);
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_68);
            const u32 res_74 =
                botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
            if (!(res_74 == 0u)) {
                const u32 tmp_75 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = 0u;
                fieldAt<u8>(local_buf.ptr(), 0x5cu) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x54u) = static_cast<u8>(0u);
                if (static_cast<s32>(tmp_75) == -1) {
                    botw::abi::call<void>(0x031f9dc0u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 0u);
                    if (!(res_67 == 0u)) {
                        fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                        const u32 res_76 = botw::abi::call<u32>(
                            0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                        botw::abi::call<void>(
                            0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_76,
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                    }
                } else {
                    const u32 res_77 = botw::abi::call<u32>(
                        0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
                    auto* ptr_res_78 = botw::abi::call<void*>(
                        0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                        static_cast<u32>(fieldAt<u8>(self, 0x28u)));
                    if (!(ptr_res_78 == nullptr)) {
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        }
                        const u32 res_80 = virtualCall<u32>(ptr_res_78, 0xe8u, 0u, 0x10485cdcu);
                        void* ptr_val_81 = ptr_res_78;
                        if (!(res_80 != 0u)) {
                            ptr_val_81 = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                              ptr_val_81);
                    }
                    if (res_77 == 0u) {
                        if (!(res_67 == 0u)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                            const u32 res_82 = botw::abi::call<u32>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                            botw::abi::call<void>(
                                0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_82,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                        }
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_77);
                        if (!(res_67 == 0u)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                            const u32 res_83 = botw::abi::call<u32>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                            botw::abi::call<void>(
                                0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_83,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                        }
                    }
                }
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                      2u);
            }
        } else {
            auto* tmp_84 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_85 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_85);
            const f32 ftmp_87 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
            const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_87);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_89);
            const f32 ftmp_91 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
            const f32 ftmp_92 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
            const f32 ftmp_93 = static_cast<f32>(fieldAt<be<f32>>(tmp_84, 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(ftmp_93);
            const u32 tmp_95 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x60u));
            const f32 ftmp_96 = static_cast<f32>(fieldAt<be<f32>>(tmp_84, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(ftmp_96);
            const u32 tmp_98 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
            const f32 ftmp_99 = static_cast<f32>(fieldAt<be<f32>>(tmp_84, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_99);
            const u32 tmp_101 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x80u) = tmp_98;
            fieldAt<be<u32>>(local_buf.ptr(), 0x84u) = tmp_101;
            const f32 ftmp_102 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x7cu) = tmp_95;
            const f32 ftmp_106 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu))) -
                static_cast<f64>(ftmp_91));
            const f32 ftmp_107 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u))) -
                static_cast<f64>(ftmp_92));
            fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(ftmp_106);
            fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(ftmp_107);
            const u32 tmp_108 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
            const u32 tmp_109 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_108;
            const f32 ftmp_110 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_109;
            const f32 ftmp_112 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_102) - static_cast<f64>(ftmp_85)));
            const u32 tmp_114 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_114;
            f32 fval_137 = 0.0f;
            f32 fval_138 = 0.0f;
            if (static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(ftmp_112) * static_cast<f64>(ftmp_112)) +
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_110) *
                                                           static_cast<f64>(ftmp_110))))))))) >
                static_cast<f64>(0.0f)) {
                const f32 ftmp_121 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>((-(
                                (static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         (1.0 /
                                          std::sqrt(static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                               static_cast<f64>(static_cast<f32>(
                                                   ((static_cast<f64>(ftmp_112) *
                                                     static_cast<f64>(ftmp_112)) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(ftmp_110) *
                                                        static_cast<f64>(ftmp_110)))))))))))) *
                                     static_cast<f64>(
                                         (1.0 /
                                          std::sqrt(static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                               static_cast<f64>(static_cast<f32>(
                                                   ((static_cast<f64>(ftmp_112) *
                                                     static_cast<f64>(ftmp_112)) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(ftmp_110) *
                                                        static_cast<f64>(ftmp_110)))))))))))))) *
                                 static_cast<f64>(static_cast<f32>((
                                     (static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                     static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_112) * static_cast<f64>(ftmp_112)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_110) *
                                                              static_cast<f64>(ftmp_110)))))))))) -
                                static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                               ((static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                static_cast<f64>(static_cast<f32>(
                                                    ((static_cast<f64>(ftmp_112) *
                                                      static_cast<f64>(ftmp_112)) +
                                                     static_cast<f64>(static_cast<f32>(
                                                         static_cast<f64>(ftmp_110) *
                                                         static_cast<f64>(ftmp_110)))))))))))) *
                                static_cast<f64>(0.5f))))))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                const f32 ftmp_123 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>((-(
                                (static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         (1.0 /
                                          std::sqrt(static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                               static_cast<f64>(static_cast<f32>(
                                                   ((static_cast<f64>(ftmp_112) *
                                                     static_cast<f64>(ftmp_112)) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(ftmp_110) *
                                                        static_cast<f64>(ftmp_110)))))))))))) *
                                     static_cast<f64>(
                                         (1.0 /
                                          std::sqrt(static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                static_cast<f64>(static_cast<f32>(
                                                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                               static_cast<f64>(static_cast<f32>(
                                                   ((static_cast<f64>(ftmp_112) *
                                                     static_cast<f64>(ftmp_112)) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(ftmp_110) *
                                                        static_cast<f64>(ftmp_110)))))))))))))) *
                                 static_cast<f64>(static_cast<f32>((
                                     (static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                      static_cast<f64>(static_cast<f32>(
                                          fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                     static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_112) * static_cast<f64>(ftmp_112)) +
                                         static_cast<f64>(
                                             static_cast<f32>(static_cast<f64>(ftmp_110) *
                                                              static_cast<f64>(ftmp_110)))))))))) -
                                static_cast<f64>(3.0f))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                               ((static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                static_cast<f64>(static_cast<f32>(
                                                    ((static_cast<f64>(ftmp_112) *
                                                      static_cast<f64>(ftmp_112)) +
                                                     static_cast<f64>(static_cast<f32>(
                                                         static_cast<f64>(ftmp_110) *
                                                         static_cast<f64>(ftmp_110)))))))))))) *
                                static_cast<f64>(0.5f))))))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_123);
                fval_137 = ftmp_123;
                fval_138 = ftmp_121;
            } else {
                const f32 ftmp_131 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                const f32 ftmp_133 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_133);
                fval_137 = ftmp_133;
                fval_138 = ftmp_131;
            }
            const f32 ftmp_139 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) +
                static_cast<f64>(fval_137));
            const f32 ftmp_143 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) +
                static_cast<f64>(fval_138));
            const f32 ftmp_144 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) +
                static_cast<f64>(1.0f));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_143);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_144);
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_139);
            const u32 res_145 =
                botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
            if (!(res_145 == 0u)) {
                const u32 tmp_146 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = 0u;
                fieldAt<u8>(local_buf.ptr(), 0x5cu) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x54u) = static_cast<u8>(0u);
                if (static_cast<s32>(tmp_146) == -1) {
                    botw::abi::call<void>(0x031f9dc0u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 0u);
                    if (!(res_67 == 0u)) {
                        fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                        const u32 res_147 = botw::abi::call<u32>(
                            0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                        botw::abi::call<void>(
                            0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_147,
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                    }
                } else {
                    const u32 res_148 = botw::abi::call<u32>(
                        0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
                    auto* ptr_res_149 = botw::abi::call<void*>(
                        0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                        static_cast<u32>(fieldAt<u8>(self, 0x28u)));
                    if (!(ptr_res_149 == nullptr)) {
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        }
                        const u32 res_151 = virtualCall<u32>(ptr_res_149, 0xe8u, 0u, 0x10485cdcu);
                        void* ptr_val_152 = ptr_res_149;
                        if (!(res_151 != 0u)) {
                            ptr_val_152 = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                              ptr_val_152);
                    }
                    if (res_148 == 0u) {
                        if (!(res_67 == 0u)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                            const u32 res_153 = botw::abi::call<u32>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                            botw::abi::call<void>(
                                0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_153,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                        }
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_148);
                        if (!(res_67 == 0u)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                            const u32 res_154 = botw::abi::call<u32>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                            botw::abi::call<void>(
                                0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_154,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                        }
                    }
                }
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                      2u);
            }
        }
        val_336 = res_67;
    } else {
        u32 val_335 = 0u;
        if (rawPtr(fieldAt<gptr<void>>(tmp_65, 0x14u)) == nullptr) {
            fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
            const u32 res_156 = botw::abi::call<u32>(
                0x02859044u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
            if (res_156 == 0u) {
                const f32 ftmp_157 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
                const f32 ftmp_159 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
                const f32 ftmp_161 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_159);
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_161);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_157);
                const u32 res_163 =
                    botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
                if (!(res_163 == 0u)) {
                    const u32 tmp_164 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = 0u;
                    fieldAt<u8>(local_buf.ptr(), 0x5cu) = static_cast<u8>(0u);
                    fieldAt<u8>(local_buf.ptr(), 0x54u) = static_cast<u8>(0u);
                    if (static_cast<s32>(tmp_164) == -1) {
                        botw::abi::call<void>(0x031f9dc0u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 0u);
                        if (!(res_156 == 0u)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                            const u32 res_165 = botw::abi::call<u32>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                            botw::abi::call<void>(
                                0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_165,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                        }
                    } else {
                        const u32 res_166 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
                        auto* ptr_res_167 = botw::abi::call<void*>(
                            0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                            static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                            static_cast<u32>(fieldAt<u8>(self, 0x28u)));
                        if (!(ptr_res_167 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                            }
                            const u32 res_169 =
                                virtualCall<u32>(ptr_res_167, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_170 = ptr_res_167;
                            if (!(res_169 != 0u)) {
                                ptr_val_170 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                                  ptr_val_170);
                        }
                        if (res_166 == 0u) {
                            if (!(res_156 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                                const u32 res_171 = botw::abi::call<u32>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                                botw::abi::call<void>(
                                    0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_171,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                            }
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_166);
                            if (!(res_156 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                                const u32 res_172 = botw::abi::call<u32>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                                botw::abi::call<void>(
                                    0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_172,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                            }
                        }
                    }
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 2u);
                }
            } else {
                auto* tmp_173 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_174 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_174);
                const f32 ftmp_176 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_178 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_176);
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_178);
                const f32 ftmp_180 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
                const f32 ftmp_181 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_182 = static_cast<f32>(fieldAt<be<f32>>(tmp_173, 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(ftmp_182);
                const u32 tmp_184 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x60u));
                const f32 ftmp_185 = static_cast<f32>(fieldAt<be<f32>>(tmp_173, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(ftmp_185);
                const u32 tmp_187 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
                const f32 ftmp_188 = static_cast<f32>(fieldAt<be<f32>>(tmp_173, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_188);
                const u32 tmp_190 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x80u) = tmp_187;
                fieldAt<be<u32>>(local_buf.ptr(), 0x84u) = tmp_190;
                const f32 ftmp_191 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x7cu) = tmp_184;
                const f32 ftmp_195 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu))) -
                    static_cast<f64>(ftmp_180));
                const f32 ftmp_196 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u))) -
                    static_cast<f64>(ftmp_181));
                fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(ftmp_195);
                fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(ftmp_196);
                const u32 tmp_197 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
                const u32 tmp_198 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_197;
                const f32 ftmp_199 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_198;
                const f32 ftmp_201 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_191) - static_cast<f64>(ftmp_174)));
                const u32 tmp_203 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_203;
                f32 fval_226 = 0.0f;
                f32 fval_227 = 0.0f;
                if (static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_201) * static_cast<f64>(ftmp_201)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_199) *
                                                                static_cast<f64>(ftmp_199))))))))) >
                    static_cast<f64>(0.0f)) {
                    const f32 ftmp_210 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>((-(
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_201) *
                                                        static_cast<f64>(ftmp_201)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_199) *
                                                           static_cast<f64>(ftmp_199)))))))))))) *
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_201) *
                                                        static_cast<f64>(ftmp_201)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_199) *
                                                           static_cast<f64>(ftmp_199)))))))))))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         ((static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                          static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(ftmp_201) *
                                                static_cast<f64>(ftmp_201)) +
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_199) *
                                                   static_cast<f64>(ftmp_199)))))))))) -
                                    static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((
                                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_201) *
                                                        static_cast<f64>(ftmp_201)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_199) *
                                                           static_cast<f64>(ftmp_199)))))))))))) *
                                    static_cast<f64>(0.5f))))))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                    const f32 ftmp_212 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>((-(
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_201) *
                                                        static_cast<f64>(ftmp_201)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_199) *
                                                           static_cast<f64>(ftmp_199)))))))))))) *
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_201) *
                                                        static_cast<f64>(ftmp_201)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_199) *
                                                           static_cast<f64>(ftmp_199)))))))))))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         ((static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                          static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(ftmp_201) *
                                                static_cast<f64>(ftmp_201)) +
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_199) *
                                                   static_cast<f64>(ftmp_199)))))))))) -
                                    static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((
                                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_201) *
                                                        static_cast<f64>(ftmp_201)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_199) *
                                                           static_cast<f64>(ftmp_199)))))))))))) *
                                    static_cast<f64>(0.5f))))))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_212);
                    fval_226 = ftmp_212;
                    fval_227 = ftmp_210;
                } else {
                    const f32 ftmp_220 = static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                    const f32 ftmp_222 = static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_222);
                    fval_226 = ftmp_222;
                    fval_227 = ftmp_220;
                }
                const f32 ftmp_228 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) +
                    static_cast<f64>(fval_226));
                const f32 ftmp_232 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) +
                    static_cast<f64>(fval_227));
                const f32 ftmp_233 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) +
                    static_cast<f64>(1.0f));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_232);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_233);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_228);
                const u32 res_234 =
                    botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
                if (!(res_234 == 0u)) {
                    const u32 tmp_235 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = 0u;
                    fieldAt<u8>(local_buf.ptr(), 0x5cu) = static_cast<u8>(0u);
                    fieldAt<u8>(local_buf.ptr(), 0x54u) = static_cast<u8>(0u);
                    if (static_cast<s32>(tmp_235) == -1) {
                        botw::abi::call<void>(0x031f9dc0u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 0u);
                        if (!(res_156 == 0u)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                            const u32 res_236 = botw::abi::call<u32>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                            botw::abi::call<void>(
                                0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_236,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                        }
                    } else {
                        const u32 res_237 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
                        auto* ptr_res_238 = botw::abi::call<void*>(
                            0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                            static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                            static_cast<u32>(fieldAt<u8>(self, 0x28u)));
                        if (!(ptr_res_238 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                            }
                            const u32 res_240 =
                                virtualCall<u32>(ptr_res_238, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_241 = ptr_res_238;
                            if (!(res_240 != 0u)) {
                                ptr_val_241 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                                  ptr_val_241);
                        }
                        if (res_237 == 0u) {
                            if (!(res_156 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                                const u32 res_242 = botw::abi::call<u32>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                                botw::abi::call<void>(
                                    0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_242,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                            }
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_237);
                            if (!(res_156 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                                const u32 res_243 = botw::abi::call<u32>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                                botw::abi::call<void>(
                                    0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_243,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                            }
                        }
                    }
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 2u);
                }
            }
            val_335 = res_156;
        } else {
            const f32 ftmp_245 = static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(tmp_65, 0x14u)), 0x41cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(ftmp_245);
            const u32 res_247 = botw::abi::call<u32>(
                0x02859044u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
            if (res_247 == 0u) {
                const f32 ftmp_248 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
                const f32 ftmp_250 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
                const f32 ftmp_252 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_250);
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_252);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_248);
                const u32 res_254 =
                    botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
                if (!(res_254 == 0u)) {
                    const u32 tmp_255 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = 0u;
                    fieldAt<u8>(local_buf.ptr(), 0x5cu) = static_cast<u8>(0u);
                    fieldAt<u8>(local_buf.ptr(), 0x54u) = static_cast<u8>(0u);
                    if (static_cast<s32>(tmp_255) == -1) {
                        botw::abi::call<void>(0x031f9dc0u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 0u);
                        if (!(res_247 == 0u)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                            const u32 res_256 = botw::abi::call<u32>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                            botw::abi::call<void>(
                                0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_256,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                        }
                    } else {
                        const u32 res_257 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
                        auto* ptr_res_258 = botw::abi::call<void*>(
                            0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                            static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                            static_cast<u32>(fieldAt<u8>(self, 0x28u)));
                        if (!(ptr_res_258 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                            }
                            const u32 res_260 =
                                virtualCall<u32>(ptr_res_258, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_261 = ptr_res_258;
                            if (!(res_260 != 0u)) {
                                ptr_val_261 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                                  ptr_val_261);
                        }
                        if (res_257 == 0u) {
                            if (!(res_247 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                                const u32 res_262 = botw::abi::call<u32>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                                botw::abi::call<void>(
                                    0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_262,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                            }
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_257);
                            if (!(res_247 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                                const u32 res_263 = botw::abi::call<u32>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                                botw::abi::call<void>(
                                    0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_263,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                            }
                        }
                    }
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 2u);
                }
            } else {
                auto* tmp_264 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_265 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_265);
                const f32 ftmp_267 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_269 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_267);
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_269);
                const f32 ftmp_271 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
                const f32 ftmp_272 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_273 = static_cast<f32>(fieldAt<be<f32>>(tmp_264, 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(ftmp_273);
                const u32 tmp_275 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x60u));
                const f32 ftmp_276 = static_cast<f32>(fieldAt<be<f32>>(tmp_264, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(ftmp_276);
                const u32 tmp_278 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
                const f32 ftmp_279 = static_cast<f32>(fieldAt<be<f32>>(tmp_264, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_279);
                const u32 tmp_281 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x80u) = tmp_278;
                fieldAt<be<u32>>(local_buf.ptr(), 0x84u) = tmp_281;
                const f32 ftmp_282 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x7cu) = tmp_275;
                const f32 ftmp_286 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu))) -
                    static_cast<f64>(ftmp_271));
                const f32 ftmp_287 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u))) -
                    static_cast<f64>(ftmp_272));
                fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(ftmp_286);
                fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(ftmp_287);
                const u32 tmp_288 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
                const u32 tmp_289 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_288;
                const f32 ftmp_290 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_289;
                const f32 ftmp_292 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(
                    static_cast<f32>(static_cast<f64>(ftmp_282) - static_cast<f64>(ftmp_265)));
                const u32 tmp_294 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_294;
                f32 fval_317 = 0.0f;
                f32 fval_318 = 0.0f;
                if (static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_292) * static_cast<f64>(ftmp_292)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_290) *
                                                                static_cast<f64>(ftmp_290))))))))) >
                    static_cast<f64>(0.0f)) {
                    const f32 ftmp_301 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>((-(
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_292) *
                                                        static_cast<f64>(ftmp_292)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_290) *
                                                           static_cast<f64>(ftmp_290)))))))))))) *
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_292) *
                                                        static_cast<f64>(ftmp_292)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_290) *
                                                           static_cast<f64>(ftmp_290)))))))))))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         ((static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                          static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(ftmp_292) *
                                                static_cast<f64>(ftmp_292)) +
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_290) *
                                                   static_cast<f64>(ftmp_290)))))))))) -
                                    static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((
                                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_292) *
                                                        static_cast<f64>(ftmp_292)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_290) *
                                                           static_cast<f64>(ftmp_290)))))))))))) *
                                    static_cast<f64>(0.5f))))))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                    const f32 ftmp_303 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>((-(
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_292) *
                                                        static_cast<f64>(ftmp_292)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_290) *
                                                           static_cast<f64>(ftmp_290)))))))))))) *
                                         static_cast<f64>(
                                             (1.0 /
                                              std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_292) *
                                                        static_cast<f64>(ftmp_292)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_290) *
                                                           static_cast<f64>(ftmp_290)))))))))))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         ((static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                           static_cast<f64>(static_cast<f32>(
                                               fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                          static_cast<f64>(static_cast<f32>(
                                              ((static_cast<f64>(ftmp_292) *
                                                static_cast<f64>(ftmp_292)) +
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(ftmp_290) *
                                                   static_cast<f64>(ftmp_290)))))))))) -
                                    static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((
                                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                                  (static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_292) *
                                                        static_cast<f64>(ftmp_292)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_290) *
                                                           static_cast<f64>(ftmp_290)))))))))))) *
                                    static_cast<f64>(0.5f))))))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_303);
                    fval_317 = ftmp_303;
                    fval_318 = ftmp_301;
                } else {
                    const f32 ftmp_311 = static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                    const f32 ftmp_313 = static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_313);
                    fval_317 = ftmp_313;
                    fval_318 = ftmp_311;
                }
                const f32 ftmp_319 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) +
                    static_cast<f64>(fval_317));
                const f32 ftmp_323 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) +
                    static_cast<f64>(fval_318));
                const f32 ftmp_324 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) +
                    static_cast<f64>(1.0f));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_323);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_324);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_319);
                const u32 res_325 =
                    botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
                if (!(res_325 == 0u)) {
                    const u32 tmp_326 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = 0u;
                    fieldAt<u8>(local_buf.ptr(), 0x5cu) = static_cast<u8>(0u);
                    fieldAt<u8>(local_buf.ptr(), 0x54u) = static_cast<u8>(0u);
                    if (static_cast<s32>(tmp_326) == -1) {
                        botw::abi::call<void>(0x031f9dc0u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 0u);
                        if (!(res_247 == 0u)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                            const u32 res_327 = botw::abi::call<u32>(
                                0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                            botw::abi::call<void>(
                                0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_327,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                        }
                    } else {
                        const u32 res_328 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
                        auto* ptr_res_329 = botw::abi::call<void*>(
                            0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
                            static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                            static_cast<u32>(fieldAt<u8>(self, 0x28u)));
                        if (!(ptr_res_329 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1014777cu;
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                            }
                            const u32 res_331 =
                                virtualCall<u32>(ptr_res_329, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_332 = ptr_res_329;
                            if (!(res_331 != 0u)) {
                                ptr_val_332 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u),
                                                  ptr_val_332);
                        }
                        if (res_328 == 0u) {
                            if (!(res_247 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                                const u32 res_333 = botw::abi::call<u32>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                                botw::abi::call<void>(
                                    0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_333,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                            }
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_328);
                            if (!(res_247 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x8000087u;
                                const u32 res_334 = botw::abi::call<u32>(
                                    0x030e0414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u));
                                botw::abi::call<void>(
                                    0x037d6ab8u, (reinterpret_cast<u8*>(self) + 0x38u), res_334,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0u, 1u);
                            }
                        }
                    }
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x54u), 2u);
                }
            }
            val_335 = res_247;
        }
        val_336 = val_335;
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 0x20u,
                          0x34u, 0x285a6b4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x708u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x101477e8u>("IsProtected");
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), val_336,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x101477f4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x101477d8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101477e0u>("\347\231\272\345\260\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 0x20u,
                          0x34u, 0x285a750u, 0u);
    return;
}

u32 helper_ai_0266be9c(void* self) {
    botw::GuestLocal<LocalStorage<0xf8u>> local_buf;
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x480u))) != 11) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xacu) = static_cast<f32>(ftmp_3);
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xacu));
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xb0u) = static_cast<f32>(ftmp_6);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xb0u));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xb4u) = static_cast<f32>(ftmp_9);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xb4u));
        auto* tmp_12 = rawPtr(botw::global_at<gptr<void>, 0x1046fe50u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = tmp_5;
        fieldAt<be<u32>>(local_buf.ptr(), 0x74u) = tmp_8;
        fieldAt<be<u32>>(local_buf.ptr(), 0x78u) = tmp_11;
        if (tmp_12 == nullptr) {
            auto* ptr_res_13 = virtualCall<void*>(tmp_1, 0xe8u, 44u);
            if (ptr_res_13 == nullptr) {
                return 0u;
            } else {
                botw::abi::call<void>(0x034677b0u, ptr_res_13,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x7cu),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u), 5.0f);
                const u32 res_14 = botw::abi::call<u32>(
                    0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u));
                botw::abi::call<void>(0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u),
                                      2u);
                if ((res_14 ^ 0x1u) != 0u) {
                    return 1u;
                } else {
                    u32 loop_val_15 = 0x10u;
                    u32 loop_val_16 = 0u;
                    u32 loop_exit_32 = 0u;
                    while (true) {
                        auto* tmp_33 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        const f32 ftmp_34 = static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = (loop_val_16 ^ 0x80000000u);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_34);
                        const u32 tmp_36 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                        const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(tmp_33, 0x210u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_37);
                        const u32 tmp_39 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x43300000u;
                        const f64 ftmp_40 =
                            static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x28u));
                        const f32 ftmp_42 = static_cast<f32>(fieldAt<be<f32>>(tmp_33, 0x220u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = tmp_36;
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_42);
                        const u32 tmp_44 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x98u) = tmp_39;
                        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x9cu) = tmp_44;
                        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
                            static_cast<f32>(static_cast<f64>(0.392699093f) *
                                             static_cast<f64>(static_cast<f32>(
                                                 (static_cast<f64>(ftmp_40) -
                                                  static_cast<f64>(4503601774854144.0))))));
                        botw::abi::call<void>(0x020225b4u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc4u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                        botw::abi::call<void>(0x03c6fe08u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc4u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u));
                        const u32 tmp_45 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
                        const u32 tmp_46 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
                        const u32 tmp_47 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
                        const f32 ftmp_52 =
                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x94u))) *
                                             static_cast<f64>(5.0f));
                        const f32 ftmp_53 =
                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x98u))) *
                                             static_cast<f64>(5.0f));
                        const f32 ftmp_54 =
                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x9cu))) *
                                             static_cast<f64>(5.0f));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(ftmp_52);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_53);
                        const u32 tmp_56 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_46;
                        fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(ftmp_54);
                        const u32 tmp_57 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
                        const u32 tmp_58 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0xa0u) = tmp_56;
                        fieldAt<be<u32>>(local_buf.ptr(), 0xa4u) = tmp_58;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_45;
                        const f32 ftmp_59 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                        const f32 ftmp_60 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0xa8u) = tmp_57;
                        const f32 ftmp_61 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa8u));
                        const f32 ftmp_63 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa0u));
                        const f32 ftmp_64 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa4u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_47;
                        const f32 ftmp_65 =
                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) +
                                             static_cast<f64>(ftmp_61));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(static_cast<f32>(
                            static_cast<f64>(ftmp_59) + static_cast<f64>(ftmp_63)));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(static_cast<f32>(
                            static_cast<f64>(ftmp_60) + static_cast<f64>(ftmp_64)));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_65);
                        botw::abi::call<void>(0x034677b0u, ptr_res_13,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x7cu),
                                              local_buf.ptr(), 1.0f);
                        const u32 res_67 = botw::abi::call<u32>(
                            0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u));
                        if (res_67 == 0u) {
                            botw::abi::call<void>(
                                0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 2u);
                            if ((loop_val_15 + 0xffffffffu) != 0u) {
                                loop_val_15 = (loop_val_15 + 0xffffffffu);
                                loop_val_16 = (loop_val_16 + 0x1u);
                                continue;
                            } else {
                                loop_val_15 = (loop_val_15 + 0xffffffffu);
                                loop_val_16 = (loop_val_16 + 0x1u);
                                loop_exit_32 = 2u;
                                break;
                            }
                        } else {
                            f32 fval_74 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485d38u>()) !=
                                  0u)) {
                                const f32 ftmp_71 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                                botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
                                botw::global_at<be<u32>, 0x10485d38u>() = 1u;
                                fval_74 = ftmp_71;
                            }
                            const f32 ftmp_75 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x78u));
                            const f32 ftmp_77 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x70u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_75);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_77);
                            const u32 tmp_79 =
                                static_cast<u32>(botw::global_at<be<u32>, 0x10549ddcu>());
                            const f32 ftmp_80 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(ftmp_80);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_79;
                            const f32 ftmp_82 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(0.0f);
                            const u32 tmp_84 =
                                static_cast<u32>(botw::global_at<be<u32>, 0x10549de0u>());
                            const u32 tmp_85 =
                                static_cast<u32>(botw::global_at<be<u32>, 0x10549de4u>());
                            fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_84;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_85;
                            fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(ftmp_82);
                            const f32 ftmp_86 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(fval_74);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_86);
                            fieldAt<u8>(local_buf.ptr(), 0x60u) = static_cast<u8>(0xffffffffu);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(3.5f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(-1.0f);
                            u32 val_88 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_13, 0xcu));
                            if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_13, 0xcu)) != 0u)) {
                                val_88 = static_cast<u32>(botw::global_at<be<u32>, 0x1046fe50u>());
                            }
                            const u32 res_89 = botw::abi::call<u32>(
                                0x0347f1b4u, val_88, ptr_res_13,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u);
                            if (res_89 == 0u) {
                                botw::abi::call<void>(
                                    0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                                    2u);
                                if ((loop_val_15 + 0xffffffffu) != 0u) {
                                    loop_val_15 = (loop_val_15 + 0xffffffffu);
                                    loop_val_16 = (loop_val_16 + 0x1u);
                                    continue;
                                } else {
                                    loop_val_15 = (loop_val_15 + 0xffffffffu);
                                    loop_val_16 = (loop_val_16 + 0x1u);
                                    loop_exit_32 = 2u;
                                    break;
                                }
                            } else {
                                loop_exit_32 = 1u;
                                break;
                            }
                        }
                    }
                    if (loop_exit_32 == 1u) {
                        botw::abi::call<void>(0x0347339cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 2u);
                        return 0u;
                    } else {
                        return 1u;
                    }
                }
            }
        } else {
            const u32 res_90 =
                botw::abi::call<u32>(0x03483b50u, static_cast<u32>(fieldAt<be<u32>>(tmp_12, 0x24u)),
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u));
            if (res_90 == 0u) {
                return 0u;
            } else {
                auto* ptr_res_91 =
                    virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
                if (ptr_res_91 == nullptr) {
                    return 0u;
                } else {
                    botw::abi::call<void>(0x034677b0u, ptr_res_91,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x7cu),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u), 5.0f);
                    const u32 res_92 = botw::abi::call<u32>(
                        0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u));
                    botw::abi::call<void>(0x0347339cu,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u), 2u);
                    if ((res_92 ^ 0x1u) != 0u) {
                        return 1u;
                    } else {
                        u32 loop_val_93 = 0x10u;
                        u32 loop_val_94 = 0u;
                        u32 loop_exit_110 = 0u;
                        while (true) {
                            auto* tmp_111 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_112 = static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = (loop_val_94 ^ 0x80000000u);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_112);
                            const u32 tmp_114 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                            const f32 ftmp_115 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_111, 0x210u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_115);
                            const u32 tmp_117 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x43300000u;
                            const f64 ftmp_118 =
                                static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x28u));
                            const f32 ftmp_120 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_111, 0x220u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = tmp_114;
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_120);
                            const u32 tmp_122 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x98u) = tmp_117;
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x9cu) = tmp_122;
                            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
                                static_cast<f32>(static_cast<f64>(0.392699093f) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     (static_cast<f64>(ftmp_118) -
                                                      static_cast<f64>(4503601774854144.0))))));
                            botw::abi::call<void>(0x020225b4u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc4u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                            botw::abi::call<void>(0x03c6fe08u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc4u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u));
                            const u32 tmp_123 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
                            const u32 tmp_124 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
                            const u32 tmp_125 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
                            const f32 ftmp_130 =
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x94u))) *
                                                 static_cast<f64>(5.0f));
                            const f32 ftmp_131 =
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x98u))) *
                                                 static_cast<f64>(5.0f));
                            const f32 ftmp_132 =
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x9cu))) *
                                                 static_cast<f64>(5.0f));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(ftmp_130);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_131);
                            const u32 tmp_134 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_124;
                            fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(ftmp_132);
                            const u32 tmp_135 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
                            const u32 tmp_136 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0xa0u) = tmp_134;
                            fieldAt<be<u32>>(local_buf.ptr(), 0xa4u) = tmp_136;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_123;
                            const f32 ftmp_137 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                            const f32 ftmp_138 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0xa8u) = tmp_135;
                            const f32 ftmp_139 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa8u));
                            const f32 ftmp_141 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa0u));
                            const f32 ftmp_142 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa4u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_125;
                            const f32 ftmp_143 =
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) +
                                                 static_cast<f64>(ftmp_139));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_137) +
                                                                  static_cast<f64>(ftmp_141)));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_138) +
                                                                  static_cast<f64>(ftmp_142)));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_143);
                            botw::abi::call<void>(0x034677b0u, ptr_res_91,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x7cu),
                                                  local_buf.ptr(), 1.0f);
                            const u32 res_145 = botw::abi::call<u32>(
                                0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u));
                            if (res_145 == 0u) {
                                botw::abi::call<void>(
                                    0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                                    2u);
                                if ((loop_val_93 + 0xffffffffu) != 0u) {
                                    loop_val_93 = (loop_val_93 + 0xffffffffu);
                                    loop_val_94 = (loop_val_94 + 0x1u);
                                    continue;
                                } else {
                                    loop_val_93 = (loop_val_93 + 0xffffffffu);
                                    loop_val_94 = (loop_val_94 + 0x1u);
                                    loop_exit_110 = 2u;
                                    break;
                                }
                            } else {
                                f32 fval_152 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485d38u>()) !=
                                      0u)) {
                                    const f32 ftmp_149 =
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                                    botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
                                    botw::global_at<be<u32>, 0x10485d38u>() = 1u;
                                    fval_152 = ftmp_149;
                                }
                                const f32 ftmp_153 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x78u));
                                const f32 ftmp_155 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x70u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
                                    static_cast<f32>(ftmp_153);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
                                    static_cast<f32>(ftmp_155);
                                const u32 tmp_157 =
                                    static_cast<u32>(botw::global_at<be<u32>, 0x10549ddcu>());
                                const f32 ftmp_158 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x44u) =
                                    static_cast<f32>(ftmp_158);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_157;
                                const f32 ftmp_160 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(0.0f);
                                const u32 tmp_162 =
                                    static_cast<u32>(botw::global_at<be<u32>, 0x10549de0u>());
                                const u32 tmp_163 =
                                    static_cast<u32>(botw::global_at<be<u32>, 0x10549de4u>());
                                fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_162;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_163;
                                fieldAt<be<f32>>(local_buf.ptr(), 0x40u) =
                                    static_cast<f32>(ftmp_160);
                                const f32 ftmp_164 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x48u) =
                                    static_cast<f32>(fval_152);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                                    static_cast<f32>(ftmp_164);
                                fieldAt<u8>(local_buf.ptr(), 0x60u) = static_cast<u8>(0xffffffffu);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(3.5f);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(-1.0f);
                                u32 val_166 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0xcu));
                                if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0xcu)) != 0u)) {
                                    val_166 =
                                        static_cast<u32>(botw::global_at<be<u32>, 0x1046fe50u>());
                                }
                                const u32 res_167 = botw::abi::call<u32>(
                                    0x0347f1b4u, val_166, ptr_res_91,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u);
                                if (res_167 == 0u) {
                                    botw::abi::call<void>(
                                        0x0347339cu,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 2u);
                                    if ((loop_val_93 + 0xffffffffu) != 0u) {
                                        loop_val_93 = (loop_val_93 + 0xffffffffu);
                                        loop_val_94 = (loop_val_94 + 0x1u);
                                        continue;
                                    } else {
                                        loop_val_93 = (loop_val_93 + 0xffffffffu);
                                        loop_val_94 = (loop_val_94 + 0x1u);
                                        loop_exit_110 = 2u;
                                        break;
                                    }
                                } else {
                                    loop_exit_110 = 1u;
                                    break;
                                }
                            }
                        }
                        if (loop_exit_110 == 1u) {
                            botw::abi::call<void>(
                                0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 2u);
                            return 0u;
                        } else {
                            return 1u;
                        }
                    }
                }
            }
        }
    } else {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) != 0u) {
            return 1u;
        } else {
            auto* tmp_168 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_171 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xacu) = static_cast<f32>(ftmp_171);
            const u32 tmp_173 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xacu));
            const f32 ftmp_174 = static_cast<f32>(fieldAt<be<f32>>(tmp_168, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xb0u) = static_cast<f32>(ftmp_174);
            const u32 tmp_176 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xb0u));
            const f32 ftmp_177 = static_cast<f32>(fieldAt<be<f32>>(tmp_168, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xb4u) = static_cast<f32>(ftmp_177);
            const u32 tmp_179 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xb4u));
            auto* tmp_180 = rawPtr(botw::global_at<gptr<void>, 0x1046fe50u>());
            fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = tmp_173;
            fieldAt<be<u32>>(local_buf.ptr(), 0x74u) = tmp_176;
            fieldAt<be<u32>>(local_buf.ptr(), 0x78u) = tmp_179;
            if (tmp_180 == nullptr) {
                auto* ptr_res_181 = virtualCall<void*>(tmp_168, 0xe8u, 44u);
                if (ptr_res_181 == nullptr) {
                    return 0u;
                } else {
                    botw::abi::call<void>(0x034677b0u, ptr_res_181,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x7cu),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u), 5.0f);
                    const u32 res_182 = botw::abi::call<u32>(
                        0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u));
                    botw::abi::call<void>(0x0347339cu,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u), 2u);
                    if ((res_182 ^ 0x1u) != 0u) {
                        return 1u;
                    } else {
                        u32 loop_val_183 = 0x10u;
                        u32 loop_val_184 = 0u;
                        u32 loop_exit_200 = 0u;
                        while (true) {
                            auto* tmp_201 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_202 = static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = (loop_val_184 ^ 0x80000000u);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_202);
                            const u32 tmp_204 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                            const f32 ftmp_205 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_201, 0x210u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_205);
                            const u32 tmp_207 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x43300000u;
                            const f64 ftmp_208 =
                                static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x28u));
                            const f32 ftmp_210 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_201, 0x220u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = tmp_204;
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_210);
                            const u32 tmp_212 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x98u) = tmp_207;
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x9cu) = tmp_212;
                            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
                                static_cast<f32>(static_cast<f64>(0.392699093f) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     (static_cast<f64>(ftmp_208) -
                                                      static_cast<f64>(4503601774854144.0))))));
                            botw::abi::call<void>(0x020225b4u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc4u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                            botw::abi::call<void>(0x03c6fe08u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc4u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u));
                            const u32 tmp_213 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
                            const u32 tmp_214 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
                            const u32 tmp_215 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
                            const f32 ftmp_220 =
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x94u))) *
                                                 static_cast<f64>(5.0f));
                            const f32 ftmp_221 =
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x98u))) *
                                                 static_cast<f64>(5.0f));
                            const f32 ftmp_222 =
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x9cu))) *
                                                 static_cast<f64>(5.0f));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(ftmp_220);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(ftmp_221);
                            const u32 tmp_224 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_214;
                            fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(ftmp_222);
                            const u32 tmp_225 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
                            const u32 tmp_226 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0xa0u) = tmp_224;
                            fieldAt<be<u32>>(local_buf.ptr(), 0xa4u) = tmp_226;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_213;
                            const f32 ftmp_227 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                            const f32 ftmp_228 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0xa8u) = tmp_225;
                            const f32 ftmp_229 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa8u));
                            const f32 ftmp_231 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa0u));
                            const f32 ftmp_232 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa4u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_215;
                            const f32 ftmp_233 =
                                static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) +
                                                 static_cast<f64>(ftmp_229));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_227) +
                                                                  static_cast<f64>(ftmp_231)));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_228) +
                                                                  static_cast<f64>(ftmp_232)));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_233);
                            botw::abi::call<void>(0x034677b0u, ptr_res_181,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x7cu),
                                                  local_buf.ptr(), 1.0f);
                            const u32 res_235 = botw::abi::call<u32>(
                                0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u));
                            if (res_235 == 0u) {
                                botw::abi::call<void>(
                                    0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                                    2u);
                                if ((loop_val_183 + 0xffffffffu) != 0u) {
                                    loop_val_183 = (loop_val_183 + 0xffffffffu);
                                    loop_val_184 = (loop_val_184 + 0x1u);
                                    continue;
                                } else {
                                    loop_val_183 = (loop_val_183 + 0xffffffffu);
                                    loop_val_184 = (loop_val_184 + 0x1u);
                                    loop_exit_200 = 2u;
                                    break;
                                }
                            } else {
                                f32 fval_242 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485d38u>()) !=
                                      0u)) {
                                    const f32 ftmp_239 =
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                                    botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
                                    botw::global_at<be<u32>, 0x10485d38u>() = 1u;
                                    fval_242 = ftmp_239;
                                }
                                const f32 ftmp_243 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x78u));
                                const f32 ftmp_245 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x70u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
                                    static_cast<f32>(ftmp_243);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
                                    static_cast<f32>(ftmp_245);
                                const u32 tmp_247 =
                                    static_cast<u32>(botw::global_at<be<u32>, 0x10549ddcu>());
                                const f32 ftmp_248 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x44u) =
                                    static_cast<f32>(ftmp_248);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_247;
                                const f32 ftmp_250 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(0.0f);
                                const u32 tmp_252 =
                                    static_cast<u32>(botw::global_at<be<u32>, 0x10549de0u>());
                                const u32 tmp_253 =
                                    static_cast<u32>(botw::global_at<be<u32>, 0x10549de4u>());
                                fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_252;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_253;
                                fieldAt<be<f32>>(local_buf.ptr(), 0x40u) =
                                    static_cast<f32>(ftmp_250);
                                const f32 ftmp_254 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x48u) =
                                    static_cast<f32>(fval_242);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                                    static_cast<f32>(ftmp_254);
                                fieldAt<u8>(local_buf.ptr(), 0x60u) = static_cast<u8>(0xffffffffu);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(3.5f);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(-1.0f);
                                u32 val_256 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_181, 0xcu));
                                if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_181, 0xcu)) !=
                                      0u)) {
                                    val_256 =
                                        static_cast<u32>(botw::global_at<be<u32>, 0x1046fe50u>());
                                }
                                const u32 res_257 = botw::abi::call<u32>(
                                    0x0347f1b4u, val_256, ptr_res_181,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u);
                                if (res_257 == 0u) {
                                    botw::abi::call<void>(
                                        0x0347339cu,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 2u);
                                    if ((loop_val_183 + 0xffffffffu) != 0u) {
                                        loop_val_183 = (loop_val_183 + 0xffffffffu);
                                        loop_val_184 = (loop_val_184 + 0x1u);
                                        continue;
                                    } else {
                                        loop_val_183 = (loop_val_183 + 0xffffffffu);
                                        loop_val_184 = (loop_val_184 + 0x1u);
                                        loop_exit_200 = 2u;
                                        break;
                                    }
                                } else {
                                    loop_exit_200 = 1u;
                                    break;
                                }
                            }
                        }
                        if (loop_exit_200 == 1u) {
                            botw::abi::call<void>(
                                0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 2u);
                            return 0u;
                        } else {
                            return 1u;
                        }
                    }
                }
            } else {
                const u32 res_258 = botw::abi::call<u32>(
                    0x03483b50u, static_cast<u32>(fieldAt<be<u32>>(tmp_180, 0x24u)),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u));
                if (res_258 == 0u) {
                    return 0u;
                } else {
                    auto* ptr_res_259 =
                        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
                    if (ptr_res_259 == nullptr) {
                        return 0u;
                    } else {
                        botw::abi::call<void>(0x034677b0u, ptr_res_259,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x7cu),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                              5.0f);
                        const u32 res_260 = botw::abi::call<u32>(
                            0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u));
                        botw::abi::call<void>(0x0347339cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u), 2u);
                        if ((res_260 ^ 0x1u) != 0u) {
                            return 1u;
                        } else {
                            u32 loop_val_261 = 0x10u;
                            u32 loop_val_262 = 0u;
                            u32 loop_exit_278 = 0u;
                            while (true) {
                                auto* tmp_279 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                const f32 ftmp_280 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) =
                                    (loop_val_262 ^ 0x80000000u);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
                                    static_cast<f32>(ftmp_280);
                                const u32 tmp_282 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                                const f32 ftmp_283 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_279, 0x210u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) =
                                    static_cast<f32>(ftmp_283);
                                const u32 tmp_285 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x43300000u;
                                const f64 ftmp_286 =
                                    static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x28u));
                                const f32 ftmp_288 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_279, 0x220u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = tmp_282;
                                fieldAt<be<f32>>(local_buf.ptr(), 0x20u) =
                                    static_cast<f32>(ftmp_288);
                                const u32 tmp_290 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x98u) = tmp_285;
                                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x9cu) = tmp_290;
                                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
                                    static_cast<f32>(static_cast<f64>(0.392699093f) *
                                                     static_cast<f64>(static_cast<f32>(
                                                         (static_cast<f64>(ftmp_286) -
                                                          static_cast<f64>(4503601774854144.0))))));
                                botw::abi::call<void>(
                                    0x020225b4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc4u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                                botw::abi::call<void>(
                                    0x03c6fe08u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc4u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u));
                                const u32 tmp_291 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
                                const u32 tmp_292 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
                                const u32 tmp_293 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
                                const f32 ftmp_298 = static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x94u))) *
                                    static_cast<f64>(5.0f));
                                const f32 ftmp_299 = static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x98u))) *
                                    static_cast<f64>(5.0f));
                                const f32 ftmp_300 = static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x9cu))) *
                                    static_cast<f64>(5.0f));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x64u) =
                                    static_cast<f32>(ftmp_298);
                                fieldAt<be<f32>>(local_buf.ptr(), 0x68u) =
                                    static_cast<f32>(ftmp_299);
                                const u32 tmp_302 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_292;
                                fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) =
                                    static_cast<f32>(ftmp_300);
                                const u32 tmp_303 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
                                const u32 tmp_304 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0xa0u) = tmp_302;
                                fieldAt<be<u32>>(local_buf.ptr(), 0xa4u) = tmp_304;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_291;
                                const f32 ftmp_305 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                                const f32 ftmp_306 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0xa8u) = tmp_303;
                                const f32 ftmp_307 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa8u));
                                const f32 ftmp_309 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa0u));
                                const f32 ftmp_310 =
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa4u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_293;
                                const f32 ftmp_311 =
                                    static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                         fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) +
                                                     static_cast<f64>(ftmp_307));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_305) +
                                                                      static_cast<f64>(ftmp_309)));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_306) +
                                                                      static_cast<f64>(ftmp_310)));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                                    static_cast<f32>(ftmp_311);
                                botw::abi::call<void>(
                                    0x034677b0u, ptr_res_259,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x7cu),
                                    local_buf.ptr(), 1.0f);
                                const u32 res_313 = botw::abi::call<u32>(
                                    0x03473414u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u));
                                if (res_313 == 0u) {
                                    botw::abi::call<void>(
                                        0x0347339cu,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 2u);
                                    if ((loop_val_261 + 0xffffffffu) != 0u) {
                                        loop_val_261 = (loop_val_261 + 0xffffffffu);
                                        loop_val_262 = (loop_val_262 + 0x1u);
                                        continue;
                                    } else {
                                        loop_val_261 = (loop_val_261 + 0xffffffffu);
                                        loop_val_262 = (loop_val_262 + 0x1u);
                                        loop_exit_278 = 2u;
                                        break;
                                    }
                                } else {
                                    f32 fval_320 =
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485d38u>()) != 0u)) {
                                        const f32 ftmp_317 = static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
                                        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
                                        botw::global_at<be<u32>, 0x10485d38u>() = 1u;
                                        fval_320 = ftmp_317;
                                    }
                                    const f32 ftmp_321 =
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x78u));
                                    const f32 ftmp_323 =
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x70u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
                                        static_cast<f32>(ftmp_321);
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
                                        static_cast<f32>(ftmp_323);
                                    const u32 tmp_325 =
                                        static_cast<u32>(botw::global_at<be<u32>, 0x10549ddcu>());
                                    const f32 ftmp_326 =
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) =
                                        static_cast<f32>(ftmp_326);
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_325;
                                    const f32 ftmp_328 =
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) =
                                        static_cast<f32>(0.0f);
                                    const u32 tmp_330 =
                                        static_cast<u32>(botw::global_at<be<u32>, 0x10549de0u>());
                                    const u32 tmp_331 =
                                        static_cast<u32>(botw::global_at<be<u32>, 0x10549de4u>());
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_330;
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_331;
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x40u) =
                                        static_cast<f32>(ftmp_328);
                                    const f32 ftmp_332 =
                                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) =
                                        static_cast<f32>(fval_320);
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                                        static_cast<f32>(ftmp_332);
                                    fieldAt<u8>(local_buf.ptr(), 0x60u) =
                                        static_cast<u8>(0xffffffffu);
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) =
                                        static_cast<f32>(3.5f);
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) =
                                        static_cast<f32>(-1.0f);
                                    u32 val_334 =
                                        static_cast<u32>(fieldAt<be<u32>>(ptr_res_259, 0xcu));
                                    if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_259, 0xcu)) !=
                                          0u)) {
                                        val_334 = static_cast<u32>(
                                            botw::global_at<be<u32>, 0x1046fe50u>());
                                    }
                                    const u32 res_335 = botw::abi::call<u32>(
                                        0x0347f1b4u, val_334, ptr_res_259,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0u);
                                    if (res_335 == 0u) {
                                        botw::abi::call<void>(
                                            0x0347339cu,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u), 2u);
                                        if ((loop_val_261 + 0xffffffffu) != 0u) {
                                            loop_val_261 = (loop_val_261 + 0xffffffffu);
                                            loop_val_262 = (loop_val_262 + 0x1u);
                                            continue;
                                        } else {
                                            loop_val_261 = (loop_val_261 + 0xffffffffu);
                                            loop_val_262 = (loop_val_262 + 0x1u);
                                            loop_exit_278 = 2u;
                                            break;
                                        }
                                    } else {
                                        loop_exit_278 = 1u;
                                        break;
                                    }
                                }
                            }
                            if (loop_exit_278 == 1u) {
                                botw::abi::call<void>(
                                    0x0347339cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u),
                                    2u);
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

void helper_ai_02bfc028(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x02c0378cu, (reinterpret_cast<u8*>(self) + 0x20u));
    if (ptr_res_1 == nullptr) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x101bdb10u>("\343\202\250\343\203\251\343\203\274"), nullptr);
        return;
    } else {
        if ((reinterpret_cast<u8*>(ptr_res_1) + 0x550u) == nullptr) {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x101bdb10u>("\343\202\250\343\203\251\343\203\274"),
                             nullptr);
            return;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) != 0u) {
                const u32 res_2 = botw::abi::call<u32>(
                    0x02c0e5b0u,
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u)) + 0x6a0u));
                if (res_2 == 0u) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x101bdb10u>("\343\202\250\343\203\251\343\203\274"),
                                     nullptr);
                    return;
                } else {
                    void* ptr_val_3 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u)) +
                         0x6a0u);
                    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) != 0u)) {
                        ptr_val_3 =
                            (reinterpret_cast<u8*>(
                                 (reinterpret_cast<u8*>(
                                      (reinterpret_cast<u8*>(ptr_res_1) + 0x550u)) +
                                  0x6a0u)) +
                             static_cast<u32>(
                                 static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u))) *
                                 132));
                    }
                    if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x38u)) < 1u) {
                        botw::abi::call<void>(0x0420cbd8u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              0x20u, 0x34u, 0x2bfc98cu);
                        auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bda90u>("Count");
                        botw::abi::call<void>(
                            0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), 0xffffffffu,
                            static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u))));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bda88u>("Cushion");
                        botw::abi::call<void>(
                            0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.100000001f));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bdab0u>("StartCalcOnly");
                        botw::abi::call<void>(0x030ec860u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                                              local_buf.ptr(), 0xffffffffu);
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101bdb1cu;
                        botw::abi::call<void>(0x030ec860u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1u,
                                              local_buf.ptr(), 0xffffffffu);
                        const u32 tmp_6 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101bdac0u;
                        botw::abi::call<void>(0x030ec67cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              tmp_6, local_buf.ptr(), 0xffffffffu);
                        const u32 tmp_8 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bdad4u>("ReviseModeEnd");
                        botw::abi::call<void>(0x030ec67cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              tmp_8, local_buf.ptr(), 0xffffffffu);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101bdae4u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        botw::abi::call<void>(0x030ec75cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bdaf4u>("LngShiftRange");
                        botw::abi::call<void>(0x030ec75cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bdb38u>("ActorIgnoringCollision");
                        botw::abi::call<void>(0x030ec67cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              0xffffffffu, local_buf.ptr(), 0xffffffffu);
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x101bdaa0u>(
                                "\343\203\207\343\203\225\343\202\251\343\203\253\343\203\210"),
                            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
                        botw::abi::call<void>(0x0420cd64u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              0x20u, 0x34u, 0x2bfca28u, 0u);
                        return;
                    } else {
                        if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x38u)) == 1u) {
                            botw::abi::call<void>(0x0420cbd8u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                  0x20u, 0x34u, 0x2bfc98cu);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0x38u));
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x101bdb04u>("SavePoint");
                            botw::abi::call<void>(0x030ec67cu,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                  tmp_9, local_buf.ptr(), 0xffffffffu);
                            auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x101bda90u>("Count");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            botw::abi::call<void>(
                                0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                local_buf.ptr(), 0xffffffffu,
                                static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_10, 0x0u))));
                            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                             rodataStr<0x101bda98u>("\344\274\232\350\251\261"),
                                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
                            botw::abi::call<void>(0x0420cd64u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                  0x20u, 0x34u, 0x2bfca28u, 0u);
                            return;
                        } else {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x101bdb10u>("\343\202\250\343\203\251\343\203\274"),
                                nullptr);
                            return;
                        }
                    }
                }
            } else {
                const u32 res_11 = botw::abi::call<u32>(
                    0x02c0e5b0u,
                    (reinterpret_cast<u8*>(
                         (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u)) +
                          0x6a0u)) +
                     static_cast<u32>(
                         static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u))) * 132)));
                if (res_11 == 0u) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x101bdb10u>("\343\202\250\343\203\251\343\203\274"),
                                     nullptr);
                    return;
                } else {
                    void* ptr_val_12 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u)) +
                         0x6a0u);
                    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) != 0u)) {
                        ptr_val_12 =
                            (reinterpret_cast<u8*>(
                                 (reinterpret_cast<u8*>(
                                      (reinterpret_cast<u8*>(ptr_res_1) + 0x550u)) +
                                  0x6a0u)) +
                             static_cast<u32>(
                                 static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u))) *
                                 132));
                    }
                    if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_12, 0x38u)) < 1u) {
                        botw::abi::call<void>(0x0420cbd8u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              0x20u, 0x34u, 0x2bfc98cu);
                        auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bda90u>("Count");
                        botw::abi::call<void>(
                            0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), 0xffffffffu,
                            static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u))));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bda88u>("Cushion");
                        botw::abi::call<void>(
                            0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.100000001f));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bdab0u>("StartCalcOnly");
                        botw::abi::call<void>(0x030ec860u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                                              local_buf.ptr(), 0xffffffffu);
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101bdb1cu;
                        botw::abi::call<void>(0x030ec860u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1u,
                                              local_buf.ptr(), 0xffffffffu);
                        const u32 tmp_15 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101bdac0u;
                        botw::abi::call<void>(0x030ec67cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              tmp_15, local_buf.ptr(), 0xffffffffu);
                        const u32 tmp_17 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bdad4u>("ReviseModeEnd");
                        botw::abi::call<void>(0x030ec67cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              tmp_17, local_buf.ptr(), 0xffffffffu);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101bdae4u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        botw::abi::call<void>(0x030ec75cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bdaf4u>("LngShiftRange");
                        botw::abi::call<void>(0x030ec75cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x101bdb38u>("ActorIgnoringCollision");
                        botw::abi::call<void>(0x030ec67cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              0xffffffffu, local_buf.ptr(), 0xffffffffu);
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x101bdaa0u>(
                                "\343\203\207\343\203\225\343\202\251\343\203\253\343\203\210"),
                            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
                        botw::abi::call<void>(0x0420cd64u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              0x20u, 0x34u, 0x2bfca28u, 0u);
                        return;
                    } else {
                        if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_12, 0x38u)) == 1u) {
                            botw::abi::call<void>(0x0420cbd8u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                  0x20u, 0x34u, 0x2bfc98cu);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(self, 0x38u));
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x101bdb04u>("SavePoint");
                            botw::abi::call<void>(0x030ec67cu,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                  tmp_18, local_buf.ptr(), 0xffffffffu);
                            auto* tmp_19 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x101bda90u>("Count");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            botw::abi::call<void>(
                                0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                local_buf.ptr(), 0xffffffffu,
                                static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_19, 0x0u))));
                            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                             rodataStr<0x101bda98u>("\344\274\232\350\251\261"),
                                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
                            botw::abi::call<void>(0x0420cd64u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                  0x20u, 0x34u, 0x2bfca28u, 0u);
                            return;
                        } else {
                            aiChangeChildRaw(
                                reinterpret_cast<ksys::act::ai::Ai*>(self),
                                rodataStr<0x101bdb10u>("\343\202\250\343\203\251\343\203\274"),
                                nullptr);
                            return;
                        }
                    }
                }
            }
        }
    }
}

void helper_ai_02643db0(void* self, u32 param_b) {
    if (param_b >= 4u) {
        const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x40u));
        if (!(res_1 != 0u)) {
            if (param_b >= 4u) {
                if (static_cast<u32>(
                        fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x20u), 0x0u)) != 0u) {
                    if (param_b >= 4u) {
                        const u32 res_2 = botw::abi::call<u32>(
                            0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                        if (!(res_2 == 0u)) {
                            void* ptr_val_7 = nullptr;
                            if (param_b >= 4u) {
                                auto* ptr_res_3 = botw::abi::call<void*>(
                                    0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_7 = ptr_res_3;
                            } else {
                                auto* ptr_res_5 = botw::abi::call<void*>(
                                    0x0378c87cu,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                     (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_7 = ptr_res_5;
                            }
                            void* ptr_val_10 = nullptr;
                            if (ptr_val_7 == nullptr) {
                                ptr_val_10 = nullptr;
                            } else {
                                const u32 res_8 =
                                    virtualCall<u32>(ptr_val_7, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_9 = ptr_val_7;
                                if (!(res_8 != 0u)) {
                                    ptr_val_9 = nullptr;
                                }
                                ptr_val_10 = ptr_val_9;
                            }
                            if (param_b >= 4u) {
                                botw::abi::call<void>(0x0378dce8u,
                                                      (reinterpret_cast<u8*>(self) + 0x40u),
                                                      ptr_val_10, 0x0u);
                            } else {
                                botw::abi::call<void>(
                                    0x0378dce8u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                    ptr_val_10, 0x0u);
                            }
                        }
                    } else {
                        const u32 res_11 = botw::abi::call<u32>(
                            0x0378c788u,
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                             (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                        if (!(res_11 == 0u)) {
                            void* ptr_val_16 = nullptr;
                            if (param_b >= 4u) {
                                auto* ptr_res_12 = botw::abi::call<void*>(
                                    0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_16 = ptr_res_12;
                            } else {
                                auto* ptr_res_14 = botw::abi::call<void*>(
                                    0x0378c87cu,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                     (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_16 = ptr_res_14;
                            }
                            void* ptr_val_19 = nullptr;
                            if (ptr_val_16 == nullptr) {
                                ptr_val_19 = nullptr;
                            } else {
                                const u32 res_17 =
                                    virtualCall<u32>(ptr_val_16, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_18 = ptr_val_16;
                                if (!(res_17 != 0u)) {
                                    ptr_val_18 = nullptr;
                                }
                                ptr_val_19 = ptr_val_18;
                            }
                            if (param_b >= 4u) {
                                botw::abi::call<void>(0x0378dce8u,
                                                      (reinterpret_cast<u8*>(self) + 0x40u),
                                                      ptr_val_19, 0x0u);
                            } else {
                                botw::abi::call<void>(
                                    0x0378dce8u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                    ptr_val_19, 0x0u);
                            }
                        }
                    }
                } else {
                    if (!(static_cast<u32>(
                              fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x20u), 0x4u)) == 0u)) {
                        if (param_b >= 4u) {
                            const u32 res_20 = botw::abi::call<u32>(
                                0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                            if (!(res_20 == 0u)) {
                                void* ptr_val_25 = nullptr;
                                if (param_b >= 4u) {
                                    auto* ptr_res_21 = botw::abi::call<void*>(
                                        0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_25 = ptr_res_21;
                                } else {
                                    auto* ptr_res_23 = botw::abi::call<void*>(
                                        0x0378c87cu,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_25 = ptr_res_23;
                                }
                                void* ptr_val_28 = nullptr;
                                if (ptr_val_25 == nullptr) {
                                    ptr_val_28 = nullptr;
                                } else {
                                    const u32 res_26 =
                                        virtualCall<u32>(ptr_val_25, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_27 = ptr_val_25;
                                    if (!(res_26 != 0u)) {
                                        ptr_val_27 = nullptr;
                                    }
                                    ptr_val_28 = ptr_val_27;
                                }
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378dce8u,
                                                          (reinterpret_cast<u8*>(self) + 0x40u),
                                                          ptr_val_28, 0x0u);
                                } else {
                                    botw::abi::call<void>(
                                        0x0378dce8u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x40u)) +
                                         static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                        ptr_val_28, 0x0u);
                                }
                            }
                        } else {
                            const u32 res_29 = botw::abi::call<u32>(
                                0x0378c788u,
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                 (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                            if (!(res_29 == 0u)) {
                                void* ptr_val_34 = nullptr;
                                if (param_b >= 4u) {
                                    auto* ptr_res_30 = botw::abi::call<void*>(
                                        0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_34 = ptr_res_30;
                                } else {
                                    auto* ptr_res_32 = botw::abi::call<void*>(
                                        0x0378c87cu,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_34 = ptr_res_32;
                                }
                                void* ptr_val_37 = nullptr;
                                if (ptr_val_34 == nullptr) {
                                    ptr_val_37 = nullptr;
                                } else {
                                    const u32 res_35 =
                                        virtualCall<u32>(ptr_val_34, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_36 = ptr_val_34;
                                    if (!(res_35 != 0u)) {
                                        ptr_val_36 = nullptr;
                                    }
                                    ptr_val_37 = ptr_val_36;
                                }
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378dce8u,
                                                          (reinterpret_cast<u8*>(self) + 0x40u),
                                                          ptr_val_37, 0x0u);
                                } else {
                                    botw::abi::call<void>(
                                        0x0378dce8u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x40u)) +
                                         static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                        ptr_val_37, 0x0u);
                                }
                            }
                        }
                    }
                }
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)),
                        0x0u)) == 0u) {
                    if (!(static_cast<u32>(fieldAt<u8>(
                              (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                               (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)),
                              0x4u)) == 0u)) {
                        if (param_b >= 4u) {
                            const u32 res_38 = botw::abi::call<u32>(
                                0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                            if (!(res_38 == 0u)) {
                                void* ptr_val_43 = nullptr;
                                if (param_b >= 4u) {
                                    auto* ptr_res_39 = botw::abi::call<void*>(
                                        0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_43 = ptr_res_39;
                                } else {
                                    auto* ptr_res_41 = botw::abi::call<void*>(
                                        0x0378c87cu,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_43 = ptr_res_41;
                                }
                                void* ptr_val_46 = nullptr;
                                if (ptr_val_43 == nullptr) {
                                    ptr_val_46 = nullptr;
                                } else {
                                    const u32 res_44 =
                                        virtualCall<u32>(ptr_val_43, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_45 = ptr_val_43;
                                    if (!(res_44 != 0u)) {
                                        ptr_val_45 = nullptr;
                                    }
                                    ptr_val_46 = ptr_val_45;
                                }
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378dce8u,
                                                          (reinterpret_cast<u8*>(self) + 0x40u),
                                                          ptr_val_46, 0x0u);
                                } else {
                                    botw::abi::call<void>(
                                        0x0378dce8u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x40u)) +
                                         static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                        ptr_val_46, 0x0u);
                                }
                            }
                        } else {
                            const u32 res_47 = botw::abi::call<u32>(
                                0x0378c788u,
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                 (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                            if (!(res_47 == 0u)) {
                                void* ptr_val_52 = nullptr;
                                if (param_b >= 4u) {
                                    auto* ptr_res_48 = botw::abi::call<void*>(
                                        0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_52 = ptr_res_48;
                                } else {
                                    auto* ptr_res_50 = botw::abi::call<void*>(
                                        0x0378c87cu,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_52 = ptr_res_50;
                                }
                                void* ptr_val_55 = nullptr;
                                if (ptr_val_52 == nullptr) {
                                    ptr_val_55 = nullptr;
                                } else {
                                    const u32 res_53 =
                                        virtualCall<u32>(ptr_val_52, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_54 = ptr_val_52;
                                    if (!(res_53 != 0u)) {
                                        ptr_val_54 = nullptr;
                                    }
                                    ptr_val_55 = ptr_val_54;
                                }
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378dce8u,
                                                          (reinterpret_cast<u8*>(self) + 0x40u),
                                                          ptr_val_55, 0x0u);
                                } else {
                                    botw::abi::call<void>(
                                        0x0378dce8u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x40u)) +
                                         static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                        ptr_val_55, 0x0u);
                                }
                            }
                        }
                    }
                } else {
                    if (param_b >= 4u) {
                        const u32 res_56 = botw::abi::call<u32>(
                            0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                        if (!(res_56 == 0u)) {
                            void* ptr_val_61 = nullptr;
                            if (param_b >= 4u) {
                                auto* ptr_res_57 = botw::abi::call<void*>(
                                    0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_61 = ptr_res_57;
                            } else {
                                auto* ptr_res_59 = botw::abi::call<void*>(
                                    0x0378c87cu,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                     (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_61 = ptr_res_59;
                            }
                            void* ptr_val_64 = nullptr;
                            if (ptr_val_61 == nullptr) {
                                ptr_val_64 = nullptr;
                            } else {
                                const u32 res_62 =
                                    virtualCall<u32>(ptr_val_61, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_63 = ptr_val_61;
                                if (!(res_62 != 0u)) {
                                    ptr_val_63 = nullptr;
                                }
                                ptr_val_64 = ptr_val_63;
                            }
                            if (param_b >= 4u) {
                                botw::abi::call<void>(0x0378dce8u,
                                                      (reinterpret_cast<u8*>(self) + 0x40u),
                                                      ptr_val_64, 0x0u);
                            } else {
                                botw::abi::call<void>(
                                    0x0378dce8u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                    ptr_val_64, 0x0u);
                            }
                        }
                    } else {
                        const u32 res_65 = botw::abi::call<u32>(
                            0x0378c788u,
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                             (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                        if (!(res_65 == 0u)) {
                            void* ptr_val_70 = nullptr;
                            if (param_b >= 4u) {
                                auto* ptr_res_66 = botw::abi::call<void*>(
                                    0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_70 = ptr_res_66;
                            } else {
                                auto* ptr_res_68 = botw::abi::call<void*>(
                                    0x0378c87cu,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                     (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_70 = ptr_res_68;
                            }
                            void* ptr_val_73 = nullptr;
                            if (ptr_val_70 == nullptr) {
                                ptr_val_73 = nullptr;
                            } else {
                                const u32 res_71 =
                                    virtualCall<u32>(ptr_val_70, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_72 = ptr_val_70;
                                if (!(res_71 != 0u)) {
                                    ptr_val_72 = nullptr;
                                }
                                ptr_val_73 = ptr_val_72;
                            }
                            if (param_b >= 4u) {
                                botw::abi::call<void>(0x0378dce8u,
                                                      (reinterpret_cast<u8*>(self) + 0x40u),
                                                      ptr_val_73, 0x0u);
                            } else {
                                botw::abi::call<void>(
                                    0x0378dce8u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                    ptr_val_73, 0x0u);
                            }
                        }
                    }
                }
            }
            void* ptr_val_81 = nullptr;
            if (param_b >= 4u) {
                auto* ptr_res_74 = botw::abi::call<void*>(
                    0x0378de50u, (reinterpret_cast<u8*>(self) + 0x40u), 0u, 0u);
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                }
                ptr_val_81 = ptr_res_74;
            } else {
                auto* ptr_res_77 = botw::abi::call<void*>(
                    0x0378de50u,
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                    0u, 0u);
                if (static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) == 0u) {
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                } else {
                }
                ptr_val_81 = ptr_res_77;
            }
            if (!(ptr_val_81 == nullptr)) {
                const u32 res_82 = virtualCall<u32>(ptr_val_81, 0xe8u, 0u, 0x10485cdcu);
                if (!(res_82 == 0u)) {
                    if (!(ptr_val_81 == nullptr)) {
                        void* ptr_val_83 = (reinterpret_cast<u8*>(self) + 0x40u);
                        if (!(param_b >= 4u)) {
                            ptr_val_83 =
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                 static_cast<u32>(static_cast<s32>(param_b) * 12));
                        }
                        auto* ptr_res_84 = botw::abi::call<void*>(0x0378de50u, ptr_val_83, 0u, 0u);
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        }
                        void* ptr_val_89 = nullptr;
                        if (ptr_res_84 == nullptr) {
                            ptr_val_89 = nullptr;
                        } else {
                            const u32 res_87 = virtualCall<u32>(ptr_res_84, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_88 = ptr_res_84;
                            if (!(res_87 != 0u)) {
                                ptr_val_88 = nullptr;
                            }
                            ptr_val_89 = ptr_val_88;
                        }
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10486440u>() = 1u;
                            botw::global_at<be<u32>, 0x104864a4u>() = 0x100fe570u;
                        }
                        void* ptr_val_93 = nullptr;
                        if (ptr_val_89 == nullptr) {
                            ptr_val_93 = nullptr;
                        } else {
                            const u32 res_91 = virtualCall<u32>(ptr_val_89, 0xe8u, 0u);
                            void* ptr_val_92 = ptr_val_89;
                            if (!(res_91 != 0u)) {
                                ptr_val_92 = nullptr;
                            }
                            ptr_val_93 = ptr_val_92;
                        }
                        if (param_b >= 4u) {
                            const u32 res_94 = botw::abi::call<u32>(
                                0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                            if (!(res_94 == 0u)) {
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378c980u,
                                                          (reinterpret_cast<u8*>(self) + 0x20u));
                                } else {
                                    botw::abi::call<void>(
                                        0x0378c980u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                }
                            }
                        } else {
                            const u32 res_95 = botw::abi::call<u32>(
                                0x0378c788u,
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                 (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                            if (!(res_95 == 0u)) {
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378c980u,
                                                          (reinterpret_cast<u8*>(self) + 0x20u));
                                } else {
                                    botw::abi::call<void>(
                                        0x0378c980u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                }
                            }
                        }
                        const u32 res_96 = botw::abi::call<u32>(
                            0x0294dd98u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), ptr_val_93,
                            param_b);
                        if (!(res_96 == 0u)) {
                            botw::abi::call<void>(0x02950b50u,
                                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                                  param_b);
                        }
                    }
                }
            }
        }
    } else {
        const u32 res_97 = botw::abi::call<u32>(
            0x0378da88u, (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                          static_cast<u32>(static_cast<s32>(param_b) * 12)));
        if (res_97 == 0u) {
            if (param_b >= 4u) {
                if (static_cast<u32>(
                        fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x20u), 0x0u)) != 0u) {
                    if (param_b >= 4u) {
                        const u32 res_98 = botw::abi::call<u32>(
                            0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                        if (!(res_98 == 0u)) {
                            void* ptr_val_103 = nullptr;
                            if (param_b >= 4u) {
                                auto* ptr_res_99 = botw::abi::call<void*>(
                                    0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_103 = ptr_res_99;
                            } else {
                                auto* ptr_res_101 = botw::abi::call<void*>(
                                    0x0378c87cu,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                     (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_103 = ptr_res_101;
                            }
                            void* ptr_val_106 = nullptr;
                            if (ptr_val_103 == nullptr) {
                                ptr_val_106 = nullptr;
                            } else {
                                const u32 res_104 =
                                    virtualCall<u32>(ptr_val_103, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_105 = ptr_val_103;
                                if (!(res_104 != 0u)) {
                                    ptr_val_105 = nullptr;
                                }
                                ptr_val_106 = ptr_val_105;
                            }
                            if (param_b >= 4u) {
                                botw::abi::call<void>(0x0378dce8u,
                                                      (reinterpret_cast<u8*>(self) + 0x40u),
                                                      ptr_val_106, 0x0u);
                            } else {
                                botw::abi::call<void>(
                                    0x0378dce8u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                    ptr_val_106, 0x0u);
                            }
                        }
                    } else {
                        const u32 res_107 = botw::abi::call<u32>(
                            0x0378c788u,
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                             (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                        if (!(res_107 == 0u)) {
                            void* ptr_val_112 = nullptr;
                            if (param_b >= 4u) {
                                auto* ptr_res_108 = botw::abi::call<void*>(
                                    0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_112 = ptr_res_108;
                            } else {
                                auto* ptr_res_110 = botw::abi::call<void*>(
                                    0x0378c87cu,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                     (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_112 = ptr_res_110;
                            }
                            void* ptr_val_115 = nullptr;
                            if (ptr_val_112 == nullptr) {
                                ptr_val_115 = nullptr;
                            } else {
                                const u32 res_113 =
                                    virtualCall<u32>(ptr_val_112, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_114 = ptr_val_112;
                                if (!(res_113 != 0u)) {
                                    ptr_val_114 = nullptr;
                                }
                                ptr_val_115 = ptr_val_114;
                            }
                            if (param_b >= 4u) {
                                botw::abi::call<void>(0x0378dce8u,
                                                      (reinterpret_cast<u8*>(self) + 0x40u),
                                                      ptr_val_115, 0x0u);
                            } else {
                                botw::abi::call<void>(
                                    0x0378dce8u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                    ptr_val_115, 0x0u);
                            }
                        }
                    }
                } else {
                    if (!(static_cast<u32>(
                              fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x20u), 0x4u)) == 0u)) {
                        if (param_b >= 4u) {
                            const u32 res_116 = botw::abi::call<u32>(
                                0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                            if (!(res_116 == 0u)) {
                                void* ptr_val_121 = nullptr;
                                if (param_b >= 4u) {
                                    auto* ptr_res_117 = botw::abi::call<void*>(
                                        0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_121 = ptr_res_117;
                                } else {
                                    auto* ptr_res_119 = botw::abi::call<void*>(
                                        0x0378c87cu,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_121 = ptr_res_119;
                                }
                                void* ptr_val_124 = nullptr;
                                if (ptr_val_121 == nullptr) {
                                    ptr_val_124 = nullptr;
                                } else {
                                    const u32 res_122 =
                                        virtualCall<u32>(ptr_val_121, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_123 = ptr_val_121;
                                    if (!(res_122 != 0u)) {
                                        ptr_val_123 = nullptr;
                                    }
                                    ptr_val_124 = ptr_val_123;
                                }
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378dce8u,
                                                          (reinterpret_cast<u8*>(self) + 0x40u),
                                                          ptr_val_124, 0x0u);
                                } else {
                                    botw::abi::call<void>(
                                        0x0378dce8u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x40u)) +
                                         static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                        ptr_val_124, 0x0u);
                                }
                            }
                        } else {
                            const u32 res_125 = botw::abi::call<u32>(
                                0x0378c788u,
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                 (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                            if (!(res_125 == 0u)) {
                                void* ptr_val_130 = nullptr;
                                if (param_b >= 4u) {
                                    auto* ptr_res_126 = botw::abi::call<void*>(
                                        0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_130 = ptr_res_126;
                                } else {
                                    auto* ptr_res_128 = botw::abi::call<void*>(
                                        0x0378c87cu,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_130 = ptr_res_128;
                                }
                                void* ptr_val_133 = nullptr;
                                if (ptr_val_130 == nullptr) {
                                    ptr_val_133 = nullptr;
                                } else {
                                    const u32 res_131 =
                                        virtualCall<u32>(ptr_val_130, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_132 = ptr_val_130;
                                    if (!(res_131 != 0u)) {
                                        ptr_val_132 = nullptr;
                                    }
                                    ptr_val_133 = ptr_val_132;
                                }
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378dce8u,
                                                          (reinterpret_cast<u8*>(self) + 0x40u),
                                                          ptr_val_133, 0x0u);
                                } else {
                                    botw::abi::call<void>(
                                        0x0378dce8u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x40u)) +
                                         static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                        ptr_val_133, 0x0u);
                                }
                            }
                        }
                    }
                }
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)),
                        0x0u)) == 0u) {
                    if (!(static_cast<u32>(fieldAt<u8>(
                              (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                               (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)),
                              0x4u)) == 0u)) {
                        if (param_b >= 4u) {
                            const u32 res_134 = botw::abi::call<u32>(
                                0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                            if (!(res_134 == 0u)) {
                                void* ptr_val_139 = nullptr;
                                if (param_b >= 4u) {
                                    auto* ptr_res_135 = botw::abi::call<void*>(
                                        0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_139 = ptr_res_135;
                                } else {
                                    auto* ptr_res_137 = botw::abi::call<void*>(
                                        0x0378c87cu,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_139 = ptr_res_137;
                                }
                                void* ptr_val_142 = nullptr;
                                if (ptr_val_139 == nullptr) {
                                    ptr_val_142 = nullptr;
                                } else {
                                    const u32 res_140 =
                                        virtualCall<u32>(ptr_val_139, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_141 = ptr_val_139;
                                    if (!(res_140 != 0u)) {
                                        ptr_val_141 = nullptr;
                                    }
                                    ptr_val_142 = ptr_val_141;
                                }
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378dce8u,
                                                          (reinterpret_cast<u8*>(self) + 0x40u),
                                                          ptr_val_142, 0x0u);
                                } else {
                                    botw::abi::call<void>(
                                        0x0378dce8u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x40u)) +
                                         static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                        ptr_val_142, 0x0u);
                                }
                            }
                        } else {
                            const u32 res_143 = botw::abi::call<u32>(
                                0x0378c788u,
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                 (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                            if (!(res_143 == 0u)) {
                                void* ptr_val_148 = nullptr;
                                if (param_b >= 4u) {
                                    auto* ptr_res_144 = botw::abi::call<void*>(
                                        0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_148 = ptr_res_144;
                                } else {
                                    auto* ptr_res_146 = botw::abi::call<void*>(
                                        0x0378c87cu,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                    }
                                    ptr_val_148 = ptr_res_146;
                                }
                                void* ptr_val_151 = nullptr;
                                if (ptr_val_148 == nullptr) {
                                    ptr_val_151 = nullptr;
                                } else {
                                    const u32 res_149 =
                                        virtualCall<u32>(ptr_val_148, 0xe8u, 0u, 0x10485cdcu);
                                    void* ptr_val_150 = ptr_val_148;
                                    if (!(res_149 != 0u)) {
                                        ptr_val_150 = nullptr;
                                    }
                                    ptr_val_151 = ptr_val_150;
                                }
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378dce8u,
                                                          (reinterpret_cast<u8*>(self) + 0x40u),
                                                          ptr_val_151, 0x0u);
                                } else {
                                    botw::abi::call<void>(
                                        0x0378dce8u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x40u)) +
                                         static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                        ptr_val_151, 0x0u);
                                }
                            }
                        }
                    }
                } else {
                    if (param_b >= 4u) {
                        const u32 res_152 = botw::abi::call<u32>(
                            0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                        if (!(res_152 == 0u)) {
                            void* ptr_val_157 = nullptr;
                            if (param_b >= 4u) {
                                auto* ptr_res_153 = botw::abi::call<void*>(
                                    0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_157 = ptr_res_153;
                            } else {
                                auto* ptr_res_155 = botw::abi::call<void*>(
                                    0x0378c87cu,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                     (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_157 = ptr_res_155;
                            }
                            void* ptr_val_160 = nullptr;
                            if (ptr_val_157 == nullptr) {
                                ptr_val_160 = nullptr;
                            } else {
                                const u32 res_158 =
                                    virtualCall<u32>(ptr_val_157, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_159 = ptr_val_157;
                                if (!(res_158 != 0u)) {
                                    ptr_val_159 = nullptr;
                                }
                                ptr_val_160 = ptr_val_159;
                            }
                            if (param_b >= 4u) {
                                botw::abi::call<void>(0x0378dce8u,
                                                      (reinterpret_cast<u8*>(self) + 0x40u),
                                                      ptr_val_160, 0x0u);
                            } else {
                                botw::abi::call<void>(
                                    0x0378dce8u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                    ptr_val_160, 0x0u);
                            }
                        }
                    } else {
                        const u32 res_161 = botw::abi::call<u32>(
                            0x0378c788u,
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                             (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                        if (!(res_161 == 0u)) {
                            void* ptr_val_166 = nullptr;
                            if (param_b >= 4u) {
                                auto* ptr_res_162 = botw::abi::call<void*>(
                                    0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x20u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_166 = ptr_res_162;
                            } else {
                                auto* ptr_res_164 = botw::abi::call<void*>(
                                    0x0378c87cu,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                     (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                      0u)) {
                                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                }
                                ptr_val_166 = ptr_res_164;
                            }
                            void* ptr_val_169 = nullptr;
                            if (ptr_val_166 == nullptr) {
                                ptr_val_169 = nullptr;
                            } else {
                                const u32 res_167 =
                                    virtualCall<u32>(ptr_val_166, 0xe8u, 0u, 0x10485cdcu);
                                void* ptr_val_168 = ptr_val_166;
                                if (!(res_167 != 0u)) {
                                    ptr_val_168 = nullptr;
                                }
                                ptr_val_169 = ptr_val_168;
                            }
                            if (param_b >= 4u) {
                                botw::abi::call<void>(0x0378dce8u,
                                                      (reinterpret_cast<u8*>(self) + 0x40u),
                                                      ptr_val_169, 0x0u);
                            } else {
                                botw::abi::call<void>(
                                    0x0378dce8u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                                    ptr_val_169, 0x0u);
                            }
                        }
                    }
                }
            }
            void* ptr_val_177 = nullptr;
            if (param_b >= 4u) {
                auto* ptr_res_170 = botw::abi::call<void*>(
                    0x0378de50u, (reinterpret_cast<u8*>(self) + 0x40u), 0u, 0u);
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                }
                ptr_val_177 = ptr_res_170;
            } else {
                auto* ptr_res_173 = botw::abi::call<void*>(
                    0x0378de50u,
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                     static_cast<u32>(static_cast<s32>(param_b) * 12)),
                    0u, 0u);
                if (static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) == 0u) {
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                } else {
                }
                ptr_val_177 = ptr_res_173;
            }
            if (!(ptr_val_177 == nullptr)) {
                const u32 res_178 = virtualCall<u32>(ptr_val_177, 0xe8u, 0u, 0x10485cdcu);
                if (!(res_178 == 0u)) {
                    if (!(ptr_val_177 == nullptr)) {
                        void* ptr_val_179 = (reinterpret_cast<u8*>(self) + 0x40u);
                        if (!(param_b >= 4u)) {
                            ptr_val_179 =
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x40u)) +
                                 static_cast<u32>(static_cast<s32>(param_b) * 12));
                        }
                        auto* ptr_res_180 =
                            botw::abi::call<void*>(0x0378de50u, ptr_val_179, 0u, 0u);
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fe550u;
                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        }
                        void* ptr_val_185 = nullptr;
                        if (ptr_res_180 == nullptr) {
                            ptr_val_185 = nullptr;
                        } else {
                            const u32 res_183 =
                                virtualCall<u32>(ptr_res_180, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_184 = ptr_res_180;
                            if (!(res_183 != 0u)) {
                                ptr_val_184 = nullptr;
                            }
                            ptr_val_185 = ptr_val_184;
                        }
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10486440u>() = 1u;
                            botw::global_at<be<u32>, 0x104864a4u>() = 0x100fe570u;
                        }
                        void* ptr_val_189 = nullptr;
                        if (ptr_val_185 == nullptr) {
                            ptr_val_189 = nullptr;
                        } else {
                            const u32 res_187 = virtualCall<u32>(ptr_val_185, 0xe8u, 0u);
                            void* ptr_val_188 = ptr_val_185;
                            if (!(res_187 != 0u)) {
                                ptr_val_188 = nullptr;
                            }
                            ptr_val_189 = ptr_val_188;
                        }
                        if (param_b >= 4u) {
                            const u32 res_190 = botw::abi::call<u32>(
                                0x0378c788u, (reinterpret_cast<u8*>(self) + 0x20u));
                            if (!(res_190 == 0u)) {
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378c980u,
                                                          (reinterpret_cast<u8*>(self) + 0x20u));
                                } else {
                                    botw::abi::call<void>(
                                        0x0378c980u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                }
                            }
                        } else {
                            const u32 res_191 = botw::abi::call<u32>(
                                0x0378c788u,
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                                 (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                            if (!(res_191 == 0u)) {
                                if (param_b >= 4u) {
                                    botw::abi::call<void>(0x0378c980u,
                                                          (reinterpret_cast<u8*>(self) + 0x20u));
                                } else {
                                    botw::abi::call<void>(
                                        0x0378c980u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x20u)) +
                                         (((param_b << 3u) | (param_b >> 29u)) & 0xfffffff8u)));
                                }
                            }
                        }
                        const u32 res_192 = botw::abi::call<u32>(
                            0x0294dd98u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            ptr_val_189, param_b);
                        if (!(res_192 == 0u)) {
                            botw::abi::call<void>(0x02950b50u,
                                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                                  param_b);
                        }
                    }
                }
            }
        } else {
        }
    }
    return;
}

void helper_ai_024d94a4(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4cu))) >
        static_cast<f64>(0.0f)) {
        if (static_cast<u32>(fieldAt<u8>(self, 0x6cu)) != 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                rodataStr<0x100ca994u>("\351\200\232\345\270\270\350\241\214\345\213\225");
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            if (res_4 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                    rodataStr<0x100ca984u>("\351\233\242\350\204\261");
                const u32 res_5 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                if (res_5 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                        rodataStr<0x100ca98cu>("\346\216\245\350\277\221");
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                    if (res_6 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x100ca9a4u>(
                            "\343\203\221\343\202\271\346\244\234\347\264\242");
                        const u32 res_7 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                        if (res_7 == 0u) {
                            return;
                        } else {
                            const u32 res_8 = botw::abi::call<u32>(
                                0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                                static_cast<f32>(-1.0f));
                            if (res_8 != 0u) {
                                if (!(static_cast<u32>(fieldAt<u8>(self, 0x6du)) == 0u)) {
                                    const u32 res_9 = botw::abi::call<u32>(0x024d8720u, self);
                                    if (!(res_9 != 0u)) {
                                        botw::abi::call<void>(0x024d90c4u, self);
                                    }
                                }
                                return;
                            } else {
                                botw::abi::call<void>(0x024d9468u, self);
                                return;
                            }
                        }
                    } else {
                        const u32 res_10 = botw::abi::call<u32>(
                            0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                            static_cast<f32>(-1.0f));
                        if (res_10 == 0u) {
                            botw::abi::call<void>(0x024d9468u, self);
                            return;
                        } else {
                            const u32 res_11 = botw::abi::call<u32>(0x024d8720u, self);
                            if (res_11 == 0u) {
                                botw::abi::call<void>(0x024d9010u, self);
                                return;
                            } else {
                                const u32 res_12 = botw::abi::call<u32>(0x024d9484u, self);
                                if (res_12 == 0u) {
                                    return;
                                } else {
                                    botw::abi::call<void>(0x024d9010u, self);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    const u32 res_13 = botw::abi::call<u32>(
                        0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                        static_cast<f32>(-1.0f));
                    if (res_13 == 0u) {
                        botw::abi::call<void>(0x024d9468u, self);
                        return;
                    } else {
                        const u32 res_14 = botw::abi::call<u32>(0x024d8f1cu, self);
                        if (res_14 == 0u) {
                            return;
                        } else {
                            botw::abi::call<void>(0x024d9010u, self);
                            return;
                        }
                    }
                }
            } else {
                const u32 res_15 = botw::abi::call<u32>(0x024d8720u, self);
                if (res_15 == 0u) {
                    const u32 res_16 = botw::abi::call<u32>(0x024d9448u, self);
                    if (res_16 == 0u) {
                        return;
                    } else {
                        botw::abi::call<void>(0x024d8f3cu, self);
                        return;
                    }
                } else {
                    const u32 res_17 = botw::abi::call<u32>(0x024d8ff0u, self);
                    if (res_17 == 0u) {
                        const u32 res_18 = botw::abi::call<u32>(0x024d9448u, self);
                        if (res_18 == 0u) {
                            return;
                        } else {
                            botw::abi::call<void>(0x024d8f3cu, self);
                            return;
                        }
                    } else {
                        botw::abi::call<void>(0x024d8934u, self);
                        return;
                    }
                }
            }
        } else {
            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) >
                static_cast<f64>(0.0f)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                    rodataStr<0x100ca994u>("\351\200\232\345\270\270\350\241\214\345\213\225");
                const u32 res_24 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                if (res_24 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                        rodataStr<0x100ca984u>("\351\233\242\350\204\261");
                    const u32 res_25 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    if (res_25 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                            rodataStr<0x100ca98cu>("\346\216\245\350\277\221");
                        const u32 res_26 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                        if (res_26 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                                rodataStr<0x100ca9a4u>(
                                    "\343\203\221\343\202\271\346\244\234\347\264\242");
                            const u32 res_27 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                            if (res_27 == 0u) {
                                return;
                            } else {
                                const u32 res_28 = botw::abi::call<u32>(
                                    0x02b83794u, 0u,
                                    static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                                    static_cast<f32>(-1.0f));
                                if (res_28 != 0u) {
                                    if (!(static_cast<u32>(fieldAt<u8>(self, 0x6du)) == 0u)) {
                                        const u32 res_29 = botw::abi::call<u32>(0x024d8720u, self);
                                        if (!(res_29 != 0u)) {
                                            botw::abi::call<void>(0x024d90c4u, self);
                                        }
                                    }
                                    return;
                                } else {
                                    botw::abi::call<void>(0x024d9468u, self);
                                    return;
                                }
                            }
                        } else {
                            const u32 res_30 = botw::abi::call<u32>(
                                0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                                static_cast<f32>(-1.0f));
                            if (res_30 == 0u) {
                                botw::abi::call<void>(0x024d9468u, self);
                                return;
                            } else {
                                const u32 res_31 = botw::abi::call<u32>(0x024d8720u, self);
                                if (res_31 == 0u) {
                                    botw::abi::call<void>(0x024d9010u, self);
                                    return;
                                } else {
                                    const u32 res_32 = botw::abi::call<u32>(0x024d9484u, self);
                                    if (res_32 == 0u) {
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x024d9010u, self);
                                        return;
                                    }
                                }
                            }
                        }
                    } else {
                        const u32 res_33 = botw::abi::call<u32>(
                            0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                            static_cast<f32>(-1.0f));
                        if (res_33 == 0u) {
                            botw::abi::call<void>(0x024d9468u, self);
                            return;
                        } else {
                            const u32 res_34 = botw::abi::call<u32>(0x024d8f1cu, self);
                            if (res_34 == 0u) {
                                return;
                            } else {
                                botw::abi::call<void>(0x024d9010u, self);
                                return;
                            }
                        }
                    }
                } else {
                    const u32 res_35 = botw::abi::call<u32>(0x024d8720u, self);
                    if (res_35 == 0u) {
                        const u32 res_36 = botw::abi::call<u32>(0x024d9448u, self);
                        if (res_36 == 0u) {
                            return;
                        } else {
                            botw::abi::call<void>(0x024d8f3cu, self);
                            return;
                        }
                    } else {
                        const u32 res_37 = botw::abi::call<u32>(0x024d8ff0u, self);
                        if (res_37 == 0u) {
                            const u32 res_38 = botw::abi::call<u32>(0x024d9448u, self);
                            if (res_38 == 0u) {
                                return;
                            } else {
                                botw::abi::call<void>(0x024d8f3cu, self);
                                return;
                            }
                        } else {
                            botw::abi::call<void>(0x024d8934u, self);
                            return;
                        }
                    }
                }
            } else {
                const u32 tmp_39 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 2u;
                botw::abi::call<void>(0x024b8708u, tmp_39,
                                      (static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) + 0x844u),
                                      local_buf.ptr());
                fieldAt<u8>(self, 0x6cu) = static_cast<u8>(1u);
                return;
            }
        }
    } else {
        const u32 res_45 = botw::abi::call<u32>(0x024d8720u, self);
        if (res_45 == 0u) {
            if (static_cast<u32>(fieldAt<u8>(self, 0x6cu)) != 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                    rodataStr<0x100ca994u>("\351\200\232\345\270\270\350\241\214\345\213\225");
                const u32 res_47 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                if (res_47 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                        rodataStr<0x100ca984u>("\351\233\242\350\204\261");
                    const u32 res_48 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    if (res_48 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                            rodataStr<0x100ca98cu>("\346\216\245\350\277\221");
                        const u32 res_49 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                        if (res_49 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                                rodataStr<0x100ca9a4u>(
                                    "\343\203\221\343\202\271\346\244\234\347\264\242");
                            const u32 res_50 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                            if (res_50 == 0u) {
                                return;
                            } else {
                                const u32 res_51 = botw::abi::call<u32>(
                                    0x02b83794u, 0u,
                                    static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                                    static_cast<f32>(-1.0f));
                                if (res_51 != 0u) {
                                    if (!(static_cast<u32>(fieldAt<u8>(self, 0x6du)) == 0u)) {
                                        const u32 res_52 = botw::abi::call<u32>(0x024d8720u, self);
                                        if (!(res_52 != 0u)) {
                                            botw::abi::call<void>(0x024d90c4u, self);
                                        }
                                    }
                                    return;
                                } else {
                                    botw::abi::call<void>(0x024d9468u, self);
                                    return;
                                }
                            }
                        } else {
                            const u32 res_53 = botw::abi::call<u32>(
                                0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                                static_cast<f32>(-1.0f));
                            if (res_53 == 0u) {
                                botw::abi::call<void>(0x024d9468u, self);
                                return;
                            } else {
                                const u32 res_54 = botw::abi::call<u32>(0x024d8720u, self);
                                if (res_54 == 0u) {
                                    botw::abi::call<void>(0x024d9010u, self);
                                    return;
                                } else {
                                    const u32 res_55 = botw::abi::call<u32>(0x024d9484u, self);
                                    if (res_55 == 0u) {
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x024d9010u, self);
                                        return;
                                    }
                                }
                            }
                        }
                    } else {
                        const u32 res_56 = botw::abi::call<u32>(
                            0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                            static_cast<f32>(-1.0f));
                        if (res_56 == 0u) {
                            botw::abi::call<void>(0x024d9468u, self);
                            return;
                        } else {
                            const u32 res_57 = botw::abi::call<u32>(0x024d8f1cu, self);
                            if (res_57 == 0u) {
                                return;
                            } else {
                                botw::abi::call<void>(0x024d9010u, self);
                                return;
                            }
                        }
                    }
                } else {
                    const u32 res_58 = botw::abi::call<u32>(0x024d8720u, self);
                    if (res_58 == 0u) {
                        const u32 res_59 = botw::abi::call<u32>(0x024d9448u, self);
                        if (res_59 == 0u) {
                            return;
                        } else {
                            botw::abi::call<void>(0x024d8f3cu, self);
                            return;
                        }
                    } else {
                        const u32 res_60 = botw::abi::call<u32>(0x024d8ff0u, self);
                        if (res_60 == 0u) {
                            const u32 res_61 = botw::abi::call<u32>(0x024d9448u, self);
                            if (res_61 == 0u) {
                                return;
                            } else {
                                botw::abi::call<void>(0x024d8f3cu, self);
                                return;
                            }
                        } else {
                            botw::abi::call<void>(0x024d8934u, self);
                            return;
                        }
                    }
                }
            } else {
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) >
                    static_cast<f64>(0.0f)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                        rodataStr<0x100ca994u>("\351\200\232\345\270\270\350\241\214\345\213\225");
                    const u32 res_65 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                    if (res_65 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x100ca984u>("\351\233\242\350\204\261");
                        const u32 res_66 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                        if (res_66 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                                rodataStr<0x100ca98cu>("\346\216\245\350\277\221");
                            const u32 res_67 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                            if (res_67 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                                    rodataStr<0x100ca9a4u>(
                                        "\343\203\221\343\202\271\346\244\234\347\264\242");
                                const u32 res_68 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                                if (res_68 == 0u) {
                                    return;
                                } else {
                                    const u32 res_69 = botw::abi::call<u32>(
                                        0x02b83794u, 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                                        static_cast<f32>(-1.0f));
                                    if (res_69 != 0u) {
                                        if (!(static_cast<u32>(fieldAt<u8>(self, 0x6du)) == 0u)) {
                                            const u32 res_70 =
                                                botw::abi::call<u32>(0x024d8720u, self);
                                            if (!(res_70 != 0u)) {
                                                botw::abi::call<void>(0x024d90c4u, self);
                                            }
                                        }
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x024d9468u, self);
                                        return;
                                    }
                                }
                            } else {
                                const u32 res_71 = botw::abi::call<u32>(
                                    0x02b83794u, 0u,
                                    static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                                    static_cast<f32>(-1.0f));
                                if (res_71 == 0u) {
                                    botw::abi::call<void>(0x024d9468u, self);
                                    return;
                                } else {
                                    const u32 res_72 = botw::abi::call<u32>(0x024d8720u, self);
                                    if (res_72 == 0u) {
                                        botw::abi::call<void>(0x024d9010u, self);
                                        return;
                                    } else {
                                        const u32 res_73 = botw::abi::call<u32>(0x024d9484u, self);
                                        if (res_73 == 0u) {
                                            return;
                                        } else {
                                            botw::abi::call<void>(0x024d9010u, self);
                                            return;
                                        }
                                    }
                                }
                            }
                        } else {
                            const u32 res_74 = botw::abi::call<u32>(
                                0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)),
                                static_cast<f32>(-1.0f));
                            if (res_74 == 0u) {
                                botw::abi::call<void>(0x024d9468u, self);
                                return;
                            } else {
                                const u32 res_75 = botw::abi::call<u32>(0x024d8f1cu, self);
                                if (res_75 == 0u) {
                                    return;
                                } else {
                                    botw::abi::call<void>(0x024d9010u, self);
                                    return;
                                }
                            }
                        }
                    } else {
                        const u32 res_76 = botw::abi::call<u32>(0x024d8720u, self);
                        if (res_76 == 0u) {
                            const u32 res_77 = botw::abi::call<u32>(0x024d9448u, self);
                            if (res_77 == 0u) {
                                return;
                            } else {
                                botw::abi::call<void>(0x024d8f3cu, self);
                                return;
                            }
                        } else {
                            const u32 res_78 = botw::abi::call<u32>(0x024d8ff0u, self);
                            if (res_78 == 0u) {
                                const u32 res_79 = botw::abi::call<u32>(0x024d9448u, self);
                                if (res_79 == 0u) {
                                    return;
                                } else {
                                    botw::abi::call<void>(0x024d8f3cu, self);
                                    return;
                                }
                            } else {
                                botw::abi::call<void>(0x024d8934u, self);
                                return;
                            }
                        }
                    }
                } else {
                    const u32 tmp_80 = static_cast<u32>(fieldAt<be<u32>>(self, 0x64u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 2u;
                    botw::abi::call<void>(
                        0x024b8708u, tmp_80,
                        (static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) + 0x844u),
                        local_buf.ptr());
                    fieldAt<u8>(self, 0x6cu) = static_cast<u8>(1u);
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x024d8794u, self);
            return;
        }
    }
}

void helper_ai_028aa60c(void* self, u32 param_b, u32 param_c) {
    if (param_b != 0u) {
        if (static_cast<s32>(param_c) >= 2) {
            return;
        } else {
            if (param_c >= 2u) {
                if (static_cast<u32>(
                        fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x24u), 0x0u)) != 0u) {
                    if (param_c >= 2u) {
                        const u32 res_1 = botw::abi::call<u32>(
                            0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x24u));
                        if (res_1 == 0u) {
                            if (param_c >= 2u) {
                                const u32 res_2 = botw::abi::call<u32>(
                                    0x0378c788u, (reinterpret_cast<u8*>(self) + 0x24u));
                                if (res_2 == 0u) {
                                    return;
                                } else {
                                    void* ptr_val_10 = nullptr;
                                    if (param_c >= 2u) {
                                        auto* ptr_res_3 = botw::abi::call<void*>(
                                            0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_10 = ptr_res_3;
                                    } else {
                                        auto* ptr_res_6 = botw::abi::call<void*>(
                                            0x0378c87cu,
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(self) + 0x24u)) +
                                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_10 = ptr_res_6;
                                    }
                                    void* ptr_val_17 = nullptr;
                                    void* ptr_val_18 = nullptr;
                                    if (ptr_val_10 == nullptr) {
                                        void* ptr_val_11 = nullptr;
                                        if (param_c >= 2u) {
                                            ptr_val_11 = (reinterpret_cast<u8*>(self) + 0x34u);
                                        } else {
                                            ptr_val_11 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                 static_cast<u32>(static_cast<s32>(param_c) * 12));
                                        }
                                        ptr_val_17 = ptr_val_11;
                                        ptr_val_18 = nullptr;
                                    } else {
                                        const u32 res_12 =
                                            virtualCall<u32>(ptr_val_10, 0xe8u, 0u, 0x10485cdcu);
                                        void* ptr_val_15 = nullptr;
                                        void* ptr_val_16 = nullptr;
                                        if (res_12 == 0u) {
                                            void* ptr_val_13 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_13 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_13 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_15 = ptr_val_13;
                                            ptr_val_16 = nullptr;
                                        } else {
                                            void* ptr_val_14 = nullptr;
                                            if (param_c < 2u) {
                                                ptr_val_14 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            } else {
                                                ptr_val_14 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            }
                                            ptr_val_15 = ptr_val_14;
                                            ptr_val_16 = ptr_val_10;
                                        }
                                        ptr_val_17 = ptr_val_15;
                                        ptr_val_18 = ptr_val_16;
                                    }
                                    botw::abi::call<void>(0x0378dce8u, ptr_val_17, ptr_val_18,
                                                          0x0u);
                                    return;
                                }
                            } else {
                                const u32 res_19 = botw::abi::call<u32>(
                                    0x0378c788u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                if (res_19 == 0u) {
                                    return;
                                } else {
                                    void* ptr_val_27 = nullptr;
                                    if (param_c >= 2u) {
                                        auto* ptr_res_20 = botw::abi::call<void*>(
                                            0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_27 = ptr_res_20;
                                    } else {
                                        auto* ptr_res_23 = botw::abi::call<void*>(
                                            0x0378c87cu,
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(self) + 0x24u)) +
                                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_27 = ptr_res_23;
                                    }
                                    void* ptr_val_34 = nullptr;
                                    void* ptr_val_35 = nullptr;
                                    if (ptr_val_27 == nullptr) {
                                        void* ptr_val_28 = nullptr;
                                        if (param_c >= 2u) {
                                            ptr_val_28 = (reinterpret_cast<u8*>(self) + 0x34u);
                                        } else {
                                            ptr_val_28 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                 static_cast<u32>(static_cast<s32>(param_c) * 12));
                                        }
                                        ptr_val_34 = ptr_val_28;
                                        ptr_val_35 = nullptr;
                                    } else {
                                        const u32 res_29 =
                                            virtualCall<u32>(ptr_val_27, 0xe8u, 0u, 0x10485cdcu);
                                        void* ptr_val_32 = nullptr;
                                        void* ptr_val_33 = nullptr;
                                        if (res_29 == 0u) {
                                            void* ptr_val_30 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_30 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_30 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_32 = ptr_val_30;
                                            ptr_val_33 = nullptr;
                                        } else {
                                            void* ptr_val_31 = nullptr;
                                            if (param_c < 2u) {
                                                ptr_val_31 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            } else {
                                                ptr_val_31 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            }
                                            ptr_val_32 = ptr_val_31;
                                            ptr_val_33 = ptr_val_27;
                                        }
                                        ptr_val_34 = ptr_val_32;
                                        ptr_val_35 = ptr_val_33;
                                    }
                                    botw::abi::call<void>(0x0378dce8u, ptr_val_34, ptr_val_35,
                                                          0x0u);
                                    return;
                                }
                            }
                        } else {
                            if (param_c >= 2u) {
                                botw::abi::call<void>(0x0378c840u,
                                                      (reinterpret_cast<u8*>(self) + 0x24u));
                                botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                return;
                            } else {
                                botw::abi::call<void>(
                                    0x0378c840u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                return;
                            }
                        }
                    } else {
                        const u32 res_36 = botw::abi::call<u32>(
                            0x0378c7b0u,
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                        if (res_36 == 0u) {
                            if (param_c >= 2u) {
                                const u32 res_37 = botw::abi::call<u32>(
                                    0x0378c788u, (reinterpret_cast<u8*>(self) + 0x24u));
                                if (res_37 == 0u) {
                                    return;
                                } else {
                                    void* ptr_val_45 = nullptr;
                                    if (param_c >= 2u) {
                                        auto* ptr_res_38 = botw::abi::call<void*>(
                                            0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_45 = ptr_res_38;
                                    } else {
                                        auto* ptr_res_41 = botw::abi::call<void*>(
                                            0x0378c87cu,
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(self) + 0x24u)) +
                                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_45 = ptr_res_41;
                                    }
                                    void* ptr_val_52 = nullptr;
                                    void* ptr_val_53 = nullptr;
                                    if (ptr_val_45 == nullptr) {
                                        void* ptr_val_46 = nullptr;
                                        if (param_c >= 2u) {
                                            ptr_val_46 = (reinterpret_cast<u8*>(self) + 0x34u);
                                        } else {
                                            ptr_val_46 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                 static_cast<u32>(static_cast<s32>(param_c) * 12));
                                        }
                                        ptr_val_52 = ptr_val_46;
                                        ptr_val_53 = nullptr;
                                    } else {
                                        const u32 res_47 =
                                            virtualCall<u32>(ptr_val_45, 0xe8u, 0u, 0x10485cdcu);
                                        void* ptr_val_50 = nullptr;
                                        void* ptr_val_51 = nullptr;
                                        if (res_47 == 0u) {
                                            void* ptr_val_48 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_48 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_48 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_50 = ptr_val_48;
                                            ptr_val_51 = nullptr;
                                        } else {
                                            void* ptr_val_49 = nullptr;
                                            if (param_c < 2u) {
                                                ptr_val_49 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            } else {
                                                ptr_val_49 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            }
                                            ptr_val_50 = ptr_val_49;
                                            ptr_val_51 = ptr_val_45;
                                        }
                                        ptr_val_52 = ptr_val_50;
                                        ptr_val_53 = ptr_val_51;
                                    }
                                    botw::abi::call<void>(0x0378dce8u, ptr_val_52, ptr_val_53,
                                                          0x0u);
                                    return;
                                }
                            } else {
                                const u32 res_54 = botw::abi::call<u32>(
                                    0x0378c788u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                if (res_54 == 0u) {
                                    return;
                                } else {
                                    void* ptr_val_62 = nullptr;
                                    if (param_c >= 2u) {
                                        auto* ptr_res_55 = botw::abi::call<void*>(
                                            0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_62 = ptr_res_55;
                                    } else {
                                        auto* ptr_res_58 = botw::abi::call<void*>(
                                            0x0378c87cu,
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(self) + 0x24u)) +
                                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_62 = ptr_res_58;
                                    }
                                    void* ptr_val_69 = nullptr;
                                    void* ptr_val_70 = nullptr;
                                    if (ptr_val_62 == nullptr) {
                                        void* ptr_val_63 = nullptr;
                                        if (param_c >= 2u) {
                                            ptr_val_63 = (reinterpret_cast<u8*>(self) + 0x34u);
                                        } else {
                                            ptr_val_63 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                 static_cast<u32>(static_cast<s32>(param_c) * 12));
                                        }
                                        ptr_val_69 = ptr_val_63;
                                        ptr_val_70 = nullptr;
                                    } else {
                                        const u32 res_64 =
                                            virtualCall<u32>(ptr_val_62, 0xe8u, 0u, 0x10485cdcu);
                                        void* ptr_val_67 = nullptr;
                                        void* ptr_val_68 = nullptr;
                                        if (res_64 == 0u) {
                                            void* ptr_val_65 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_65 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_65 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_67 = ptr_val_65;
                                            ptr_val_68 = nullptr;
                                        } else {
                                            void* ptr_val_66 = nullptr;
                                            if (param_c < 2u) {
                                                ptr_val_66 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            } else {
                                                ptr_val_66 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            }
                                            ptr_val_67 = ptr_val_66;
                                            ptr_val_68 = ptr_val_62;
                                        }
                                        ptr_val_69 = ptr_val_67;
                                        ptr_val_70 = ptr_val_68;
                                    }
                                    botw::abi::call<void>(0x0378dce8u, ptr_val_69, ptr_val_70,
                                                          0x0u);
                                    return;
                                }
                            }
                        } else {
                            if (param_c >= 2u) {
                                botw::abi::call<void>(0x0378c840u,
                                                      (reinterpret_cast<u8*>(self) + 0x24u));
                                botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                return;
                            } else {
                                botw::abi::call<void>(
                                    0x0378c840u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                return;
                            }
                        }
                    }
                } else {
                    if (static_cast<u32>(
                            fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x24u), 0x4u)) == 0u) {
                        botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                        return;
                    } else {
                        if (param_c >= 2u) {
                            const u32 res_71 = botw::abi::call<u32>(
                                0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x24u));
                            if (res_71 == 0u) {
                                if (param_c >= 2u) {
                                    const u32 res_72 = botw::abi::call<u32>(
                                        0x0378c788u, (reinterpret_cast<u8*>(self) + 0x24u));
                                    if (res_72 == 0u) {
                                        return;
                                    } else {
                                        void* ptr_val_80 = nullptr;
                                        if (param_c >= 2u) {
                                            auto* ptr_res_73 = botw::abi::call<void*>(
                                                0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_80 = ptr_res_73;
                                        } else {
                                            auto* ptr_res_76 = botw::abi::call<void*>(
                                                0x0378c87cu,
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x24u)) +
                                                 (((param_c << 3u) | (param_c >> 29u)) &
                                                  0xfffffff8u)));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_80 = ptr_res_76;
                                        }
                                        void* ptr_val_87 = nullptr;
                                        void* ptr_val_88 = nullptr;
                                        if (ptr_val_80 == nullptr) {
                                            void* ptr_val_81 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_81 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_81 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_87 = ptr_val_81;
                                            ptr_val_88 = nullptr;
                                        } else {
                                            const u32 res_82 = virtualCall<u32>(ptr_val_80, 0xe8u,
                                                                                0u, 0x10485cdcu);
                                            void* ptr_val_85 = nullptr;
                                            void* ptr_val_86 = nullptr;
                                            if (res_82 == 0u) {
                                                void* ptr_val_83 = nullptr;
                                                if (param_c >= 2u) {
                                                    ptr_val_83 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                } else {
                                                    ptr_val_83 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                }
                                                ptr_val_85 = ptr_val_83;
                                                ptr_val_86 = nullptr;
                                            } else {
                                                void* ptr_val_84 = nullptr;
                                                if (param_c < 2u) {
                                                    ptr_val_84 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                } else {
                                                    ptr_val_84 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                }
                                                ptr_val_85 = ptr_val_84;
                                                ptr_val_86 = ptr_val_80;
                                            }
                                            ptr_val_87 = ptr_val_85;
                                            ptr_val_88 = ptr_val_86;
                                        }
                                        botw::abi::call<void>(0x0378dce8u, ptr_val_87, ptr_val_88,
                                                              0x0u);
                                        return;
                                    }
                                } else {
                                    const u32 res_89 = botw::abi::call<u32>(
                                        0x0378c788u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x24u)) +
                                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                    if (res_89 == 0u) {
                                        return;
                                    } else {
                                        void* ptr_val_97 = nullptr;
                                        if (param_c >= 2u) {
                                            auto* ptr_res_90 = botw::abi::call<void*>(
                                                0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_97 = ptr_res_90;
                                        } else {
                                            auto* ptr_res_93 = botw::abi::call<void*>(
                                                0x0378c87cu,
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x24u)) +
                                                 (((param_c << 3u) | (param_c >> 29u)) &
                                                  0xfffffff8u)));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_97 = ptr_res_93;
                                        }
                                        void* ptr_val_104 = nullptr;
                                        void* ptr_val_105 = nullptr;
                                        if (ptr_val_97 == nullptr) {
                                            void* ptr_val_98 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_98 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_98 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_104 = ptr_val_98;
                                            ptr_val_105 = nullptr;
                                        } else {
                                            const u32 res_99 = virtualCall<u32>(ptr_val_97, 0xe8u,
                                                                                0u, 0x10485cdcu);
                                            void* ptr_val_102 = nullptr;
                                            void* ptr_val_103 = nullptr;
                                            if (res_99 == 0u) {
                                                void* ptr_val_100 = nullptr;
                                                if (param_c >= 2u) {
                                                    ptr_val_100 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                } else {
                                                    ptr_val_100 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                }
                                                ptr_val_102 = ptr_val_100;
                                                ptr_val_103 = nullptr;
                                            } else {
                                                void* ptr_val_101 = nullptr;
                                                if (param_c < 2u) {
                                                    ptr_val_101 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                } else {
                                                    ptr_val_101 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                }
                                                ptr_val_102 = ptr_val_101;
                                                ptr_val_103 = ptr_val_97;
                                            }
                                            ptr_val_104 = ptr_val_102;
                                            ptr_val_105 = ptr_val_103;
                                        }
                                        botw::abi::call<void>(0x0378dce8u, ptr_val_104, ptr_val_105,
                                                              0x0u);
                                        return;
                                    }
                                }
                            } else {
                                if (param_c >= 2u) {
                                    botw::abi::call<void>(0x0378c840u,
                                                          (reinterpret_cast<u8*>(self) + 0x24u));
                                    botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                    return;
                                } else {
                                    botw::abi::call<void>(
                                        0x0378c840u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x24u)) +
                                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                    botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                    return;
                                }
                            }
                        } else {
                            const u32 res_106 = botw::abi::call<u32>(
                                0x0378c7b0u,
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                 (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                            if (res_106 == 0u) {
                                if (param_c >= 2u) {
                                    const u32 res_107 = botw::abi::call<u32>(
                                        0x0378c788u, (reinterpret_cast<u8*>(self) + 0x24u));
                                    if (res_107 == 0u) {
                                        return;
                                    } else {
                                        void* ptr_val_115 = nullptr;
                                        if (param_c >= 2u) {
                                            auto* ptr_res_108 = botw::abi::call<void*>(
                                                0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_115 = ptr_res_108;
                                        } else {
                                            auto* ptr_res_111 = botw::abi::call<void*>(
                                                0x0378c87cu,
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x24u)) +
                                                 (((param_c << 3u) | (param_c >> 29u)) &
                                                  0xfffffff8u)));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_115 = ptr_res_111;
                                        }
                                        void* ptr_val_122 = nullptr;
                                        void* ptr_val_123 = nullptr;
                                        if (ptr_val_115 == nullptr) {
                                            void* ptr_val_116 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_116 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_116 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_122 = ptr_val_116;
                                            ptr_val_123 = nullptr;
                                        } else {
                                            const u32 res_117 = virtualCall<u32>(ptr_val_115, 0xe8u,
                                                                                 0u, 0x10485cdcu);
                                            void* ptr_val_120 = nullptr;
                                            void* ptr_val_121 = nullptr;
                                            if (res_117 == 0u) {
                                                void* ptr_val_118 = nullptr;
                                                if (param_c >= 2u) {
                                                    ptr_val_118 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                } else {
                                                    ptr_val_118 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                }
                                                ptr_val_120 = ptr_val_118;
                                                ptr_val_121 = nullptr;
                                            } else {
                                                void* ptr_val_119 = nullptr;
                                                if (param_c < 2u) {
                                                    ptr_val_119 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                } else {
                                                    ptr_val_119 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                }
                                                ptr_val_120 = ptr_val_119;
                                                ptr_val_121 = ptr_val_115;
                                            }
                                            ptr_val_122 = ptr_val_120;
                                            ptr_val_123 = ptr_val_121;
                                        }
                                        botw::abi::call<void>(0x0378dce8u, ptr_val_122, ptr_val_123,
                                                              0x0u);
                                        return;
                                    }
                                } else {
                                    const u32 res_124 = botw::abi::call<u32>(
                                        0x0378c788u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x24u)) +
                                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                    if (res_124 == 0u) {
                                        return;
                                    } else {
                                        void* ptr_val_132 = nullptr;
                                        if (param_c >= 2u) {
                                            auto* ptr_res_125 = botw::abi::call<void*>(
                                                0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_132 = ptr_res_125;
                                        } else {
                                            auto* ptr_res_128 = botw::abi::call<void*>(
                                                0x0378c87cu,
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x24u)) +
                                                 (((param_c << 3u) | (param_c >> 29u)) &
                                                  0xfffffff8u)));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_132 = ptr_res_128;
                                        }
                                        void* ptr_val_139 = nullptr;
                                        void* ptr_val_140 = nullptr;
                                        if (ptr_val_132 == nullptr) {
                                            void* ptr_val_133 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_133 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_133 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_139 = ptr_val_133;
                                            ptr_val_140 = nullptr;
                                        } else {
                                            const u32 res_134 = virtualCall<u32>(ptr_val_132, 0xe8u,
                                                                                 0u, 0x10485cdcu);
                                            void* ptr_val_137 = nullptr;
                                            void* ptr_val_138 = nullptr;
                                            if (res_134 == 0u) {
                                                void* ptr_val_135 = nullptr;
                                                if (param_c >= 2u) {
                                                    ptr_val_135 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                } else {
                                                    ptr_val_135 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                }
                                                ptr_val_137 = ptr_val_135;
                                                ptr_val_138 = nullptr;
                                            } else {
                                                void* ptr_val_136 = nullptr;
                                                if (param_c < 2u) {
                                                    ptr_val_136 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                } else {
                                                    ptr_val_136 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                }
                                                ptr_val_137 = ptr_val_136;
                                                ptr_val_138 = ptr_val_132;
                                            }
                                            ptr_val_139 = ptr_val_137;
                                            ptr_val_140 = ptr_val_138;
                                        }
                                        botw::abi::call<void>(0x0378dce8u, ptr_val_139, ptr_val_140,
                                                              0x0u);
                                        return;
                                    }
                                }
                            } else {
                                if (param_c >= 2u) {
                                    botw::abi::call<void>(0x0378c840u,
                                                          (reinterpret_cast<u8*>(self) + 0x24u));
                                    botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                    return;
                                } else {
                                    botw::abi::call<void>(
                                        0x0378c840u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x24u)) +
                                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                    botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                    return;
                                }
                            }
                        }
                    }
                }
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)),
                        0x0u)) == 0u) {
                    if (static_cast<u32>(fieldAt<u8>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)),
                            0x4u)) == 0u) {
                        botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                        return;
                    } else {
                        if (param_c >= 2u) {
                            const u32 res_141 = botw::abi::call<u32>(
                                0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x24u));
                            if (res_141 == 0u) {
                                if (param_c >= 2u) {
                                    const u32 res_142 = botw::abi::call<u32>(
                                        0x0378c788u, (reinterpret_cast<u8*>(self) + 0x24u));
                                    if (res_142 == 0u) {
                                        return;
                                    } else {
                                        void* ptr_val_150 = nullptr;
                                        if (param_c >= 2u) {
                                            auto* ptr_res_143 = botw::abi::call<void*>(
                                                0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_150 = ptr_res_143;
                                        } else {
                                            auto* ptr_res_146 = botw::abi::call<void*>(
                                                0x0378c87cu,
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x24u)) +
                                                 (((param_c << 3u) | (param_c >> 29u)) &
                                                  0xfffffff8u)));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_150 = ptr_res_146;
                                        }
                                        void* ptr_val_157 = nullptr;
                                        void* ptr_val_158 = nullptr;
                                        if (ptr_val_150 == nullptr) {
                                            void* ptr_val_151 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_151 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_151 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_157 = ptr_val_151;
                                            ptr_val_158 = nullptr;
                                        } else {
                                            const u32 res_152 = virtualCall<u32>(ptr_val_150, 0xe8u,
                                                                                 0u, 0x10485cdcu);
                                            void* ptr_val_155 = nullptr;
                                            void* ptr_val_156 = nullptr;
                                            if (res_152 == 0u) {
                                                void* ptr_val_153 = nullptr;
                                                if (param_c >= 2u) {
                                                    ptr_val_153 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                } else {
                                                    ptr_val_153 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                }
                                                ptr_val_155 = ptr_val_153;
                                                ptr_val_156 = nullptr;
                                            } else {
                                                void* ptr_val_154 = nullptr;
                                                if (param_c < 2u) {
                                                    ptr_val_154 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                } else {
                                                    ptr_val_154 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                }
                                                ptr_val_155 = ptr_val_154;
                                                ptr_val_156 = ptr_val_150;
                                            }
                                            ptr_val_157 = ptr_val_155;
                                            ptr_val_158 = ptr_val_156;
                                        }
                                        botw::abi::call<void>(0x0378dce8u, ptr_val_157, ptr_val_158,
                                                              0x0u);
                                        return;
                                    }
                                } else {
                                    const u32 res_159 = botw::abi::call<u32>(
                                        0x0378c788u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x24u)) +
                                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                    if (res_159 == 0u) {
                                        return;
                                    } else {
                                        void* ptr_val_167 = nullptr;
                                        if (param_c >= 2u) {
                                            auto* ptr_res_160 = botw::abi::call<void*>(
                                                0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_167 = ptr_res_160;
                                        } else {
                                            auto* ptr_res_163 = botw::abi::call<void*>(
                                                0x0378c87cu,
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x24u)) +
                                                 (((param_c << 3u) | (param_c >> 29u)) &
                                                  0xfffffff8u)));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_167 = ptr_res_163;
                                        }
                                        void* ptr_val_174 = nullptr;
                                        void* ptr_val_175 = nullptr;
                                        if (ptr_val_167 == nullptr) {
                                            void* ptr_val_168 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_168 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_168 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_174 = ptr_val_168;
                                            ptr_val_175 = nullptr;
                                        } else {
                                            const u32 res_169 = virtualCall<u32>(ptr_val_167, 0xe8u,
                                                                                 0u, 0x10485cdcu);
                                            void* ptr_val_172 = nullptr;
                                            void* ptr_val_173 = nullptr;
                                            if (res_169 == 0u) {
                                                void* ptr_val_170 = nullptr;
                                                if (param_c >= 2u) {
                                                    ptr_val_170 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                } else {
                                                    ptr_val_170 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                }
                                                ptr_val_172 = ptr_val_170;
                                                ptr_val_173 = nullptr;
                                            } else {
                                                void* ptr_val_171 = nullptr;
                                                if (param_c < 2u) {
                                                    ptr_val_171 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                } else {
                                                    ptr_val_171 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                }
                                                ptr_val_172 = ptr_val_171;
                                                ptr_val_173 = ptr_val_167;
                                            }
                                            ptr_val_174 = ptr_val_172;
                                            ptr_val_175 = ptr_val_173;
                                        }
                                        botw::abi::call<void>(0x0378dce8u, ptr_val_174, ptr_val_175,
                                                              0x0u);
                                        return;
                                    }
                                }
                            } else {
                                if (param_c >= 2u) {
                                    botw::abi::call<void>(0x0378c840u,
                                                          (reinterpret_cast<u8*>(self) + 0x24u));
                                    botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                    return;
                                } else {
                                    botw::abi::call<void>(
                                        0x0378c840u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x24u)) +
                                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                    botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                    return;
                                }
                            }
                        } else {
                            const u32 res_176 = botw::abi::call<u32>(
                                0x0378c7b0u,
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                 (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                            if (res_176 == 0u) {
                                if (param_c >= 2u) {
                                    const u32 res_177 = botw::abi::call<u32>(
                                        0x0378c788u, (reinterpret_cast<u8*>(self) + 0x24u));
                                    if (res_177 == 0u) {
                                        return;
                                    } else {
                                        void* ptr_val_185 = nullptr;
                                        if (param_c >= 2u) {
                                            auto* ptr_res_178 = botw::abi::call<void*>(
                                                0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_185 = ptr_res_178;
                                        } else {
                                            auto* ptr_res_181 = botw::abi::call<void*>(
                                                0x0378c87cu,
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x24u)) +
                                                 (((param_c << 3u) | (param_c >> 29u)) &
                                                  0xfffffff8u)));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_185 = ptr_res_181;
                                        }
                                        void* ptr_val_192 = nullptr;
                                        void* ptr_val_193 = nullptr;
                                        if (ptr_val_185 == nullptr) {
                                            void* ptr_val_186 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_186 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_186 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_192 = ptr_val_186;
                                            ptr_val_193 = nullptr;
                                        } else {
                                            const u32 res_187 = virtualCall<u32>(ptr_val_185, 0xe8u,
                                                                                 0u, 0x10485cdcu);
                                            void* ptr_val_190 = nullptr;
                                            void* ptr_val_191 = nullptr;
                                            if (res_187 == 0u) {
                                                void* ptr_val_188 = nullptr;
                                                if (param_c >= 2u) {
                                                    ptr_val_188 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                } else {
                                                    ptr_val_188 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                }
                                                ptr_val_190 = ptr_val_188;
                                                ptr_val_191 = nullptr;
                                            } else {
                                                void* ptr_val_189 = nullptr;
                                                if (param_c < 2u) {
                                                    ptr_val_189 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                } else {
                                                    ptr_val_189 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                }
                                                ptr_val_190 = ptr_val_189;
                                                ptr_val_191 = ptr_val_185;
                                            }
                                            ptr_val_192 = ptr_val_190;
                                            ptr_val_193 = ptr_val_191;
                                        }
                                        botw::abi::call<void>(0x0378dce8u, ptr_val_192, ptr_val_193,
                                                              0x0u);
                                        return;
                                    }
                                } else {
                                    const u32 res_194 = botw::abi::call<u32>(
                                        0x0378c788u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x24u)) +
                                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                    if (res_194 == 0u) {
                                        return;
                                    } else {
                                        void* ptr_val_202 = nullptr;
                                        if (param_c >= 2u) {
                                            auto* ptr_res_195 = botw::abi::call<void*>(
                                                0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_202 = ptr_res_195;
                                        } else {
                                            auto* ptr_res_198 = botw::abi::call<void*>(
                                                0x0378c87cu,
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x24u)) +
                                                 (((param_c << 3u) | (param_c >> 29u)) &
                                                  0xfffffff8u)));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                                  0u)) {
                                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                                botw::global_at<be<u32>, 0x10485cdcu>() =
                                                    0x10154948u;
                                            }
                                            ptr_val_202 = ptr_res_198;
                                        }
                                        void* ptr_val_209 = nullptr;
                                        void* ptr_val_210 = nullptr;
                                        if (ptr_val_202 == nullptr) {
                                            void* ptr_val_203 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_203 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_203 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_209 = ptr_val_203;
                                            ptr_val_210 = nullptr;
                                        } else {
                                            const u32 res_204 = virtualCall<u32>(ptr_val_202, 0xe8u,
                                                                                 0u, 0x10485cdcu);
                                            void* ptr_val_207 = nullptr;
                                            void* ptr_val_208 = nullptr;
                                            if (res_204 == 0u) {
                                                void* ptr_val_205 = nullptr;
                                                if (param_c >= 2u) {
                                                    ptr_val_205 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                } else {
                                                    ptr_val_205 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                }
                                                ptr_val_207 = ptr_val_205;
                                                ptr_val_208 = nullptr;
                                            } else {
                                                void* ptr_val_206 = nullptr;
                                                if (param_c < 2u) {
                                                    ptr_val_206 =
                                                        (reinterpret_cast<u8*>((
                                                             reinterpret_cast<u8*>(self) + 0x34u)) +
                                                         static_cast<u32>(
                                                             static_cast<s32>(param_c) * 12));
                                                } else {
                                                    ptr_val_206 =
                                                        (reinterpret_cast<u8*>(self) + 0x34u);
                                                }
                                                ptr_val_207 = ptr_val_206;
                                                ptr_val_208 = ptr_val_202;
                                            }
                                            ptr_val_209 = ptr_val_207;
                                            ptr_val_210 = ptr_val_208;
                                        }
                                        botw::abi::call<void>(0x0378dce8u, ptr_val_209, ptr_val_210,
                                                              0x0u);
                                        return;
                                    }
                                }
                            } else {
                                if (param_c >= 2u) {
                                    botw::abi::call<void>(0x0378c840u,
                                                          (reinterpret_cast<u8*>(self) + 0x24u));
                                    botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                    return;
                                } else {
                                    botw::abi::call<void>(
                                        0x0378c840u,
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(self) + 0x24u)) +
                                         (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                    botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    if (param_c >= 2u) {
                        const u32 res_211 = botw::abi::call<u32>(
                            0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x24u));
                        if (res_211 == 0u) {
                            if (param_c >= 2u) {
                                const u32 res_212 = botw::abi::call<u32>(
                                    0x0378c788u, (reinterpret_cast<u8*>(self) + 0x24u));
                                if (res_212 == 0u) {
                                    return;
                                } else {
                                    void* ptr_val_220 = nullptr;
                                    if (param_c >= 2u) {
                                        auto* ptr_res_213 = botw::abi::call<void*>(
                                            0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_220 = ptr_res_213;
                                    } else {
                                        auto* ptr_res_216 = botw::abi::call<void*>(
                                            0x0378c87cu,
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(self) + 0x24u)) +
                                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_220 = ptr_res_216;
                                    }
                                    void* ptr_val_227 = nullptr;
                                    void* ptr_val_228 = nullptr;
                                    if (ptr_val_220 == nullptr) {
                                        void* ptr_val_221 = nullptr;
                                        if (param_c >= 2u) {
                                            ptr_val_221 = (reinterpret_cast<u8*>(self) + 0x34u);
                                        } else {
                                            ptr_val_221 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                 static_cast<u32>(static_cast<s32>(param_c) * 12));
                                        }
                                        ptr_val_227 = ptr_val_221;
                                        ptr_val_228 = nullptr;
                                    } else {
                                        const u32 res_222 =
                                            virtualCall<u32>(ptr_val_220, 0xe8u, 0u, 0x10485cdcu);
                                        void* ptr_val_225 = nullptr;
                                        void* ptr_val_226 = nullptr;
                                        if (res_222 == 0u) {
                                            void* ptr_val_223 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_223 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_223 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_225 = ptr_val_223;
                                            ptr_val_226 = nullptr;
                                        } else {
                                            void* ptr_val_224 = nullptr;
                                            if (param_c < 2u) {
                                                ptr_val_224 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            } else {
                                                ptr_val_224 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            }
                                            ptr_val_225 = ptr_val_224;
                                            ptr_val_226 = ptr_val_220;
                                        }
                                        ptr_val_227 = ptr_val_225;
                                        ptr_val_228 = ptr_val_226;
                                    }
                                    botw::abi::call<void>(0x0378dce8u, ptr_val_227, ptr_val_228,
                                                          0x0u);
                                    return;
                                }
                            } else {
                                const u32 res_229 = botw::abi::call<u32>(
                                    0x0378c788u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                if (res_229 == 0u) {
                                    return;
                                } else {
                                    void* ptr_val_237 = nullptr;
                                    if (param_c >= 2u) {
                                        auto* ptr_res_230 = botw::abi::call<void*>(
                                            0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_237 = ptr_res_230;
                                    } else {
                                        auto* ptr_res_233 = botw::abi::call<void*>(
                                            0x0378c87cu,
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(self) + 0x24u)) +
                                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_237 = ptr_res_233;
                                    }
                                    void* ptr_val_244 = nullptr;
                                    void* ptr_val_245 = nullptr;
                                    if (ptr_val_237 == nullptr) {
                                        void* ptr_val_238 = nullptr;
                                        if (param_c >= 2u) {
                                            ptr_val_238 = (reinterpret_cast<u8*>(self) + 0x34u);
                                        } else {
                                            ptr_val_238 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                 static_cast<u32>(static_cast<s32>(param_c) * 12));
                                        }
                                        ptr_val_244 = ptr_val_238;
                                        ptr_val_245 = nullptr;
                                    } else {
                                        const u32 res_239 =
                                            virtualCall<u32>(ptr_val_237, 0xe8u, 0u, 0x10485cdcu);
                                        void* ptr_val_242 = nullptr;
                                        void* ptr_val_243 = nullptr;
                                        if (res_239 == 0u) {
                                            void* ptr_val_240 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_240 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_240 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_242 = ptr_val_240;
                                            ptr_val_243 = nullptr;
                                        } else {
                                            void* ptr_val_241 = nullptr;
                                            if (param_c < 2u) {
                                                ptr_val_241 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            } else {
                                                ptr_val_241 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            }
                                            ptr_val_242 = ptr_val_241;
                                            ptr_val_243 = ptr_val_237;
                                        }
                                        ptr_val_244 = ptr_val_242;
                                        ptr_val_245 = ptr_val_243;
                                    }
                                    botw::abi::call<void>(0x0378dce8u, ptr_val_244, ptr_val_245,
                                                          0x0u);
                                    return;
                                }
                            }
                        } else {
                            if (param_c >= 2u) {
                                botw::abi::call<void>(0x0378c840u,
                                                      (reinterpret_cast<u8*>(self) + 0x24u));
                                botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                return;
                            } else {
                                botw::abi::call<void>(
                                    0x0378c840u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                return;
                            }
                        }
                    } else {
                        const u32 res_246 = botw::abi::call<u32>(
                            0x0378c7b0u,
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                        if (res_246 == 0u) {
                            if (param_c >= 2u) {
                                const u32 res_247 = botw::abi::call<u32>(
                                    0x0378c788u, (reinterpret_cast<u8*>(self) + 0x24u));
                                if (res_247 == 0u) {
                                    return;
                                } else {
                                    void* ptr_val_255 = nullptr;
                                    if (param_c >= 2u) {
                                        auto* ptr_res_248 = botw::abi::call<void*>(
                                            0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_255 = ptr_res_248;
                                    } else {
                                        auto* ptr_res_251 = botw::abi::call<void*>(
                                            0x0378c87cu,
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(self) + 0x24u)) +
                                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_255 = ptr_res_251;
                                    }
                                    void* ptr_val_262 = nullptr;
                                    void* ptr_val_263 = nullptr;
                                    if (ptr_val_255 == nullptr) {
                                        void* ptr_val_256 = nullptr;
                                        if (param_c >= 2u) {
                                            ptr_val_256 = (reinterpret_cast<u8*>(self) + 0x34u);
                                        } else {
                                            ptr_val_256 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                 static_cast<u32>(static_cast<s32>(param_c) * 12));
                                        }
                                        ptr_val_262 = ptr_val_256;
                                        ptr_val_263 = nullptr;
                                    } else {
                                        const u32 res_257 =
                                            virtualCall<u32>(ptr_val_255, 0xe8u, 0u, 0x10485cdcu);
                                        void* ptr_val_260 = nullptr;
                                        void* ptr_val_261 = nullptr;
                                        if (res_257 == 0u) {
                                            void* ptr_val_258 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_258 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_258 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_260 = ptr_val_258;
                                            ptr_val_261 = nullptr;
                                        } else {
                                            void* ptr_val_259 = nullptr;
                                            if (param_c < 2u) {
                                                ptr_val_259 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            } else {
                                                ptr_val_259 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            }
                                            ptr_val_260 = ptr_val_259;
                                            ptr_val_261 = ptr_val_255;
                                        }
                                        ptr_val_262 = ptr_val_260;
                                        ptr_val_263 = ptr_val_261;
                                    }
                                    botw::abi::call<void>(0x0378dce8u, ptr_val_262, ptr_val_263,
                                                          0x0u);
                                    return;
                                }
                            } else {
                                const u32 res_264 = botw::abi::call<u32>(
                                    0x0378c788u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                if (res_264 == 0u) {
                                    return;
                                } else {
                                    void* ptr_val_272 = nullptr;
                                    if (param_c >= 2u) {
                                        auto* ptr_res_265 = botw::abi::call<void*>(
                                            0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x24u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_272 = ptr_res_265;
                                    } else {
                                        auto* ptr_res_268 = botw::abi::call<void*>(
                                            0x0378c87cu,
                                            (reinterpret_cast<u8*>(
                                                 (reinterpret_cast<u8*>(self) + 0x24u)) +
                                             (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
                                        }
                                        ptr_val_272 = ptr_res_268;
                                    }
                                    void* ptr_val_279 = nullptr;
                                    void* ptr_val_280 = nullptr;
                                    if (ptr_val_272 == nullptr) {
                                        void* ptr_val_273 = nullptr;
                                        if (param_c >= 2u) {
                                            ptr_val_273 = (reinterpret_cast<u8*>(self) + 0x34u);
                                        } else {
                                            ptr_val_273 =
                                                (reinterpret_cast<u8*>(
                                                     (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                 static_cast<u32>(static_cast<s32>(param_c) * 12));
                                        }
                                        ptr_val_279 = ptr_val_273;
                                        ptr_val_280 = nullptr;
                                    } else {
                                        const u32 res_274 =
                                            virtualCall<u32>(ptr_val_272, 0xe8u, 0u, 0x10485cdcu);
                                        void* ptr_val_277 = nullptr;
                                        void* ptr_val_278 = nullptr;
                                        if (res_274 == 0u) {
                                            void* ptr_val_275 = nullptr;
                                            if (param_c >= 2u) {
                                                ptr_val_275 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            } else {
                                                ptr_val_275 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            }
                                            ptr_val_277 = ptr_val_275;
                                            ptr_val_278 = nullptr;
                                        } else {
                                            void* ptr_val_276 = nullptr;
                                            if (param_c < 2u) {
                                                ptr_val_276 =
                                                    (reinterpret_cast<u8*>(
                                                         (reinterpret_cast<u8*>(self) + 0x34u)) +
                                                     static_cast<u32>(static_cast<s32>(param_c) *
                                                                      12));
                                            } else {
                                                ptr_val_276 = (reinterpret_cast<u8*>(self) + 0x34u);
                                            }
                                            ptr_val_277 = ptr_val_276;
                                            ptr_val_278 = ptr_val_272;
                                        }
                                        ptr_val_279 = ptr_val_277;
                                        ptr_val_280 = ptr_val_278;
                                    }
                                    botw::abi::call<void>(0x0378dce8u, ptr_val_279, ptr_val_280,
                                                          0x0u);
                                    return;
                                }
                            }
                        } else {
                            if (param_c >= 2u) {
                                botw::abi::call<void>(0x0378c840u,
                                                      (reinterpret_cast<u8*>(self) + 0x24u));
                                botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                return;
                            } else {
                                botw::abi::call<void>(
                                    0x0378c840u,
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x24u)) +
                                     (((param_c << 3u) | (param_c >> 29u)) & 0xfffffff8u)));
                                botw::abi::call<void>(0x028aa5b4u, self, param_b, param_c);
                                return;
                            }
                        }
                    }
                }
            }
        }
    } else {
        botw::abi::call<void>(0x028aa474u, self);
        return;
    }
}

u32 helper_ai_025ca424(void* self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == nullptr) {
        return 0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x1c8u)) == 0u) {
            return 0u;
        } else {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                         (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                                          0x1c8u),
                                         0x0u)),
                                     0x0u)) == 0u) {
                return 0u;
            } else {
                auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(0u);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x101b132cu>("");
                fieldAt<gptr<void>>(local_buf.ptr(), 0x1cu) = (reinterpret_cast<u8*>(self) + 0x2cu);
                fieldAt<gptr<void>>(local_buf.ptr(), 0x14u) = tmp_1;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
                u32 val_7 = 1u;
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x0u))) > 0)) {
                    u32 val_6 = 1u;
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24cu))) >
                          static_cast<f64>(0.0f))) {
                        val_6 = 0u;
                    }
                    val_7 = val_6;
                }
                if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 7u) & 0x1u) == 0u) {
                    if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 8u) & 0x1u) == 0u) {
                        if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 9u) & 0x1u) ==
                            0u) {
                            if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 10u) &
                                 0x1u) == 0u) {
                                const u32 tmp_8 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) &
                                        0xf7u) &
                                       0xdfu) &
                                      0xfbu) &
                                     0xefu);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_8);
                            } else {
                                const u32 tmp_16 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) &
                                        0xf7u) &
                                       0xdfu) &
                                      0xfbu) |
                                     0x10u);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_16);
                            }
                        } else {
                            if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 10u) &
                                 0x1u) != 0u) {
                                const u32 tmp_26 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) &
                                        0xf7u) &
                                       0xdfu) |
                                      0x4u) |
                                     0x10u);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_26);
                            } else {
                                const u32 tmp_29 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) &
                                        0xf7u) &
                                       0xdfu) |
                                      0x4u) &
                                     0xefu);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_29);
                            }
                        }
                    } else {
                        if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 9u) & 0x1u) ==
                            0u) {
                            if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 10u) &
                                 0x1u) == 0u) {
                                const u32 tmp_42 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) &
                                        0xf7u) |
                                       0x20u) &
                                      0xfbu) &
                                     0xefu);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_42);
                            } else {
                                const u32 tmp_50 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) &
                                        0xf7u) |
                                       0x20u) &
                                      0xfbu) |
                                     0x10u);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_50);
                            }
                        } else {
                            if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 10u) &
                                 0x1u) != 0u) {
                                const u32 tmp_60 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) &
                                        0xf7u) |
                                       0x20u) |
                                      0x4u) |
                                     0x10u);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_60);
                            } else {
                                const u32 tmp_63 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) &
                                        0xf7u) |
                                       0x20u) |
                                      0x4u) &
                                     0xefu);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_63);
                            }
                        }
                    }
                } else {
                    if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 8u) & 0x1u) != 0u) {
                        if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 9u) & 0x1u) ==
                            0u) {
                            if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 10u) &
                                 0x1u) == 0u) {
                                const u32 tmp_80 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) |
                                        0x8u) |
                                       0x20u) &
                                      0xfbu) &
                                     0xefu);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_80);
                            } else {
                                const u32 tmp_88 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) |
                                        0x8u) |
                                       0x20u) &
                                      0xfbu) |
                                     0x10u);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_88);
                            }
                        } else {
                            if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 10u) &
                                 0x1u) != 0u) {
                                const u32 tmp_98 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) |
                                        0x8u) |
                                       0x20u) |
                                      0x4u) |
                                     0x10u);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_98);
                            } else {
                                const u32 tmp_101 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) |
                                        0x8u) |
                                       0x20u) |
                                      0x4u) &
                                     0xefu);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_101);
                            }
                        }
                    } else {
                        if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 9u) & 0x1u) ==
                            0u) {
                            if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 10u) &
                                 0x1u) == 0u) {
                                const u32 tmp_114 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) |
                                        0x8u) &
                                       0xdfu) &
                                      0xfbu) &
                                     0xefu);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_114);
                            } else {
                                const u32 tmp_122 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) |
                                        0x8u) &
                                       0xdfu) &
                                      0xfbu) |
                                     0x10u);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_122);
                            }
                        } else {
                            if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >> 10u) &
                                 0x1u) != 0u) {
                                const u32 tmp_132 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) |
                                        0x8u) &
                                       0xdfu) |
                                      0x4u) |
                                     0x10u);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_132);
                            } else {
                                const u32 tmp_135 =
                                    ((((((~((val_7 & 0xffu) + 0xffffffffu)) + (val_7 & 0xffu) +
                                         ((static_cast<u64>((val_7 & 0xffu)) + 0xffffffffull) >>
                                          32)) |
                                        0x8u) &
                                       0xdfu) |
                                      0x4u) &
                                     0xefu);
                                fieldAt<u8>(local_buf.ptr(), 0x18u) = static_cast<u8>(tmp_135);
                            }
                        }
                    }
                }
                if (static_cast<u32>(
                        fieldAt<be<u32>>((reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                                          0x1c8u),
                                         0x0u)) == 0u) {
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                    return 0u;
                } else {
                    const u32 res_156 = botw::abi::call<u32>(
                        0x03180344u,
                        static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu))) +
                             0x1c8u),
                            0x0u)),
                        local_buf.ptr());
                    if (res_156 == 0u) {
                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                        return 0u;
                    } else {
                        const u32 res_157 = botw::abi::call<u32>(
                            0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        if (res_157 == 0u) {
                            const u32 res_158 = virtualCall<u32>(self, 0xcu, 44u, (res_156 + 0x7cu),
                                                                 (res_156 + 0x4u), 0u);
                            if (res_158 != 0u) {
                                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                return 0u;
                            } else {
                                const u32 res_159 =
                                    virtualCall<u32>(self, 0xcu, 43u, (res_156 + 0x7cu));
                                if (res_159 == 0u) {
                                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                    return 0u;
                                } else {
                                    const u32 res_160 = botw::abi::call<u32>(
                                        0x0294f338u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                                    const u32 res_161 =
                                        botw::abi::call<u32>(0x031766dcu, res_156, 1u);
                                    if (res_161 != 0u) {
                                        botw::abi::call<void>(0x025c5248u, param_b, res_156);
                                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                        return 1u;
                                    } else {
                                        if (((static_cast<u32>(fieldAt<be<u16>>(param_c, 0x8u)) >>
                                              11u) &
                                             0x1u) != 0u) {
                                            botw::abi::call<void>(0x025c5248u, param_b, res_156);
                                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                            return 1u;
                                        } else {
                                            if (res_160 == 0u) {
                                                botw::abi::call<void>(0x025c5248u, param_b,
                                                                      res_156);
                                                botw::abi::call<void>(0x03180688u, local_buf.ptr(),
                                                                      0u);
                                                return 1u;
                                            } else {
                                                const u32 res_168 = botw::abi::call<u32>(
                                                    0x02498f18u, res_160, (res_156 + 0x4u), 4u, 0u);
                                                if (res_168 != 0u) {
                                                    botw::abi::call<void>(0x03180688u,
                                                                          local_buf.ptr(), 0u);
                                                    return 0u;
                                                } else {
                                                    botw::abi::call<void>(0x025c5248u, param_b,
                                                                          res_156);
                                                    botw::abi::call<void>(0x03180688u,
                                                                          local_buf.ptr(), 0u);
                                                    return 1u;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            const u32 res_171 = botw::abi::call<u32>(0x0378da88u, res_157);
                            if (res_171 == 0u) {
                                const u32 res_172 = virtualCall<u32>(
                                    self, 0xcu, 44u, (res_156 + 0x7cu), (res_156 + 0x4u), 0u);
                                if (res_172 != 0u) {
                                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                    return 0u;
                                } else {
                                    const u32 res_173 =
                                        virtualCall<u32>(self, 0xcu, 43u, (res_156 + 0x7cu));
                                    if (res_173 == 0u) {
                                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                        return 0u;
                                    } else {
                                        const u32 res_174 = botw::abi::call<u32>(
                                            0x0294f338u,
                                            static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                                        const u32 res_175 =
                                            botw::abi::call<u32>(0x031766dcu, res_156, 1u);
                                        if (res_175 != 0u) {
                                            botw::abi::call<void>(0x025c5248u, param_b, res_156);
                                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                            return 1u;
                                        } else {
                                            if (((static_cast<u32>(
                                                      fieldAt<be<u16>>(param_c, 0x8u)) >>
                                                  11u) &
                                                 0x1u) != 0u) {
                                                botw::abi::call<void>(0x025c5248u, param_b,
                                                                      res_156);
                                                botw::abi::call<void>(0x03180688u, local_buf.ptr(),
                                                                      0u);
                                                return 1u;
                                            } else {
                                                if (res_174 == 0u) {
                                                    botw::abi::call<void>(0x025c5248u, param_b,
                                                                          res_156);
                                                    botw::abi::call<void>(0x03180688u,
                                                                          local_buf.ptr(), 0u);
                                                    return 1u;
                                                } else {
                                                    const u32 res_182 = botw::abi::call<u32>(
                                                        0x02498f18u, res_174, (res_156 + 0x4u), 4u,
                                                        0u);
                                                    if (res_182 != 0u) {
                                                        botw::abi::call<void>(0x03180688u,
                                                                              local_buf.ptr(), 0u);
                                                        return 0u;
                                                    } else {
                                                        botw::abi::call<void>(0x025c5248u, param_b,
                                                                              res_156);
                                                        botw::abi::call<void>(0x03180688u,
                                                                              local_buf.ptr(), 0u);
                                                        return 1u;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                const u32 res_185 =
                                    botw::abi::call<u32>(0x0378daccu, res_157, (res_156 + 0x4u));
                                if (res_185 != 0u) {
                                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                    return 0u;
                                } else {
                                    const u32 res_186 = virtualCall<u32>(
                                        self, 0xcu, 44u, (res_156 + 0x7cu), (res_156 + 0x4u), 0u);
                                    if (res_186 != 0u) {
                                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                        return 0u;
                                    } else {
                                        const u32 res_187 =
                                            virtualCall<u32>(self, 0xcu, 43u, (res_156 + 0x7cu));
                                        if (res_187 == 0u) {
                                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                                            return 0u;
                                        } else {
                                            const u32 res_188 = botw::abi::call<u32>(
                                                0x0294f338u,
                                                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                                            const u32 res_189 =
                                                botw::abi::call<u32>(0x031766dcu, res_156, 1u);
                                            if (res_189 != 0u) {
                                                botw::abi::call<void>(0x025c5248u, param_b,
                                                                      res_156);
                                                botw::abi::call<void>(0x03180688u, local_buf.ptr(),
                                                                      0u);
                                                return 1u;
                                            } else {
                                                if (((static_cast<u32>(
                                                          fieldAt<be<u16>>(param_c, 0x8u)) >>
                                                      11u) &
                                                     0x1u) != 0u) {
                                                    botw::abi::call<void>(0x025c5248u, param_b,
                                                                          res_156);
                                                    botw::abi::call<void>(0x03180688u,
                                                                          local_buf.ptr(), 0u);
                                                    return 1u;
                                                } else {
                                                    if (res_188 == 0u) {
                                                        botw::abi::call<void>(0x025c5248u, param_b,
                                                                              res_156);
                                                        botw::abi::call<void>(0x03180688u,
                                                                              local_buf.ptr(), 0u);
                                                        return 1u;
                                                    } else {
                                                        const u32 res_196 = botw::abi::call<u32>(
                                                            0x02498f18u, res_188, (res_156 + 0x4u),
                                                            4u, 0u);
                                                        if (res_196 != 0u) {
                                                            botw::abi::call<void>(
                                                                0x03180688u, local_buf.ptr(), 0u);
                                                            return 0u;
                                                        } else {
                                                            botw::abi::call<void>(0x025c5248u,
                                                                                  param_b, res_156);
                                                            botw::abi::call<void>(
                                                                0x03180688u, local_buf.ptr(), 0u);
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
        }
    }
}

u32 helper_ai_025c6270(void* self, void* param_b) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (ptr_res_1 == nullptr) {
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) <
              static_cast<f64>(0.0f))) {
            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                static_cast<f64>(0.0f)) {
                return 0u;
            } else {
                if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                    return 0u;
                } else {
                    void* ptr_val_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                        ptr_val_9 = tmp_2;
                    }
                    if (!(ptr_val_9 == nullptr)) {
                        virtualCall<void>(ptr_val_9, 0xe8u, 0u, 0x104867b8u);
                    }
                    fieldAt<gptr<void>>(param_b, 0x0u) = (reinterpret_cast<u8*>(self) + 0x178u);
                    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                    fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_12);
                    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                    fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_14);
                    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                    fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_16);
                    botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(self) + 0x184u),
                                          (reinterpret_cast<u8*>(param_b) + 0x4u));
                    const u32 tmp_19 = (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                    fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_19);
                    return 1u;
                }
            }
        } else {
            void* ptr_val_25 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_21 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                ptr_val_25 = tmp_21;
            }
            if (ptr_val_25 == nullptr) {
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                    static_cast<f64>(0.0f)) {
                    return 0u;
                } else {
                    if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                        return 0u;
                    } else {
                        void* ptr_val_31 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                            auto* tmp_26 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                            ptr_val_31 = tmp_26;
                        }
                        if (!(ptr_val_31 == nullptr)) {
                            virtualCall<void>(ptr_val_31, 0xe8u, 0u, 0x104867b8u);
                        }
                        fieldAt<gptr<void>>(param_b, 0x0u) = (reinterpret_cast<u8*>(self) + 0x178u);
                        const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                        fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_34);
                        const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                        fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_36);
                        const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                        fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_38);
                        botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(self) + 0x184u),
                                              (reinterpret_cast<u8*>(param_b) + 0x4u));
                        const u32 tmp_41 = (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                        fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_41);
                        return 1u;
                    }
                }
            } else {
                const u32 res_42 = virtualCall<u32>(ptr_val_25, 0xe8u, 0u, 0x104867b8u);
                if (res_42 == 0u) {
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                        static_cast<f64>(0.0f)) {
                        return 0u;
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                            return 0u;
                        } else {
                            void* ptr_val_48 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) !=
                                  0u)) {
                                auto* tmp_43 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                ptr_val_48 = tmp_43;
                            }
                            if (!(ptr_val_48 == nullptr)) {
                                virtualCall<void>(ptr_val_48, 0xe8u, 0u, 0x104867b8u);
                            }
                            fieldAt<gptr<void>>(param_b, 0x0u) =
                                (reinterpret_cast<u8*>(self) + 0x178u);
                            const f32 ftmp_51 = static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                            fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_51);
                            const f32 ftmp_53 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                            fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_53);
                            const f32 ftmp_55 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                            fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_55);
                            botw::abi::call<void>(0x03c6fe5cu,
                                                  (reinterpret_cast<u8*>(self) + 0x184u),
                                                  (reinterpret_cast<u8*>(param_b) + 0x4u));
                            const u32 tmp_58 =
                                (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                            fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_58);
                            return 1u;
                        }
                    }
                } else {
                    if (ptr_val_25 == nullptr) {
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                            static_cast<f64>(0.0f)) {
                            return 0u;
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                return 0u;
                            } else {
                                void* ptr_val_64 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) !=
                                      0u)) {
                                    auto* tmp_59 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                    botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                    ptr_val_64 = tmp_59;
                                }
                                if (!(ptr_val_64 == nullptr)) {
                                    virtualCall<void>(ptr_val_64, 0xe8u, 0u, 0x104867b8u);
                                }
                                fieldAt<gptr<void>>(param_b, 0x0u) =
                                    (reinterpret_cast<u8*>(self) + 0x178u);
                                const f32 ftmp_67 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_67);
                                const f32 ftmp_69 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_69);
                                const f32 ftmp_71 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_71);
                                botw::abi::call<void>(0x03c6fe5cu,
                                                      (reinterpret_cast<u8*>(self) + 0x184u),
                                                      (reinterpret_cast<u8*>(param_b) + 0x4u));
                                const u32 tmp_74 =
                                    (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_74);
                                return 1u;
                            }
                        }
                    } else {
                        botw::abi::call<void>(0x025c6020u, self, param_b,
                                              (reinterpret_cast<u8*>(ptr_val_25) + 0x998u));
                        return 1u;
                    }
                }
            }
        }
    } else {
        if (((static_cast<u32>(fieldAt<be<u16>>(ptr_res_1, 0x18eu)) >> 1u) & 0x1u) == 0u) {
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) <
                  static_cast<f64>(0.0f))) {
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                    static_cast<f64>(0.0f)) {
                    return 0u;
                } else {
                    if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                        return 0u;
                    } else {
                        void* ptr_val_84 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                            auto* tmp_76 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                            ptr_val_84 = tmp_76;
                        }
                        if (!(ptr_val_84 == nullptr)) {
                            virtualCall<void>(ptr_val_84, 0xe8u, 0u, 0x104867b8u);
                        }
                        fieldAt<gptr<void>>(param_b, 0x0u) = (reinterpret_cast<u8*>(self) + 0x178u);
                        const f32 ftmp_87 = static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                        fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_87);
                        const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                        fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_89);
                        const f32 ftmp_91 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                        fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_91);
                        botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(self) + 0x184u),
                                              (reinterpret_cast<u8*>(param_b) + 0x4u));
                        const u32 tmp_94 = (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                        fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_94);
                        return 1u;
                    }
                }
            } else {
                void* ptr_val_103 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                    auto* tmp_98 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                    botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                    ptr_val_103 = tmp_98;
                }
                if (ptr_val_103 == nullptr) {
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                        static_cast<f64>(0.0f)) {
                        return 0u;
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                            return 0u;
                        } else {
                            void* ptr_val_109 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) !=
                                  0u)) {
                                auto* tmp_104 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                ptr_val_109 = tmp_104;
                            }
                            if (!(ptr_val_109 == nullptr)) {
                                virtualCall<void>(ptr_val_109, 0xe8u, 0u, 0x104867b8u);
                            }
                            fieldAt<gptr<void>>(param_b, 0x0u) =
                                (reinterpret_cast<u8*>(self) + 0x178u);
                            const f32 ftmp_112 = static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                            fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_112);
                            const f32 ftmp_114 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                            fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_114);
                            const f32 ftmp_116 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                            fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_116);
                            botw::abi::call<void>(0x03c6fe5cu,
                                                  (reinterpret_cast<u8*>(self) + 0x184u),
                                                  (reinterpret_cast<u8*>(param_b) + 0x4u));
                            const u32 tmp_119 =
                                (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                            fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_119);
                            return 1u;
                        }
                    }
                } else {
                    const u32 res_120 = virtualCall<u32>(ptr_val_103, 0xe8u, 0u, 0x104867b8u);
                    if (res_120 == 0u) {
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                            static_cast<f64>(0.0f)) {
                            return 0u;
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                return 0u;
                            } else {
                                void* ptr_val_126 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) !=
                                      0u)) {
                                    auto* tmp_121 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                    botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                    ptr_val_126 = tmp_121;
                                }
                                if (!(ptr_val_126 == nullptr)) {
                                    virtualCall<void>(ptr_val_126, 0xe8u, 0u, 0x104867b8u);
                                }
                                fieldAt<gptr<void>>(param_b, 0x0u) =
                                    (reinterpret_cast<u8*>(self) + 0x178u);
                                const f32 ftmp_129 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_129);
                                const f32 ftmp_131 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_131);
                                const f32 ftmp_133 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_133);
                                botw::abi::call<void>(0x03c6fe5cu,
                                                      (reinterpret_cast<u8*>(self) + 0x184u),
                                                      (reinterpret_cast<u8*>(param_b) + 0x4u));
                                const u32 tmp_136 =
                                    (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_136);
                                return 1u;
                            }
                        }
                    } else {
                        if (ptr_val_103 == nullptr) {
                            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                                static_cast<f64>(0.0f)) {
                                return 0u;
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                    return 0u;
                                } else {
                                    void* ptr_val_142 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                                        auto* tmp_137 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                        ptr_val_142 = tmp_137;
                                    }
                                    if (!(ptr_val_142 == nullptr)) {
                                        virtualCall<void>(ptr_val_142, 0xe8u, 0u, 0x104867b8u);
                                    }
                                    fieldAt<gptr<void>>(param_b, 0x0u) =
                                        (reinterpret_cast<u8*>(self) + 0x178u);
                                    const f32 ftmp_145 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                    fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_145);
                                    const f32 ftmp_147 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                    fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_147);
                                    const f32 ftmp_149 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                    fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_149);
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          (reinterpret_cast<u8*>(self) + 0x184u),
                                                          (reinterpret_cast<u8*>(param_b) + 0x4u));
                                    const u32 tmp_152 =
                                        (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                    fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_152);
                                    return 1u;
                                }
                            }
                        } else {
                            botw::abi::call<void>(0x025c6020u, self, param_b,
                                                  (reinterpret_cast<u8*>(ptr_val_103) + 0x998u));
                            return 1u;
                        }
                    }
                }
            }
        } else {
            void* ptr_val_160 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_157 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                ptr_val_160 = tmp_157;
            }
            if (ptr_val_160 == nullptr) {
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) <
                      static_cast<f64>(0.0f))) {
                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                        static_cast<f64>(0.0f)) {
                        return 0u;
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                            return 0u;
                        } else {
                            void* ptr_val_168 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) !=
                                  0u)) {
                                auto* tmp_161 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                ptr_val_168 = tmp_161;
                            }
                            if (!(ptr_val_168 == nullptr)) {
                                virtualCall<void>(ptr_val_168, 0xe8u, 0u, 0x104867b8u);
                            }
                            fieldAt<gptr<void>>(param_b, 0x0u) =
                                (reinterpret_cast<u8*>(self) + 0x178u);
                            const f32 ftmp_171 = static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                            fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_171);
                            const f32 ftmp_173 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                            fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_173);
                            const f32 ftmp_175 = static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                            fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_175);
                            botw::abi::call<void>(0x03c6fe5cu,
                                                  (reinterpret_cast<u8*>(self) + 0x184u),
                                                  (reinterpret_cast<u8*>(param_b) + 0x4u));
                            const u32 tmp_178 =
                                (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                            fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_178);
                            return 1u;
                        }
                    }
                } else {
                    void* ptr_val_184 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                        auto* tmp_180 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                        ptr_val_184 = tmp_180;
                    }
                    if (ptr_val_184 == nullptr) {
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                            static_cast<f64>(0.0f)) {
                            return 0u;
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                return 0u;
                            } else {
                                void* ptr_val_190 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) !=
                                      0u)) {
                                    auto* tmp_185 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                    botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                    ptr_val_190 = tmp_185;
                                }
                                if (!(ptr_val_190 == nullptr)) {
                                    virtualCall<void>(ptr_val_190, 0xe8u, 0u, 0x104867b8u);
                                }
                                fieldAt<gptr<void>>(param_b, 0x0u) =
                                    (reinterpret_cast<u8*>(self) + 0x178u);
                                const f32 ftmp_193 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_193);
                                const f32 ftmp_195 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_195);
                                const f32 ftmp_197 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_197);
                                botw::abi::call<void>(0x03c6fe5cu,
                                                      (reinterpret_cast<u8*>(self) + 0x184u),
                                                      (reinterpret_cast<u8*>(param_b) + 0x4u));
                                const u32 tmp_200 =
                                    (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_200);
                                return 1u;
                            }
                        }
                    } else {
                        const u32 res_201 = virtualCall<u32>(ptr_val_184, 0xe8u, 0u, 0x104867b8u);
                        if (res_201 == 0u) {
                            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                                static_cast<f64>(0.0f)) {
                                return 0u;
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                    return 0u;
                                } else {
                                    void* ptr_val_207 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                                        auto* tmp_202 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                        ptr_val_207 = tmp_202;
                                    }
                                    if (!(ptr_val_207 == nullptr)) {
                                        virtualCall<void>(ptr_val_207, 0xe8u, 0u, 0x104867b8u);
                                    }
                                    fieldAt<gptr<void>>(param_b, 0x0u) =
                                        (reinterpret_cast<u8*>(self) + 0x178u);
                                    const f32 ftmp_210 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                    fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_210);
                                    const f32 ftmp_212 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                    fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_212);
                                    const f32 ftmp_214 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                    fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_214);
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          (reinterpret_cast<u8*>(self) + 0x184u),
                                                          (reinterpret_cast<u8*>(param_b) + 0x4u));
                                    const u32 tmp_217 =
                                        (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                    fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_217);
                                    return 1u;
                                }
                            }
                        } else {
                            if (ptr_val_184 == nullptr) {
                                if (static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(self, 0x250u))) > static_cast<f64>(0.0f)) {
                                    return 0u;
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                        return 0u;
                                    } else {
                                        void* ptr_val_223 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                                            auto* tmp_218 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                            botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                            ptr_val_223 = tmp_218;
                                        }
                                        if (!(ptr_val_223 == nullptr)) {
                                            virtualCall<void>(ptr_val_223, 0xe8u, 0u, 0x104867b8u);
                                        }
                                        fieldAt<gptr<void>>(param_b, 0x0u) =
                                            (reinterpret_cast<u8*>(self) + 0x178u);
                                        const f32 ftmp_226 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                        fieldAt<be<f32>>(param_b, 0x34u) =
                                            static_cast<f32>(ftmp_226);
                                        const f32 ftmp_228 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                        fieldAt<be<f32>>(param_b, 0x38u) =
                                            static_cast<f32>(ftmp_228);
                                        const f32 ftmp_230 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                        fieldAt<be<f32>>(param_b, 0x3cu) =
                                            static_cast<f32>(ftmp_230);
                                        botw::abi::call<void>(
                                            0x03c6fe5cu, (reinterpret_cast<u8*>(self) + 0x184u),
                                            (reinterpret_cast<u8*>(param_b) + 0x4u));
                                        const u32 tmp_233 =
                                            (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                        fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_233);
                                        return 1u;
                                    }
                                }
                            } else {
                                botw::abi::call<void>(
                                    0x025c6020u, self, param_b,
                                    (reinterpret_cast<u8*>(ptr_val_184) + 0x998u));
                                return 1u;
                            }
                        }
                    }
                }
            } else {
                const u32 res_235 = virtualCall<u32>(ptr_val_160, 0xe8u, 0u, 0x104867b8u);
                if (res_235 == 0u) {
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) <
                          static_cast<f64>(0.0f))) {
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                            static_cast<f64>(0.0f)) {
                            return 0u;
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                return 0u;
                            } else {
                                void* ptr_val_243 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) !=
                                      0u)) {
                                    auto* tmp_236 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                    botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                    ptr_val_243 = tmp_236;
                                }
                                if (!(ptr_val_243 == nullptr)) {
                                    virtualCall<void>(ptr_val_243, 0xe8u, 0u, 0x104867b8u);
                                }
                                fieldAt<gptr<void>>(param_b, 0x0u) =
                                    (reinterpret_cast<u8*>(self) + 0x178u);
                                const f32 ftmp_246 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_246);
                                const f32 ftmp_248 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_248);
                                const f32 ftmp_250 =
                                    static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_250);
                                botw::abi::call<void>(0x03c6fe5cu,
                                                      (reinterpret_cast<u8*>(self) + 0x184u),
                                                      (reinterpret_cast<u8*>(param_b) + 0x4u));
                                const u32 tmp_253 =
                                    (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_253);
                                return 1u;
                            }
                        }
                    } else {
                        void* ptr_val_259 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                            auto* tmp_254 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                            ptr_val_259 = tmp_254;
                        }
                        if (ptr_val_259 == nullptr) {
                            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                                static_cast<f64>(0.0f)) {
                                return 0u;
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                    return 0u;
                                } else {
                                    void* ptr_val_265 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                                        auto* tmp_260 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                        ptr_val_265 = tmp_260;
                                    }
                                    if (!(ptr_val_265 == nullptr)) {
                                        virtualCall<void>(ptr_val_265, 0xe8u, 0u, 0x104867b8u);
                                    }
                                    fieldAt<gptr<void>>(param_b, 0x0u) =
                                        (reinterpret_cast<u8*>(self) + 0x178u);
                                    const f32 ftmp_268 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                    fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_268);
                                    const f32 ftmp_270 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                    fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_270);
                                    const f32 ftmp_272 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                    fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_272);
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          (reinterpret_cast<u8*>(self) + 0x184u),
                                                          (reinterpret_cast<u8*>(param_b) + 0x4u));
                                    const u32 tmp_275 =
                                        (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                    fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_275);
                                    return 1u;
                                }
                            }
                        } else {
                            const u32 res_276 =
                                virtualCall<u32>(ptr_val_259, 0xe8u, 0u, 0x104867b8u);
                            if (res_276 == 0u) {
                                if (static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(self, 0x250u))) > static_cast<f64>(0.0f)) {
                                    return 0u;
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                        return 0u;
                                    } else {
                                        void* ptr_val_282 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                                            auto* tmp_277 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                            botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                            ptr_val_282 = tmp_277;
                                        }
                                        if (!(ptr_val_282 == nullptr)) {
                                            virtualCall<void>(ptr_val_282, 0xe8u, 0u, 0x104867b8u);
                                        }
                                        fieldAt<gptr<void>>(param_b, 0x0u) =
                                            (reinterpret_cast<u8*>(self) + 0x178u);
                                        const f32 ftmp_285 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                        fieldAt<be<f32>>(param_b, 0x34u) =
                                            static_cast<f32>(ftmp_285);
                                        const f32 ftmp_287 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                        fieldAt<be<f32>>(param_b, 0x38u) =
                                            static_cast<f32>(ftmp_287);
                                        const f32 ftmp_289 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                        fieldAt<be<f32>>(param_b, 0x3cu) =
                                            static_cast<f32>(ftmp_289);
                                        botw::abi::call<void>(
                                            0x03c6fe5cu, (reinterpret_cast<u8*>(self) + 0x184u),
                                            (reinterpret_cast<u8*>(param_b) + 0x4u));
                                        const u32 tmp_292 =
                                            (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                        fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_292);
                                        return 1u;
                                    }
                                }
                            } else {
                                if (ptr_val_259 == nullptr) {
                                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            self, 0x250u))) > static_cast<f64>(0.0f)) {
                                        return 0u;
                                    } else {
                                        if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                            return 0u;
                                        } else {
                                            void* ptr_val_298 =
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x104867bcu>()) !=
                                                  0u)) {
                                                auto* tmp_293 =
                                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                                botw::global_at<be<u32>, 0x104867b8u>() =
                                                    0x100ed600u;
                                                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                                ptr_val_298 = tmp_293;
                                            }
                                            if (!(ptr_val_298 == nullptr)) {
                                                virtualCall<void>(ptr_val_298, 0xe8u, 0u,
                                                                  0x104867b8u);
                                            }
                                            fieldAt<gptr<void>>(param_b, 0x0u) =
                                                (reinterpret_cast<u8*>(self) + 0x178u);
                                            const f32 ftmp_301 =
                                                static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                            fieldAt<be<f32>>(param_b, 0x34u) =
                                                static_cast<f32>(ftmp_301);
                                            const f32 ftmp_303 =
                                                static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                            fieldAt<be<f32>>(param_b, 0x38u) =
                                                static_cast<f32>(ftmp_303);
                                            const f32 ftmp_305 =
                                                static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                            fieldAt<be<f32>>(param_b, 0x3cu) =
                                                static_cast<f32>(ftmp_305);
                                            botw::abi::call<void>(
                                                0x03c6fe5cu, (reinterpret_cast<u8*>(self) + 0x184u),
                                                (reinterpret_cast<u8*>(param_b) + 0x4u));
                                            const u32 tmp_308 =
                                                (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) |
                                                 0x2u);
                                            fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_308);
                                            return 1u;
                                        }
                                    }
                                } else {
                                    botw::abi::call<void>(
                                        0x025c6020u, self, param_b,
                                        (reinterpret_cast<u8*>(ptr_val_259) + 0x998u));
                                    return 1u;
                                }
                            }
                        }
                    }
                } else {
                    if (ptr_val_160 == nullptr) {
                        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) <
                              static_cast<f64>(0.0f))) {
                            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x250u))) >
                                static_cast<f64>(0.0f)) {
                                return 0u;
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                    return 0u;
                                } else {
                                    void* ptr_val_317 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    if (!(static_cast<u32>(
                                              botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                                        auto* tmp_310 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                        ptr_val_317 = tmp_310;
                                    }
                                    if (!(ptr_val_317 == nullptr)) {
                                        virtualCall<void>(ptr_val_317, 0xe8u, 0u, 0x104867b8u);
                                    }
                                    fieldAt<gptr<void>>(param_b, 0x0u) =
                                        (reinterpret_cast<u8*>(self) + 0x178u);
                                    const f32 ftmp_320 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                    fieldAt<be<f32>>(param_b, 0x34u) = static_cast<f32>(ftmp_320);
                                    const f32 ftmp_322 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                    fieldAt<be<f32>>(param_b, 0x38u) = static_cast<f32>(ftmp_322);
                                    const f32 ftmp_324 =
                                        static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                    fieldAt<be<f32>>(param_b, 0x3cu) = static_cast<f32>(ftmp_324);
                                    botw::abi::call<void>(0x03c6fe5cu,
                                                          (reinterpret_cast<u8*>(self) + 0x184u),
                                                          (reinterpret_cast<u8*>(param_b) + 0x4u));
                                    const u32 tmp_327 =
                                        (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                    fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_327);
                                    return 1u;
                                }
                            }
                        } else {
                            void* ptr_val_333 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) !=
                                  0u)) {
                                auto* tmp_328 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                ptr_val_333 = tmp_328;
                            }
                            if (ptr_val_333 == nullptr) {
                                if (static_cast<f64>(static_cast<f32>(
                                        fieldAt<be<f32>>(self, 0x250u))) > static_cast<f64>(0.0f)) {
                                    return 0u;
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                        return 0u;
                                    } else {
                                        void* ptr_val_339 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                                            auto* tmp_334 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                            botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
                                            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                            ptr_val_339 = tmp_334;
                                        }
                                        if (!(ptr_val_339 == nullptr)) {
                                            virtualCall<void>(ptr_val_339, 0xe8u, 0u, 0x104867b8u);
                                        }
                                        fieldAt<gptr<void>>(param_b, 0x0u) =
                                            (reinterpret_cast<u8*>(self) + 0x178u);
                                        const f32 ftmp_342 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                        fieldAt<be<f32>>(param_b, 0x34u) =
                                            static_cast<f32>(ftmp_342);
                                        const f32 ftmp_344 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                        fieldAt<be<f32>>(param_b, 0x38u) =
                                            static_cast<f32>(ftmp_344);
                                        const f32 ftmp_346 =
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                        fieldAt<be<f32>>(param_b, 0x3cu) =
                                            static_cast<f32>(ftmp_346);
                                        botw::abi::call<void>(
                                            0x03c6fe5cu, (reinterpret_cast<u8*>(self) + 0x184u),
                                            (reinterpret_cast<u8*>(param_b) + 0x4u));
                                        const u32 tmp_349 =
                                            (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x2u);
                                        fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_349);
                                        return 1u;
                                    }
                                }
                            } else {
                                const u32 res_350 =
                                    virtualCall<u32>(ptr_val_333, 0xe8u, 0u, 0x104867b8u);
                                if (res_350 == 0u) {
                                    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            self, 0x250u))) > static_cast<f64>(0.0f)) {
                                        return 0u;
                                    } else {
                                        if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                            return 0u;
                                        } else {
                                            void* ptr_val_356 =
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                            if (!(static_cast<u32>(
                                                      botw::global_at<be<u32>, 0x104867bcu>()) !=
                                                  0u)) {
                                                auto* tmp_351 =
                                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                                botw::global_at<be<u32>, 0x104867b8u>() =
                                                    0x100ed600u;
                                                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                                ptr_val_356 = tmp_351;
                                            }
                                            if (!(ptr_val_356 == nullptr)) {
                                                virtualCall<void>(ptr_val_356, 0xe8u, 0u,
                                                                  0x104867b8u);
                                            }
                                            fieldAt<gptr<void>>(param_b, 0x0u) =
                                                (reinterpret_cast<u8*>(self) + 0x178u);
                                            const f32 ftmp_359 =
                                                static_cast<f32>(fieldAt<be<f32>>(self, 0x190u));
                                            fieldAt<be<f32>>(param_b, 0x34u) =
                                                static_cast<f32>(ftmp_359);
                                            const f32 ftmp_361 =
                                                static_cast<f32>(fieldAt<be<f32>>(self, 0x1a0u));
                                            fieldAt<be<f32>>(param_b, 0x38u) =
                                                static_cast<f32>(ftmp_361);
                                            const f32 ftmp_363 =
                                                static_cast<f32>(fieldAt<be<f32>>(self, 0x1b0u));
                                            fieldAt<be<f32>>(param_b, 0x3cu) =
                                                static_cast<f32>(ftmp_363);
                                            botw::abi::call<void>(
                                                0x03c6fe5cu, (reinterpret_cast<u8*>(self) + 0x184u),
                                                (reinterpret_cast<u8*>(param_b) + 0x4u));
                                            const u32 tmp_366 =
                                                (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) |
                                                 0x2u);
                                            fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_366);
                                            return 1u;
                                        }
                                    }
                                } else {
                                    if (ptr_val_333 == nullptr) {
                                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                self, 0x250u))) > static_cast<f64>(0.0f)) {
                                            return 0u;
                                        } else {
                                            if (static_cast<u32>(fieldAt<u8>(self, 0x164u)) == 0u) {
                                                return 0u;
                                            } else {
                                                void* ptr_val_372 =
                                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                                if (!(static_cast<u32>(
                                                          botw::global_at<be<u32>,
                                                                          0x104867bcu>()) != 0u)) {
                                                    auto* tmp_367 =
                                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                                    botw::global_at<be<u32>, 0x104867b8u>() =
                                                        0x100ed600u;
                                                    botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                                                    ptr_val_372 = tmp_367;
                                                }
                                                if (!(ptr_val_372 == nullptr)) {
                                                    virtualCall<void>(ptr_val_372, 0xe8u, 0u,
                                                                      0x104867b8u);
                                                }
                                                fieldAt<gptr<void>>(param_b, 0x0u) =
                                                    (reinterpret_cast<u8*>(self) + 0x178u);
                                                const f32 ftmp_375 = static_cast<f32>(
                                                    fieldAt<be<f32>>(self, 0x190u));
                                                fieldAt<be<f32>>(param_b, 0x34u) =
                                                    static_cast<f32>(ftmp_375);
                                                const f32 ftmp_377 = static_cast<f32>(
                                                    fieldAt<be<f32>>(self, 0x1a0u));
                                                fieldAt<be<f32>>(param_b, 0x38u) =
                                                    static_cast<f32>(ftmp_377);
                                                const f32 ftmp_379 = static_cast<f32>(
                                                    fieldAt<be<f32>>(self, 0x1b0u));
                                                fieldAt<be<f32>>(param_b, 0x3cu) =
                                                    static_cast<f32>(ftmp_379);
                                                botw::abi::call<void>(
                                                    0x03c6fe5cu,
                                                    (reinterpret_cast<u8*>(self) + 0x184u),
                                                    (reinterpret_cast<u8*>(param_b) + 0x4u));
                                                const u32 tmp_382 =
                                                    (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) |
                                                     0x2u);
                                                fieldAt<u8>(param_b, 0x40u) =
                                                    static_cast<u8>(tmp_382);
                                                return 1u;
                                            }
                                        }
                                    } else {
                                        botw::abi::call<void>(
                                            0x025c6020u, self, param_b,
                                            (reinterpret_cast<u8*>(ptr_val_333) + 0x998u));
                                        return 1u;
                                    }
                                }
                            }
                        }
                    } else {
                        botw::abi::call<void>(0x025c6020u, self, param_b,
                                              (reinterpret_cast<u8*>(ptr_val_160) + 0x998u));
                        return 1u;
                    }
                }
            }
        }
    }
}

u32 helper_ai_025ee938(void* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) != 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
            rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        if (res_3 == 0u) {
            const u32 res_4 =
                botw::abi::call<u32>(0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
            if (res_4 == 0u) {
                return 0u;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                    rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                const u32 res_5 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                if (!(res_5 != 0u)) {
                    botw::abi::call<void>(0x025ee740u, self);
                }
                return 1u;
            }
        } else {
            const u32 res_6 =
                botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x30u));
            if (res_6 == 0u) {
                const u32 res_7 =
                    botw::abi::call<u32>(0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                if (res_7 == 0u) {
                    return 0u;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                    const u32 res_8 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (!(res_8 != 0u)) {
                        botw::abi::call<void>(0x025ee740u, self);
                    }
                    return 1u;
                }
            } else {
                const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0x34u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                if (static_cast<s32>(tmp_9) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                    const u32 res_10 = botw::abi::call<u32>(0x030e7854u, local_buf.ptr());
                    if (static_cast<s32>(res_10) <= 0) {
                        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        const u32 res_11 = botw::abi::call<u32>(
                            0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                        if (res_11 == 0u) {
                            return 0u;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                            const u32 res_12 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                            if (!(res_12 != 0u)) {
                                botw::abi::call<void>(0x025ee740u, self);
                            }
                            return 1u;
                        }
                    } else {
                        auto* ptr_res_13 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0xcu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_14);
                        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x1cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_16);
                        const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                        const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_13, 0x2cu));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_19);
                        const u32 res_21 = botw::abi::call<u32>(
                            0x02b66eecu, tmp_18, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                            0u, 0xffffffffu);
                        if (res_21 == 0u) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            const u32 res_22 = botw::abi::call<u32>(
                                0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                            if (res_22 == 0u) {
                                return 0u;
                            } else {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                    rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                const u32 res_23 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                if (!(res_23 != 0u)) {
                                    botw::abi::call<void>(0x025ee740u, self);
                                }
                                return 1u;
                            }
                        } else {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            return 1u;
                        }
                    }
                } else {
                    const u32 res_25 = botw::abi::call<u32>(
                        0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
                    auto* ptr_res_26 = botw::abi::call<void*>(
                        0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)),
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)),
                        static_cast<u32>(fieldAt<u8>(self, 0x38u)));
                    if (!(ptr_res_26 == nullptr)) {
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f1bb8u;
                        }
                        const u32 res_28 = virtualCall<u32>(ptr_res_26, 0xe8u, 0u, 0x10485cdcu);
                        void* ptr_val_29 = ptr_res_26;
                        if (!(res_28 != 0u)) {
                            ptr_val_29 = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_29);
                    }
                    if (res_25 == 0u) {
                        const u32 res_30 = botw::abi::call<u32>(0x030e7854u, local_buf.ptr());
                        if (static_cast<s32>(res_30) <= 0) {
                            botw::abi::call<void>(0x0378da14u,
                                                  (reinterpret_cast<u8*>(self) + 0x30u));
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            const u32 res_31 = botw::abi::call<u32>(
                                0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                            if (res_31 == 0u) {
                                return 0u;
                            } else {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                    rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                const u32 res_32 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                if (!(res_32 != 0u)) {
                                    botw::abi::call<void>(0x025ee740u, self);
                                }
                                return 1u;
                            }
                        } else {
                            auto* ptr_res_33 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_34 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_33, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_34);
                            const f32 ftmp_36 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_33, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_36);
                            const u32 tmp_38 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                            const f32 ftmp_39 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_33, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_39);
                            const u32 res_41 = botw::abi::call<u32>(
                                0x02b66eecu, tmp_38,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0xffffffffu);
                            if (res_41 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                const u32 res_42 = botw::abi::call<u32>(
                                    0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                                if (res_42 == 0u) {
                                    return 0u;
                                } else {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                        rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                    const u32 res_43 = botw::abi::call<u32>(
                                        0x037b82e8u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                    if (!(res_43 != 0u)) {
                                        botw::abi::call<void>(0x025ee740u, self);
                                    }
                                    return 1u;
                                }
                            } else {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                return 1u;
                            }
                        }
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_25);
                        const u32 res_45 = botw::abi::call<u32>(0x030e7854u, local_buf.ptr());
                        if (static_cast<s32>(res_45) <= 0) {
                            botw::abi::call<void>(0x0378da14u,
                                                  (reinterpret_cast<u8*>(self) + 0x30u));
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            const u32 res_46 = botw::abi::call<u32>(
                                0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                            if (res_46 == 0u) {
                                return 0u;
                            } else {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                    rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                const u32 res_47 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                if (!(res_47 != 0u)) {
                                    botw::abi::call<void>(0x025ee740u, self);
                                }
                                return 1u;
                            }
                        } else {
                            auto* ptr_res_48 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_49 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_48, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_49);
                            const f32 ftmp_51 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_48, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_51);
                            const u32 tmp_53 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                            const f32 ftmp_54 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_48, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_54);
                            const u32 res_56 = botw::abi::call<u32>(
                                0x02b66eecu, tmp_53,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0xffffffffu);
                            if (res_56 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                const u32 res_57 = botw::abi::call<u32>(
                                    0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                                if (res_57 == 0u) {
                                    return 0u;
                                } else {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                        rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                    const u32 res_58 = botw::abi::call<u32>(
                                        0x037b82e8u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                    if (!(res_58 != 0u)) {
                                        botw::abi::call<void>(0x025ee740u, self);
                                    }
                                    return 1u;
                                }
                            } else {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                return 1u;
                            }
                        }
                    }
                }
            }
        }
    } else {
        const u32 res_60 =
            botw::abi::call<u32>(0x0294df04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_60 != 0u) {
            return 0u;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
            const u32 res_61 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            if (res_61 == 0u) {
                const u32 res_62 =
                    botw::abi::call<u32>(0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                if (res_62 == 0u) {
                    return 0u;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                    const u32 res_63 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (!(res_63 != 0u)) {
                        botw::abi::call<void>(0x025ee740u, self);
                    }
                    return 1u;
                }
            } else {
                const u32 res_64 =
                    botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x30u));
                if (res_64 == 0u) {
                    const u32 res_65 = botw::abi::call<u32>(0x025ee570u, self,
                                                            (reinterpret_cast<u8*>(self) + 0x30u));
                    if (res_65 == 0u) {
                        return 0u;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                        const u32 res_66 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (!(res_66 != 0u)) {
                            botw::abi::call<void>(0x025ee740u, self);
                        }
                        return 1u;
                    }
                } else {
                    const u32 tmp_67 = static_cast<u32>(fieldAt<be<u32>>(self, 0x34u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                    if (static_cast<s32>(tmp_67) == -1) {
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                        const u32 res_68 = botw::abi::call<u32>(0x030e7854u, local_buf.ptr());
                        if (static_cast<s32>(res_68) <= 0) {
                            botw::abi::call<void>(0x0378da14u,
                                                  (reinterpret_cast<u8*>(self) + 0x30u));
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            const u32 res_69 = botw::abi::call<u32>(
                                0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                            if (res_69 == 0u) {
                                return 0u;
                            } else {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                    rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                const u32 res_70 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                if (!(res_70 != 0u)) {
                                    botw::abi::call<void>(0x025ee740u, self);
                                }
                                return 1u;
                            }
                        } else {
                            auto* ptr_res_71 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                            const f32 ftmp_72 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_71, 0xcu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_72);
                            const f32 ftmp_74 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_71, 0x1cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_74);
                            const u32 tmp_76 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                            const f32 ftmp_77 =
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_71, 0x2cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_77);
                            const u32 res_79 = botw::abi::call<u32>(
                                0x02b66eecu, tmp_76,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0xffffffffu);
                            if (res_79 == 0u) {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                const u32 res_80 = botw::abi::call<u32>(
                                    0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                                if (res_80 == 0u) {
                                    return 0u;
                                } else {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                        rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                    const u32 res_81 = botw::abi::call<u32>(
                                        0x037b82e8u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                    if (!(res_81 != 0u)) {
                                        botw::abi::call<void>(0x025ee740u, self);
                                    }
                                    return 1u;
                                }
                            } else {
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                return 1u;
                            }
                        }
                    } else {
                        const u32 res_83 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
                        auto* ptr_res_84 = botw::abi::call<void*>(
                            0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)),
                            static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)),
                            static_cast<u32>(fieldAt<u8>(self, 0x38u)));
                        if (!(ptr_res_84 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f1bb8u;
                            }
                            const u32 res_86 = virtualCall<u32>(ptr_res_84, 0xe8u, 0u, 0x10485cdcu);
                            void* ptr_val_87 = ptr_res_84;
                            if (!(res_86 != 0u)) {
                                ptr_val_87 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_87);
                        }
                        if (res_83 == 0u) {
                            const u32 res_88 = botw::abi::call<u32>(0x030e7854u, local_buf.ptr());
                            if (static_cast<s32>(res_88) <= 0) {
                                botw::abi::call<void>(0x0378da14u,
                                                      (reinterpret_cast<u8*>(self) + 0x30u));
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                const u32 res_89 = botw::abi::call<u32>(
                                    0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                                if (res_89 == 0u) {
                                    return 0u;
                                } else {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                        rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                    const u32 res_90 = botw::abi::call<u32>(
                                        0x037b82e8u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                    if (!(res_90 != 0u)) {
                                        botw::abi::call<void>(0x025ee740u, self);
                                    }
                                    return 1u;
                                }
                            } else {
                                auto* ptr_res_91 =
                                    botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                                const f32 ftmp_92 =
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_91, 0xcu));
                                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_92);
                                const f32 ftmp_94 =
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_91, 0x1cu));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
                                    static_cast<f32>(ftmp_94);
                                const u32 tmp_96 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                                const f32 ftmp_97 =
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_91, 0x2cu));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
                                    static_cast<f32>(ftmp_97);
                                const u32 res_99 = botw::abi::call<u32>(
                                    0x02b66eecu, tmp_96,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u,
                                    0xffffffffu);
                                if (res_99 == 0u) {
                                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                    const u32 res_100 = botw::abi::call<u32>(
                                        0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                                    if (res_100 == 0u) {
                                        return 0u;
                                    } else {
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                            rodataStr<0x10263910u>("");
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                            rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                        const u32 res_101 = botw::abi::call<u32>(
                                            0x037b82e8u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                        if (!(res_101 != 0u)) {
                                            botw::abi::call<void>(0x025ee740u, self);
                                        }
                                        return 1u;
                                    }
                                } else {
                                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                    return 1u;
                                }
                            }
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_83);
                            const u32 res_103 = botw::abi::call<u32>(0x030e7854u, local_buf.ptr());
                            if (static_cast<s32>(res_103) <= 0) {
                                botw::abi::call<void>(0x0378da14u,
                                                      (reinterpret_cast<u8*>(self) + 0x30u));
                                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                const u32 res_104 = botw::abi::call<u32>(
                                    0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                                if (res_104 == 0u) {
                                    return 0u;
                                } else {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                        rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                    const u32 res_105 = botw::abi::call<u32>(
                                        0x037b82e8u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                    if (!(res_105 != 0u)) {
                                        botw::abi::call<void>(0x025ee740u, self);
                                    }
                                    return 1u;
                                }
                            } else {
                                auto* ptr_res_106 =
                                    botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
                                const f32 ftmp_107 =
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_106, 0xcu));
                                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
                                    static_cast<f32>(ftmp_107);
                                const f32 ftmp_109 =
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_106, 0x1cu));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
                                    static_cast<f32>(ftmp_109);
                                const u32 tmp_111 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                                const f32 ftmp_112 =
                                    static_cast<f32>(fieldAt<be<f32>>(ptr_res_106, 0x2cu));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
                                    static_cast<f32>(ftmp_112);
                                const u32 res_114 = botw::abi::call<u32>(
                                    0x02b66eecu, tmp_111,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u,
                                    0xffffffffu);
                                if (res_114 == 0u) {
                                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                                    const u32 res_115 = botw::abi::call<u32>(
                                        0x025ee570u, self, (reinterpret_cast<u8*>(self) + 0x30u));
                                    if (res_115 == 0u) {
                                        return 0u;
                                    } else {
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                            rodataStr<0x10263910u>("");
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                            rodataStr<0x100f1b80u>("\347\233\264\351\200\262");
                                        const u32 res_116 = botw::abi::call<u32>(
                                            0x037b82e8u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                        if (!(res_116 != 0u)) {
                                            botw::abi::call<void>(0x025ee740u, self);
                                        }
                                        return 1u;
                                    }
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
    }
}

u32 helper_ai_026b96a0(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 2u;
    const u32 tmp_1 = (static_cast<u32>(fieldAt<u8>(self, 0x109u)) | 0x4u);
    fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_1);
    u32 loop_val_3 = 4u;
    u32 loop_val_4 = 0u;
    u32 loop_exit_5 = 0u;
    while (true) {
        if (loop_val_4 >= 4u) {
            if (static_cast<u32>(
                    fieldAt<be<u32>>((reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)) != 0u) {
                if (loop_val_4 >= 4u) {
                    if (static_cast<s32>(static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                                 (reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)),
                                             0x0u))) <= 0) {
                        if ((loop_val_3 + 0xffffffffu) != 0u) {
                            loop_val_3 = (loop_val_3 + 0xffffffffu);
                            loop_val_4 = (loop_val_4 + 0x1u);
                            continue;
                        } else {
                            loop_val_3 = (loop_val_3 + 0xffffffffu);
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_exit_5 = 3u;
                            break;
                        }
                    } else {
                        u32 loop_val_6 = 0u;
                        u32 loop_val_7 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                                 (reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)),
                                             0x0u));
                        u32 loop_exit_19 = 0u;
                        while (true) {
                            if (loop_val_4 >= 4u) {
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)) != 0u) {
                                    u32 val_24 = 0u;
                                    if (loop_val_4 >= 4u) {
                                        u32 val_21 = 0u;
                                        if (!(static_cast<s32>(loop_val_6) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_20 = botw::abi::call<u32>(
                                                0x03178318u,
                                                rawPtr(fieldAt<gptr<void>>(
                                                    (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                    0x0u)),
                                                loop_val_6);
                                            val_21 = res_20;
                                        }
                                        val_24 = val_21;
                                    } else {
                                        u32 val_23 = 0u;
                                        if (!(static_cast<s32>(loop_val_6) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(
                                                           (reinterpret_cast<u8*>(param_b) +
                                                            0x1c4u)) +
                                                       (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                        0xfffffffcu)),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_22 = botw::abi::call<u32>(
                                                0x03178318u,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    (reinterpret_cast<u8*>((
                                                         reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                      0xfffffffcu)),
                                                    0x0u)),
                                                loop_val_6);
                                            val_23 = res_22;
                                        }
                                        val_24 = val_23;
                                    }
                                    const u32 res_25 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), val_24,
                                        loop_val_4);
                                    if (res_25 == 0u) {
                                        if ((loop_val_7 + 0xffffffffu) != 0u) {
                                            loop_val_6 = (loop_val_6 + 0x1u);
                                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_6 = (loop_val_6 + 0x1u);
                                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                                            loop_exit_19 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_27 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_27);
                                        const u32 res_28 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_28 == 0u) {
                                            if ((loop_val_7 + 0xffffffffu) != 0u) {
                                                loop_val_6 = (loop_val_6 + 0x1u);
                                                loop_val_7 = (loop_val_7 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_6 = (loop_val_6 + 0x1u);
                                                loop_val_7 = (loop_val_7 + 0xffffffffu);
                                                loop_exit_19 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_19 = 1u;
                                            break;
                                        }
                                    }
                                } else {
                                    const u32 res_29 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                        loop_val_4);
                                    if (res_29 == 0u) {
                                        if ((loop_val_7 + 0xffffffffu) != 0u) {
                                            loop_val_6 = (loop_val_6 + 0x1u);
                                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_6 = (loop_val_6 + 0x1u);
                                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                                            loop_exit_19 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_31 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_31);
                                        const u32 res_32 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_32 == 0u) {
                                            if ((loop_val_7 + 0xffffffffu) != 0u) {
                                                loop_val_6 = (loop_val_6 + 0x1u);
                                                loop_val_7 = (loop_val_7 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_6 = (loop_val_6 + 0x1u);
                                                loop_val_7 = (loop_val_7 + 0xffffffffu);
                                                loop_exit_19 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_19 = 1u;
                                            break;
                                        }
                                    }
                                }
                            } else {
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                         (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                          0xfffffffcu)),
                                        0x0u)) == 0u) {
                                    const u32 res_33 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                        loop_val_4);
                                    if (res_33 == 0u) {
                                        if ((loop_val_7 + 0xffffffffu) != 0u) {
                                            loop_val_6 = (loop_val_6 + 0x1u);
                                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_6 = (loop_val_6 + 0x1u);
                                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                                            loop_exit_19 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_35 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_35);
                                        const u32 res_36 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_36 == 0u) {
                                            if ((loop_val_7 + 0xffffffffu) != 0u) {
                                                loop_val_6 = (loop_val_6 + 0x1u);
                                                loop_val_7 = (loop_val_7 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_6 = (loop_val_6 + 0x1u);
                                                loop_val_7 = (loop_val_7 + 0xffffffffu);
                                                loop_exit_19 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_19 = 1u;
                                            break;
                                        }
                                    }
                                } else {
                                    u32 val_41 = 0u;
                                    if (loop_val_4 >= 4u) {
                                        u32 val_38 = 0u;
                                        if (!(static_cast<s32>(loop_val_6) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_37 = botw::abi::call<u32>(
                                                0x03178318u,
                                                rawPtr(fieldAt<gptr<void>>(
                                                    (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                    0x0u)),
                                                loop_val_6);
                                            val_38 = res_37;
                                        }
                                        val_41 = val_38;
                                    } else {
                                        u32 val_40 = 0u;
                                        if (!(static_cast<s32>(loop_val_6) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(
                                                           (reinterpret_cast<u8*>(param_b) +
                                                            0x1c4u)) +
                                                       (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                        0xfffffffcu)),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_39 = botw::abi::call<u32>(
                                                0x03178318u,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    (reinterpret_cast<u8*>((
                                                         reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                      0xfffffffcu)),
                                                    0x0u)),
                                                loop_val_6);
                                            val_40 = res_39;
                                        }
                                        val_41 = val_40;
                                    }
                                    const u32 res_42 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), val_41,
                                        loop_val_4);
                                    if (res_42 == 0u) {
                                        if ((loop_val_7 + 0xffffffffu) != 0u) {
                                            loop_val_6 = (loop_val_6 + 0x1u);
                                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_6 = (loop_val_6 + 0x1u);
                                            loop_val_7 = (loop_val_7 + 0xffffffffu);
                                            loop_exit_19 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_44 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_44);
                                        const u32 res_45 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_45 == 0u) {
                                            if ((loop_val_7 + 0xffffffffu) != 0u) {
                                                loop_val_6 = (loop_val_6 + 0x1u);
                                                loop_val_7 = (loop_val_7 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_6 = (loop_val_6 + 0x1u);
                                                loop_val_7 = (loop_val_7 + 0xffffffffu);
                                                loop_exit_19 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_19 = 1u;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (loop_exit_19 == 1u) {
                            loop_exit_5 = 2u;
                            break;
                        } else {
                            if ((loop_val_3 + 0xffffffffu) != 0u) {
                                loop_val_3 = (loop_val_3 + 0xffffffffu);
                                loop_val_4 = (loop_val_4 + 0x1u);
                                continue;
                            } else {
                                loop_val_3 = (loop_val_3 + 0xffffffffu);
                                loop_val_4 = (loop_val_4 + 0x1u);
                                loop_exit_5 = 3u;
                                break;
                            }
                        }
                    }
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                 (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) & 0xfffffffcu)),
                                0x0u)),
                            0x0u))) > 0) {
                        u32 loop_val_46 = 0u;
                        u32 loop_val_47 = static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                 (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) & 0xfffffffcu)),
                                0x0u)),
                            0x0u));
                        u32 loop_exit_59 = 0u;
                        while (true) {
                            if (loop_val_4 >= 4u) {
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)) != 0u) {
                                    u32 val_64 = 0u;
                                    if (loop_val_4 >= 4u) {
                                        u32 val_61 = 0u;
                                        if (!(static_cast<s32>(loop_val_46) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_60 = botw::abi::call<u32>(
                                                0x03178318u,
                                                rawPtr(fieldAt<gptr<void>>(
                                                    (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                    0x0u)),
                                                loop_val_46);
                                            val_61 = res_60;
                                        }
                                        val_64 = val_61;
                                    } else {
                                        u32 val_63 = 0u;
                                        if (!(static_cast<s32>(loop_val_46) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(
                                                           (reinterpret_cast<u8*>(param_b) +
                                                            0x1c4u)) +
                                                       (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                        0xfffffffcu)),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_62 = botw::abi::call<u32>(
                                                0x03178318u,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    (reinterpret_cast<u8*>((
                                                         reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                      0xfffffffcu)),
                                                    0x0u)),
                                                loop_val_46);
                                            val_63 = res_62;
                                        }
                                        val_64 = val_63;
                                    }
                                    const u32 res_65 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), val_64,
                                        loop_val_4);
                                    if (res_65 == 0u) {
                                        if ((loop_val_47 + 0xffffffffu) != 0u) {
                                            loop_val_46 = (loop_val_46 + 0x1u);
                                            loop_val_47 = (loop_val_47 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_46 = (loop_val_46 + 0x1u);
                                            loop_val_47 = (loop_val_47 + 0xffffffffu);
                                            loop_exit_59 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_67 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_67);
                                        const u32 res_68 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_68 == 0u) {
                                            if ((loop_val_47 + 0xffffffffu) != 0u) {
                                                loop_val_46 = (loop_val_46 + 0x1u);
                                                loop_val_47 = (loop_val_47 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_46 = (loop_val_46 + 0x1u);
                                                loop_val_47 = (loop_val_47 + 0xffffffffu);
                                                loop_exit_59 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_59 = 1u;
                                            break;
                                        }
                                    }
                                } else {
                                    const u32 res_69 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                        loop_val_4);
                                    if (res_69 == 0u) {
                                        if ((loop_val_47 + 0xffffffffu) != 0u) {
                                            loop_val_46 = (loop_val_46 + 0x1u);
                                            loop_val_47 = (loop_val_47 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_46 = (loop_val_46 + 0x1u);
                                            loop_val_47 = (loop_val_47 + 0xffffffffu);
                                            loop_exit_59 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_71 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_71);
                                        const u32 res_72 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_72 == 0u) {
                                            if ((loop_val_47 + 0xffffffffu) != 0u) {
                                                loop_val_46 = (loop_val_46 + 0x1u);
                                                loop_val_47 = (loop_val_47 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_46 = (loop_val_46 + 0x1u);
                                                loop_val_47 = (loop_val_47 + 0xffffffffu);
                                                loop_exit_59 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_59 = 1u;
                                            break;
                                        }
                                    }
                                }
                            } else {
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                         (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                          0xfffffffcu)),
                                        0x0u)) == 0u) {
                                    const u32 res_73 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                        loop_val_4);
                                    if (res_73 == 0u) {
                                        if ((loop_val_47 + 0xffffffffu) != 0u) {
                                            loop_val_46 = (loop_val_46 + 0x1u);
                                            loop_val_47 = (loop_val_47 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_46 = (loop_val_46 + 0x1u);
                                            loop_val_47 = (loop_val_47 + 0xffffffffu);
                                            loop_exit_59 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_75 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_75);
                                        const u32 res_76 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_76 == 0u) {
                                            if ((loop_val_47 + 0xffffffffu) != 0u) {
                                                loop_val_46 = (loop_val_46 + 0x1u);
                                                loop_val_47 = (loop_val_47 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_46 = (loop_val_46 + 0x1u);
                                                loop_val_47 = (loop_val_47 + 0xffffffffu);
                                                loop_exit_59 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_59 = 1u;
                                            break;
                                        }
                                    }
                                } else {
                                    u32 val_81 = 0u;
                                    if (loop_val_4 >= 4u) {
                                        u32 val_78 = 0u;
                                        if (!(static_cast<s32>(loop_val_46) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_77 = botw::abi::call<u32>(
                                                0x03178318u,
                                                rawPtr(fieldAt<gptr<void>>(
                                                    (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                    0x0u)),
                                                loop_val_46);
                                            val_78 = res_77;
                                        }
                                        val_81 = val_78;
                                    } else {
                                        u32 val_80 = 0u;
                                        if (!(static_cast<s32>(loop_val_46) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(
                                                           (reinterpret_cast<u8*>(param_b) +
                                                            0x1c4u)) +
                                                       (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                        0xfffffffcu)),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_79 = botw::abi::call<u32>(
                                                0x03178318u,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    (reinterpret_cast<u8*>((
                                                         reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                      0xfffffffcu)),
                                                    0x0u)),
                                                loop_val_46);
                                            val_80 = res_79;
                                        }
                                        val_81 = val_80;
                                    }
                                    const u32 res_82 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), val_81,
                                        loop_val_4);
                                    if (res_82 == 0u) {
                                        if ((loop_val_47 + 0xffffffffu) != 0u) {
                                            loop_val_46 = (loop_val_46 + 0x1u);
                                            loop_val_47 = (loop_val_47 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_46 = (loop_val_46 + 0x1u);
                                            loop_val_47 = (loop_val_47 + 0xffffffffu);
                                            loop_exit_59 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_84 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_84);
                                        const u32 res_85 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_85 == 0u) {
                                            if ((loop_val_47 + 0xffffffffu) != 0u) {
                                                loop_val_46 = (loop_val_46 + 0x1u);
                                                loop_val_47 = (loop_val_47 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_46 = (loop_val_46 + 0x1u);
                                                loop_val_47 = (loop_val_47 + 0xffffffffu);
                                                loop_exit_59 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_59 = 1u;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (loop_exit_59 == 1u) {
                            loop_exit_5 = 2u;
                            break;
                        } else {
                            if ((loop_val_3 + 0xffffffffu) != 0u) {
                                loop_val_3 = (loop_val_3 + 0xffffffffu);
                                loop_val_4 = (loop_val_4 + 0x1u);
                                continue;
                            } else {
                                loop_val_3 = (loop_val_3 + 0xffffffffu);
                                loop_val_4 = (loop_val_4 + 0x1u);
                                loop_exit_5 = 3u;
                                break;
                            }
                        }
                    } else {
                        if ((loop_val_3 + 0xffffffffu) != 0u) {
                            loop_val_3 = (loop_val_3 + 0xffffffffu);
                            loop_val_4 = (loop_val_4 + 0x1u);
                            continue;
                        } else {
                            loop_val_3 = (loop_val_3 + 0xffffffffu);
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_exit_5 = 3u;
                            break;
                        }
                    }
                }
            } else {
                if ((loop_val_3 + 0xffffffffu) != 0u) {
                    loop_val_3 = (loop_val_3 + 0xffffffffu);
                    loop_val_4 = (loop_val_4 + 0x1u);
                    continue;
                } else {
                    loop_val_3 = (loop_val_3 + 0xffffffffu);
                    loop_val_4 = (loop_val_4 + 0x1u);
                    loop_exit_5 = 1u;
                    break;
                }
            }
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) & 0xfffffffcu)),
                    0x0u)) == 0u) {
                if ((loop_val_3 + 0xffffffffu) != 0u) {
                    loop_val_3 = (loop_val_3 + 0xffffffffu);
                    loop_val_4 = (loop_val_4 + 0x1u);
                    continue;
                } else {
                    loop_val_3 = (loop_val_3 + 0xffffffffu);
                    loop_val_4 = (loop_val_4 + 0x1u);
                    loop_exit_5 = 1u;
                    break;
                }
            } else {
                if (loop_val_4 >= 4u) {
                    if (static_cast<s32>(static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                                 (reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)),
                                             0x0u))) <= 0) {
                        if ((loop_val_3 + 0xffffffffu) != 0u) {
                            loop_val_3 = (loop_val_3 + 0xffffffffu);
                            loop_val_4 = (loop_val_4 + 0x1u);
                            continue;
                        } else {
                            loop_val_3 = (loop_val_3 + 0xffffffffu);
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_exit_5 = 3u;
                            break;
                        }
                    } else {
                        u32 loop_val_86 = 0u;
                        u32 loop_val_87 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                                 (reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)),
                                             0x0u));
                        u32 loop_exit_99 = 0u;
                        while (true) {
                            if (loop_val_4 >= 4u) {
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)) != 0u) {
                                    u32 val_104 = 0u;
                                    if (loop_val_4 >= 4u) {
                                        u32 val_101 = 0u;
                                        if (!(static_cast<s32>(loop_val_86) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_100 = botw::abi::call<u32>(
                                                0x03178318u,
                                                rawPtr(fieldAt<gptr<void>>(
                                                    (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                    0x0u)),
                                                loop_val_86);
                                            val_101 = res_100;
                                        }
                                        val_104 = val_101;
                                    } else {
                                        u32 val_103 = 0u;
                                        if (!(static_cast<s32>(loop_val_86) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(
                                                           (reinterpret_cast<u8*>(param_b) +
                                                            0x1c4u)) +
                                                       (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                        0xfffffffcu)),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_102 = botw::abi::call<u32>(
                                                0x03178318u,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    (reinterpret_cast<u8*>((
                                                         reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                      0xfffffffcu)),
                                                    0x0u)),
                                                loop_val_86);
                                            val_103 = res_102;
                                        }
                                        val_104 = val_103;
                                    }
                                    const u32 res_105 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), val_104,
                                        loop_val_4);
                                    if (res_105 == 0u) {
                                        if ((loop_val_87 + 0xffffffffu) != 0u) {
                                            loop_val_86 = (loop_val_86 + 0x1u);
                                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_86 = (loop_val_86 + 0x1u);
                                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                                            loop_exit_99 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_107 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_107);
                                        const u32 res_108 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_108 == 0u) {
                                            if ((loop_val_87 + 0xffffffffu) != 0u) {
                                                loop_val_86 = (loop_val_86 + 0x1u);
                                                loop_val_87 = (loop_val_87 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_86 = (loop_val_86 + 0x1u);
                                                loop_val_87 = (loop_val_87 + 0xffffffffu);
                                                loop_exit_99 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_99 = 1u;
                                            break;
                                        }
                                    }
                                } else {
                                    const u32 res_109 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                        loop_val_4);
                                    if (res_109 == 0u) {
                                        if ((loop_val_87 + 0xffffffffu) != 0u) {
                                            loop_val_86 = (loop_val_86 + 0x1u);
                                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_86 = (loop_val_86 + 0x1u);
                                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                                            loop_exit_99 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_111 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_111);
                                        const u32 res_112 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_112 == 0u) {
                                            if ((loop_val_87 + 0xffffffffu) != 0u) {
                                                loop_val_86 = (loop_val_86 + 0x1u);
                                                loop_val_87 = (loop_val_87 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_86 = (loop_val_86 + 0x1u);
                                                loop_val_87 = (loop_val_87 + 0xffffffffu);
                                                loop_exit_99 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_99 = 1u;
                                            break;
                                        }
                                    }
                                }
                            } else {
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                         (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                          0xfffffffcu)),
                                        0x0u)) == 0u) {
                                    const u32 res_113 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                        loop_val_4);
                                    if (res_113 == 0u) {
                                        if ((loop_val_87 + 0xffffffffu) != 0u) {
                                            loop_val_86 = (loop_val_86 + 0x1u);
                                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_86 = (loop_val_86 + 0x1u);
                                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                                            loop_exit_99 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_115 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_115);
                                        const u32 res_116 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_116 == 0u) {
                                            if ((loop_val_87 + 0xffffffffu) != 0u) {
                                                loop_val_86 = (loop_val_86 + 0x1u);
                                                loop_val_87 = (loop_val_87 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_86 = (loop_val_86 + 0x1u);
                                                loop_val_87 = (loop_val_87 + 0xffffffffu);
                                                loop_exit_99 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_99 = 1u;
                                            break;
                                        }
                                    }
                                } else {
                                    u32 val_121 = 0u;
                                    if (loop_val_4 >= 4u) {
                                        u32 val_118 = 0u;
                                        if (!(static_cast<s32>(loop_val_86) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_117 = botw::abi::call<u32>(
                                                0x03178318u,
                                                rawPtr(fieldAt<gptr<void>>(
                                                    (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                    0x0u)),
                                                loop_val_86);
                                            val_118 = res_117;
                                        }
                                        val_121 = val_118;
                                    } else {
                                        u32 val_120 = 0u;
                                        if (!(static_cast<s32>(loop_val_86) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(
                                                           (reinterpret_cast<u8*>(param_b) +
                                                            0x1c4u)) +
                                                       (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                        0xfffffffcu)),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_119 = botw::abi::call<u32>(
                                                0x03178318u,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    (reinterpret_cast<u8*>((
                                                         reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                      0xfffffffcu)),
                                                    0x0u)),
                                                loop_val_86);
                                            val_120 = res_119;
                                        }
                                        val_121 = val_120;
                                    }
                                    const u32 res_122 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), val_121,
                                        loop_val_4);
                                    if (res_122 == 0u) {
                                        if ((loop_val_87 + 0xffffffffu) != 0u) {
                                            loop_val_86 = (loop_val_86 + 0x1u);
                                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_86 = (loop_val_86 + 0x1u);
                                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                                            loop_exit_99 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_124 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_124);
                                        const u32 res_125 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_125 == 0u) {
                                            if ((loop_val_87 + 0xffffffffu) != 0u) {
                                                loop_val_86 = (loop_val_86 + 0x1u);
                                                loop_val_87 = (loop_val_87 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_86 = (loop_val_86 + 0x1u);
                                                loop_val_87 = (loop_val_87 + 0xffffffffu);
                                                loop_exit_99 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_99 = 1u;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (loop_exit_99 == 1u) {
                            loop_exit_5 = 2u;
                            break;
                        } else {
                            if ((loop_val_3 + 0xffffffffu) != 0u) {
                                loop_val_3 = (loop_val_3 + 0xffffffffu);
                                loop_val_4 = (loop_val_4 + 0x1u);
                                continue;
                            } else {
                                loop_val_3 = (loop_val_3 + 0xffffffffu);
                                loop_val_4 = (loop_val_4 + 0x1u);
                                loop_exit_5 = 3u;
                                break;
                            }
                        }
                    }
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                 (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) & 0xfffffffcu)),
                                0x0u)),
                            0x0u))) > 0) {
                        u32 loop_val_126 = 0u;
                        u32 loop_val_127 = static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(
                                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                 (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) & 0xfffffffcu)),
                                0x0u)),
                            0x0u));
                        u32 loop_exit_139 = 0u;
                        while (true) {
                            if (loop_val_4 >= 4u) {
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(param_b) + 0x1c4u), 0x0u)) != 0u) {
                                    u32 val_144 = 0u;
                                    if (loop_val_4 >= 4u) {
                                        u32 val_141 = 0u;
                                        if (!(static_cast<s32>(loop_val_126) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_140 = botw::abi::call<u32>(
                                                0x03178318u,
                                                rawPtr(fieldAt<gptr<void>>(
                                                    (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                    0x0u)),
                                                loop_val_126);
                                            val_141 = res_140;
                                        }
                                        val_144 = val_141;
                                    } else {
                                        u32 val_143 = 0u;
                                        if (!(static_cast<s32>(loop_val_126) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(
                                                           (reinterpret_cast<u8*>(param_b) +
                                                            0x1c4u)) +
                                                       (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                        0xfffffffcu)),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_142 = botw::abi::call<u32>(
                                                0x03178318u,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    (reinterpret_cast<u8*>((
                                                         reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                      0xfffffffcu)),
                                                    0x0u)),
                                                loop_val_126);
                                            val_143 = res_142;
                                        }
                                        val_144 = val_143;
                                    }
                                    const u32 res_145 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), val_144,
                                        loop_val_4);
                                    if (res_145 == 0u) {
                                        if ((loop_val_127 + 0xffffffffu) != 0u) {
                                            loop_val_126 = (loop_val_126 + 0x1u);
                                            loop_val_127 = (loop_val_127 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_126 = (loop_val_126 + 0x1u);
                                            loop_val_127 = (loop_val_127 + 0xffffffffu);
                                            loop_exit_139 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_147 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_147);
                                        const u32 res_148 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_148 == 0u) {
                                            if ((loop_val_127 + 0xffffffffu) != 0u) {
                                                loop_val_126 = (loop_val_126 + 0x1u);
                                                loop_val_127 = (loop_val_127 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_126 = (loop_val_126 + 0x1u);
                                                loop_val_127 = (loop_val_127 + 0xffffffffu);
                                                loop_exit_139 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_139 = 1u;
                                            break;
                                        }
                                    }
                                } else {
                                    const u32 res_149 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                        loop_val_4);
                                    if (res_149 == 0u) {
                                        if ((loop_val_127 + 0xffffffffu) != 0u) {
                                            loop_val_126 = (loop_val_126 + 0x1u);
                                            loop_val_127 = (loop_val_127 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_126 = (loop_val_126 + 0x1u);
                                            loop_val_127 = (loop_val_127 + 0xffffffffu);
                                            loop_exit_139 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_151 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_151);
                                        const u32 res_152 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_152 == 0u) {
                                            if ((loop_val_127 + 0xffffffffu) != 0u) {
                                                loop_val_126 = (loop_val_126 + 0x1u);
                                                loop_val_127 = (loop_val_127 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_126 = (loop_val_126 + 0x1u);
                                                loop_val_127 = (loop_val_127 + 0xffffffffu);
                                                loop_exit_139 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_139 = 1u;
                                            break;
                                        }
                                    }
                                }
                            } else {
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        (reinterpret_cast<u8*>(
                                             (reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                         (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                          0xfffffffcu)),
                                        0x0u)) == 0u) {
                                    const u32 res_153 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                                        loop_val_4);
                                    if (res_153 == 0u) {
                                        if ((loop_val_127 + 0xffffffffu) != 0u) {
                                            loop_val_126 = (loop_val_126 + 0x1u);
                                            loop_val_127 = (loop_val_127 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_126 = (loop_val_126 + 0x1u);
                                            loop_val_127 = (loop_val_127 + 0xffffffffu);
                                            loop_exit_139 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_155 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_155);
                                        const u32 res_156 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_156 == 0u) {
                                            if ((loop_val_127 + 0xffffffffu) != 0u) {
                                                loop_val_126 = (loop_val_126 + 0x1u);
                                                loop_val_127 = (loop_val_127 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_126 = (loop_val_126 + 0x1u);
                                                loop_val_127 = (loop_val_127 + 0xffffffffu);
                                                loop_exit_139 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_139 = 1u;
                                            break;
                                        }
                                    }
                                } else {
                                    u32 val_161 = 0u;
                                    if (loop_val_4 >= 4u) {
                                        u32 val_158 = 0u;
                                        if (!(static_cast<s32>(loop_val_126) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_157 = botw::abi::call<u32>(
                                                0x03178318u,
                                                rawPtr(fieldAt<gptr<void>>(
                                                    (reinterpret_cast<u8*>(param_b) + 0x1c4u),
                                                    0x0u)),
                                                loop_val_126);
                                            val_158 = res_157;
                                        }
                                        val_161 = val_158;
                                    } else {
                                        u32 val_160 = 0u;
                                        if (!(static_cast<s32>(loop_val_126) >=
                                              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(
                                                      (reinterpret_cast<u8*>(
                                                           (reinterpret_cast<u8*>(param_b) +
                                                            0x1c4u)) +
                                                       (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                        0xfffffffcu)),
                                                      0x0u)),
                                                  0x0u))))) {
                                            const u32 res_159 = botw::abi::call<u32>(
                                                0x03178318u,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    (reinterpret_cast<u8*>((
                                                         reinterpret_cast<u8*>(param_b) + 0x1c4u)) +
                                                     (((loop_val_4 << 2u) | (loop_val_4 >> 30u)) &
                                                      0xfffffffcu)),
                                                    0x0u)),
                                                loop_val_126);
                                            val_160 = res_159;
                                        }
                                        val_161 = val_160;
                                    }
                                    const u32 res_162 = botw::abi::call<u32>(
                                        0x0330aed0u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), val_161,
                                        loop_val_4);
                                    if (res_162 == 0u) {
                                        if ((loop_val_127 + 0xffffffffu) != 0u) {
                                            loop_val_126 = (loop_val_126 + 0x1u);
                                            loop_val_127 = (loop_val_127 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_126 = (loop_val_126 + 0x1u);
                                            loop_val_127 = (loop_val_127 + 0xffffffffu);
                                            loop_exit_139 = 2u;
                                            break;
                                        }
                                    } else {
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                                        const u32 tmp_164 =
                                            (static_cast<u32>(fieldAt<u8>(self, 0x109u)) |
                                             ((static_cast<u32>(
                                                   fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) &
                                               0x20u)
                                                  ? 0u
                                                  : (1u << (static_cast<u32>(fieldAt<be<u32>>(
                                                                local_buf.ptr(), 0x0u)) &
                                                            0x1fu))));
                                        fieldAt<u8>(self, 0x109u) = static_cast<u8>(tmp_164);
                                        const u32 res_165 = botw::abi::call<u32>(
                                            0x026b8574u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
                                            param_c);
                                        if (res_165 == 0u) {
                                            if ((loop_val_127 + 0xffffffffu) != 0u) {
                                                loop_val_126 = (loop_val_126 + 0x1u);
                                                loop_val_127 = (loop_val_127 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_126 = (loop_val_126 + 0x1u);
                                                loop_val_127 = (loop_val_127 + 0xffffffffu);
                                                loop_exit_139 = 2u;
                                                break;
                                            }
                                        } else {
                                            loop_exit_139 = 1u;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (loop_exit_139 == 1u) {
                            loop_exit_5 = 2u;
                            break;
                        } else {
                            if ((loop_val_3 + 0xffffffffu) != 0u) {
                                loop_val_3 = (loop_val_3 + 0xffffffffu);
                                loop_val_4 = (loop_val_4 + 0x1u);
                                continue;
                            } else {
                                loop_val_3 = (loop_val_3 + 0xffffffffu);
                                loop_val_4 = (loop_val_4 + 0x1u);
                                loop_exit_5 = 3u;
                                break;
                            }
                        }
                    } else {
                        if ((loop_val_3 + 0xffffffffu) != 0u) {
                            loop_val_3 = (loop_val_3 + 0xffffffffu);
                            loop_val_4 = (loop_val_4 + 0x1u);
                            continue;
                        } else {
                            loop_val_3 = (loop_val_3 + 0xffffffffu);
                            loop_val_4 = (loop_val_4 + 0x1u);
                            loop_exit_5 = 3u;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (loop_exit_5 == 1u) {
        return 0u;
    } else if (loop_exit_5 == 2u) {
        return 1u;
    } else {
        return 0u;
    }
}

u32 helper_ai_0253e718(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d9c70u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104864a4u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                return 0u;
            } else {
                const u32 res_5 = botw::abi::call<u32>(0x0253e4ecu, self);
                if (res_5 != 0u) {
                    const u32 res_6 = botw::abi::call<u32>(0x0253e4ecu, self);
                    if (res_6 != 0u) {
                        const u32 res_7 = botw::abi::call<u32>(0x0253e4ecu, self);
                        if (res_7 != 0u) {
                            return 0u;
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                return 0u;
                            } else {
                                const u32 res_8 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                if (res_8 == 0u) {
                                    return 0u;
                                } else {
                                    if (((static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x888u)) >> 3u) &
                                         0x1u) == 0u) {
                                        return 0u;
                                    } else {
                                        const u32 res_9 = virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                        if (res_9 == 0u) {
                                            return 0u;
                                        } else {
                                            const u32 res_10 =
                                                virtualCall<u32>(ptr_val_3, 0xe8u, 213u);
                                            if (res_10 != 0u) {
                                                return 0u;
                                            } else {
                                                return 1u;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x950u)) != 0u) {
                            const u32 res_11 = botw::abi::call<u32>(0x0253e4ecu, self);
                            if (res_11 != 0u) {
                                return 0u;
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                    return 0u;
                                } else {
                                    const u32 res_12 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                    if (res_12 == 0u) {
                                        return 0u;
                                    } else {
                                        if (((static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                              3u) &
                                             0x1u) == 0u) {
                                            return 0u;
                                        } else {
                                            const u32 res_13 =
                                                virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                            if (res_13 == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_14 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 213u);
                                                if (res_14 != 0u) {
                                                    return 0u;
                                                } else {
                                                    return 1u;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            const u32 res_15 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                            if (res_15 != 0u) {
                                const u32 res_16 = botw::abi::call<u32>(0x0253e4ecu, self);
                                if (res_16 != 0u) {
                                    return 0u;
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                        return 0u;
                                    } else {
                                        const u32 res_17 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                        if (res_17 == 0u) {
                                            return 0u;
                                        } else {
                                            if (((static_cast<u32>(
                                                      fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                  3u) &
                                                 0x1u) == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_18 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                                if (res_18 == 0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_19 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 213u);
                                                    if (res_19 != 0u) {
                                                        return 0u;
                                                    } else {
                                                        return 1u;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                    const u32 res_20 = botw::abi::call<u32>(0x0253e4ecu, self);
                                    if (res_20 != 0u) {
                                        return 0u;
                                    } else {
                                        if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                            return 0u;
                                        } else {
                                            const u32 res_21 =
                                                virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                            if (res_21 == 0u) {
                                                return 0u;
                                            } else {
                                                if (((static_cast<u32>(
                                                          fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                      3u) &
                                                     0x1u) == 0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_22 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                                    if (res_22 == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_23 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 213u);
                                                        if (res_23 != 0u) {
                                                            return 0u;
                                                        } else {
                                                            return 1u;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (((static_cast<u32>(fieldAt<be<u16>>(ptr_val_3, 0xa14u)) >>
                                          1u) &
                                         0x1u) == 0u) {
                                        return 1u;
                                    } else {
                                        const u32 res_24 = botw::abi::call<u32>(0x0253e4ecu, self);
                                        if (res_24 != 0u) {
                                            return 0u;
                                        } else {
                                            if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_25 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                                if (res_25 == 0u) {
                                                    return 0u;
                                                } else {
                                                    if (((static_cast<u32>(
                                                              fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                          3u) &
                                                         0x1u) == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_26 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 231u);
                                                        if (res_26 == 0u) {
                                                            return 0u;
                                                        } else {
                                                            const u32 res_27 = virtualCall<u32>(
                                                                ptr_val_3, 0xe8u, 213u);
                                                            if (res_27 != 0u) {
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
                } else {
                    if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                        const u32 res_28 = botw::abi::call<u32>(0x0253e4ecu, self);
                        if (res_28 != 0u) {
                            const u32 res_29 = botw::abi::call<u32>(0x0253e4ecu, self);
                            if (res_29 != 0u) {
                                return 0u;
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                    return 0u;
                                } else {
                                    const u32 res_30 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                    if (res_30 == 0u) {
                                        return 0u;
                                    } else {
                                        if (((static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                              3u) &
                                             0x1u) == 0u) {
                                            return 0u;
                                        } else {
                                            const u32 res_31 =
                                                virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                            if (res_31 == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_32 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 213u);
                                                if (res_32 != 0u) {
                                                    return 0u;
                                                } else {
                                                    return 1u;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x950u)) != 0u) {
                                const u32 res_33 = botw::abi::call<u32>(0x0253e4ecu, self);
                                if (res_33 != 0u) {
                                    return 0u;
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                        return 0u;
                                    } else {
                                        const u32 res_34 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                        if (res_34 == 0u) {
                                            return 0u;
                                        } else {
                                            if (((static_cast<u32>(
                                                      fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                  3u) &
                                                 0x1u) == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_35 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                                if (res_35 == 0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_36 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 213u);
                                                    if (res_36 != 0u) {
                                                        return 0u;
                                                    } else {
                                                        return 1u;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                const u32 res_37 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                if (res_37 != 0u) {
                                    const u32 res_38 = botw::abi::call<u32>(0x0253e4ecu, self);
                                    if (res_38 != 0u) {
                                        return 0u;
                                    } else {
                                        if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                            return 0u;
                                        } else {
                                            const u32 res_39 =
                                                virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                            if (res_39 == 0u) {
                                                return 0u;
                                            } else {
                                                if (((static_cast<u32>(
                                                          fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                      3u) &
                                                     0x1u) == 0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_40 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                                    if (res_40 == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_41 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 213u);
                                                        if (res_41 != 0u) {
                                                            return 0u;
                                                        } else {
                                                            return 1u;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                        const u32 res_42 = botw::abi::call<u32>(0x0253e4ecu, self);
                                        if (res_42 != 0u) {
                                            return 0u;
                                        } else {
                                            if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_43 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                                if (res_43 == 0u) {
                                                    return 0u;
                                                } else {
                                                    if (((static_cast<u32>(
                                                              fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                          3u) &
                                                         0x1u) == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_44 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 231u);
                                                        if (res_44 == 0u) {
                                                            return 0u;
                                                        } else {
                                                            const u32 res_45 = virtualCall<u32>(
                                                                ptr_val_3, 0xe8u, 213u);
                                                            if (res_45 != 0u) {
                                                                return 0u;
                                                            } else {
                                                                return 1u;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (((static_cast<u32>(
                                                  fieldAt<be<u16>>(ptr_val_3, 0xa14u)) >>
                                              1u) &
                                             0x1u) == 0u) {
                                            return 1u;
                                        } else {
                                            const u32 res_46 =
                                                botw::abi::call<u32>(0x0253e4ecu, self);
                                            if (res_46 != 0u) {
                                                return 0u;
                                            } else {
                                                if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) ==
                                                    0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_47 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                                    if (res_47 == 0u) {
                                                        return 0u;
                                                    } else {
                                                        if (((static_cast<u32>(
                                                                  fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                              3u) &
                                                             0x1u) == 0u) {
                                                            return 0u;
                                                        } else {
                                                            const u32 res_48 = virtualCall<u32>(
                                                                ptr_val_3, 0xe8u, 231u);
                                                            if (res_48 == 0u) {
                                                                return 0u;
                                                            } else {
                                                                const u32 res_49 = virtualCall<u32>(
                                                                    ptr_val_3, 0xe8u, 213u);
                                                                if (res_49 != 0u) {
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
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x950u)) != 0u) {
                            const u32 res_50 = botw::abi::call<u32>(0x0253e4ecu, self);
                            if (res_50 != 0u) {
                                const u32 res_51 = botw::abi::call<u32>(0x0253e4ecu, self);
                                if (res_51 != 0u) {
                                    return 0u;
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                        return 0u;
                                    } else {
                                        const u32 res_52 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                        if (res_52 == 0u) {
                                            return 0u;
                                        } else {
                                            if (((static_cast<u32>(
                                                      fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                  3u) &
                                                 0x1u) == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_53 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                                if (res_53 == 0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_54 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 213u);
                                                    if (res_54 != 0u) {
                                                        return 0u;
                                                    } else {
                                                        return 1u;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x950u)) != 0u) {
                                    const u32 res_55 = botw::abi::call<u32>(0x0253e4ecu, self);
                                    if (res_55 != 0u) {
                                        return 0u;
                                    } else {
                                        if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                            return 0u;
                                        } else {
                                            const u32 res_56 =
                                                virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                            if (res_56 == 0u) {
                                                return 0u;
                                            } else {
                                                if (((static_cast<u32>(
                                                          fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                      3u) &
                                                     0x1u) == 0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_57 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                                    if (res_57 == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_58 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 213u);
                                                        if (res_58 != 0u) {
                                                            return 0u;
                                                        } else {
                                                            return 1u;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    const u32 res_59 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                    if (res_59 != 0u) {
                                        const u32 res_60 = botw::abi::call<u32>(0x0253e4ecu, self);
                                        if (res_60 != 0u) {
                                            return 0u;
                                        } else {
                                            if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_61 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                                if (res_61 == 0u) {
                                                    return 0u;
                                                } else {
                                                    if (((static_cast<u32>(
                                                              fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                          3u) &
                                                         0x1u) == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_62 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 231u);
                                                        if (res_62 == 0u) {
                                                            return 0u;
                                                        } else {
                                                            const u32 res_63 = virtualCall<u32>(
                                                                ptr_val_3, 0xe8u, 213u);
                                                            if (res_63 != 0u) {
                                                                return 0u;
                                                            } else {
                                                                return 1u;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                            const u32 res_64 =
                                                botw::abi::call<u32>(0x0253e4ecu, self);
                                            if (res_64 != 0u) {
                                                return 0u;
                                            } else {
                                                if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) ==
                                                    0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_65 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                                    if (res_65 == 0u) {
                                                        return 0u;
                                                    } else {
                                                        if (((static_cast<u32>(
                                                                  fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                              3u) &
                                                             0x1u) == 0u) {
                                                            return 0u;
                                                        } else {
                                                            const u32 res_66 = virtualCall<u32>(
                                                                ptr_val_3, 0xe8u, 231u);
                                                            if (res_66 == 0u) {
                                                                return 0u;
                                                            } else {
                                                                const u32 res_67 = virtualCall<u32>(
                                                                    ptr_val_3, 0xe8u, 213u);
                                                                if (res_67 != 0u) {
                                                                    return 0u;
                                                                } else {
                                                                    return 1u;
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                            if (((static_cast<u32>(
                                                      fieldAt<be<u16>>(ptr_val_3, 0xa14u)) >>
                                                  1u) &
                                                 0x1u) == 0u) {
                                                return 1u;
                                            } else {
                                                const u32 res_68 =
                                                    botw::abi::call<u32>(0x0253e4ecu, self);
                                                if (res_68 != 0u) {
                                                    return 0u;
                                                } else {
                                                    if (static_cast<u32>(
                                                            fieldAt<u8>(self, 0xa8u)) == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_69 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 182u);
                                                        if (res_69 == 0u) {
                                                            return 0u;
                                                        } else {
                                                            if (((static_cast<u32>(fieldAt<u8>(
                                                                      ptr_val_3, 0x888u)) >>
                                                                  3u) &
                                                                 0x1u) == 0u) {
                                                                return 0u;
                                                            } else {
                                                                const u32 res_70 = virtualCall<u32>(
                                                                    ptr_val_3, 0xe8u, 231u);
                                                                if (res_70 == 0u) {
                                                                    return 0u;
                                                                } else {
                                                                    const u32 res_71 =
                                                                        virtualCall<u32>(
                                                                            ptr_val_3, 0xe8u, 213u);
                                                                    if (res_71 != 0u) {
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
                        } else {
                            const u32 res_72 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                            if (res_72 == 0u) {
                                return 1u;
                            } else {
                                const u32 res_73 = botw::abi::call<u32>(0x0253e4ecu, self);
                                if (res_73 != 0u) {
                                    const u32 res_74 = botw::abi::call<u32>(0x0253e4ecu, self);
                                    if (res_74 != 0u) {
                                        return 0u;
                                    } else {
                                        if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                            return 0u;
                                        } else {
                                            const u32 res_75 =
                                                virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                            if (res_75 == 0u) {
                                                return 0u;
                                            } else {
                                                if (((static_cast<u32>(
                                                          fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                      3u) &
                                                     0x1u) == 0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_76 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 231u);
                                                    if (res_76 == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_77 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 213u);
                                                        if (res_77 != 0u) {
                                                            return 0u;
                                                        } else {
                                                            return 1u;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x950u)) != 0u) {
                                        const u32 res_78 = botw::abi::call<u32>(0x0253e4ecu, self);
                                        if (res_78 != 0u) {
                                            return 0u;
                                        } else {
                                            if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                                return 0u;
                                            } else {
                                                const u32 res_79 =
                                                    virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                                if (res_79 == 0u) {
                                                    return 0u;
                                                } else {
                                                    if (((static_cast<u32>(
                                                              fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                          3u) &
                                                         0x1u) == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_80 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 231u);
                                                        if (res_80 == 0u) {
                                                            return 0u;
                                                        } else {
                                                            const u32 res_81 = virtualCall<u32>(
                                                                ptr_val_3, 0xe8u, 213u);
                                                            if (res_81 != 0u) {
                                                                return 0u;
                                                            } else {
                                                                return 1u;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        const u32 res_82 = virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                        if (res_82 != 0u) {
                                            const u32 res_83 =
                                                botw::abi::call<u32>(0x0253e4ecu, self);
                                            if (res_83 != 0u) {
                                                return 0u;
                                            } else {
                                                if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) ==
                                                    0u) {
                                                    return 0u;
                                                } else {
                                                    const u32 res_84 =
                                                        virtualCall<u32>(ptr_val_3, 0xe8u, 182u);
                                                    if (res_84 == 0u) {
                                                        return 0u;
                                                    } else {
                                                        if (((static_cast<u32>(
                                                                  fieldAt<u8>(ptr_val_3, 0x888u)) >>
                                                              3u) &
                                                             0x1u) == 0u) {
                                                            return 0u;
                                                        } else {
                                                            const u32 res_85 = virtualCall<u32>(
                                                                ptr_val_3, 0xe8u, 231u);
                                                            if (res_85 == 0u) {
                                                                return 0u;
                                                            } else {
                                                                const u32 res_86 = virtualCall<u32>(
                                                                    ptr_val_3, 0xe8u, 213u);
                                                                if (res_86 != 0u) {
                                                                    return 0u;
                                                                } else {
                                                                    return 1u;
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                            if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
                                                const u32 res_87 =
                                                    botw::abi::call<u32>(0x0253e4ecu, self);
                                                if (res_87 != 0u) {
                                                    return 0u;
                                                } else {
                                                    if (static_cast<u32>(
                                                            fieldAt<u8>(self, 0xa8u)) == 0u) {
                                                        return 0u;
                                                    } else {
                                                        const u32 res_88 = virtualCall<u32>(
                                                            ptr_val_3, 0xe8u, 182u);
                                                        if (res_88 == 0u) {
                                                            return 0u;
                                                        } else {
                                                            if (((static_cast<u32>(fieldAt<u8>(
                                                                      ptr_val_3, 0x888u)) >>
                                                                  3u) &
                                                                 0x1u) == 0u) {
                                                                return 0u;
                                                            } else {
                                                                const u32 res_89 = virtualCall<u32>(
                                                                    ptr_val_3, 0xe8u, 231u);
                                                                if (res_89 == 0u) {
                                                                    return 0u;
                                                                } else {
                                                                    const u32 res_90 =
                                                                        virtualCall<u32>(
                                                                            ptr_val_3, 0xe8u, 213u);
                                                                    if (res_90 != 0u) {
                                                                        return 0u;
                                                                    } else {
                                                                        return 1u;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            } else {
                                                if (((static_cast<u32>(
                                                          fieldAt<be<u16>>(ptr_val_3, 0xa14u)) >>
                                                      1u) &
                                                     0x1u) == 0u) {
                                                    return 1u;
                                                } else {
                                                    const u32 res_91 =
                                                        botw::abi::call<u32>(0x0253e4ecu, self);
                                                    if (res_91 != 0u) {
                                                        return 0u;
                                                    } else {
                                                        if (static_cast<u32>(
                                                                fieldAt<u8>(self, 0xa8u)) == 0u) {
                                                            return 0u;
                                                        } else {
                                                            const u32 res_92 = virtualCall<u32>(
                                                                ptr_val_3, 0xe8u, 182u);
                                                            if (res_92 == 0u) {
                                                                return 0u;
                                                            } else {
                                                                if (((static_cast<u32>(fieldAt<u8>(
                                                                          ptr_val_3, 0x888u)) >>
                                                                      3u) &
                                                                     0x1u) == 0u) {
                                                                    return 0u;
                                                                } else {
                                                                    const u32 res_93 =
                                                                        virtualCall<u32>(
                                                                            ptr_val_3, 0xe8u, 231u);
                                                                    if (res_93 == 0u) {
                                                                        return 0u;
                                                                    } else {
                                                                        const u32 res_94 =
                                                                            virtualCall<u32>(
                                                                                ptr_val_3, 0xe8u,
                                                                                213u);
                                                                        if (res_94 != 0u) {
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
                        }
                    }
                }
            }
        }
    }
}

void helper_ai_02550db0(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    botw::abi::call<void>(0x02550ce4u, self);
    const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + 0xffffffffu);
    fieldAt<be<u32>>(self, 0x78u) = tmp_2;
    if (!(static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + 0xffffffffu)) > 0)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100dd2c4u;
        botw::abi::call<void>(0x0339bd38u, tmp_1, local_buf.ptr());
    }
    virtualCall<void>(self, 0xcu, 34u);
    botw::abi::call<void>(0x0339a080u, tmp_1);
    const u32 res_3 = botw::abi::call<u32>(0x02550c28u, self);
    if (res_3 == 0u) {
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x100dd2e0u>(
                "\343\203\241\343\202\244\343\203\263\343\203\234\343\202\277\343\203\263"),
            nullptr);
        return;
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2551ab0u);
        const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x84u)) -
                           (static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + 0x1u));
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
        void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x80u));
        if (!(tmp_5 >= tmp_6)) {
            ptr_val_7 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x80u))) +
                         static_cast<u32>(static_cast<s32>(tmp_5) * 76));
        }
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x100dd2d0u>("GetActorName");
        virtualCall<void>(ptr_val_7, 0x4u, 2u);
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                              static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x0u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u, 0xffffffffu);
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x100dd2e0u>(
                "\343\203\241\343\202\244\343\203\263\343\203\234\343\202\277\343\203\263"),
            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2551b4cu, 0u);
        return;
    }
}

void helper_ai_02834cb4(void* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0282feb4u, self);
    if (ptr_res_1 == nullptr) {
        return;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 37u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_2;
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = res_2;
        void* ptr_val_4 = (reinterpret_cast<u8*>(ptr_res_1) + 0x1a8u);
        if (!(tmp_3 >= 5u)) {
            ptr_val_4 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x1a8u)) +
                         static_cast<u32>(static_cast<s32>(tmp_3) * 3));
        }
        if (static_cast<u32>(fieldAt<u8>(ptr_val_4, 0x0u)) != 0u) {
            const u32 res_5 = virtualCall<u32>(self, 0xcu, 37u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_5;
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = res_5;
            void* ptr_val_7 = (reinterpret_cast<u8*>(ptr_res_1) + 0x1a8u);
            if (!(tmp_6 >= 5u)) {
                ptr_val_7 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x1a8u)) +
                             static_cast<u32>(static_cast<s32>(tmp_6) * 3));
            }
            if (!(static_cast<u32>(fieldAt<u8>(ptr_val_7, 0x0u)) == 0u)) {
                if (!(static_cast<u32>(fieldAt<u8>(ptr_val_7, 0x1u)) == 0u)) {
                    if (!(static_cast<u32>(static_cast<s32>(static_cast<s8>(
                              static_cast<u32>(fieldAt<u8>(ptr_val_7, 0x2u))))) != 0u)) {
                        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u16>>(self, 0x34u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 2u;
                        fieldAt<be<u16>>(self, 0x34u) = static_cast<u16>((tmp_8 | 0x4u));
                    }
                }
            }
            return;
        } else {
            const u32 res_11 = virtualCall<u32>(self, 0xcu, 35u);
            if (res_11 == 0u) {
                return;
            } else {
                virtualCall<void>(self, 0xcu, 34u);
                const u32 res_12 = virtualCall<u32>(self, 0xcu, 37u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = res_12;
                const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = res_12;
                void* ptr_val_14 = (reinterpret_cast<u8*>(ptr_res_1) + 0x1a8u);
                if (!(tmp_13 >= 5u)) {
                    ptr_val_14 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x1a8u)) +
                         static_cast<u32>(static_cast<s32>(tmp_13) * 3));
                }
                fieldAt<u8>(ptr_val_14, 0x0u) = static_cast<u8>(1u);
                fieldAt<u8>(ptr_val_14, 0x2u) = static_cast<u8>(0u);
                fieldAt<u8>(ptr_val_14, 0x1u) = static_cast<u8>(0u);
                return;
            }
        }
    }
}

u32 helper_ai_027feedc(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x1013a0d8u>(
        "\343\203\220\343\203\212\343\203\212\343\203\242\343\203\274\343\203\211");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    if (res_1 == 0u) {
        const bool flag_2 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
        if (flag_2) {
            auto* ptr_res_3 = botw::abi::call<void*>(0x027fe888u, self);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 8u;
            if ((((static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x64u)) & 0x100u) != 0u)
                     ? 1u
                     : 0u) == 0u) {
                return 0u;
            } else {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1013a0d8u>(
                        "\343\203\220\343\203\212\343\203\212\343\203\242\343\203\274\343\203\211"),
                    0u);
                return 1u;
            }
        } else {
            const bool flag_5 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
            if (flag_5) {
                auto* ptr_res_6 = botw::abi::call<void*>(0x027fe888u, self);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 8u;
                if ((((static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x64u)) & 0x100u) != 0u)
                         ? 1u
                         : 0u) == 0u) {
                    return 0u;
                } else {
                    botw::abi::call<void>(
                        0x037b8284u, self,
                        rodataStr<0x1013a0d8u>("\343\203\220\343\203\212\343\203\212\343\203\242"
                                               "\343\203\274\343\203\211"),
                        0u);
                    return 1u;
                }
            } else {
                const bool flag_8 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(self));
                if (!flag_8) {
                    return 0u;
                } else {
                    auto* ptr_res_9 = botw::abi::call<void*>(0x027fe888u, self);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 8u;
                    if ((((static_cast<u32>(fieldAt<be<u32>>(ptr_res_9, 0x64u)) & 0x100u) != 0u)
                             ? 1u
                             : 0u) == 0u) {
                        return 0u;
                    } else {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            rodataStr<0x1013a0d8u>("\343\203\220\343\203\212\343\203\212\343\203"
                                                   "\242\343\203\274\343\203\211"),
                            0u);
                        return 1u;
                    }
                }
            }
        }
    } else {
        auto* child_11 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_12 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_11));
        if (flag_12) {
            return 0u;
        } else {
            const bool flag_13 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_11));
            if (flag_13) {
                return 0u;
            } else {
                return 1u;
            }
        }
    }
}

void helper_ai_0297de1c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x0297cac0u, self);
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 46u);
    if (res_1 != 0u) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 46u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_2 ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_4 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x88u) = static_cast<f32>(ftmp_4);
        fieldAt<be<f32>>(self, 0x8cu) = static_cast<f32>(ftmp_4);
        fieldAt<be<f32>>(self, 0x90u) = static_cast<f32>(-1.0f);
        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0xf4u)) == 0u)) {
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0xf4u));
            botw::abi::call<void>(0x03489708u, static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0xf4u)),
                                  0x10549dd0u, static_cast<f32>(1.1920929e-07f));
            botw::abi::call<void>(0x0348cfa4u, tmp_6, static_cast<f32>(0.0f));
        }
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1017356cu>("\345\210\272\343\201\225\343\202\213"), nullptr);
        botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        return;
    } else {
        virtualCall<void>(self, 0xcu, 39u);
        return;
    }
}

f32 helper_ai_029981cc(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* ptr_res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    u32 val_3 = 1u;
    if (!(ptr_res_2 == nullptr)) {
        val_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
    }
    const u32 res_4 = virtualCall<u32>(tmp_1, 0xe8u, 29u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_4 ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    const f64 ftmp_5 = static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_3 ^ 0x80000000u);
    return botw::abi::call<f32>(
        0x029980f4u,
        static_cast<f32>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)))),
        static_cast<f32>(0.0f),
        static_cast<f32>(
            static_cast<f32>((static_cast<f64>(ftmp_5) - static_cast<f64>(4503601774854144.0)))),
        static_cast<f32>(0.0900000036f));
}

void helper_ai_026e7234(void* self, u32 param_b) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10117670u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                if (!((reinterpret_cast<u8*>(ptr_val_4) + 0x934u) == nullptr)) {
                    const u32 res_6 = botw::abi::call<u32>(
                        0x024990a0u, (reinterpret_cast<u8*>(ptr_val_4) + 0x934u), 0xffffffffu);
                    if (!(res_6 != 0u)) {
                        botw::abi::call<void>(0x024988c0u,
                                              (reinterpret_cast<u8*>(ptr_val_4) + 0x934u));
                    }
                    botw::abi::call<void>(0x02498cccu, (reinterpret_cast<u8*>(ptr_val_4) + 0x934u),
                                          param_b, 1u);
                }
            }
        }
    }
    return;
}

void helper_ai_028a9d0c(void* self) {
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x391u)) != 0u)) {
        void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
            botw::global_at<be<u32>, 0x10487aa0u>() = 0x101546ecu;
            ptr_val_6 = tmp_3;
        }
        if (!(ptr_val_6 == nullptr)) {
            const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u, 0x10487aa0u);
            if (!(res_7 == 0u)) {
                if (!(ptr_val_6 == nullptr)) {
                    if (!((reinterpret_cast<u8*>(ptr_val_6) + 0xf04u) == nullptr)) {
                        const u32 res_8 = botw::abi::call<u32>(
                            0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        botw::abi::call<void>(
                            0x02a1e3e0u, (reinterpret_cast<u8*>(ptr_val_6) + 0xf04u), res_8, 0x14u);
                        fieldAt<u8>(self, 0x391u) = static_cast<u8>(0u);
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_0268498c(void* self) {
    if (!((reinterpret_cast<u8*>(self) + 0x4cu) == nullptr)) {
        auto* ptr_res_1 =
            botw::abi::call<void*>(0x0378c87cu, (reinterpret_cast<u8*>(self) + 0x4cu));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486468u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486468u>() = 1u;
            botw::global_at<be<u32>, 0x1048646cu>() = 0x10108bf0u;
        }
        if (!(ptr_res_1 == nullptr)) {
            const u32 res_2 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u, 0x1048646cu);
            if (!(res_2 == 0u)) {
                if (!(ptr_res_1 == nullptr)) {
                    botw::abi::call<void>(0x02002b4cu, ptr_res_1,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(ptr_res_1) + 0x850u),
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                }
            }
        }
    }
    botw::abi::call<void>(0x026a5428u, self);
    return;
}

void helper_ai_028bf068(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015728cu;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                if (!((reinterpret_cast<u8*>(ptr_val_4) + 0xf04u) == nullptr)) {
                    botw::abi::call<void>(0x02a1e1d0u, (reinterpret_cast<u8*>(ptr_val_4) + 0xf04u),
                                          0u, 0x14u);
                    fieldAt<u8>(self, 0x214u) = static_cast<u8>(1u);
                }
            }
        }
    }
    return;
}

void helper_ai_028bf114(void* self, u32 param_b, u32 param_c) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015728cu;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                if (!((reinterpret_cast<u8*>(ptr_val_2) + 0xf04u) == nullptr)) {
                    botw::abi::call<void>(0x02a1ff44u, (reinterpret_cast<u8*>(ptr_val_2) + 0xf04u),
                                          param_b, param_c);
                }
            }
        }
    }
    return;
}

u32 helper_ai_028ccdac(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x10158b9cu;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return 0u;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10487aa0u);
        if (res_3 == 0u) {
            return 0u;
        } else {
            if (ptr_val_2 == nullptr) {
                return 0u;
            } else {
                if ((reinterpret_cast<u8*>(ptr_val_2) + 0xf04u) == nullptr) {
                    return 0u;
                } else {
                    const u32 res_4 = botw::abi::call<u32>(
                        0x02a1db18u, (reinterpret_cast<u8*>(ptr_val_2) + 0xf04u));
                    return ((~(res_4 + 0xffffffffu)) + res_4 +
                            ((static_cast<u64>(res_4) + 0xffffffffull) >> 32));
                }
            }
        }
    }
}

void helper_ai_028ce3e4(void* self, u32 param_b, u32 param_c) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x10158b9cu;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                if (!((reinterpret_cast<u8*>(ptr_val_2) + 0xf04u) == nullptr)) {
                    botw::abi::call<void>(0x02a1fd28u, (reinterpret_cast<u8*>(ptr_val_2) + 0xf04u),
                                          param_b, param_c);
                }
            }
        }
    }
    return;
}

void helper_ai_025c7ab8(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    virtualCall<void>(self, 0xcu, 47u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
    const f32 fres_8 = botw::abi::call<f32>(
        0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), local_buf.ptr());
    if (!(static_cast<f64>(fres_8) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x0u))))) {
        virtualCall<void>(self, 0xcu, 37u);
        return;
    } else {
        virtualCall<void>(self, 0xcu, 36u);
        return;
    }
}

void helper_ai_028befd0(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015728cu;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                if (!((reinterpret_cast<u8*>(ptr_val_3) + 0xf04u) == nullptr)) {
                    botw::abi::call<void>(0x02a1e1acu, (reinterpret_cast<u8*>(ptr_val_3) + 0xf04u),
                                          0u, 0x14u);
                }
            }
        }
    }
    return;
}

void helper_ai_026e7aa8(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10117670u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                if (!((reinterpret_cast<u8*>(ptr_val_2) + 0x934u) == nullptr)) {
                    botw::abi::call<void>(0x024988c0u, (reinterpret_cast<u8*>(ptr_val_2) + 0x934u));
                }
            }
        }
    }
    return;
}
BOTW_EXPORT(0x02859454, &helper_ai_02859454);
BOTW_EXPORT(0x0266be9c, &helper_ai_0266be9c);
BOTW_EXPORT(0x02bfc028, &helper_ai_02bfc028);
BOTW_EXPORT(0x02643db0, &helper_ai_02643db0);
BOTW_EXPORT(0x024d94a4, &helper_ai_024d94a4);
BOTW_EXPORT(0x028aa60c, &helper_ai_028aa60c);
BOTW_EXPORT(0x025ca424, &helper_ai_025ca424);
BOTW_EXPORT(0x025c6270, &helper_ai_025c6270);
BOTW_EXPORT(0x025ee938, &helper_ai_025ee938);
BOTW_EXPORT(0x026b96a0, &helper_ai_026b96a0);
BOTW_EXPORT(0x0253e718, &helper_ai_0253e718);
BOTW_EXPORT(0x02550db0, &helper_ai_02550db0);
BOTW_EXPORT(0x02834cb4, &helper_ai_02834cb4);
BOTW_EXPORT(0x027feedc, &helper_ai_027feedc);
BOTW_EXPORT(0x0297de1c, &helper_ai_0297de1c);
BOTW_EXPORT(0x029981cc, &helper_ai_029981cc);
BOTW_EXPORT(0x026e7234, &helper_ai_026e7234);
BOTW_EXPORT(0x028a9d0c, &helper_ai_028a9d0c);
BOTW_EXPORT(0x0268498c, &helper_ai_0268498c);
BOTW_EXPORT(0x028bf068, &helper_ai_028bf068);
BOTW_EXPORT(0x028bf114, &helper_ai_028bf114);
BOTW_EXPORT(0x028ccdac, &helper_ai_028ccdac);
BOTW_EXPORT(0x028ce3e4, &helper_ai_028ce3e4);
BOTW_EXPORT(0x025c7ab8, &helper_ai_025c7ab8);
BOTW_EXPORT(0x028befd0, &helper_ai_028befd0);
BOTW_EXPORT(0x026e7aa8, &helper_ai_026e7aa8);

} // namespace uking::ai
