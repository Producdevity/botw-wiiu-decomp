// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_ai_025c98b0(void* self) {
    botw::GuestLocal<LocalStorage<0x98u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x68u) = 0x100edc88u;
    const u32 res_2 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u));
    if (res_2 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x74u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = 0x100edc58u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u));
        if (res_3 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x7cu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x78u) = 0x100edc70u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x78u));
            u32 val_7 = 1u;
            if (!(res_4 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x84u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x80u) = rodataStr<0x100edc30u>(
                    "\344\270\215\345\257\251\350\200\205\347\231\272\350\246\213");
                const u32 res_5 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x80u));
                u32 val_6 = 1u;
                if (!(res_5 != 0u)) {
                    val_6 = 0u;
                }
                val_7 = val_6;
            }
            if (val_7 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x88u) =
                    rodataStr<0x100edc98u>("\346\224\273\346\222\203\345\217\215\345\277\234");
                const u32 res_8 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u));
                if (!(res_8 == 0u)) {
                    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x258u))) >
                            static_cast<f64>(0.0f)))) {
                        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x258u),
                                              static_cast<f32>(-1.0f));
                    }
                }
                return;
            } else {
                const u32 res_9 = botw::abi::call<u32>(
                    0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                    rodataStr<0x100edc4cu>("TargetPos");
                fieldAt<be<u16>>(local_buf.ptr(), 0x38u) = static_cast<u16>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = 0x25cb4bcu;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u16>>(local_buf.ptr(), 0x3au) = static_cast<u16>(0xffffffffu);
                void* loop_ptr_10 = child_1;
                u32 loop_exit_25 = 0u;
                while (true) {
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_10, 0xbu)) >> 7u) & 0x1u) == 0u) {
                        botw::abi::call<void>(0x025cb4bcu,
                                              (reinterpret_cast<u8*>(loop_ptr_10) + 0x4u), res_9,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_10, 0xbu)) >> 4u) & 0x1u) ==
                            0u) {
                            loop_exit_25 = 3u;
                            break;
                        } else {
                            auto* child_26 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_10)
                                                 ->vcallGetCurrentChild();
                            if (child_26 != nullptr) {
                                loop_ptr_10 = child_26;
                                continue;
                            } else {
                                loop_ptr_10 = child_26;
                                loop_exit_25 = 2u;
                                break;
                            }
                        }
                    } else {
                        loop_exit_25 = 1u;
                        break;
                    }
                }
                if (loop_exit_25 == 1u) {
                    const u32 res_27 = virtualCall<u32>(loop_ptr_10, 0xcu, 23u);
                    if (static_cast<s32>(res_27) <= 0) {
                        return;
                    } else {
                        u32 loop_val_28 = 0u;
                        u32 loop_val_29 = res_27;
                        while (true) {
                            const u32 res_30 =
                                virtualCall<u32>(loop_ptr_10, 0xcu, 29u, loop_val_28);
                            const u32 tmp_31 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x38u));
                            const u32 tmp_32 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_31;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x64u) = tmp_32;
                            botw::abi::call<void>(0x025cb674u, res_30, res_9,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
                            if ((loop_val_29 + 0xffffffffu) != 0u) {
                                loop_val_28 = (loop_val_28 + 0x1u);
                                loop_val_29 = (loop_val_29 + 0xffffffffu);
                                continue;
                            } else {
                                loop_val_28 = (loop_val_28 + 0x1u);
                                loop_val_29 = (loop_val_29 + 0xffffffffu);
                                break;
                            }
                        }
                        return;
                    }
                } else if (loop_exit_25 == 2u) {
                    return;
                } else {
                    return;
                }
            }
        } else {
            auto* ptr_res_33 =
                botw::abi::call<void*>(0x025c5940u, self, (reinterpret_cast<u8*>(self) + 0x274u));
            if (ptr_res_33 == nullptr) {
                return;
            } else {
                botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x274u),
                                      (reinterpret_cast<u8*>(ptr_res_33) + 0x4u));
                const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_33, 0x7cu));
                fieldAt<be<f32>>(self, 0x280u) = static_cast<f32>(ftmp_34);
                const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_33, 0x80u));
                fieldAt<be<f32>>(self, 0x284u) = static_cast<f32>(ftmp_36);
                const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_33, 0x84u));
                fieldAt<be<u16>>(local_buf.ptr(), 0x28u) = static_cast<u16>(0u);
                fieldAt<be<f32>>(self, 0x288u) = static_cast<f32>(ftmp_38);
                fieldAt<be<u16>>(local_buf.ptr(), 0x2au) = static_cast<u16>(0xffffffffu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = 0x25cb4bcu;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x100edc4cu>("TargetPos");
                void* loop_ptr_40 = child_1;
                u32 loop_exit_57 = 0u;
                while (true) {
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_40, 0xbu)) >> 7u) & 0x1u) == 0u) {
                        botw::abi::call<void>(0x025cb4bcu,
                                              (reinterpret_cast<u8*>(loop_ptr_40) + 0x4u),
                                              (reinterpret_cast<u8*>(self) + 0x280u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_40, 0xbu)) >> 4u) & 0x1u) ==
                            0u) {
                            loop_exit_57 = 2u;
                            break;
                        } else {
                            auto* child_58 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_40)
                                                 ->vcallGetCurrentChild();
                            if (child_58 != nullptr) {
                                loop_ptr_40 = child_58;
                                continue;
                            } else {
                                loop_ptr_40 = child_58;
                                loop_exit_57 = 2u;
                                break;
                            }
                        }
                    } else {
                        loop_exit_57 = 1u;
                        break;
                    }
                }
                if (loop_exit_57 == 1u) {
                    const u32 res_59 = virtualCall<u32>(loop_ptr_40, 0xcu, 23u);
                    if (!(static_cast<s32>(res_59) <= 0)) {
                        u32 loop_val_60 = res_59;
                        u32 loop_val_61 = 0u;
                        while (true) {
                            const u32 res_76 =
                                virtualCall<u32>(loop_ptr_40, 0xcu, 29u, loop_val_61);
                            const u32 tmp_77 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
                            const u32 tmp_78 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_77;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_78;
                            botw::abi::call<void>(0x025cb674u, res_76,
                                                  (reinterpret_cast<u8*>(self) + 0x280u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u));
                            if ((loop_val_60 + 0xffffffffu) != 0u) {
                                loop_val_60 = (loop_val_60 + 0xffffffffu);
                                loop_val_61 = (loop_val_61 + 0x1u);
                                continue;
                            } else {
                                loop_val_60 = (loop_val_60 + 0xffffffffu);
                                loop_val_61 = (loop_val_61 + 0x1u);
                                break;
                            }
                        }
                    }
                    fieldAt<be<u16>>(local_buf.ptr(), 0x30u) = static_cast<u16>(0u);
                    fieldAt<be<u16>>(local_buf.ptr(), 0x32u) = static_cast<u16>(0xffffffffu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0x30ec3d8u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100edc40u>("TargetActor");
                    void* loop_ptr_79 = child_1;
                    u32 loop_exit_93 = 0u;
                    while (true) {
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_79, 0xbu)) >> 7u) & 0x1u) ==
                            0u) {
                            botw::abi::call<void>(0x030ec3d8u,
                                                  (reinterpret_cast<u8*>(loop_ptr_79) + 0x4u),
                                                  (reinterpret_cast<u8*>(self) + 0x274u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_79, 0xbu)) >> 4u) & 0x1u) ==
                                0u) {
                                loop_exit_93 = 3u;
                                break;
                            } else {
                                auto* child_94 =
                                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_79)
                                        ->vcallGetCurrentChild();
                                if (child_94 != nullptr) {
                                    loop_ptr_79 = child_94;
                                    continue;
                                } else {
                                    loop_ptr_79 = child_94;
                                    loop_exit_93 = 2u;
                                    break;
                                }
                            }
                        } else {
                            loop_exit_93 = 1u;
                            break;
                        }
                    }
                    if (loop_exit_93 == 1u) {
                        const u32 res_95 = virtualCall<u32>(
                            loop_ptr_79, 0xcu, 23u, rawPtr(fieldAt<gptr<void>>(loop_ptr_79, 0xcu)),
                            static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(fieldAt<gptr<void>>(loop_ptr_79, 0xcu)), 0xc4u)));
                        if (static_cast<s32>(res_95) <= 0) {
                            return;
                        } else {
                            u32 loop_val_96 = res_95;
                            u32 loop_val_97 = 0u;
                            while (true) {
                                const u32 res_98 =
                                    virtualCall<u32>(loop_ptr_79, 0xcu, 29u, loop_val_97);
                                const u32 tmp_99 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
                                const u32 tmp_100 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_99;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_100;
                                botw::abi::call<void>(
                                    0x025cb7c0u, res_98, (reinterpret_cast<u8*>(self) + 0x274u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x58u));
                                if ((loop_val_96 + 0xffffffffu) != 0u) {
                                    loop_val_96 = (loop_val_96 + 0xffffffffu);
                                    loop_val_97 = (loop_val_97 + 0x1u);
                                    continue;
                                } else {
                                    loop_val_96 = (loop_val_96 + 0xffffffffu);
                                    loop_val_97 = (loop_val_97 + 0x1u);
                                    break;
                                }
                            }
                            return;
                        }
                    } else if (loop_exit_93 == 2u) {
                        return;
                    } else {
                        return;
                    }
                } else {
                    fieldAt<be<u16>>(local_buf.ptr(), 0x30u) = static_cast<u16>(0u);
                    fieldAt<be<u16>>(local_buf.ptr(), 0x32u) = static_cast<u16>(0xffffffffu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0x30ec3d8u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100edc40u>("TargetActor");
                    void* loop_ptr_101 = child_1;
                    u32 loop_exit_115 = 0u;
                    while (true) {
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_101, 0xbu)) >> 7u) & 0x1u) ==
                            0u) {
                            botw::abi::call<void>(0x030ec3d8u,
                                                  (reinterpret_cast<u8*>(loop_ptr_101) + 0x4u),
                                                  (reinterpret_cast<u8*>(self) + 0x274u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_101, 0xbu)) >> 4u) &
                                 0x1u) == 0u) {
                                loop_exit_115 = 3u;
                                break;
                            } else {
                                auto* child_116 =
                                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_101)
                                        ->vcallGetCurrentChild();
                                if (child_116 != nullptr) {
                                    loop_ptr_101 = child_116;
                                    continue;
                                } else {
                                    loop_ptr_101 = child_116;
                                    loop_exit_115 = 2u;
                                    break;
                                }
                            }
                        } else {
                            loop_exit_115 = 1u;
                            break;
                        }
                    }
                    if (loop_exit_115 == 1u) {
                        const u32 res_117 = virtualCall<u32>(
                            loop_ptr_101, 0xcu, 23u,
                            rawPtr(fieldAt<gptr<void>>(loop_ptr_101, 0xcu)),
                            static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(fieldAt<gptr<void>>(loop_ptr_101, 0xcu)), 0xc4u)));
                        if (static_cast<s32>(res_117) <= 0) {
                            return;
                        } else {
                            u32 loop_val_118 = res_117;
                            u32 loop_val_119 = 0u;
                            while (true) {
                                const u32 res_120 =
                                    virtualCall<u32>(loop_ptr_101, 0xcu, 29u, loop_val_119);
                                const u32 tmp_121 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
                                const u32 tmp_122 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_121;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_122;
                                botw::abi::call<void>(
                                    0x025cb7c0u, res_120, (reinterpret_cast<u8*>(self) + 0x274u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x58u));
                                if ((loop_val_118 + 0xffffffffu) != 0u) {
                                    loop_val_118 = (loop_val_118 + 0xffffffffu);
                                    loop_val_119 = (loop_val_119 + 0x1u);
                                    continue;
                                } else {
                                    loop_val_118 = (loop_val_118 + 0xffffffffu);
                                    loop_val_119 = (loop_val_119 + 0x1u);
                                    break;
                                }
                            }
                            return;
                        }
                    } else if (loop_exit_115 == 2u) {
                        return;
                    } else {
                        return;
                    }
                }
            }
        }
    } else {
        const u32 res_123 = virtualCall<u32>(self, 0xcu, 42u);
        if (res_123 == 0u) {
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x240u))) >
                  static_cast<f64>(1.1920929e-07f))) {
                return;
            } else {
                botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x240u));
                return;
            }
        } else {
            fieldAt<be<u16>>(local_buf.ptr(), 0x18u) = static_cast<u16>(0u);
            fieldAt<be<u16>>(local_buf.ptr(), 0x1au) = static_cast<u16>(0xffffffffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x25cb4bcu;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100edc4cu>("TargetPos");
            void* loop_ptr_124 = child_1;
            u32 loop_exit_141 = 0u;
            while (true) {
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_124, 0xbu)) >> 7u) & 0x1u) == 0u) {
                    botw::abi::call<void>(0x025cb4bcu, (reinterpret_cast<u8*>(loop_ptr_124) + 0x4u),
                                          (reinterpret_cast<u8*>(self) + 0x38u), local_buf.ptr());
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_124, 0xbu)) >> 4u) & 0x1u) == 0u) {
                        loop_exit_141 = 2u;
                        break;
                    } else {
                        auto* child_142 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_124)
                                              ->vcallGetCurrentChild();
                        if (child_142 != nullptr) {
                            loop_ptr_124 = child_142;
                            continue;
                        } else {
                            loop_ptr_124 = child_142;
                            loop_exit_141 = 2u;
                            break;
                        }
                    }
                } else {
                    loop_exit_141 = 1u;
                    break;
                }
            }
            if (loop_exit_141 == 1u) {
                const u32 res_143 = virtualCall<u32>(loop_ptr_124, 0xcu, 23u);
                if (!(static_cast<s32>(res_143) <= 0)) {
                    u32 loop_val_144 = 0u;
                    u32 loop_val_145 = res_143;
                    while (true) {
                        const u32 res_158 = virtualCall<u32>(
                            loop_ptr_124, 0xcu, 29u, loop_val_144,
                            static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(fieldAt<gptr<void>>(loop_ptr_124, 0xcu)), 0xf4u)));
                        const u32 tmp_159 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                        const u32 tmp_160 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_159;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_160;
                        botw::abi::call<void>(
                            0x025cb674u, res_158, (reinterpret_cast<u8*>(self) + 0x38u),
                            local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
                        if ((loop_val_145 + 0xffffffffu) != 0u) {
                            loop_val_144 = (loop_val_144 + 0x1u);
                            loop_val_145 = (loop_val_145 + 0xffffffffu);
                            continue;
                        } else {
                            loop_val_144 = (loop_val_144 + 0x1u);
                            loop_val_145 = (loop_val_145 + 0xffffffffu);
                            break;
                        }
                    }
                }
                fieldAt<be<u16>>(local_buf.ptr(), 0x20u) = static_cast<u16>(0u);
                fieldAt<be<u16>>(local_buf.ptr(), 0x22u) = static_cast<u16>(0xffffffffu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x30ec3d8u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x100edc40u>("TargetActor");
                void* loop_ptr_161 = child_1;
                u32 loop_exit_177 = 0u;
                while (true) {
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_161, 0xbu)) >> 7u) & 0x1u) == 0u) {
                        botw::abi::call<void>(
                            0x030ec3d8u, (reinterpret_cast<u8*>(loop_ptr_161) + 0x4u),
                            (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr());
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_161, 0xbu)) >> 4u) & 0x1u) ==
                            0u) {
                            loop_exit_177 = 2u;
                            break;
                        } else {
                            auto* child_178 =
                                reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_161)
                                    ->vcallGetCurrentChild();
                            if (child_178 != nullptr) {
                                loop_ptr_161 = child_178;
                                continue;
                            } else {
                                loop_ptr_161 = child_178;
                                loop_exit_177 = 2u;
                                break;
                            }
                        }
                    } else {
                        loop_exit_177 = 1u;
                        break;
                    }
                }
                if (loop_exit_177 == 1u) {
                    const u32 res_179 = virtualCall<u32>(loop_ptr_161, 0xcu, 23u);
                    if (static_cast<s32>(res_179) <= 0) {
                        const u32 tmp_181 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x90u) = 0x43300000u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = (tmp_181 ^ 0x80000000u);
                        const f32 ftmp_186 =
                            static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x90u))) -
                                              static_cast<f64>(4503601774854144.0)));
                        fieldAt<be<f32>>(self, 0x240u) = static_cast<f32>(ftmp_186);
                        fieldAt<be<f32>>(self, 0x244u) = static_cast<f32>(ftmp_186);
                        fieldAt<be<f32>>(self, 0x248u) = static_cast<f32>(-1.0f);
                        return;
                    } else {
                        u32 loop_val_188 = res_179;
                        u32 loop_val_189 = 0u;
                        while (true) {
                            const u32 res_191 =
                                virtualCall<u32>(loop_ptr_161, 0xcu, 29u, loop_val_189);
                            const u32 tmp_192 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
                            const u32 tmp_193 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_193;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_192;
                            botw::abi::call<void>(
                                0x025cb7c0u, res_191, (reinterpret_cast<u8*>(self) + 0x2cu),
                                local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
                            if ((loop_val_188 + 0xffffffffu) != 0u) {
                                loop_val_188 = (loop_val_188 + 0xffffffffu);
                                loop_val_189 = (loop_val_189 + 0x1u);
                                continue;
                            } else {
                                loop_val_188 = (loop_val_188 + 0xffffffffu);
                                loop_val_189 = (loop_val_189 + 0x1u);
                                break;
                            }
                        }
                        const u32 tmp_195 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x90u) = 0x43300000u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = (tmp_195 ^ 0x80000000u);
                        const f32 ftmp_200 =
                            static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x90u))) -
                                              static_cast<f64>(4503601774854144.0)));
                        fieldAt<be<f32>>(self, 0x240u) = static_cast<f32>(ftmp_200);
                        fieldAt<be<f32>>(self, 0x244u) = static_cast<f32>(ftmp_200);
                        fieldAt<be<f32>>(self, 0x248u) = static_cast<f32>(-1.0f);
                        return;
                    }
                } else {
                    const u32 tmp_203 = static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x90u) = 0x43300000u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = (tmp_203 ^ 0x80000000u);
                    const f32 ftmp_208 =
                        static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                              fieldAt<be<f64>>(local_buf.ptr(), 0x90u))) -
                                          static_cast<f64>(4503601774854144.0)));
                    fieldAt<be<f32>>(self, 0x240u) = static_cast<f32>(ftmp_208);
                    fieldAt<be<f32>>(self, 0x244u) = static_cast<f32>(ftmp_208);
                    fieldAt<be<f32>>(self, 0x248u) = static_cast<f32>(-1.0f);
                    return;
                }
            } else {
                fieldAt<be<u16>>(local_buf.ptr(), 0x20u) = static_cast<u16>(0u);
                fieldAt<be<u16>>(local_buf.ptr(), 0x22u) = static_cast<u16>(0xffffffffu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x30ec3d8u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x100edc40u>("TargetActor");
                void* loop_ptr_210 = child_1;
                u32 loop_exit_226 = 0u;
                while (true) {
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_210, 0xbu)) >> 7u) & 0x1u) == 0u) {
                        botw::abi::call<void>(
                            0x030ec3d8u, (reinterpret_cast<u8*>(loop_ptr_210) + 0x4u),
                            (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr());
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_210, 0xbu)) >> 4u) & 0x1u) ==
                            0u) {
                            loop_exit_226 = 2u;
                            break;
                        } else {
                            auto* child_227 =
                                reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_210)
                                    ->vcallGetCurrentChild();
                            if (child_227 != nullptr) {
                                loop_ptr_210 = child_227;
                                continue;
                            } else {
                                loop_ptr_210 = child_227;
                                loop_exit_226 = 2u;
                                break;
                            }
                        }
                    } else {
                        loop_exit_226 = 1u;
                        break;
                    }
                }
                if (loop_exit_226 == 1u) {
                    const u32 res_228 = virtualCall<u32>(loop_ptr_210, 0xcu, 23u);
                    if (static_cast<s32>(res_228) <= 0) {
                        const u32 tmp_230 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x90u) = 0x43300000u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = (tmp_230 ^ 0x80000000u);
                        const f32 ftmp_235 =
                            static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x90u))) -
                                              static_cast<f64>(4503601774854144.0)));
                        fieldAt<be<f32>>(self, 0x240u) = static_cast<f32>(ftmp_235);
                        fieldAt<be<f32>>(self, 0x244u) = static_cast<f32>(ftmp_235);
                        fieldAt<be<f32>>(self, 0x248u) = static_cast<f32>(-1.0f);
                        return;
                    } else {
                        u32 loop_val_237 = res_228;
                        u32 loop_val_238 = 0u;
                        while (true) {
                            const u32 res_240 =
                                virtualCall<u32>(loop_ptr_210, 0xcu, 29u, loop_val_238);
                            const u32 tmp_241 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
                            const u32 tmp_242 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_242;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_241;
                            botw::abi::call<void>(
                                0x025cb7c0u, res_240, (reinterpret_cast<u8*>(self) + 0x2cu),
                                local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
                            if ((loop_val_237 + 0xffffffffu) != 0u) {
                                loop_val_237 = (loop_val_237 + 0xffffffffu);
                                loop_val_238 = (loop_val_238 + 0x1u);
                                continue;
                            } else {
                                loop_val_237 = (loop_val_237 + 0xffffffffu);
                                loop_val_238 = (loop_val_238 + 0x1u);
                                break;
                            }
                        }
                        const u32 tmp_244 = static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x90u) = 0x43300000u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = (tmp_244 ^ 0x80000000u);
                        const f32 ftmp_249 =
                            static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x90u))) -
                                              static_cast<f64>(4503601774854144.0)));
                        fieldAt<be<f32>>(self, 0x240u) = static_cast<f32>(ftmp_249);
                        fieldAt<be<f32>>(self, 0x244u) = static_cast<f32>(ftmp_249);
                        fieldAt<be<f32>>(self, 0x248u) = static_cast<f32>(-1.0f);
                        return;
                    }
                } else {
                    const u32 tmp_251 = static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x90u) = 0x43300000u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x94u) = (tmp_251 ^ 0x80000000u);
                    const f32 ftmp_257 =
                        static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                              fieldAt<be<f64>>(local_buf.ptr(), 0x90u))) -
                                          static_cast<f64>(4503601774854144.0)));
                    fieldAt<be<f32>>(self, 0x240u) = static_cast<f32>(ftmp_257);
                    fieldAt<be<f32>>(self, 0x244u) = static_cast<f32>(ftmp_257);
                    fieldAt<be<f32>>(self, 0x248u) = static_cast<f32>(-1.0f);
                    return;
                }
            }
        }
    }
}

void helper_ai_0277d6b8(void* self) {
    botw::GuestLocal<LocalStorage<0x8cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x54u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x58u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_5;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_8;
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(ftmp_9);
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x5cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_5;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_8;
    fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_13;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_13;
    const f32 ftmp_14 =
        static_cast<f32>(static_cast<f64>(ftmp_11) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
    const f32 ftmp_15 =
        static_cast<f32>(static_cast<f64>(ftmp_12) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x4u))));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_14);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_15);
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_22 =
        static_cast<f32>(static_cast<f64>(ftmp_18) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))));
    const f32 ftmp_26 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(static_cast<f64>(ftmp_18) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))) *
        static_cast<f64>(
            static_cast<f32>(static_cast<f64>(ftmp_18) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
    if (static_cast<f64>(static_cast<f32>(((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                           static_cast<f64>(ftmp_26)))) > static_cast<f64>(0.0f)) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_22);
        auto* tmp_28 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
        const f32 ftmp_29 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                           static_cast<f64>(ftmp_26))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                           static_cast<f64>(ftmp_26))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(ftmp_26))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                        static_cast<f64>(ftmp_26))))))) *
                        static_cast<f64>(0.5f))))))) *
            static_cast<f64>(0.25f));
        const f32 ftmp_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                           static_cast<f64>(ftmp_26))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                           static_cast<f64>(ftmp_26))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(ftmp_26))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                        static_cast<f64>(ftmp_26))))))) *
                        static_cast<f64>(0.5f))))))) *
            static_cast<f64>(0.25f));
        const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
        const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
        const f32 ftmp_33 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                           static_cast<f64>(ftmp_26))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                           static_cast<f64>(ftmp_26))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                              static_cast<f64>(ftmp_26))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_20) * static_cast<f64>(ftmp_20)) +
                                        static_cast<f64>(ftmp_26))))))) *
                        static_cast<f64>(0.5f))))))) *
            static_cast<f64>(0.25f));
        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_33);
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_29);
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_30);
        const u32 tmp_43 = static_cast<u32>(fieldAt<be<u32>>(tmp_28, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_43;
        const u32 tmp_44 = static_cast<u32>(fieldAt<be<u32>>(tmp_28, 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_44;
        const u32 tmp_45 = static_cast<u32>(fieldAt<be<u32>>(tmp_28, 0x8u));
        const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_47 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_45;
        const f32 ftmp_48 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
            static_cast<f64>(ftmp_35));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_46) - static_cast<f64>(ftmp_31)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_47) - static_cast<f64>(ftmp_32)));
        const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_48);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_48) *
                                                       static_cast<f64>(ftmp_48)))))) >
                static_cast<f64>(0.0f)))) {
            const f32 ftmp_52 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(ftmp_48) *
                                                                static_cast<f64>(ftmp_48))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_48) *
                                               static_cast<f64>(ftmp_48))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_48) *
                                                                static_cast<f64>(ftmp_48))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_48) * static_cast<f64>(ftmp_48))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_53 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(ftmp_48) *
                                                                static_cast<f64>(ftmp_48))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_48) *
                                               static_cast<f64>(ftmp_48))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_48) *
                                                                static_cast<f64>(ftmp_48))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_48) * static_cast<f64>(ftmp_48))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_54 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(ftmp_48) *
                                                                static_cast<f64>(ftmp_48))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_48) *
                                               static_cast<f64>(ftmp_48))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_48) *
                                                                static_cast<f64>(ftmp_48))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_50)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_48) * static_cast<f64>(ftmp_48))))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_54);
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_52);
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_53);
        }
    } else {
        auto* tmp_60 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
        const f32 ftmp_61 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
            static_cast<f64>(0.25f));
        const f32 ftmp_62 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
            static_cast<f64>(0.25f));
        const f32 ftmp_63 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
        const f32 ftmp_64 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) =
            static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_22) * static_cast<f64>(0.25f)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_61);
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_62);
        const u32 tmp_67 = static_cast<u32>(fieldAt<be<u32>>(tmp_60, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_67;
        const u32 tmp_68 = static_cast<u32>(fieldAt<be<u32>>(tmp_60, 0x4u));
        const f32 ftmp_69 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_68;
        const u32 tmp_71 = static_cast<u32>(fieldAt<be<u32>>(tmp_60, 0x8u));
        const f32 ftmp_72 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_73 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_71;
        const f32 ftmp_74 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
            static_cast<f64>(ftmp_69));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_72) - static_cast<f64>(ftmp_63)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_73) - static_cast<f64>(ftmp_64)));
        const f32 ftmp_76 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_74);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_74) *
                                                       static_cast<f64>(ftmp_74)))))) >
                static_cast<f64>(0.0f)))) {
            const f32 ftmp_78 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(ftmp_74) *
                                                                static_cast<f64>(ftmp_74))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_74) *
                                               static_cast<f64>(ftmp_74))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_74) *
                                                                static_cast<f64>(ftmp_74))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_74) * static_cast<f64>(ftmp_74))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_79 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(ftmp_74) *
                                                                static_cast<f64>(ftmp_74))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_74) *
                                               static_cast<f64>(ftmp_74))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_74) *
                                                                static_cast<f64>(ftmp_74))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_74) * static_cast<f64>(ftmp_74))))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_80 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(ftmp_74) *
                                                                static_cast<f64>(ftmp_74))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_74) *
                                               static_cast<f64>(ftmp_74))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_74) *
                                                                static_cast<f64>(ftmp_74))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_76)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_74) * static_cast<f64>(ftmp_74))))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_80);
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_78);
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_79);
        }
    }
    auto* ptr_res_91 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (ptr_res_91 != nullptr) {
        const u32 tmp_92 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
        const u32 tmp_93 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
        const u32 tmp_94 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
        const f32 ftmp_95 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_96 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_93;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_94;
        const f32 ftmp_97 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_98 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_92;
        const f32 ftmp_99 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        const f32 ftmp_101 = static_cast<f32>(static_cast<f64>(ftmp_95) * static_cast<f64>(0.75f) +
                                              static_cast<f64>(ftmp_97));
        const f32 ftmp_102 = static_cast<f32>(static_cast<f64>(ftmp_96) * static_cast<f64>(0.75f) +
                                              static_cast<f64>(ftmp_98));
        const f32 ftmp_103 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_101);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_102);
        const f32 ftmp_107 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_111 = static_cast<f32>(
            ((static_cast<f64>(
                  static_cast<f32>(((static_cast<f64>(0.75f) * static_cast<f64>(ftmp_103)) +
                                    static_cast<f64>(ftmp_99)))) *
              static_cast<f64>(
                  static_cast<f32>(((static_cast<f64>(0.75f) * static_cast<f64>(ftmp_103)) +
                                    static_cast<f64>(ftmp_99))))) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                      static_cast<f64>(
                          static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(static_cast<f32>(
            ((static_cast<f64>(0.75f) * static_cast<f64>(ftmp_103)) + static_cast<f64>(ftmp_99))));
        f32 fval_121 = static_cast<f32>(
            ((static_cast<f64>(0.75f) * static_cast<f64>(ftmp_103)) + static_cast<f64>(ftmp_99)));
        f32 fval_123 = ftmp_107;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(
                          static_cast<f32>(((static_cast<f64>(0.75f) * static_cast<f64>(ftmp_103)) +
                                            static_cast<f64>(ftmp_99)))) *
                      static_cast<f64>(
                          static_cast<f32>(((static_cast<f64>(0.75f) * static_cast<f64>(ftmp_103)) +
                                            static_cast<f64>(ftmp_99))))) +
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
            const f32 ftmp_115 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))))) *
                            static_cast<f64>(ftmp_111)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_117 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))))) *
                            static_cast<f64>(ftmp_111)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_118 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))))) *
                            static_cast<f64>(ftmp_111)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_111)))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_117);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_118);
            const f32 ftmp_119 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_115);
            fval_121 = ftmp_115;
            fval_123 = ftmp_119;
        }
        if (!(static_cast<f64>(fval_123) == static_cast<f64>(fval_123))) {
            const u32 tmp_124 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x1fcu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_124;
            const u32 tmp_125 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x200u));
            const f32 ftmp_126 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_125;
            const u32 tmp_128 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x204u));
            const f32 ftmp_129 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_128;
            const f32 ftmp_131 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>((-(ftmp_126)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>((-(ftmp_129)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>((-(ftmp_131)));
        } else {
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) ==
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))) {
                const u32 tmp_133 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x1fcu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_133;
                const u32 tmp_136 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x200u));
                const f32 ftmp_137 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_136;
                const u32 tmp_139 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x204u));
                const f32 ftmp_140 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_139;
                const f32 ftmp_142 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>((-(ftmp_137)));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>((-(ftmp_140)));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>((-(ftmp_142)));
            } else {
                if (!(static_cast<f64>(fval_121) == static_cast<f64>(fval_121))) {
                    const u32 tmp_144 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x1fcu));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_144;
                    const u32 tmp_147 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x200u));
                    const f32 ftmp_148 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_147;
                    const u32 tmp_150 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_91, 0x204u));
                    const f32 ftmp_151 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_150;
                    const f32 ftmp_153 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>((-(ftmp_148)));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>((-(ftmp_151)));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>((-(ftmp_153)));
                }
            }
        }
        botw::abi::call<void>(0x03c6fc8cu, local_buf.ptr(),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x80u));
        const u32 tmp_160 =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ^
             0x80000000u);
        const f32 ftmp_161 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
        const f32 ftmp_165 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x88u));
        const f32 ftmp_167 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u))) *
                static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>())))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u))) *
                static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>())))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x78u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x7cu) = tmp_160;
        const f32 ftmp_175 = static_cast<f32>(
            static_cast<f64>(3.14159274f) /
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x78u))) -
                 static_cast<f64>(4503601774854144.0)))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(static_cast<f32>(
            static_cast<f64>(ftmp_175) *
            static_cast<f64>(
                (((-(static_cast<f32>(((static_cast<f64>(ftmp_165) * static_cast<f64>(ftmp_161)) +
                                       static_cast<f64>(ftmp_167))))) >= 0.0)
                     ? static_cast<f64>(-1.0f)
                     : static_cast<f64>(1.0f)))));
        botw::abi::call<void>(0x020344ecu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
        if (0 >= static_cast<s32>(static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))) {
            const u32 tmp_178 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
            const u32 tmp_179 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<u32>>(self, 0x34u) = tmp_179;
            const u32 tmp_180 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<u32>>(self, 0x38u) = tmp_178;
            fieldAt<be<u32>>(self, 0x3cu) = tmp_180;
            return;
        } else {
            u32 loop_val_181 = 0u;
            u32 loop_exit_183 = 0u;
            while (true) {
                const u32 res_184 = botw::abi::call<u32>(0x02b836ccu);
                if (res_184 == 0u) {
                    auto* tmp_185 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
                    const f32 ftmp_188 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                    const f32 ftmp_190 = static_cast<f32>(
                        ((static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                                  static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))))))));
                    const f32 ftmp_196 = static_cast<f32>(
                        ((static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) *
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))));
                    const f32 ftmp_200 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
                    const f32 ftmp_202 = static_cast<f32>(
                        ((static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) *
                                  static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))))))));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_202);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_190);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(static_cast<f32>(
                        ((static_cast<f64>(ftmp_200) * static_cast<f64>(ftmp_188)) +
                         static_cast<f64>(ftmp_196))));
                    if (static_cast<s32>((loop_val_181 + 0x1u)) <
                        static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_185, 0x0u)))) {
                        loop_val_181 = (loop_val_181 + 0x1u);
                        continue;
                    } else {
                        loop_val_181 = (loop_val_181 + 0x1u);
                        loop_exit_183 = 2u;
                        break;
                    }
                } else {
                    loop_exit_183 = 1u;
                    break;
                }
            }
            if (loop_exit_183 == 1u) {
                const f32 ftmp_216 = static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u)))));
                const f32 ftmp_218 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) +
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))));
                const f32 ftmp_219 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) +
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu))));
                fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_218);
                fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_219);
                fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_216);
                return;
            } else {
                const u32 tmp_220 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                const u32 tmp_221 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<u32>>(self, 0x34u) = tmp_221;
                const u32 tmp_222 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<u32>>(self, 0x38u) = tmp_220;
                fieldAt<be<u32>>(self, 0x3cu) = tmp_222;
                return;
            }
        }
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void helper_ai_025eb7dc(void* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    botw::abi::call<void>(0x0277e9d4u, self);
    const u32 res_1 = botw::abi::call<u32>(0x0277f32cu, self);
    if (res_1 == 0u) {
        botw::abi::call<void>(0x02950880u);
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (flag_3) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            if (res_4 == 0u) {
                const u32 res_5 = botw::abi::call<u32>(0x0277f32cu, self);
                if (res_5 != 0u) {
                    return;
                } else {
                    auto* child_6 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_7 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
                    if (!flag_7) {
                        virtualCall<void>(self, 0xcu, 43u);
                        return;
                    } else {
                        const u32 res_8 = botw::abi::call<u32>(0x025ea1f4u, self);
                        if (res_8 != 0u) {
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 43u);
                            return;
                        }
                    }
                }
            } else {
                auto* child_9 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_10 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_9));
                if (!flag_10) {
                    const u32 res_11 = botw::abi::call<u32>(0x025ea1f4u, self);
                    if (res_11 != 0u) {
                        return;
                    } else {
                        virtualCall<void>(self, 0xcu, 43u);
                        return;
                    }
                } else {
                    virtualCall<void>(self, 0xcu, 44u);
                    return;
                }
            }
        } else {
            const bool flag_12 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            if (!flag_12) {
                auto* child_13 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_14 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_13));
                if (!(!flag_14)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x100f1950u>(
                        "\346\255\246\345\231\250\346\213\276\343\201\204\345\276\205\343\201\241");
                    const u32 res_15 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (!(res_15 == 0u)) {
                        const u32 res_16 = botw::abi::call<u32>(0x025ea1f4u, self);
                        if (!(res_16 != 0u)) {
                            virtualCall<void>(self, 0xcu, 43u);
                        }
                    }
                }
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                const u32 res_17 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                if (res_17 == 0u) {
                    const u32 res_18 = botw::abi::call<u32>(0x0277f32cu, self);
                    if (res_18 != 0u) {
                        return;
                    } else {
                        auto* child_19 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                             ->vcallGetCurrentChild();
                        const bool flag_20 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_19));
                        if (!flag_20) {
                            virtualCall<void>(self, 0xcu, 43u);
                            return;
                        } else {
                            const u32 res_21 = botw::abi::call<u32>(0x025ea1f4u, self);
                            if (res_21 != 0u) {
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 43u);
                                return;
                            }
                        }
                    }
                } else {
                    auto* child_22 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_23 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_22));
                    if (!flag_23) {
                        const u32 res_24 = botw::abi::call<u32>(0x025ea1f4u, self);
                        if (res_24 != 0u) {
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 43u);
                            return;
                        }
                    } else {
                        virtualCall<void>(self, 0xcu, 44u);
                        return;
                    }
                }
            }
        }
    } else {
        fieldAt<u8>(local_buf.ptr(), 0xcu) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x14u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
        const u32 res_25 = botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(self) + 0x3cu));
        if (res_25 == 0u) {
            auto* ptr_res_26 =
                botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_26, 0x0u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_27);
            const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_26, 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_29);
            const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_26, 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_32);
            botw::abi::call<void>(0x029505e4u);
            botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
            auto* child_34 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_35 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_34));
            if (flag_35) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                const u32 res_36 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                if (res_36 == 0u) {
                    const u32 res_37 = botw::abi::call<u32>(0x0277f32cu, self);
                    if (res_37 != 0u) {
                        return;
                    } else {
                        auto* child_38 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                             ->vcallGetCurrentChild();
                        const bool flag_39 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_38));
                        if (!flag_39) {
                            virtualCall<void>(self, 0xcu, 43u);
                            return;
                        } else {
                            const u32 res_40 = botw::abi::call<u32>(0x025ea1f4u, self);
                            if (res_40 != 0u) {
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 43u);
                                return;
                            }
                        }
                    }
                } else {
                    auto* child_41 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_42 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_41));
                    if (!flag_42) {
                        const u32 res_43 = botw::abi::call<u32>(0x025ea1f4u, self);
                        if (res_43 != 0u) {
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 43u);
                            return;
                        }
                    } else {
                        virtualCall<void>(self, 0xcu, 44u);
                        return;
                    }
                }
            } else {
                const bool flag_44 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_34));
                if (!flag_44) {
                    auto* child_45 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_46 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_45));
                    if (!(!flag_46)) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x100f1950u>("\346\255\246\345\231\250\346\213\276\343\201"
                                                   "\204\345\276\205\343\201\241");
                        const u32 res_47 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (!(res_47 == 0u)) {
                            const u32 res_48 = botw::abi::call<u32>(0x025ea1f4u, self);
                            if (!(res_48 != 0u)) {
                                virtualCall<void>(self, 0xcu, 43u);
                            }
                        }
                    }
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                    const u32 res_49 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    if (res_49 == 0u) {
                        const u32 res_50 = botw::abi::call<u32>(0x0277f32cu, self);
                        if (res_50 != 0u) {
                            return;
                        } else {
                            auto* child_51 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                 ->vcallGetCurrentChild();
                            const bool flag_52 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_51));
                            if (!flag_52) {
                                virtualCall<void>(self, 0xcu, 43u);
                                return;
                            } else {
                                const u32 res_53 = botw::abi::call<u32>(0x025ea1f4u, self);
                                if (res_53 != 0u) {
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 43u);
                                    return;
                                }
                            }
                        }
                    } else {
                        auto* child_54 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                             ->vcallGetCurrentChild();
                        const bool flag_55 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_54));
                        if (!flag_55) {
                            const u32 res_56 = botw::abi::call<u32>(0x025ea1f4u, self);
                            if (res_56 != 0u) {
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 43u);
                                return;
                            }
                        } else {
                            virtualCall<void>(self, 0xcu, 44u);
                            return;
                        }
                    }
                }
            }
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x40u))) == -1) {
                botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      0u);
                auto* ptr_res_57 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                const f32 ftmp_58 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_57, 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_58);
                const f32 ftmp_60 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_57, 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_60);
                const f32 ftmp_63 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_57, 0x2cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_63);
                botw::abi::call<void>(0x029505e4u);
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      2u);
                auto* child_65 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_66 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_65));
                if (flag_66) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                    const u32 res_67 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    if (res_67 == 0u) {
                        const u32 res_68 = botw::abi::call<u32>(0x0277f32cu, self);
                        if (res_68 != 0u) {
                            return;
                        } else {
                            auto* child_69 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                 ->vcallGetCurrentChild();
                            const bool flag_70 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_69));
                            if (!flag_70) {
                                virtualCall<void>(self, 0xcu, 43u);
                                return;
                            } else {
                                const u32 res_71 = botw::abi::call<u32>(0x025ea1f4u, self);
                                if (res_71 != 0u) {
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 43u);
                                    return;
                                }
                            }
                        }
                    } else {
                        auto* child_72 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                             ->vcallGetCurrentChild();
                        const bool flag_73 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_72));
                        if (!flag_73) {
                            const u32 res_74 = botw::abi::call<u32>(0x025ea1f4u, self);
                            if (res_74 != 0u) {
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 43u);
                                return;
                            }
                        } else {
                            virtualCall<void>(self, 0xcu, 44u);
                            return;
                        }
                    }
                } else {
                    const bool flag_75 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_65));
                    if (!flag_75) {
                        auto* child_76 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                             ->vcallGetCurrentChild();
                        const bool flag_77 = aiIsChildChangeable(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_76));
                        if (!(!flag_77)) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                rodataStr<0x100f1950u>("\346\255\246\345\231\250\346\213\276\343"
                                                       "\201\204\345\276\205\343\201\241");
                            const u32 res_78 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                            if (!(res_78 == 0u)) {
                                const u32 res_79 = botw::abi::call<u32>(0x025ea1f4u, self);
                                if (!(res_79 != 0u)) {
                                    virtualCall<void>(self, 0xcu, 43u);
                                }
                            }
                        }
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                        const u32 res_80 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        if (res_80 == 0u) {
                            const u32 res_81 = botw::abi::call<u32>(0x0277f32cu, self);
                            if (res_81 != 0u) {
                                return;
                            } else {
                                auto* child_82 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                     ->vcallGetCurrentChild();
                                const bool flag_83 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_82));
                                if (!flag_83) {
                                    virtualCall<void>(self, 0xcu, 43u);
                                    return;
                                } else {
                                    const u32 res_84 = botw::abi::call<u32>(0x025ea1f4u, self);
                                    if (res_84 != 0u) {
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 43u);
                                        return;
                                    }
                                }
                            }
                        } else {
                            auto* child_85 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                 ->vcallGetCurrentChild();
                            const bool flag_86 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_85));
                            if (!flag_86) {
                                const u32 res_87 = botw::abi::call<u32>(0x025ea1f4u, self);
                                if (res_87 != 0u) {
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 43u);
                                    return;
                                }
                            } else {
                                virtualCall<void>(self, 0xcu, 44u);
                                return;
                            }
                        }
                    }
                }
            } else {
                const u32 res_88 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)));
                auto* ptr_res_89 = botw::abi::call<void*>(
                    0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)));
                if (!(ptr_res_89 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f1888u;
                    }
                    const u32 res_92 = virtualCall<u32>(ptr_res_89, 0xe8u, 0u);
                    void* ptr_val_93 = ptr_res_89;
                    if (!(res_92 != 0u)) {
                        ptr_val_93 = nullptr;
                    }
                    botw::abi::call<void>(
                        0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), ptr_val_93);
                }
                if (res_88 == 0u) {
                    auto* ptr_res_94 = botw::abi::call<void*>(
                        0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    const f32 ftmp_95 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_94, 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_95);
                    const f32 ftmp_97 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_94, 0x1cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_97);
                    const f32 ftmp_100 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_94, 0x2cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_100);
                    botw::abi::call<void>(0x029505e4u);
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
                    auto* child_102 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_103 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_102));
                    if (flag_103) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                        const u32 res_104 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        if (res_104 == 0u) {
                            const u32 res_105 = botw::abi::call<u32>(0x0277f32cu, self);
                            if (res_105 != 0u) {
                                return;
                            } else {
                                auto* child_106 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                      ->vcallGetCurrentChild();
                                const bool flag_107 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_106));
                                if (!flag_107) {
                                    virtualCall<void>(self, 0xcu, 43u);
                                    return;
                                } else {
                                    const u32 res_108 = botw::abi::call<u32>(0x025ea1f4u, self);
                                    if (res_108 != 0u) {
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 43u);
                                        return;
                                    }
                                }
                            }
                        } else {
                            auto* child_109 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                  ->vcallGetCurrentChild();
                            const bool flag_110 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_109));
                            if (!flag_110) {
                                const u32 res_111 = botw::abi::call<u32>(0x025ea1f4u, self);
                                if (res_111 != 0u) {
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 43u);
                                    return;
                                }
                            } else {
                                virtualCall<void>(self, 0xcu, 44u);
                                return;
                            }
                        }
                    } else {
                        const bool flag_112 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_102));
                        if (!flag_112) {
                            auto* child_113 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                  ->vcallGetCurrentChild();
                            const bool flag_114 = aiIsChildChangeable(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_113));
                            if (!(!flag_114)) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                    rodataStr<0x100f1950u>("\346\255\246\345\231\250\346\213\276"
                                                           "\343\201\204\345\276\205\343\201\241");
                                const u32 res_115 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                if (!(res_115 == 0u)) {
                                    const u32 res_116 = botw::abi::call<u32>(0x025ea1f4u, self);
                                    if (!(res_116 != 0u)) {
                                        virtualCall<void>(self, 0xcu, 43u);
                                    }
                                }
                            }
                            return;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                            const u32 res_117 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                            if (res_117 == 0u) {
                                const u32 res_118 = botw::abi::call<u32>(0x0277f32cu, self);
                                if (res_118 != 0u) {
                                    return;
                                } else {
                                    auto* child_119 =
                                        reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                            ->vcallGetCurrentChild();
                                    const bool flag_120 = aiIsChildFinished(
                                        reinterpret_cast<const ksys::act::ai::ActionBase*>(
                                            child_119));
                                    if (!flag_120) {
                                        virtualCall<void>(self, 0xcu, 43u);
                                        return;
                                    } else {
                                        const u32 res_121 = botw::abi::call<u32>(0x025ea1f4u, self);
                                        if (res_121 != 0u) {
                                            return;
                                        } else {
                                            virtualCall<void>(self, 0xcu, 43u);
                                            return;
                                        }
                                    }
                                }
                            } else {
                                auto* child_122 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                      ->vcallGetCurrentChild();
                                const bool flag_123 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_122));
                                if (!flag_123) {
                                    const u32 res_124 = botw::abi::call<u32>(0x025ea1f4u, self);
                                    if (res_124 != 0u) {
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 43u);
                                        return;
                                    }
                                } else {
                                    virtualCall<void>(self, 0xcu, 44u);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_88);
                    auto* ptr_res_125 = botw::abi::call<void*>(
                        0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    const f32 ftmp_126 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_125, 0xcu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_126);
                    const f32 ftmp_128 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_125, 0x1cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_128);
                    const f32 ftmp_131 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_125, 0x2cu));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_131);
                    botw::abi::call<void>(0x029505e4u);
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 2u);
                    auto* child_133 =
                        reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                    const bool flag_134 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_133));
                    if (flag_134) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                        const u32 res_135 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        if (res_135 == 0u) {
                            const u32 res_136 = botw::abi::call<u32>(0x0277f32cu, self);
                            if (res_136 != 0u) {
                                return;
                            } else {
                                auto* child_137 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                      ->vcallGetCurrentChild();
                                const bool flag_138 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_137));
                                if (!flag_138) {
                                    virtualCall<void>(self, 0xcu, 43u);
                                    return;
                                } else {
                                    const u32 res_139 = botw::abi::call<u32>(0x025ea1f4u, self);
                                    if (res_139 != 0u) {
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 43u);
                                        return;
                                    }
                                }
                            }
                        } else {
                            auto* child_140 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                  ->vcallGetCurrentChild();
                            const bool flag_141 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_140));
                            if (!flag_141) {
                                const u32 res_142 = botw::abi::call<u32>(0x025ea1f4u, self);
                                if (res_142 != 0u) {
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 43u);
                                    return;
                                }
                            } else {
                                virtualCall<void>(self, 0xcu, 44u);
                                return;
                            }
                        }
                    } else {
                        const bool flag_143 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_133));
                        if (!flag_143) {
                            auto* child_144 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                  ->vcallGetCurrentChild();
                            const bool flag_145 = aiIsChildChangeable(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_144));
                            if (!(!flag_145)) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                                    rodataStr<0x100f1950u>("\346\255\246\345\231\250\346\213\276"
                                                           "\343\201\204\345\276\205\343\201\241");
                                const u32 res_146 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                if (!(res_146 == 0u)) {
                                    const u32 res_147 = botw::abi::call<u32>(0x025ea1f4u, self);
                                    if (!(res_147 != 0u)) {
                                        virtualCall<void>(self, 0xcu, 43u);
                                    }
                                }
                            }
                            return;
                        } else {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100f1940u;
                            const u32 res_148 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                            if (res_148 == 0u) {
                                const u32 res_149 = botw::abi::call<u32>(0x0277f32cu, self);
                                if (res_149 != 0u) {
                                    return;
                                } else {
                                    auto* child_150 =
                                        reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                            ->vcallGetCurrentChild();
                                    const bool flag_151 = aiIsChildFinished(
                                        reinterpret_cast<const ksys::act::ai::ActionBase*>(
                                            child_150));
                                    if (!flag_151) {
                                        virtualCall<void>(self, 0xcu, 43u);
                                        return;
                                    } else {
                                        const u32 res_152 = botw::abi::call<u32>(0x025ea1f4u, self);
                                        if (res_152 != 0u) {
                                            return;
                                        } else {
                                            virtualCall<void>(self, 0xcu, 43u);
                                            return;
                                        }
                                    }
                                }
                            } else {
                                auto* child_153 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                      ->vcallGetCurrentChild();
                                const bool flag_154 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_153));
                                if (!flag_154) {
                                    const u32 res_155 = botw::abi::call<u32>(0x025ea1f4u, self);
                                    if (res_155 != 0u) {
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 43u);
                                        return;
                                    }
                                } else {
                                    virtualCall<void>(self, 0xcu, 44u);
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

void helper_ai_02546dfc(void* self) {
    botw::GuestLocal<LocalStorage<0x80u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_3) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        } else {
            botw::abi::call<void>(0x02546c10u, self, 0u);
        }
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4cu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
            rodataStr<0x100db598u>("\347\247\273\345\213\225");
        const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
        if (res_4 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x64u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x60u) =
                rodataStr<0x100db5a0u>("\350\277\221\343\201\245\343\201\215");
            const u32 res_5 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
            if (res_5 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x68u) =
                    rodataStr<0x100db5b8u>("\351\201\240\343\201\226\343\201\213\343\202\212");
                const u32 res_6 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u));
                if (res_6 == 0u) {
                    return;
                } else {
                    botw::abi::call<void>(0x02546388u, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                    fieldAt<be<u16>>(local_buf.ptr(), 0x18u) = static_cast<u16>(0u);
                    fieldAt<be<u16>>(local_buf.ptr(), 0x1au) = static_cast<u16>(0xffffffffu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x25475b8u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                        rodataStr<0x100db5acu>("TargetPos");
                    void* loop_ptr_7 = child_1;
                    u32 loop_exit_21 = 0u;
                    while (true) {
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_7, 0xbu)) >> 7u) & 0x1u) ==
                            0u) {
                            botw::abi::call<void>(0x025475b8u,
                                                  (reinterpret_cast<u8*>(loop_ptr_7) + 0x4u),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_7, 0xbu)) >> 4u) & 0x1u) ==
                                0u) {
                                loop_exit_21 = 2u;
                                break;
                            } else {
                                auto* child_22 =
                                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_7)
                                        ->vcallGetCurrentChild();
                                if (child_22 != nullptr) {
                                    loop_ptr_7 = child_22;
                                    continue;
                                } else {
                                    loop_ptr_7 = child_22;
                                    loop_exit_21 = 2u;
                                    break;
                                }
                            }
                        } else {
                            loop_exit_21 = 1u;
                            break;
                        }
                    }
                    if (loop_exit_21 == 1u) {
                        const u32 res_23 = virtualCall<u32>(loop_ptr_7, 0xcu, 23u);
                        if (static_cast<s32>(res_23) <= 0) {
                            return;
                        } else {
                            u32 loop_val_24 = 0u;
                            u32 loop_val_25 = res_23;
                            while (true) {
                                const u32 res_26 =
                                    virtualCall<u32>(loop_ptr_7, 0xcu, 29u, loop_val_24);
                                const u32 tmp_27 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                                const u32 tmp_28 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_27;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_28;
                                botw::abi::call<void>(
                                    0x02547778u, res_26,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                                if ((loop_val_25 + 0xffffffffu) != 0u) {
                                    loop_val_24 = (loop_val_24 + 0x1u);
                                    loop_val_25 = (loop_val_25 + 0xffffffffu);
                                    continue;
                                } else {
                                    loop_val_24 = (loop_val_24 + 0x1u);
                                    loop_val_25 = (loop_val_25 + 0xffffffffu);
                                    break;
                                }
                            }
                            return;
                        }
                    } else {
                        return;
                    }
                }
            } else {
                virtualCall<void>(self, 0xcu, 33u,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                fieldAt<be<u16>>(local_buf.ptr(), 0x10u) = static_cast<u16>(0u);
                fieldAt<be<u16>>(local_buf.ptr(), 0x12u) = static_cast<u16>(0xffffffffu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x25475b8u;
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x100db5acu>("TargetPos");
                void* loop_ptr_29 = child_1;
                u32 loop_exit_45 = 0u;
                while (true) {
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_29, 0xbu)) >> 7u) & 0x1u) == 0u) {
                        botw::abi::call<void>(
                            0x025475b8u, (reinterpret_cast<u8*>(loop_ptr_29) + 0x4u),
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), local_buf.ptr());
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_29, 0xbu)) >> 4u) & 0x1u) ==
                            0u) {
                            loop_exit_45 = 3u;
                            break;
                        } else {
                            auto* child_46 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_29)
                                                 ->vcallGetCurrentChild();
                            if (child_46 != nullptr) {
                                loop_ptr_29 = child_46;
                                continue;
                            } else {
                                loop_ptr_29 = child_46;
                                loop_exit_45 = 2u;
                                break;
                            }
                        }
                    } else {
                        loop_exit_45 = 1u;
                        break;
                    }
                }
                if (loop_exit_45 == 1u) {
                    const u32 res_47 = virtualCall<u32>(loop_ptr_29, 0xcu, 23u);
                    if (static_cast<s32>(res_47) <= 0) {
                        return;
                    } else {
                        u32 loop_val_48 = res_47;
                        u32 loop_val_49 = 0u;
                        while (true) {
                            const u32 res_50 = virtualCall<u32>(
                                loop_ptr_29, 0xcu, 29u, loop_val_49,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(loop_ptr_29, 0xcu)), 0xf4u)));
                            const u32 tmp_51 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                            const u32 tmp_52 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_51;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_52;
                            botw::abi::call<void>(0x02547778u, res_50,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  local_buf.ptr(),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                            if ((loop_val_48 + 0xffffffffu) != 0u) {
                                loop_val_48 = (loop_val_48 + 0xffffffffu);
                                loop_val_49 = (loop_val_49 + 0x1u);
                                continue;
                            } else {
                                loop_val_48 = (loop_val_48 + 0xffffffffu);
                                loop_val_49 = (loop_val_49 + 0x1u);
                                break;
                            }
                        }
                        return;
                    }
                } else if (loop_exit_45 == 2u) {
                    return;
                } else {
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x02546b58u, self);
            const f32 fres_54 = virtualCall<f32>(self, 0xcu, 36u);
            virtualCall<void>(self, 0xcu, 37u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                              static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))),
                              static_cast<f32>(fres_54));
            virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                              rawPtr(fieldAt<gptr<void>>(self, 0xcu)),
                              static_cast<u32>(fieldAt<be<u32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x124u)));
            return;
        }
    } else {
        const bool flag_55 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_55) {
            const bool flag_56 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_56) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                    rodataStr<0x100db598u>("\347\247\273\345\213\225");
                const u32 res_57 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
                if (res_57 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x64u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x60u) =
                        rodataStr<0x100db5a0u>("\350\277\221\343\201\245\343\201\215");
                    const u32 res_58 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
                    if (res_58 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x68u) = rodataStr<0x100db5b8u>(
                            "\351\201\240\343\201\226\343\201\213\343\202\212");
                        const u32 res_59 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u));
                        if (res_59 == 0u) {
                            return;
                        } else {
                            botw::abi::call<void>(0x02546388u, self,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                            fieldAt<be<u16>>(local_buf.ptr(), 0x18u) = static_cast<u16>(0u);
                            fieldAt<be<u16>>(local_buf.ptr(), 0x1au) =
                                static_cast<u16>(0xffffffffu);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x25475b8u;
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                rodataStr<0x100db5acu>("TargetPos");
                            void* loop_ptr_60 = child_1;
                            u32 loop_exit_74 = 0u;
                            while (true) {
                                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_60, 0xbu)) >> 7u) &
                                     0x1u) == 0u) {
                                    botw::abi::call<void>(
                                        0x025475b8u, (reinterpret_cast<u8*>(loop_ptr_60) + 0x4u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_60, 0xbu)) >> 4u) &
                                         0x1u) == 0u) {
                                        loop_exit_74 = 2u;
                                        break;
                                    } else {
                                        auto* child_75 =
                                            reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_60)
                                                ->vcallGetCurrentChild();
                                        if (child_75 != nullptr) {
                                            loop_ptr_60 = child_75;
                                            continue;
                                        } else {
                                            loop_ptr_60 = child_75;
                                            loop_exit_74 = 2u;
                                            break;
                                        }
                                    }
                                } else {
                                    loop_exit_74 = 1u;
                                    break;
                                }
                            }
                            if (loop_exit_74 == 1u) {
                                const u32 res_76 = virtualCall<u32>(loop_ptr_60, 0xcu, 23u);
                                if (static_cast<s32>(res_76) <= 0) {
                                    return;
                                } else {
                                    u32 loop_val_77 = 0u;
                                    u32 loop_val_78 = res_76;
                                    while (true) {
                                        const u32 res_79 =
                                            virtualCall<u32>(loop_ptr_60, 0xcu, 29u, loop_val_77);
                                        const u32 tmp_80 = static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                                        const u32 tmp_81 = static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_80;
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_81;
                                        botw::abi::call<void>(
                                            0x02547778u, res_79,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                                        if ((loop_val_78 + 0xffffffffu) != 0u) {
                                            loop_val_77 = (loop_val_77 + 0x1u);
                                            loop_val_78 = (loop_val_78 + 0xffffffffu);
                                            continue;
                                        } else {
                                            loop_val_77 = (loop_val_77 + 0x1u);
                                            loop_val_78 = (loop_val_78 + 0xffffffffu);
                                            break;
                                        }
                                    }
                                    return;
                                }
                            } else {
                                return;
                            }
                        }
                    } else {
                        virtualCall<void>(self, 0xcu, 33u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                        fieldAt<be<u16>>(local_buf.ptr(), 0x10u) = static_cast<u16>(0u);
                        fieldAt<be<u16>>(local_buf.ptr(), 0x12u) = static_cast<u16>(0xffffffffu);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x25475b8u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x100db5acu>("TargetPos");
                        void* loop_ptr_82 = child_1;
                        u32 loop_exit_98 = 0u;
                        while (true) {
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_82, 0xbu)) >> 7u) & 0x1u) ==
                                0u) {
                                botw::abi::call<void>(
                                    0x025475b8u, (reinterpret_cast<u8*>(loop_ptr_82) + 0x4u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    local_buf.ptr());
                                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_82, 0xbu)) >> 4u) &
                                     0x1u) == 0u) {
                                    loop_exit_98 = 3u;
                                    break;
                                } else {
                                    auto* child_99 =
                                        reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_82)
                                            ->vcallGetCurrentChild();
                                    if (child_99 != nullptr) {
                                        loop_ptr_82 = child_99;
                                        continue;
                                    } else {
                                        loop_ptr_82 = child_99;
                                        loop_exit_98 = 2u;
                                        break;
                                    }
                                }
                            } else {
                                loop_exit_98 = 1u;
                                break;
                            }
                        }
                        if (loop_exit_98 == 1u) {
                            const u32 res_100 = virtualCall<u32>(loop_ptr_82, 0xcu, 23u);
                            if (static_cast<s32>(res_100) <= 0) {
                                return;
                            } else {
                                u32 loop_val_101 = res_100;
                                u32 loop_val_102 = 0u;
                                while (true) {
                                    const u32 res_103 = virtualCall<u32>(
                                        loop_ptr_82, 0xcu, 29u, loop_val_102,
                                        static_cast<u32>(fieldAt<be<u32>>(
                                            rawPtr(fieldAt<gptr<void>>(loop_ptr_82, 0xcu)),
                                            0xf4u)));
                                    const u32 tmp_104 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                                    const u32 tmp_105 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_104;
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_105;
                                    botw::abi::call<void>(
                                        0x02547778u, res_103,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                        local_buf.ptr(),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                    if ((loop_val_101 + 0xffffffffu) != 0u) {
                                        loop_val_101 = (loop_val_101 + 0xffffffffu);
                                        loop_val_102 = (loop_val_102 + 0x1u);
                                        continue;
                                    } else {
                                        loop_val_101 = (loop_val_101 + 0xffffffffu);
                                        loop_val_102 = (loop_val_102 + 0x1u);
                                        break;
                                    }
                                }
                                return;
                            }
                        } else if (loop_exit_98 == 2u) {
                            return;
                        } else {
                            return;
                        }
                    }
                } else {
                    botw::abi::call<void>(0x02546b58u, self);
                    const f32 fres_107 = virtualCall<f32>(self, 0xcu, 36u);
                    virtualCall<void>(
                        self, 0xcu, 37u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                        static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))),
                        static_cast<f32>(fres_107));
                    virtualCall<void>(self, 0xcu, 35u,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                      rawPtr(fieldAt<gptr<void>>(self, 0xcu)),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x124u)));
                    return;
                }
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x54u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x50u) =
                    rodataStr<0x100db5a0u>("\350\277\221\343\201\245\343\201\215");
                const u32 res_108 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u));
                if (res_108 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x5cu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x58u) =
                        rodataStr<0x100db5b8u>("\351\201\240\343\201\226\343\201\213\343\202\212");
                    const u32 res_109 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x58u));
                    if (res_109 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                            rodataStr<0x100db598u>("\347\247\273\345\213\225");
                        const u32 res_110 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
                        if (res_110 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x64u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x60u) =
                                rodataStr<0x100db5a0u>("\350\277\221\343\201\245\343\201\215");
                            const u32 res_111 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
                            if (res_111 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x68u) =
                                    rodataStr<0x100db5b8u>(
                                        "\351\201\240\343\201\226\343\201\213\343\202\212");
                                const u32 res_112 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u));
                                if (res_112 == 0u) {
                                    return;
                                } else {
                                    botw::abi::call<void>(
                                        0x02546388u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                                    fieldAt<be<u16>>(local_buf.ptr(), 0x18u) = static_cast<u16>(0u);
                                    fieldAt<be<u16>>(local_buf.ptr(), 0x1au) =
                                        static_cast<u16>(0xffffffffu);
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x25475b8u;
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                        rodataStr<0x100db5acu>("TargetPos");
                                    void* loop_ptr_113 = child_1;
                                    u32 loop_exit_127 = 0u;
                                    while (true) {
                                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_113, 0xbu)) >>
                                              7u) &
                                             0x1u) == 0u) {
                                            botw::abi::call<void>(
                                                0x025475b8u,
                                                (reinterpret_cast<u8*>(loop_ptr_113) + 0x4u),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                                            if (((static_cast<u32>(
                                                      fieldAt<u8>(loop_ptr_113, 0xbu)) >>
                                                  4u) &
                                                 0x1u) == 0u) {
                                                loop_exit_127 = 2u;
                                                break;
                                            } else {
                                                auto* child_128 =
                                                    reinterpret_cast<const ksys::act::ai::Ai*>(
                                                        loop_ptr_113)
                                                        ->vcallGetCurrentChild();
                                                if (child_128 != nullptr) {
                                                    loop_ptr_113 = child_128;
                                                    continue;
                                                } else {
                                                    loop_ptr_113 = child_128;
                                                    loop_exit_127 = 2u;
                                                    break;
                                                }
                                            }
                                        } else {
                                            loop_exit_127 = 1u;
                                            break;
                                        }
                                    }
                                    if (loop_exit_127 == 1u) {
                                        const u32 res_129 =
                                            virtualCall<u32>(loop_ptr_113, 0xcu, 23u);
                                        if (static_cast<s32>(res_129) <= 0) {
                                            return;
                                        } else {
                                            u32 loop_val_130 = 0u;
                                            u32 loop_val_131 = res_129;
                                            while (true) {
                                                const u32 res_132 = virtualCall<u32>(
                                                    loop_ptr_113, 0xcu, 29u, loop_val_130);
                                                const u32 tmp_133 = static_cast<u32>(
                                                    fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                                                const u32 tmp_134 = static_cast<u32>(
                                                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_133;
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_134;
                                                botw::abi::call<void>(
                                                    0x02547778u, res_132,
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                     0x3cu),
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                     0x28u));
                                                if ((loop_val_131 + 0xffffffffu) != 0u) {
                                                    loop_val_130 = (loop_val_130 + 0x1u);
                                                    loop_val_131 = (loop_val_131 + 0xffffffffu);
                                                    continue;
                                                } else {
                                                    loop_val_130 = (loop_val_130 + 0x1u);
                                                    loop_val_131 = (loop_val_131 + 0xffffffffu);
                                                    break;
                                                }
                                            }
                                            return;
                                        }
                                    } else {
                                        return;
                                    }
                                }
                            } else {
                                virtualCall<void>(self, 0xcu, 33u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                                fieldAt<be<u16>>(local_buf.ptr(), 0x10u) = static_cast<u16>(0u);
                                fieldAt<be<u16>>(local_buf.ptr(), 0x12u) =
                                    static_cast<u16>(0xffffffffu);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x25475b8u;
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                    rodataStr<0x100db5acu>("TargetPos");
                                void* loop_ptr_135 = child_1;
                                u32 loop_exit_151 = 0u;
                                while (true) {
                                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_135, 0xbu)) >> 7u) &
                                         0x1u) == 0u) {
                                        botw::abi::call<void>(
                                            0x025475b8u,
                                            (reinterpret_cast<u8*>(loop_ptr_135) + 0x4u),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                            local_buf.ptr());
                                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_135, 0xbu)) >>
                                              4u) &
                                             0x1u) == 0u) {
                                            loop_exit_151 = 3u;
                                            break;
                                        } else {
                                            auto* child_152 =
                                                reinterpret_cast<const ksys::act::ai::Ai*>(
                                                    loop_ptr_135)
                                                    ->vcallGetCurrentChild();
                                            if (child_152 != nullptr) {
                                                loop_ptr_135 = child_152;
                                                continue;
                                            } else {
                                                loop_ptr_135 = child_152;
                                                loop_exit_151 = 2u;
                                                break;
                                            }
                                        }
                                    } else {
                                        loop_exit_151 = 1u;
                                        break;
                                    }
                                }
                                if (loop_exit_151 == 1u) {
                                    const u32 res_153 = virtualCall<u32>(loop_ptr_135, 0xcu, 23u);
                                    if (static_cast<s32>(res_153) <= 0) {
                                        return;
                                    } else {
                                        u32 loop_val_154 = res_153;
                                        u32 loop_val_155 = 0u;
                                        while (true) {
                                            const u32 res_156 = virtualCall<u32>(
                                                loop_ptr_135, 0xcu, 29u, loop_val_155,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    rawPtr(fieldAt<gptr<void>>(loop_ptr_135, 0xcu)),
                                                    0xf4u)));
                                            const u32 tmp_157 = static_cast<u32>(
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                                            const u32 tmp_158 = static_cast<u32>(
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_157;
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_158;
                                            botw::abi::call<void>(
                                                0x02547778u, res_156,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                local_buf.ptr(),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                            if ((loop_val_154 + 0xffffffffu) != 0u) {
                                                loop_val_154 = (loop_val_154 + 0xffffffffu);
                                                loop_val_155 = (loop_val_155 + 0x1u);
                                                continue;
                                            } else {
                                                loop_val_154 = (loop_val_154 + 0xffffffffu);
                                                loop_val_155 = (loop_val_155 + 0x1u);
                                                break;
                                            }
                                        }
                                        return;
                                    }
                                } else if (loop_exit_151 == 2u) {
                                    return;
                                } else {
                                    return;
                                }
                            }
                        } else {
                            botw::abi::call<void>(0x02546b58u, self);
                            const f32 fres_160 = virtualCall<f32>(self, 0xcu, 36u);
                            virtualCall<void>(
                                self, 0xcu, 37u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))),
                                static_cast<f32>(fres_160));
                            virtualCall<void>(
                                self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                rawPtr(fieldAt<gptr<void>>(self, 0xcu)),
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x124u)));
                            return;
                        }
                    } else {
                        const u32 res_161 = botw::abi::call<u32>(0x025460f0u, self);
                        if (res_161 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                                rodataStr<0x100db598u>("\347\247\273\345\213\225");
                            const u32 res_162 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
                            if (res_162 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x64u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x60u) =
                                    rodataStr<0x100db5a0u>("\350\277\221\343\201\245\343\201\215");
                                const u32 res_163 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
                                if (res_163 == 0u) {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x68u) =
                                        rodataStr<0x100db5b8u>(
                                            "\351\201\240\343\201\226\343\201\213\343\202\212");
                                    const u32 res_164 = botw::abi::call<u32>(
                                        0x037b82e8u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u));
                                    if (res_164 == 0u) {
                                        return;
                                    } else {
                                        botw::abi::call<void>(
                                            0x02546388u, self,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                                        fieldAt<be<u16>>(local_buf.ptr(), 0x18u) =
                                            static_cast<u16>(0u);
                                        fieldAt<be<u16>>(local_buf.ptr(), 0x1au) =
                                            static_cast<u16>(0xffffffffu);
                                        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x25475b8u;
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                            rodataStr<0x10263910u>("");
                                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                            rodataStr<0x100db5acu>("TargetPos");
                                        void* loop_ptr_165 = child_1;
                                        u32 loop_exit_179 = 0u;
                                        while (true) {
                                            if (((static_cast<u32>(
                                                      fieldAt<u8>(loop_ptr_165, 0xbu)) >>
                                                  7u) &
                                                 0x1u) == 0u) {
                                                botw::abi::call<void>(
                                                    0x025475b8u,
                                                    (reinterpret_cast<u8*>(loop_ptr_165) + 0x4u),
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                     0x3cu),
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                     0x8u));
                                                if (((static_cast<u32>(
                                                          fieldAt<u8>(loop_ptr_165, 0xbu)) >>
                                                      4u) &
                                                     0x1u) == 0u) {
                                                    loop_exit_179 = 2u;
                                                    break;
                                                } else {
                                                    auto* child_180 =
                                                        reinterpret_cast<const ksys::act::ai::Ai*>(
                                                            loop_ptr_165)
                                                            ->vcallGetCurrentChild();
                                                    if (child_180 != nullptr) {
                                                        loop_ptr_165 = child_180;
                                                        continue;
                                                    } else {
                                                        loop_ptr_165 = child_180;
                                                        loop_exit_179 = 2u;
                                                        break;
                                                    }
                                                }
                                            } else {
                                                loop_exit_179 = 1u;
                                                break;
                                            }
                                        }
                                        if (loop_exit_179 == 1u) {
                                            const u32 res_181 =
                                                virtualCall<u32>(loop_ptr_165, 0xcu, 23u);
                                            if (static_cast<s32>(res_181) <= 0) {
                                                return;
                                            } else {
                                                u32 loop_val_182 = 0u;
                                                u32 loop_val_183 = res_181;
                                                while (true) {
                                                    const u32 res_184 = virtualCall<u32>(
                                                        loop_ptr_165, 0xcu, 29u, loop_val_182);
                                                    const u32 tmp_185 = static_cast<u32>(
                                                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                                                    const u32 tmp_186 = static_cast<u32>(
                                                        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                                                    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
                                                        tmp_185;
                                                    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) =
                                                        tmp_186;
                                                    botw::abi::call<void>(
                                                        0x02547778u, res_184,
                                                        (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                         0x3cu),
                                                        (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                         0x8u),
                                                        (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                         0x28u));
                                                    if ((loop_val_183 + 0xffffffffu) != 0u) {
                                                        loop_val_182 = (loop_val_182 + 0x1u);
                                                        loop_val_183 = (loop_val_183 + 0xffffffffu);
                                                        continue;
                                                    } else {
                                                        loop_val_182 = (loop_val_182 + 0x1u);
                                                        loop_val_183 = (loop_val_183 + 0xffffffffu);
                                                        break;
                                                    }
                                                }
                                                return;
                                            }
                                        } else {
                                            return;
                                        }
                                    }
                                } else {
                                    virtualCall<void>(
                                        self, 0xcu, 33u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                                    fieldAt<be<u16>>(local_buf.ptr(), 0x10u) = static_cast<u16>(0u);
                                    fieldAt<be<u16>>(local_buf.ptr(), 0x12u) =
                                        static_cast<u16>(0xffffffffu);
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x25475b8u;
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                        rodataStr<0x100db5acu>("TargetPos");
                                    void* loop_ptr_187 = child_1;
                                    u32 loop_exit_203 = 0u;
                                    while (true) {
                                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_187, 0xbu)) >>
                                              7u) &
                                             0x1u) == 0u) {
                                            botw::abi::call<void>(
                                                0x025475b8u,
                                                (reinterpret_cast<u8*>(loop_ptr_187) + 0x4u),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                local_buf.ptr());
                                            if (((static_cast<u32>(
                                                      fieldAt<u8>(loop_ptr_187, 0xbu)) >>
                                                  4u) &
                                                 0x1u) == 0u) {
                                                loop_exit_203 = 3u;
                                                break;
                                            } else {
                                                auto* child_204 =
                                                    reinterpret_cast<const ksys::act::ai::Ai*>(
                                                        loop_ptr_187)
                                                        ->vcallGetCurrentChild();
                                                if (child_204 != nullptr) {
                                                    loop_ptr_187 = child_204;
                                                    continue;
                                                } else {
                                                    loop_ptr_187 = child_204;
                                                    loop_exit_203 = 2u;
                                                    break;
                                                }
                                            }
                                        } else {
                                            loop_exit_203 = 1u;
                                            break;
                                        }
                                    }
                                    if (loop_exit_203 == 1u) {
                                        const u32 res_205 =
                                            virtualCall<u32>(loop_ptr_187, 0xcu, 23u);
                                        if (static_cast<s32>(res_205) <= 0) {
                                            return;
                                        } else {
                                            u32 loop_val_206 = res_205;
                                            u32 loop_val_207 = 0u;
                                            while (true) {
                                                const u32 res_208 = virtualCall<u32>(
                                                    loop_ptr_187, 0xcu, 29u, loop_val_207,
                                                    static_cast<u32>(
                                                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                                                             loop_ptr_187, 0xcu)),
                                                                         0xf4u)));
                                                const u32 tmp_209 = static_cast<u32>(
                                                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                                                const u32 tmp_210 = static_cast<u32>(
                                                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_209;
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_210;
                                                botw::abi::call<void>(
                                                    0x02547778u, res_208,
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                     0x30u),
                                                    local_buf.ptr(),
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                     0x20u));
                                                if ((loop_val_206 + 0xffffffffu) != 0u) {
                                                    loop_val_206 = (loop_val_206 + 0xffffffffu);
                                                    loop_val_207 = (loop_val_207 + 0x1u);
                                                    continue;
                                                } else {
                                                    loop_val_206 = (loop_val_206 + 0xffffffffu);
                                                    loop_val_207 = (loop_val_207 + 0x1u);
                                                    break;
                                                }
                                            }
                                            return;
                                        }
                                    } else if (loop_exit_203 == 2u) {
                                        return;
                                    } else {
                                        return;
                                    }
                                }
                            } else {
                                botw::abi::call<void>(0x02546b58u, self);
                                const f32 fres_212 = virtualCall<f32>(self, 0xcu, 36u);
                                virtualCall<void>(self, 0xcu, 37u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                                  static_cast<f32>(static_cast<f32>(
                                                      fieldAt<be<f32>>(self, 0x30u))),
                                                  static_cast<f32>(fres_212));
                                virtualCall<void>(
                                    self, 0xcu, 35u,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                    rawPtr(fieldAt<gptr<void>>(self, 0xcu)),
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x124u)));
                                return;
                            }
                        } else {
                            botw::abi::call<void>(0x02546c10u, self, 0u);
                            return;
                        }
                    }
                } else {
                    const u32 res_213 = botw::abi::call<u32>(0x025460f0u, self);
                    if (static_cast<s32>(res_213) == 2) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                            rodataStr<0x100db598u>("\347\247\273\345\213\225");
                        const u32 res_214 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
                        if (res_214 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x64u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x60u) =
                                rodataStr<0x100db5a0u>("\350\277\221\343\201\245\343\201\215");
                            const u32 res_215 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
                            if (res_215 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x68u) =
                                    rodataStr<0x100db5b8u>(
                                        "\351\201\240\343\201\226\343\201\213\343\202\212");
                                const u32 res_216 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u));
                                if (res_216 == 0u) {
                                    return;
                                } else {
                                    botw::abi::call<void>(
                                        0x02546388u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                                    fieldAt<be<u16>>(local_buf.ptr(), 0x18u) = static_cast<u16>(0u);
                                    fieldAt<be<u16>>(local_buf.ptr(), 0x1au) =
                                        static_cast<u16>(0xffffffffu);
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x25475b8u;
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                                        rodataStr<0x100db5acu>("TargetPos");
                                    void* loop_ptr_217 = child_1;
                                    u32 loop_exit_231 = 0u;
                                    while (true) {
                                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_217, 0xbu)) >>
                                              7u) &
                                             0x1u) == 0u) {
                                            botw::abi::call<void>(
                                                0x025475b8u,
                                                (reinterpret_cast<u8*>(loop_ptr_217) + 0x4u),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                                            if (((static_cast<u32>(
                                                      fieldAt<u8>(loop_ptr_217, 0xbu)) >>
                                                  4u) &
                                                 0x1u) == 0u) {
                                                loop_exit_231 = 2u;
                                                break;
                                            } else {
                                                auto* child_232 =
                                                    reinterpret_cast<const ksys::act::ai::Ai*>(
                                                        loop_ptr_217)
                                                        ->vcallGetCurrentChild();
                                                if (child_232 != nullptr) {
                                                    loop_ptr_217 = child_232;
                                                    continue;
                                                } else {
                                                    loop_ptr_217 = child_232;
                                                    loop_exit_231 = 2u;
                                                    break;
                                                }
                                            }
                                        } else {
                                            loop_exit_231 = 1u;
                                            break;
                                        }
                                    }
                                    if (loop_exit_231 == 1u) {
                                        const u32 res_233 =
                                            virtualCall<u32>(loop_ptr_217, 0xcu, 23u);
                                        if (static_cast<s32>(res_233) <= 0) {
                                            return;
                                        } else {
                                            u32 loop_val_234 = 0u;
                                            u32 loop_val_235 = res_233;
                                            while (true) {
                                                const u32 res_236 = virtualCall<u32>(
                                                    loop_ptr_217, 0xcu, 29u, loop_val_234);
                                                const u32 tmp_237 = static_cast<u32>(
                                                    fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                                                const u32 tmp_238 = static_cast<u32>(
                                                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_237;
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_238;
                                                botw::abi::call<void>(
                                                    0x02547778u, res_236,
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                     0x3cu),
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                                    (reinterpret_cast<u8*>(local_buf.ptr()) +
                                                     0x28u));
                                                if ((loop_val_235 + 0xffffffffu) != 0u) {
                                                    loop_val_234 = (loop_val_234 + 0x1u);
                                                    loop_val_235 = (loop_val_235 + 0xffffffffu);
                                                    continue;
                                                } else {
                                                    loop_val_234 = (loop_val_234 + 0x1u);
                                                    loop_val_235 = (loop_val_235 + 0xffffffffu);
                                                    break;
                                                }
                                            }
                                            return;
                                        }
                                    } else {
                                        return;
                                    }
                                }
                            } else {
                                virtualCall<void>(self, 0xcu, 33u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                                fieldAt<be<u16>>(local_buf.ptr(), 0x10u) = static_cast<u16>(0u);
                                fieldAt<be<u16>>(local_buf.ptr(), 0x12u) =
                                    static_cast<u16>(0xffffffffu);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x25475b8u;
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                    rodataStr<0x100db5acu>("TargetPos");
                                void* loop_ptr_239 = child_1;
                                u32 loop_exit_255 = 0u;
                                while (true) {
                                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_239, 0xbu)) >> 7u) &
                                         0x1u) == 0u) {
                                        botw::abi::call<void>(
                                            0x025475b8u,
                                            (reinterpret_cast<u8*>(loop_ptr_239) + 0x4u),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                            local_buf.ptr());
                                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_239, 0xbu)) >>
                                              4u) &
                                             0x1u) == 0u) {
                                            loop_exit_255 = 3u;
                                            break;
                                        } else {
                                            auto* child_256 =
                                                reinterpret_cast<const ksys::act::ai::Ai*>(
                                                    loop_ptr_239)
                                                    ->vcallGetCurrentChild();
                                            if (child_256 != nullptr) {
                                                loop_ptr_239 = child_256;
                                                continue;
                                            } else {
                                                loop_ptr_239 = child_256;
                                                loop_exit_255 = 2u;
                                                break;
                                            }
                                        }
                                    } else {
                                        loop_exit_255 = 1u;
                                        break;
                                    }
                                }
                                if (loop_exit_255 == 1u) {
                                    const u32 res_257 = virtualCall<u32>(loop_ptr_239, 0xcu, 23u);
                                    if (static_cast<s32>(res_257) <= 0) {
                                        return;
                                    } else {
                                        u32 loop_val_258 = res_257;
                                        u32 loop_val_259 = 0u;
                                        while (true) {
                                            const u32 res_260 = virtualCall<u32>(
                                                loop_ptr_239, 0xcu, 29u, loop_val_259,
                                                static_cast<u32>(fieldAt<be<u32>>(
                                                    rawPtr(fieldAt<gptr<void>>(loop_ptr_239, 0xcu)),
                                                    0xf4u)));
                                            const u32 tmp_261 = static_cast<u32>(
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                                            const u32 tmp_262 = static_cast<u32>(
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_261;
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_262;
                                            botw::abi::call<void>(
                                                0x02547778u, res_260,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                local_buf.ptr(),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                            if ((loop_val_258 + 0xffffffffu) != 0u) {
                                                loop_val_258 = (loop_val_258 + 0xffffffffu);
                                                loop_val_259 = (loop_val_259 + 0x1u);
                                                continue;
                                            } else {
                                                loop_val_258 = (loop_val_258 + 0xffffffffu);
                                                loop_val_259 = (loop_val_259 + 0x1u);
                                                break;
                                            }
                                        }
                                        return;
                                    }
                                } else if (loop_exit_255 == 2u) {
                                    return;
                                } else {
                                    return;
                                }
                            }
                        } else {
                            botw::abi::call<void>(0x02546b58u, self);
                            const f32 fres_264 = virtualCall<f32>(self, 0xcu, 36u);
                            virtualCall<void>(
                                self, 0xcu, 37u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))),
                                static_cast<f32>(fres_264));
                            virtualCall<void>(
                                self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                rawPtr(fieldAt<gptr<void>>(self, 0xcu)),
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x124u)));
                            return;
                        }
                    } else {
                        botw::abi::call<void>(0x02546c10u, self, 0u);
                        return;
                    }
                }
            }
        } else {
            const bool flag_265 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_265) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            } else {
                botw::abi::call<void>(0x02546c10u, self, 0u);
            }
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4cu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                rodataStr<0x100db598u>("\347\247\273\345\213\225");
            const u32 res_266 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
            if (res_266 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x64u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x60u) =
                    rodataStr<0x100db5a0u>("\350\277\221\343\201\245\343\201\215");
                const u32 res_267 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
                if (res_267 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x68u) =
                        rodataStr<0x100db5b8u>("\351\201\240\343\201\226\343\201\213\343\202\212");
                    const u32 res_268 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u));
                    if (res_268 == 0u) {
                        return;
                    } else {
                        botw::abi::call<void>(0x02546388u, self,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                        fieldAt<be<u16>>(local_buf.ptr(), 0x18u) = static_cast<u16>(0u);
                        fieldAt<be<u16>>(local_buf.ptr(), 0x1au) = static_cast<u16>(0xffffffffu);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x25475b8u;
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                            rodataStr<0x100db5acu>("TargetPos");
                        void* loop_ptr_269 = child_1;
                        u32 loop_exit_283 = 0u;
                        while (true) {
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_269, 0xbu)) >> 7u) &
                                 0x1u) == 0u) {
                                botw::abi::call<void>(
                                    0x025475b8u, (reinterpret_cast<u8*>(loop_ptr_269) + 0x4u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_269, 0xbu)) >> 4u) &
                                     0x1u) == 0u) {
                                    loop_exit_283 = 2u;
                                    break;
                                } else {
                                    auto* child_284 =
                                        reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_269)
                                            ->vcallGetCurrentChild();
                                    if (child_284 != nullptr) {
                                        loop_ptr_269 = child_284;
                                        continue;
                                    } else {
                                        loop_ptr_269 = child_284;
                                        loop_exit_283 = 2u;
                                        break;
                                    }
                                }
                            } else {
                                loop_exit_283 = 1u;
                                break;
                            }
                        }
                        if (loop_exit_283 == 1u) {
                            const u32 res_285 = virtualCall<u32>(loop_ptr_269, 0xcu, 23u);
                            if (static_cast<s32>(res_285) <= 0) {
                                return;
                            } else {
                                u32 loop_val_286 = 0u;
                                u32 loop_val_287 = res_285;
                                while (true) {
                                    const u32 res_288 =
                                        virtualCall<u32>(loop_ptr_269, 0xcu, 29u, loop_val_286);
                                    const u32 tmp_289 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                                    const u32 tmp_290 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_289;
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_290;
                                    botw::abi::call<void>(
                                        0x02547778u, res_288,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                                    if ((loop_val_287 + 0xffffffffu) != 0u) {
                                        loop_val_286 = (loop_val_286 + 0x1u);
                                        loop_val_287 = (loop_val_287 + 0xffffffffu);
                                        continue;
                                    } else {
                                        loop_val_286 = (loop_val_286 + 0x1u);
                                        loop_val_287 = (loop_val_287 + 0xffffffffu);
                                        break;
                                    }
                                }
                                return;
                            }
                        } else {
                            return;
                        }
                    }
                } else {
                    virtualCall<void>(self, 0xcu, 33u,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                    fieldAt<be<u16>>(local_buf.ptr(), 0x10u) = static_cast<u16>(0u);
                    fieldAt<be<u16>>(local_buf.ptr(), 0x12u) = static_cast<u16>(0xffffffffu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x25475b8u;
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x100db5acu>("TargetPos");
                    void* loop_ptr_291 = child_1;
                    u32 loop_exit_307 = 0u;
                    while (true) {
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_291, 0xbu)) >> 7u) & 0x1u) ==
                            0u) {
                            botw::abi::call<void>(
                                0x025475b8u, (reinterpret_cast<u8*>(loop_ptr_291) + 0x4u),
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), local_buf.ptr());
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_291, 0xbu)) >> 4u) &
                                 0x1u) == 0u) {
                                loop_exit_307 = 3u;
                                break;
                            } else {
                                auto* child_308 =
                                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_291)
                                        ->vcallGetCurrentChild();
                                if (child_308 != nullptr) {
                                    loop_ptr_291 = child_308;
                                    continue;
                                } else {
                                    loop_ptr_291 = child_308;
                                    loop_exit_307 = 2u;
                                    break;
                                }
                            }
                        } else {
                            loop_exit_307 = 1u;
                            break;
                        }
                    }
                    if (loop_exit_307 == 1u) {
                        const u32 res_309 = virtualCall<u32>(loop_ptr_291, 0xcu, 23u);
                        if (static_cast<s32>(res_309) <= 0) {
                            return;
                        } else {
                            u32 loop_val_310 = res_309;
                            u32 loop_val_311 = 0u;
                            while (true) {
                                const u32 res_312 = virtualCall<u32>(
                                    loop_ptr_291, 0xcu, 29u, loop_val_311,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(loop_ptr_291, 0xcu)), 0xf4u)));
                                const u32 tmp_313 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                                const u32 tmp_314 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_313;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_314;
                                botw::abi::call<void>(
                                    0x02547778u, res_312,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    local_buf.ptr(),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                                if ((loop_val_310 + 0xffffffffu) != 0u) {
                                    loop_val_310 = (loop_val_310 + 0xffffffffu);
                                    loop_val_311 = (loop_val_311 + 0x1u);
                                    continue;
                                } else {
                                    loop_val_310 = (loop_val_310 + 0xffffffffu);
                                    loop_val_311 = (loop_val_311 + 0x1u);
                                    break;
                                }
                            }
                            return;
                        }
                    } else if (loop_exit_307 == 2u) {
                        return;
                    } else {
                        return;
                    }
                }
            } else {
                botw::abi::call<void>(0x02546b58u, self);
                const f32 fres_316 = virtualCall<f32>(self, 0xcu, 36u);
                virtualCall<void>(self, 0xcu, 37u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))),
                                  static_cast<f32>(fres_316));
                virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  rawPtr(fieldAt<gptr<void>>(self, 0xcu)),
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0xcu)), 0x124u)));
                return;
            }
        }
    }
}

void helper_ai_0271d8fc(void* self) {
    botw::GuestLocal<LocalStorage<0x54u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    if (child_1 != nullptr) {
        botw::abi::call<void>(0x0271d688u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011d21cu>("TargetPos");
        fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x271e638u;
        fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
        void* loop_ptr_2 = child_1;
        u32 loop_exit_18 = 0u;
        while (true) {
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_2, 0xbu)) >> 7u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x0271e638u, (reinterpret_cast<u8*>(loop_ptr_2) + 0x4u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      local_buf.ptr());
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_2, 0xbu)) >> 4u) & 0x1u) == 0u) {
                    loop_exit_18 = 2u;
                    break;
                } else {
                    auto* child_19 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_2)
                                         ->vcallGetCurrentChild();
                    if (child_19 != nullptr) {
                        loop_ptr_2 = child_19;
                        continue;
                    } else {
                        loop_ptr_2 = child_19;
                        loop_exit_18 = 2u;
                        break;
                    }
                }
            } else {
                loop_exit_18 = 1u;
                break;
            }
        }
        if (loop_exit_18 == 1u) {
            const u32 res_20 = virtualCall<u32>(loop_ptr_2, 0xcu, 23u);
            if (static_cast<s32>(res_20) <= 0) {
                const bool flag_21 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (flag_21) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x40u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x3cu) =
                        rodataStr<0x1011d204u>("\346\210\246\351\227\230");
                    const u32 res_22 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                    if (res_22 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x44u) = rodataStr<0x1011d20cu>(
                            "\343\203\257\343\203\274\343\203\227\347\247\273\345\213\225");
                        const u32 res_23 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
                        if (res_23 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x50u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = 0x1011d228u;
                            const u32 res_24 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu));
                            if (res_24 == 0u) {
                                return;
                            } else {
                                auto* tmp_25 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
                                    static_cast<f32>(ftmp_26);
                                const f32 ftmp_28 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_25, 0x214u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                                    static_cast<f32>(ftmp_28);
                                const f32 ftmp_30 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_25, 0x224u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
                                    static_cast<f32>(ftmp_30);
                                const f32 fres_32 = botw::abi::call<f32>(
                                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                if (static_cast<f64>(fres_32) <
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))) {
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            }
                        } else {
                            const bool flag_33 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                            if (flag_33) {
                                auto* tmp_34 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                    static_cast<f32>(ftmp_35);
                                const f32 ftmp_37 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_34, 0x214u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                    static_cast<f32>(ftmp_37);
                                const f32 ftmp_39 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_34, 0x224u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                    static_cast<f32>(ftmp_39);
                                const f32 fres_41 = botw::abi::call<f32>(
                                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                if (static_cast<f64>(fres_41) <
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                    auto* tmp_43 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                    fieldAt<be<u32>>(self, 0x38u) = 0u;
                                    const u32 res_46 = botw::abi::call<u32>(
                                        0x030c499cu,
                                        static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                    const u32 tmp_47 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                         static_cast<u32>(
                                             (static_cast<u64>(res_46) *
                                              static_cast<u64>((
                                                  static_cast<u32>(fieldAt<be<u32>>(tmp_43, 0x0u)) +
                                                  0x1u))) >>
                                             32));
                                    fieldAt<be<u32>>(self, 0x34u) = tmp_47;
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            } else {
                                const bool flag_50 = aiIsChildFailed(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                                if (!flag_50) {
                                    return;
                                } else {
                                    auto* tmp_51 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    const f32 ftmp_52 = static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                        static_cast<f32>(ftmp_52);
                                    const f32 ftmp_54 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_51, 0x214u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                        static_cast<f32>(ftmp_54);
                                    const f32 ftmp_56 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_51, 0x224u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                        static_cast<f32>(ftmp_56);
                                    const f32 fres_58 = botw::abi::call<f32>(
                                        0x03c6fd44u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                    if (static_cast<f64>(fres_58) <
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                        auto* tmp_60 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                        fieldAt<be<u32>>(self, 0x38u) = 0u;
                                        const u32 res_63 = botw::abi::call<u32>(
                                            0x030c499cu,
                                            static_cast<u32>(
                                                botw::global_at<be<u32>, 0x1046c948u>()));
                                        const u32 tmp_64 =
                                            (static_cast<u32>(fieldAt<be<u32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                             static_cast<u32>(
                                                 (static_cast<u64>(res_63) *
                                                  static_cast<u64>(
                                                      (static_cast<u32>(
                                                           fieldAt<be<u32>>(tmp_60, 0x0u)) +
                                                       0x1u))) >>
                                                 32));
                                        fieldAt<be<u32>>(self, 0x34u) = tmp_64;
                                        botw::abi::call<void>(0x0271d5d8u, self);
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 39u);
                                        return;
                                    }
                                }
                            }
                        }
                    } else {
                        const u32 res_67 = virtualCall<u32>(self, 0xcu, 35u);
                        if (res_67 != 0u) {
                            virtualCall<void>(self, 0xcu, 39u);
                            return;
                        } else {
                            auto* child_68 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                 ->vcallGetCurrentChild();
                            const bool flag_69 = aiIsChildFailed(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_68));
                            if (!flag_69) {
                                botw::abi::call<void>(0x0271d5d8u, self);
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 39u);
                                return;
                            }
                        }
                    }
                } else {
                    const bool flag_70 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (!flag_70) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x40u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x3cu) =
                            rodataStr<0x1011d204u>("\346\210\246\351\227\230");
                        const u32 res_71 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                        if (res_71 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x44u) =
                                rodataStr<0x1011d20cu>(
                                    "\343\203\257\343\203\274\343\203\227\347\247\273\345\213\225");
                            const u32 res_72 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
                            if (res_72 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x50u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = 0x1011d228u;
                                const u32 res_73 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu));
                                if (res_73 == 0u) {
                                    return;
                                } else {
                                    auto* tmp_74 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    const f32 ftmp_75 = static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
                                        static_cast<f32>(ftmp_75);
                                    const f32 ftmp_77 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_74, 0x214u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                                        static_cast<f32>(ftmp_77);
                                    const f32 ftmp_79 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_74, 0x224u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
                                        static_cast<f32>(ftmp_79);
                                    const f32 fres_81 = botw::abi::call<f32>(
                                        0x03c6fd44u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                    if (static_cast<f64>(fres_81) <
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))) {
                                        botw::abi::call<void>(0x0271d5d8u, self);
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 39u);
                                        return;
                                    }
                                }
                            } else {
                                const bool flag_82 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                                if (flag_82) {
                                    auto* tmp_83 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    const f32 ftmp_84 = static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                        static_cast<f32>(ftmp_84);
                                    const f32 ftmp_86 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_83, 0x214u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                        static_cast<f32>(ftmp_86);
                                    const f32 ftmp_88 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_83, 0x224u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                        static_cast<f32>(ftmp_88);
                                    const f32 fres_90 = botw::abi::call<f32>(
                                        0x03c6fd44u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                    if (static_cast<f64>(fres_90) <
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                        auto* tmp_92 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                        fieldAt<be<u32>>(self, 0x38u) = 0u;
                                        const u32 res_95 = botw::abi::call<u32>(
                                            0x030c499cu,
                                            static_cast<u32>(
                                                botw::global_at<be<u32>, 0x1046c948u>()));
                                        const u32 tmp_96 =
                                            (static_cast<u32>(fieldAt<be<u32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                             static_cast<u32>(
                                                 (static_cast<u64>(res_95) *
                                                  static_cast<u64>(
                                                      (static_cast<u32>(
                                                           fieldAt<be<u32>>(tmp_92, 0x0u)) +
                                                       0x1u))) >>
                                                 32));
                                        fieldAt<be<u32>>(self, 0x34u) = tmp_96;
                                        botw::abi::call<void>(0x0271d5d8u, self);
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 39u);
                                        return;
                                    }
                                } else {
                                    const bool flag_99 = aiIsChildFailed(
                                        reinterpret_cast<const ksys::act::ai::ActionBase*>(
                                            child_1));
                                    if (!flag_99) {
                                        return;
                                    } else {
                                        auto* tmp_100 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        const f32 ftmp_101 = static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                            static_cast<f32>(ftmp_101);
                                        const f32 ftmp_103 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_100, 0x214u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                            static_cast<f32>(ftmp_103);
                                        const f32 ftmp_105 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_100, 0x224u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                            static_cast<f32>(ftmp_105);
                                        const f32 fres_107 = botw::abi::call<f32>(
                                            0x03c6fd44u,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                        if (static_cast<f64>(fres_107) <
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                            auto* tmp_109 =
                                                rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                            fieldAt<be<u32>>(self, 0x38u) = 0u;
                                            const u32 res_112 = botw::abi::call<u32>(
                                                0x030c499cu,
                                                static_cast<u32>(
                                                    botw::global_at<be<u32>, 0x1046c948u>()));
                                            const u32 tmp_113 =
                                                (static_cast<u32>(fieldAt<be<u32>>(
                                                     rawPtr(fieldAt<gptr<void>>(self, 0x20u)),
                                                     0x0u)) +
                                                 static_cast<u32>(
                                                     (static_cast<u64>(res_112) *
                                                      static_cast<u64>(
                                                          (static_cast<u32>(
                                                               fieldAt<be<u32>>(tmp_109, 0x0u)) +
                                                           0x1u))) >>
                                                     32));
                                            fieldAt<be<u32>>(self, 0x34u) = tmp_113;
                                            botw::abi::call<void>(0x0271d5d8u, self);
                                            return;
                                        } else {
                                            virtualCall<void>(self, 0xcu, 39u);
                                            return;
                                        }
                                    }
                                }
                            }
                        } else {
                            const u32 res_116 = virtualCall<u32>(self, 0xcu, 35u);
                            if (res_116 != 0u) {
                                virtualCall<void>(self, 0xcu, 39u);
                                return;
                            } else {
                                auto* child_117 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                      ->vcallGetCurrentChild();
                                const bool flag_118 = aiIsChildFailed(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_117));
                                if (!flag_118) {
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            }
                        }
                    }
                }
            } else {
                u32 loop_val_119 = 0u;
                u32 loop_val_120 = res_20;
                while (true) {
                    const u32 res_135 = virtualCall<u32>(loop_ptr_2, 0xcu, 29u, loop_val_119);
                    const u32 tmp_136 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    const u32 tmp_137 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_136;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_137;
                    botw::abi::call<void>(
                        0x0271e988u, res_135, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                        local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if ((loop_val_120 + 0xffffffffu) != 0u) {
                        loop_val_119 = (loop_val_119 + 0x1u);
                        loop_val_120 = (loop_val_120 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_119 = (loop_val_119 + 0x1u);
                        loop_val_120 = (loop_val_120 + 0xffffffffu);
                        break;
                    }
                }
                const bool flag_138 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (flag_138) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x40u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x3cu) =
                        rodataStr<0x1011d204u>("\346\210\246\351\227\230");
                    const u32 res_139 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                    if (res_139 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x44u) = rodataStr<0x1011d20cu>(
                            "\343\203\257\343\203\274\343\203\227\347\247\273\345\213\225");
                        const u32 res_140 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
                        if (res_140 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x50u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = 0x1011d228u;
                            const u32 res_141 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu));
                            if (res_141 == 0u) {
                                return;
                            } else {
                                auto* tmp_142 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                const f32 ftmp_143 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
                                    static_cast<f32>(ftmp_143);
                                const f32 ftmp_145 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_142, 0x214u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                                    static_cast<f32>(ftmp_145);
                                const f32 ftmp_147 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_142, 0x224u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
                                    static_cast<f32>(ftmp_147);
                                const f32 fres_149 = botw::abi::call<f32>(
                                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                if (static_cast<f64>(fres_149) <
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))) {
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            }
                        } else {
                            const bool flag_150 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                            if (flag_150) {
                                auto* tmp_151 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                const f32 ftmp_152 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                    static_cast<f32>(ftmp_152);
                                const f32 ftmp_154 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_151, 0x214u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                    static_cast<f32>(ftmp_154);
                                const f32 ftmp_156 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_151, 0x224u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                    static_cast<f32>(ftmp_156);
                                const f32 fres_158 = botw::abi::call<f32>(
                                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                if (static_cast<f64>(fres_158) <
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                    auto* tmp_160 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                    fieldAt<be<u32>>(self, 0x38u) = 0u;
                                    const u32 res_163 = botw::abi::call<u32>(
                                        0x030c499cu,
                                        static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                    const u32 tmp_164 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                         static_cast<u32>(
                                             (static_cast<u64>(res_163) *
                                              static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(
                                                                    tmp_160, 0x0u)) +
                                                                0x1u))) >>
                                             32));
                                    fieldAt<be<u32>>(self, 0x34u) = tmp_164;
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            } else {
                                const bool flag_167 = aiIsChildFailed(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                                if (!flag_167) {
                                    return;
                                } else {
                                    auto* tmp_168 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    const f32 ftmp_169 = static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                        static_cast<f32>(ftmp_169);
                                    const f32 ftmp_171 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_168, 0x214u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                        static_cast<f32>(ftmp_171);
                                    const f32 ftmp_173 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_168, 0x224u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                        static_cast<f32>(ftmp_173);
                                    const f32 fres_175 = botw::abi::call<f32>(
                                        0x03c6fd44u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                    if (static_cast<f64>(fres_175) <
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                        auto* tmp_177 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                        fieldAt<be<u32>>(self, 0x38u) = 0u;
                                        const u32 res_180 = botw::abi::call<u32>(
                                            0x030c499cu,
                                            static_cast<u32>(
                                                botw::global_at<be<u32>, 0x1046c948u>()));
                                        const u32 tmp_181 =
                                            (static_cast<u32>(fieldAt<be<u32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                             static_cast<u32>(
                                                 (static_cast<u64>(res_180) *
                                                  static_cast<u64>(
                                                      (static_cast<u32>(
                                                           fieldAt<be<u32>>(tmp_177, 0x0u)) +
                                                       0x1u))) >>
                                                 32));
                                        fieldAt<be<u32>>(self, 0x34u) = tmp_181;
                                        botw::abi::call<void>(0x0271d5d8u, self);
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 39u);
                                        return;
                                    }
                                }
                            }
                        }
                    } else {
                        const u32 res_184 = virtualCall<u32>(self, 0xcu, 35u);
                        if (res_184 != 0u) {
                            virtualCall<void>(self, 0xcu, 39u);
                            return;
                        } else {
                            auto* child_185 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                  ->vcallGetCurrentChild();
                            const bool flag_186 = aiIsChildFailed(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_185));
                            if (!flag_186) {
                                botw::abi::call<void>(0x0271d5d8u, self);
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 39u);
                                return;
                            }
                        }
                    }
                } else {
                    const bool flag_187 = aiIsChildFailed(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (!flag_187) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x40u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x3cu) =
                            rodataStr<0x1011d204u>("\346\210\246\351\227\230");
                        const u32 res_188 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                        if (res_188 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x44u) =
                                rodataStr<0x1011d20cu>(
                                    "\343\203\257\343\203\274\343\203\227\347\247\273\345\213\225");
                            const u32 res_189 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
                            if (res_189 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x50u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = 0x1011d228u;
                                const u32 res_190 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu));
                                if (res_190 == 0u) {
                                    return;
                                } else {
                                    auto* tmp_191 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    const f32 ftmp_192 = static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
                                        static_cast<f32>(ftmp_192);
                                    const f32 ftmp_194 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_191, 0x214u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                                        static_cast<f32>(ftmp_194);
                                    const f32 ftmp_196 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_191, 0x224u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
                                        static_cast<f32>(ftmp_196);
                                    const f32 fres_198 = botw::abi::call<f32>(
                                        0x03c6fd44u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                    if (static_cast<f64>(fres_198) <
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))) {
                                        botw::abi::call<void>(0x0271d5d8u, self);
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 39u);
                                        return;
                                    }
                                }
                            } else {
                                const bool flag_199 = aiIsChildFinished(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                                if (flag_199) {
                                    auto* tmp_200 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    const f32 ftmp_201 = static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                        static_cast<f32>(ftmp_201);
                                    const f32 ftmp_203 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_200, 0x214u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                        static_cast<f32>(ftmp_203);
                                    const f32 ftmp_205 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_200, 0x224u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                        static_cast<f32>(ftmp_205);
                                    const f32 fres_207 = botw::abi::call<f32>(
                                        0x03c6fd44u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                    if (static_cast<f64>(fres_207) <
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                        auto* tmp_209 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                        fieldAt<be<u32>>(self, 0x38u) = 0u;
                                        const u32 res_212 = botw::abi::call<u32>(
                                            0x030c499cu,
                                            static_cast<u32>(
                                                botw::global_at<be<u32>, 0x1046c948u>()));
                                        const u32 tmp_213 =
                                            (static_cast<u32>(fieldAt<be<u32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                             static_cast<u32>(
                                                 (static_cast<u64>(res_212) *
                                                  static_cast<u64>(
                                                      (static_cast<u32>(
                                                           fieldAt<be<u32>>(tmp_209, 0x0u)) +
                                                       0x1u))) >>
                                                 32));
                                        fieldAt<be<u32>>(self, 0x34u) = tmp_213;
                                        botw::abi::call<void>(0x0271d5d8u, self);
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 39u);
                                        return;
                                    }
                                } else {
                                    const bool flag_216 = aiIsChildFailed(
                                        reinterpret_cast<const ksys::act::ai::ActionBase*>(
                                            child_1));
                                    if (!flag_216) {
                                        return;
                                    } else {
                                        auto* tmp_217 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                        const f32 ftmp_218 = static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                            static_cast<f32>(ftmp_218);
                                        const f32 ftmp_220 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_217, 0x214u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                            static_cast<f32>(ftmp_220);
                                        const f32 ftmp_222 =
                                            static_cast<f32>(fieldAt<be<f32>>(tmp_217, 0x224u));
                                        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                            static_cast<f32>(ftmp_222);
                                        const f32 fres_224 = botw::abi::call<f32>(
                                            0x03c6fd44u,
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                        if (static_cast<f64>(fres_224) <
                                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                            auto* tmp_226 =
                                                rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                            fieldAt<be<u32>>(self, 0x38u) = 0u;
                                            const u32 res_229 = botw::abi::call<u32>(
                                                0x030c499cu,
                                                static_cast<u32>(
                                                    botw::global_at<be<u32>, 0x1046c948u>()));
                                            const u32 tmp_230 =
                                                (static_cast<u32>(fieldAt<be<u32>>(
                                                     rawPtr(fieldAt<gptr<void>>(self, 0x20u)),
                                                     0x0u)) +
                                                 static_cast<u32>(
                                                     (static_cast<u64>(res_229) *
                                                      static_cast<u64>(
                                                          (static_cast<u32>(
                                                               fieldAt<be<u32>>(tmp_226, 0x0u)) +
                                                           0x1u))) >>
                                                     32));
                                            fieldAt<be<u32>>(self, 0x34u) = tmp_230;
                                            botw::abi::call<void>(0x0271d5d8u, self);
                                            return;
                                        } else {
                                            virtualCall<void>(self, 0xcu, 39u);
                                            return;
                                        }
                                    }
                                }
                            }
                        } else {
                            const u32 res_233 = virtualCall<u32>(self, 0xcu, 35u);
                            if (res_233 != 0u) {
                                virtualCall<void>(self, 0xcu, 39u);
                                return;
                            } else {
                                auto* child_234 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                      ->vcallGetCurrentChild();
                                const bool flag_235 = aiIsChildFailed(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_234));
                                if (!flag_235) {
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            const bool flag_236 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_236) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x40u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x3cu) =
                    rodataStr<0x1011d204u>("\346\210\246\351\227\230");
                const u32 res_237 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                if (res_237 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x44u) = rodataStr<0x1011d20cu>(
                        "\343\203\257\343\203\274\343\203\227\347\247\273\345\213\225");
                    const u32 res_238 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
                    if (res_238 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x50u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = 0x1011d228u;
                        const u32 res_239 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu));
                        if (res_239 == 0u) {
                            return;
                        } else {
                            auto* tmp_240 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_241 = static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_241);
                            const f32 ftmp_243 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_240, 0x214u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_243);
                            const f32 ftmp_245 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_240, 0x224u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_245);
                            const f32 fres_247 = botw::abi::call<f32>(
                                0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                            if (static_cast<f64>(fres_247) <
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))) {
                                botw::abi::call<void>(0x0271d5d8u, self);
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 39u);
                                return;
                            }
                        }
                    } else {
                        const bool flag_248 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                        if (flag_248) {
                            auto* tmp_249 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                            const f32 ftmp_250 = static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_250);
                            const f32 ftmp_252 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_249, 0x214u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_252);
                            const f32 ftmp_254 =
                                static_cast<f32>(fieldAt<be<f32>>(tmp_249, 0x224u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_254);
                            const f32 fres_256 = botw::abi::call<f32>(
                                0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                            if (static_cast<f64>(fres_256) <
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                auto* tmp_258 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                fieldAt<be<u32>>(self, 0x38u) = 0u;
                                const u32 res_261 = botw::abi::call<u32>(
                                    0x030c499cu,
                                    static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                const u32 tmp_262 =
                                    (static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                     static_cast<u32>(
                                         (static_cast<u64>(res_261) *
                                          static_cast<u64>(
                                              (static_cast<u32>(fieldAt<be<u32>>(tmp_258, 0x0u)) +
                                               0x1u))) >>
                                         32));
                                fieldAt<be<u32>>(self, 0x34u) = tmp_262;
                                botw::abi::call<void>(0x0271d5d8u, self);
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 39u);
                                return;
                            }
                        } else {
                            const bool flag_265 = aiIsChildFailed(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                            if (!flag_265) {
                                return;
                            } else {
                                auto* tmp_266 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                const f32 ftmp_267 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                    static_cast<f32>(ftmp_267);
                                const f32 ftmp_269 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_266, 0x214u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                    static_cast<f32>(ftmp_269);
                                const f32 ftmp_271 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_266, 0x224u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                    static_cast<f32>(ftmp_271);
                                const f32 fres_273 = botw::abi::call<f32>(
                                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                if (static_cast<f64>(fres_273) <
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                    auto* tmp_275 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                    fieldAt<be<u32>>(self, 0x38u) = 0u;
                                    const u32 res_278 = botw::abi::call<u32>(
                                        0x030c499cu,
                                        static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                    const u32 tmp_279 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                         static_cast<u32>(
                                             (static_cast<u64>(res_278) *
                                              static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(
                                                                    tmp_275, 0x0u)) +
                                                                0x1u))) >>
                                             32));
                                    fieldAt<be<u32>>(self, 0x34u) = tmp_279;
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    const u32 res_282 = virtualCall<u32>(self, 0xcu, 35u);
                    if (res_282 != 0u) {
                        virtualCall<void>(self, 0xcu, 39u);
                        return;
                    } else {
                        auto* child_283 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                              ->vcallGetCurrentChild();
                        const bool flag_284 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_283));
                        if (!flag_284) {
                            botw::abi::call<void>(0x0271d5d8u, self);
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 39u);
                            return;
                        }
                    }
                }
            } else {
                const bool flag_285 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!flag_285) {
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x40u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x3cu) =
                        rodataStr<0x1011d204u>("\346\210\246\351\227\230");
                    const u32 res_286 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
                    if (res_286 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x48u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x44u) = rodataStr<0x1011d20cu>(
                            "\343\203\257\343\203\274\343\203\227\347\247\273\345\213\225");
                        const u32 res_287 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u));
                        if (res_287 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x50u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = 0x1011d228u;
                            const u32 res_288 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu));
                            if (res_288 == 0u) {
                                return;
                            } else {
                                auto* tmp_289 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                const f32 ftmp_290 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x30u) =
                                    static_cast<f32>(ftmp_290);
                                const f32 ftmp_292 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_289, 0x214u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                                    static_cast<f32>(ftmp_292);
                                const f32 ftmp_294 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_289, 0x224u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
                                    static_cast<f32>(ftmp_294);
                                const f32 fres_296 = botw::abi::call<f32>(
                                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                if (static_cast<f64>(fres_296) <
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)))) {
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            }
                        } else {
                            const bool flag_297 = aiIsChildFinished(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                            if (flag_297) {
                                auto* tmp_298 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                const f32 ftmp_299 = static_cast<f32>(fieldAt<be<f32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                    static_cast<f32>(ftmp_299);
                                const f32 ftmp_301 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_298, 0x214u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                    static_cast<f32>(ftmp_301);
                                const f32 ftmp_303 =
                                    static_cast<f32>(fieldAt<be<f32>>(tmp_298, 0x224u));
                                fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                    static_cast<f32>(ftmp_303);
                                const f32 fres_305 = botw::abi::call<f32>(
                                    0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                if (static_cast<f64>(fres_305) <
                                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                    auto* tmp_307 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                    fieldAt<be<u32>>(self, 0x38u) = 0u;
                                    const u32 res_310 = botw::abi::call<u32>(
                                        0x030c499cu,
                                        static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                                    const u32 tmp_311 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                         static_cast<u32>(
                                             (static_cast<u64>(res_310) *
                                              static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(
                                                                    tmp_307, 0x0u)) +
                                                                0x1u))) >>
                                             32));
                                    fieldAt<be<u32>>(self, 0x34u) = tmp_311;
                                    botw::abi::call<void>(0x0271d5d8u, self);
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 39u);
                                    return;
                                }
                            } else {
                                const bool flag_314 = aiIsChildFailed(
                                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                                if (!flag_314) {
                                    return;
                                } else {
                                    auto* tmp_315 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                                    const f32 ftmp_316 = static_cast<f32>(fieldAt<be<f32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                                        static_cast<f32>(ftmp_316);
                                    const f32 ftmp_318 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_315, 0x214u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) =
                                        static_cast<f32>(ftmp_318);
                                    const f32 ftmp_320 =
                                        static_cast<f32>(fieldAt<be<f32>>(tmp_315, 0x224u));
                                    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) =
                                        static_cast<f32>(ftmp_320);
                                    const f32 fres_322 = botw::abi::call<f32>(
                                        0x03c6fd44u,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                                    if (static_cast<f64>(fres_322) <
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) {
                                        auto* tmp_324 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
                                        fieldAt<be<u32>>(self, 0x38u) = 0u;
                                        const u32 res_327 = botw::abi::call<u32>(
                                            0x030c499cu,
                                            static_cast<u32>(
                                                botw::global_at<be<u32>, 0x1046c948u>()));
                                        const u32 tmp_328 =
                                            (static_cast<u32>(fieldAt<be<u32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                                             static_cast<u32>(
                                                 (static_cast<u64>(res_327) *
                                                  static_cast<u64>(
                                                      (static_cast<u32>(
                                                           fieldAt<be<u32>>(tmp_324, 0x0u)) +
                                                       0x1u))) >>
                                                 32));
                                        fieldAt<be<u32>>(self, 0x34u) = tmp_328;
                                        botw::abi::call<void>(0x0271d5d8u, self);
                                        return;
                                    } else {
                                        virtualCall<void>(self, 0xcu, 39u);
                                        return;
                                    }
                                }
                            }
                        }
                    } else {
                        const u32 res_331 = virtualCall<u32>(self, 0xcu, 35u);
                        if (res_331 != 0u) {
                            virtualCall<void>(self, 0xcu, 39u);
                            return;
                        } else {
                            auto* child_332 = reinterpret_cast<const ksys::act::ai::Ai*>(self)
                                                  ->vcallGetCurrentChild();
                            const bool flag_333 = aiIsChildFailed(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_332));
                            if (!flag_333) {
                                botw::abi::call<void>(0x0271d5d8u, self);
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 39u);
                                return;
                            }
                        }
                    }
                }
            }
        }
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void helper_ai_02558cc0(void* self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0xc8u>> local_buf;
    if (!(param_b == 0u)) {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x68u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x64u) = rodataStr<0x100de35fu>("@P");
            botw::abi::call<void>(0x031f9870u, (param_b + 0x4u), param_c,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x64u), 0xcu, 4u);
        } else {
            virtualCallThis<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb8u),
                                  self);
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xc0u));
            const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xb8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x84u) = tmp_3;
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xbcu));
            const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
            const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x7cu) = tmp_4;
            fieldAt<be<u32>>(local_buf.ptr(), 0x80u) = tmp_5;
            const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu));
            const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x80u));
            const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u));
            const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_6) - static_cast<f64>(ftmp_8)));
            const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x60u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_10) - static_cast<f64>(ftmp_12)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_11) - static_cast<f64>(ftmp_13)));
            const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x5cu));
            const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x58u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_15;
            const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_16;
            const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_14;
            if (!(static_cast<f64>(static_cast<f32>((
                      (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                       static_cast<f64>(
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                      static_cast<f64>(static_cast<f32>(
                          ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                           static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_17) *
                                                             static_cast<f64>(ftmp_17))))))))) >
                  static_cast<f64>(0.0f))) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x70u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) = rodataStr<0x100de35fu>("@P");
                botw::abi::call<void>(0x031f9870u, (param_b + 0x4u), param_c,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0xcu, 4u);
            } else {
                const f32 ftmp_31 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_19) *
                                                       static_cast<f64>(ftmp_19)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_17) *
                                                          static_cast<f64>(ftmp_17)))))))))))) *
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_19) *
                                                       static_cast<f64>(ftmp_19)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_17) *
                                                          static_cast<f64>(ftmp_17)))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_17) *
                                                            static_cast<f64>(ftmp_17)))))))))) -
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
                                          ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_17) *
                                               static_cast<f64>(ftmp_17)))))))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_33 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_19) *
                                                       static_cast<f64>(ftmp_19)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_17) *
                                                          static_cast<f64>(ftmp_17)))))))))))) *
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_19) *
                                                       static_cast<f64>(ftmp_19)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_17) *
                                                          static_cast<f64>(ftmp_17)))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_17) *
                                                            static_cast<f64>(ftmp_17)))))))))) -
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
                                          ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_17) *
                                               static_cast<f64>(ftmp_17)))))))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_34 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_19) *
                                                       static_cast<f64>(ftmp_19)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_17) *
                                                          static_cast<f64>(ftmp_17)))))))))))) *
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_19) *
                                                       static_cast<f64>(ftmp_19)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_17) *
                                                          static_cast<f64>(ftmp_17)))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                   static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_17) *
                                                            static_cast<f64>(ftmp_17)))))))))) -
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
                                          ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_17) *
                                               static_cast<f64>(ftmp_17)))))))))))) *
                            static_cast<f64>(0.5f))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_33);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_34);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_31);
                if (!(static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              ((static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                               static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                    static_cast<f64>(
                                        static_cast<f32>(static_cast<f64>(ftmp_17) *
                                                         static_cast<f64>(ftmp_17))))))))) *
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
                                                     ((static_cast<f64>(ftmp_19) *
                                                       static_cast<f64>(ftmp_19)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_17) *
                                                          static_cast<f64>(ftmp_17)))))))))))) *
                                       static_cast<f64>(
                                           (1.0 /
                                            std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_19) *
                                                       static_cast<f64>(ftmp_19)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_17) *
                                                          static_cast<f64>(ftmp_17)))))))))))))) *
                                   static_cast<f64>(static_cast<f32>((
                                       (static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(ftmp_17) *
                                                                static_cast<f64>(ftmp_17)))))))))) -
                                  static_cast<f64>(3.0f))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                 ((static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      ((static_cast<f64>(ftmp_19) *
                                                        static_cast<f64>(ftmp_19)) +
                                                       static_cast<f64>(static_cast<f32>(
                                                           static_cast<f64>(ftmp_17) *
                                                           static_cast<f64>(ftmp_17)))))))))))) *
                                  static_cast<f64>(0.5f))))))) > static_cast<f64>(0.0f))) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x70u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x6cu) =
                        rodataStr<0x100de35fu>("@P");
                    botw::abi::call<void>(0x031f9870u, (param_b + 0x4u), param_c,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu), 0xcu,
                                          4u);
                } else {
                    botw::abi::call<void>(0x03c6fc8cu, 0x10549df4u, local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x88u));
                    if (static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                ((static_cast<f64>(
                                      static_cast<f32>(botw::global_at<be<f32>, 0x10549dfcu>())) *
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             botw::global_at<be<f32>, 0x10549df4u>())) *
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             botw::global_at<be<f32>, 0x10549df8u>())) *
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))))))) +
                            static_cast<f64>(1.0f))) > static_cast<f64>(1.1920929e-06f)) {
                        f32 fval_39 = 0.0f;
                        if (!(!(static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  botw::global_at<be<f32>, 0x10549dfcu>())) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>(
                                                         botw::global_at<be<f32>, 0x10549df4u>())) *
                                                     static_cast<f64>(
                                                         static_cast<f32>(fieldAt<be<f32>>(
                                                             local_buf.ptr(), 0x0u))))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>(
                                                         botw::global_at<be<f32>, 0x10549df8u>())) *
                                                     static_cast<f64>(
                                                         static_cast<f32>(fieldAt<be<f32>>(
                                                             local_buf.ptr(), 0x4u)))))))))) +
                                        static_cast<f64>(1.0f))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            ((static_cast<f64>(static_cast<f32>(
                                                  botw::global_at<be<f32>, 0x10549dfcu>())) *
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>(
                                                         botw::global_at<be<f32>, 0x10549df4u>())) *
                                                     static_cast<f64>(
                                                         static_cast<f32>(fieldAt<be<f32>>(
                                                             local_buf.ptr(), 0x0u))))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>(
                                                         botw::global_at<be<f32>, 0x10549df8u>())) *
                                                     static_cast<f64>(
                                                         static_cast<f32>(fieldAt<be<f32>>(
                                                             local_buf.ptr(), 0x4u)))))))))) +
                                        static_cast<f64>(1.0f))))) > static_cast<f64>(0.0f)))) {
                            fval_39 = static_cast<f32>(
                                static_cast<f64>(static_cast<f32>((-(
                                    (static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>((
                                             1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>((
                                                         (static_cast<f64>(static_cast<f32>(
                                                              botw::global_at<be<f32>,
                                                                              0x10549dfcu>())) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  local_buf.ptr(), 0x8u)))) +
                                                         static_cast<f64>(static_cast<f32>(
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     botw::global_at<
                                                                         be<f32>, 0x10549df4u>())) *
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fieldAt<be<f32>>(
                                                                         local_buf.ptr(),
                                                                         0x0u))))) +
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     botw::global_at<
                                                                         be<f32>, 0x10549df8u>())) *
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fieldAt<be<f32>>(
                                                                         local_buf.ptr(),
                                                                         0x4u)))))))))) +
                                                     static_cast<f64>(1.0f))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>((
                                                         (static_cast<f64>(static_cast<f32>(
                                                              botw::global_at<be<f32>,
                                                                              0x10549dfcu>())) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  local_buf.ptr(), 0x8u)))) +
                                                         static_cast<f64>(static_cast<f32>(
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     botw::global_at<
                                                                         be<f32>, 0x10549df4u>())) *
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fieldAt<be<f32>>(
                                                                         local_buf.ptr(),
                                                                         0x0u))))) +
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     botw::global_at<
                                                                         be<f32>, 0x10549df8u>())) *
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fieldAt<be<f32>>(
                                                                         local_buf.ptr(),
                                                                         0x4u)))))))))) +
                                                     static_cast<f64>(1.0f)))))))) *
                                         static_cast<f64>((
                                             1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>((
                                                         (static_cast<f64>(static_cast<f32>(
                                                              botw::global_at<be<f32>,
                                                                              0x10549dfcu>())) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  local_buf.ptr(), 0x8u)))) +
                                                         static_cast<f64>(static_cast<f32>(
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     botw::global_at<
                                                                         be<f32>, 0x10549df4u>())) *
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fieldAt<be<f32>>(
                                                                         local_buf.ptr(),
                                                                         0x0u))))) +
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     botw::global_at<
                                                                         be<f32>, 0x10549df8u>())) *
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fieldAt<be<f32>>(
                                                                         local_buf.ptr(),
                                                                         0x4u)))))))))) +
                                                     static_cast<f64>(1.0f))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     static_cast<f64>(static_cast<f32>((
                                                         (static_cast<f64>(static_cast<f32>(
                                                              botw::global_at<be<f32>,
                                                                              0x10549dfcu>())) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  local_buf.ptr(), 0x8u)))) +
                                                         static_cast<f64>(static_cast<f32>(
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     botw::global_at<
                                                                         be<f32>, 0x10549df4u>())) *
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fieldAt<be<f32>>(
                                                                         local_buf.ptr(),
                                                                         0x0u))))) +
                                                             static_cast<f64>(static_cast<f32>(
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     botw::global_at<
                                                                         be<f32>, 0x10549df8u>())) *
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fieldAt<be<f32>>(
                                                                         local_buf.ptr(),
                                                                         0x4u)))))))))) +
                                                     static_cast<f64>(1.0f)))))))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 ((static_cast<f64>(static_cast<f32>(
                                                       botw::global_at<be<f32>, 0x10549dfcu>())) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(static_cast<f32>(
                                                              botw::global_at<be<f32>,
                                                                              0x10549df4u>())) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  local_buf.ptr(), 0x0u))))) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(static_cast<f32>(
                                                              botw::global_at<be<f32>,
                                                                              0x10549df8u>())) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  local_buf.ptr(), 0x4u)))))))))) +
                                             static_cast<f64>(1.0f))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 ((static_cast<f64>(static_cast<f32>(
                                                       botw::global_at<be<f32>, 0x10549dfcu>())) *
                                                   static_cast<f64>(static_cast<f32>(
                                                       fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(static_cast<f32>(
                                                              botw::global_at<be<f32>,
                                                                              0x10549df4u>())) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  local_buf.ptr(), 0x0u))))) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(static_cast<f32>(
                                                              botw::global_at<be<f32>,
                                                                              0x10549df8u>())) *
                                                          static_cast<f64>(
                                                              static_cast<f32>(fieldAt<be<f32>>(
                                                                  local_buf.ptr(), 0x4u)))))))))) +
                                             static_cast<f64>(1.0f)))))) -
                                    static_cast<f64>(3.0f))))) *
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>((
                                        1.0 /
                                        std::sqrt(static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>((
                                                    (static_cast<f64>(static_cast<f32>(
                                                         botw::global_at<be<f32>, 0x10549dfcu>())) *
                                                     static_cast<f64>(
                                                         static_cast<f32>(fieldAt<be<f32>>(
                                                             local_buf.ptr(), 0x8u)))) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(static_cast<f32>(
                                                                botw::global_at<be<f32>,
                                                                                0x10549df4u>())) *
                                                            static_cast<f64>(
                                                                static_cast<f32>(fieldAt<be<f32>>(
                                                                    local_buf.ptr(), 0x0u))))) +
                                                        static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(static_cast<f32>(
                                                                botw::global_at<be<f32>,
                                                                                0x10549df8u>())) *
                                                            static_cast<f64>(static_cast<f32>(
                                                                fieldAt<be<f32>>(local_buf.ptr(),
                                                                                 0x4u)))))))))) +
                                                static_cast<f64>(1.0f))) +
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>((
                                                    (static_cast<f64>(static_cast<f32>(
                                                         botw::global_at<be<f32>, 0x10549dfcu>())) *
                                                     static_cast<f64>(
                                                         static_cast<f32>(fieldAt<be<f32>>(
                                                             local_buf.ptr(), 0x8u)))) +
                                                    static_cast<f64>(static_cast<f32>(
                                                        static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(static_cast<f32>(
                                                                botw::global_at<be<f32>,
                                                                                0x10549df4u>())) *
                                                            static_cast<f64>(
                                                                static_cast<f32>(fieldAt<be<f32>>(
                                                                    local_buf.ptr(), 0x0u))))) +
                                                        static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(static_cast<f32>(
                                                                botw::global_at<be<f32>,
                                                                                0x10549df8u>())) *
                                                            static_cast<f64>(static_cast<f32>(
                                                                fieldAt<be<f32>>(local_buf.ptr(),
                                                                                 0x4u)))))))))) +
                                                static_cast<f64>(1.0f)))))))) *
                                    static_cast<f64>(0.5f))));
                        }
                        const f32 ftmp_40 =
                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x90u))) *
                                             static_cast<f64>(fval_39));
                        const f32 ftmp_48 =
                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x88u))) *
                                             static_cast<f64>(fval_39));
                        const f32 ftmp_49 =
                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x8cu))) *
                                             static_cast<f64>(fval_39));
                        const f32 ftmp_50 = static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              botw::global_at<be<f32>, 0x10549dfcu>())) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     botw::global_at<be<f32>, 0x10549df4u>())) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     botw::global_at<be<f32>, 0x10549df8u>())) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))) +
                                    static_cast<f64>(1.0f))) +
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              botw::global_at<be<f32>, 0x10549dfcu>())) *
                                          static_cast<f64>(static_cast<f32>(
                                              fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     botw::global_at<be<f32>, 0x10549df4u>())) *
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))) +
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     botw::global_at<be<f32>, 0x10549df8u>())) *
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     local_buf.ptr(), 0x4u)))))))))) +
                                    static_cast<f64>(1.0f))))) *
                            static_cast<f64>(fval_39));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_40);
                        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_48);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_49);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(
                            static_cast<f32>(static_cast<f64>(ftmp_50) * static_cast<f64>(0.5f)));
                        botw::abi::call<void>(0x0203d48cu,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x94u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                        const f32 ftmp_55 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa8u));
                        const f32 ftmp_57 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa0u));
                        const f32 ftmp_58 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa4u));
                        const f32 ftmp_59 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x94u));
                        const f32 ftmp_60 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x98u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(1.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
                        const f32 ftmp_61 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                        const f32 ftmp_63 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(0.0f);
                        const f32 ftmp_65 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x9cu));
                        const f32 ftmp_67 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xb4u));
                        const f32 ftmp_69 = static_cast<f32>(
                            static_cast<f64>(ftmp_57) * static_cast<f64>(0.0f) +
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_59) *
                                                              static_cast<f64>(1.0f))));
                        const f32 ftmp_70 = static_cast<f32>(
                            static_cast<f64>(ftmp_58) * static_cast<f64>(0.0f) +
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_60) *
                                                              static_cast<f64>(1.0f))));
                        const f32 ftmp_71 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
                        const f32 ftmp_73 = static_cast<f32>(
                            ((static_cast<f64>(ftmp_61) *
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x9cu)))) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_63) *
                                                               static_cast<f64>(ftmp_55)))));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(1.0f);
                        const f32 ftmp_75 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(1.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(0.0f);
                        const f32 ftmp_77 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
                        const f32 ftmp_79 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xacu));
                        const f32 ftmp_80 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xb0u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(0.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(0.0f);
                        const f32 ftmp_81 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
                        const f32 ftmp_83 = static_cast<f32>(
                            static_cast<f64>(ftmp_57) * static_cast<f64>(1.0f) +
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_59) *
                                                              static_cast<f64>(0.0f))));
                        const f32 ftmp_84 = static_cast<f32>(
                            static_cast<f64>(ftmp_58) * static_cast<f64>(1.0f) +
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_60) *
                                                              static_cast<f64>(0.0f))));
                        const f32 ftmp_85 =
                            static_cast<f32>(static_cast<f64>(ftmp_79) * static_cast<f64>(0.0f) +
                                             static_cast<f64>(ftmp_69));
                        const f32 ftmp_86 =
                            static_cast<f32>(static_cast<f64>(ftmp_80) * static_cast<f64>(0.0f) +
                                             static_cast<f64>(ftmp_70));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(0.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(0.0f);
                        const f32 ftmp_87 =
                            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                 fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) *
                                             static_cast<f64>(ftmp_55));
                        const f32 ftmp_89 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
                        const f32 ftmp_93 =
                            static_cast<f32>(static_cast<f64>(ftmp_79) * static_cast<f64>(0.0f) +
                                             static_cast<f64>(ftmp_83));
                        const f32 ftmp_94 =
                            static_cast<f32>(static_cast<f64>(ftmp_80) * static_cast<f64>(0.0f) +
                                             static_cast<f64>(ftmp_84));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_93);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_94);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x34u) =
                            static_cast<f32>(static_cast<f32>(
                                ((static_cast<f64>(ftmp_81) * static_cast<f64>(ftmp_67)) +
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(ftmp_77) * static_cast<f64>(ftmp_65)) +
                                      static_cast<f64>(
                                          static_cast<f32>(static_cast<f64>(ftmp_75) *
                                                           static_cast<f64>(ftmp_55)))))))));
                        const f32 ftmp_95 =
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
                        const f32 ftmp_97 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u));
                        const f32 ftmp_99 = static_cast<f32>(
                            static_cast<f64>(ftmp_57) * static_cast<f64>(0.0f) +
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_59) *
                                                              static_cast<f64>(0.0f))));
                        const f32 ftmp_100 = static_cast<f32>(
                            static_cast<f64>(ftmp_58) * static_cast<f64>(0.0f) +
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_60) *
                                                              static_cast<f64>(0.0f))));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_97);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) =
                            static_cast<f32>(static_cast<f32>(
                                ((static_cast<f64>(ftmp_71) * static_cast<f64>(ftmp_67)) +
                                 static_cast<f64>(ftmp_73))));
                        const f32 ftmp_101 =
                            static_cast<f32>(static_cast<f64>(ftmp_79) * static_cast<f64>(ftmp_95) +
                                             static_cast<f64>(ftmp_99));
                        const f32 ftmp_102 =
                            static_cast<f32>(static_cast<f64>(ftmp_80) * static_cast<f64>(ftmp_95) +
                                             static_cast<f64>(ftmp_100));
                        const f32 ftmp_103 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x44u) =
                            static_cast<f32>(static_cast<f32>(
                                ((static_cast<f64>(ftmp_95) * static_cast<f64>(ftmp_67)) +
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(ftmp_89) * static_cast<f64>(ftmp_65)) +
                                      static_cast<f64>(ftmp_87)))))));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_103);
                        const f32 ftmp_105 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
                        fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(ftmp_101);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(ftmp_102);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(ftmp_105);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_85);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_86);
                    } else {
                        fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(0.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(1.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(3.14159274f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(0.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
                        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
                        botw::abi::call<void>(
                            0x02000afcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu), param_c);
                    }
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x78u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x74u) = 0x100de35cu;
                    botw::abi::call<void>(0x031f9870u, (param_b + 0x4u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u), 0x30u,
                                          7u);
                }
            }
        }
    }
    return;
}

void helper_ai_0264e99c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x60u>> local_buf;
    void* loop_ptr_1 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f4u);
    void* loop_ptr_2 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u);
    u32 loop_val_3 = 3u;
    while (true) {
        const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0x4u));
        fieldAt<be<u32>>(loop_ptr_2, 0x4u) = tmp_7;
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0x8u));
        fieldAt<be<u32>>(loop_ptr_2, 0x8u) = tmp_8;
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0xcu));
        fieldAt<be<u32>>(loop_ptr_2, 0xcu) = tmp_9;
        const u32 tmp_10 =
            static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_1) + 0x10u), 0x0u));
        fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_2) + 0x10u), 0x0u) = tmp_10;
        const u32 ctr_11 = (loop_val_3 - 1u);
        if (ctr_11 != 0u) {
            loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x10u);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
            loop_val_3 = ctr_11;
            continue;
        } else {
            loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x10u);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
            loop_val_3 = ctr_11;
            break;
        }
    }
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_20 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
    f32 fval_30 = ftmp_18;
    f32 fval_32 = ftmp_14;
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                  static_cast<f64>(ftmp_20)))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_24 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                         static_cast<f64>(ftmp_20))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                         static_cast<f64>(ftmp_20))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                           static_cast<f64>(ftmp_20))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                    static_cast<f64>(ftmp_20))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_26 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                         static_cast<f64>(ftmp_20))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                         static_cast<f64>(ftmp_20))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                           static_cast<f64>(ftmp_20))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                    static_cast<f64>(ftmp_20))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                         static_cast<f64>(ftmp_20))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                         static_cast<f64>(ftmp_20))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                           static_cast<f64>(ftmp_20))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_14) * static_cast<f64>(ftmp_14)) +
                                    static_cast<f64>(ftmp_20))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_26);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_27);
        const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
        fval_30 = ftmp_28;
        fval_32 = ftmp_24;
    }
    u32 val_203 = 0u;
    if (static_cast<f64>(
            static_cast<f32>(((static_cast<f64>(fval_30) * static_cast<f64>(fval_30)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_32) *
                                                                static_cast<f64>(fval_32)))))) >
        static_cast<f64>(0.0f)) {
        u32 val_117 = 0u;
        if (static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(fval_30) * static_cast<f64>(fval_30)) +
                                           static_cast<f64>(
                                               static_cast<f32>(static_cast<f64>(fval_32) *
                                                                static_cast<f64>(fval_32))))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(fval_30) * static_cast<f64>(fval_30)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(fval_32) *
                                               static_cast<f64>(fval_32))))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(fval_30) * static_cast<f64>(fval_30)) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_32) *
                                                                static_cast<f64>(fval_32))))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(fval_30) * static_cast<f64>(fval_30)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(fval_32) * static_cast<f64>(fval_32))))))))) *
                        static_cast<f64>(0.5f))))) *
                static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(fval_30) * static_cast<f64>(fval_30)) +
                     static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_32) *
                                                       static_cast<f64>(fval_32)))))))) ==
            static_cast<f64>(0.0f)) {
            const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
            const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
            const f32 ftmp_37 = static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))))));
            const f32 ftmp_39 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_39);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_33);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_35);
            f32 fval_49 = ftmp_33;
            f32 fval_52 = ftmp_39;
            if (!(!(static_cast<f64>(
                        static_cast<f32>(((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                          static_cast<f64>(ftmp_37)))) > static_cast<f64>(0.0f)))) {
                const f32 ftmp_43 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))) *
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                  static_cast<f64>(ftmp_37))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_44 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))) *
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                  static_cast<f64>(ftmp_37))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_47 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_43);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_44);
                fval_49 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fval_52 = static_cast<f32>(
                    static_cast<f64>(ftmp_47) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))) *
                                 static_cast<f64>(
                                     (1.0 /
                                      std::sqrt(static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                  static_cast<f64>(ftmp_37))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_39)) +
                                           static_cast<f64>(ftmp_37))))))) *
                            static_cast<f64>(0.5f))))));
            }
            u32 val_84 = 0u;
            if (!(static_cast<f64>(fval_52) == static_cast<f64>(0.0f))) {
                u32 val_67 = 0u;
                if (static_cast<f64>(fval_52) < static_cast<f64>(0.0f)) {
                    u32 val_59 = 0u;
                    if (static_cast<f64>(fval_49) < static_cast<f64>(0.0f)) {
                        u32 val_55 = 0u;
                        if (static_cast<f64>(fval_52) > static_cast<f64>(fval_49)) {
                            const u32 res_53 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_52) /
                                                                  static_cast<f64>(fval_49))));
                            val_55 = (param_b - ((0x0u - res_53) + 0xc0000000u));
                        } else {
                            const u32 res_54 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_49) /
                                                                  static_cast<f64>(fval_52))));
                            val_55 = (param_b - (res_54 + 0x80000000u));
                        }
                        val_59 = val_55;
                    } else {
                        u32 val_58 = 0u;
                        if (static_cast<f64>((-(fval_52))) < static_cast<f64>(fval_49)) {
                            const u32 res_56 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>((-(static_cast<f32>(static_cast<f64>(fval_52) /
                                                                     static_cast<f64>(fval_49))))));
                            val_58 = (param_b - (res_56 + 0x40000000u));
                        } else {
                            const u32 res_57 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>((-(static_cast<f32>(static_cast<f64>(fval_49) /
                                                                     static_cast<f64>(fval_52))))));
                            val_58 = (param_b - ((0x0u - res_57) + 0x80000000u));
                        }
                        val_59 = val_58;
                    }
                    val_67 = val_59;
                } else {
                    u32 val_66 = 0u;
                    if (static_cast<f64>(fval_49) < static_cast<f64>(0.0f)) {
                        u32 val_62 = 0u;
                        if (static_cast<f64>(fval_52) < static_cast<f64>((-(fval_49)))) {
                            const u32 res_60 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>((-(static_cast<f32>(static_cast<f64>(fval_52) /
                                                                     static_cast<f64>(fval_49))))));
                            val_62 = (param_b - (res_60 + 0xc0000000u));
                        } else {
                            const u32 res_61 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>((-(static_cast<f32>(static_cast<f64>(fval_49) /
                                                                     static_cast<f64>(fval_52))))));
                            val_62 = (param_b + res_61);
                        }
                        val_66 = val_62;
                    } else {
                        u32 val_65 = 0u;
                        if (static_cast<f64>(fval_52) < static_cast<f64>(fval_49)) {
                            const u32 res_63 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_52) /
                                                                  static_cast<f64>(fval_49))));
                            val_65 = (param_b - ((0x0u - res_63) + 0x40000000u));
                        } else {
                            const u32 res_64 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_49) /
                                                                  static_cast<f64>(fval_52))));
                            val_65 = (param_b - res_64);
                        }
                        val_66 = val_65;
                    }
                    val_67 = val_66;
                }
                val_84 = val_67;
            } else {
                u32 val_83 = 0u;
                if (!(static_cast<f64>(fval_49) == static_cast<f64>(0.0f))) {
                    u32 val_82 = 0u;
                    if (static_cast<f64>(fval_52) < static_cast<f64>(0.0f)) {
                        u32 val_74 = 0u;
                        if (static_cast<f64>(fval_49) < static_cast<f64>(0.0f)) {
                            u32 val_70 = 0u;
                            if (static_cast<f64>(fval_52) > static_cast<f64>(fval_49)) {
                                const u32 res_68 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_52) /
                                                                      static_cast<f64>(fval_49))));
                                val_70 = (param_b - ((0x0u - res_68) + 0xc0000000u));
                            } else {
                                const u32 res_69 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_49) /
                                                                      static_cast<f64>(fval_52))));
                                val_70 = (param_b - (res_69 + 0x80000000u));
                            }
                            val_74 = val_70;
                        } else {
                            u32 val_73 = 0u;
                            if (static_cast<f64>((-(fval_52))) < static_cast<f64>(fval_49)) {
                                const u32 res_71 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(fval_52) / static_cast<f64>(fval_49))))));
                                val_73 = (param_b - (res_71 + 0x40000000u));
                            } else {
                                const u32 res_72 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(fval_49) / static_cast<f64>(fval_52))))));
                                val_73 = (param_b - ((0x0u - res_72) + 0x80000000u));
                            }
                            val_74 = val_73;
                        }
                        val_82 = val_74;
                    } else {
                        u32 val_81 = 0u;
                        if (static_cast<f64>(fval_49) < static_cast<f64>(0.0f)) {
                            u32 val_77 = 0u;
                            if (static_cast<f64>(fval_52) < static_cast<f64>((-(fval_49)))) {
                                const u32 res_75 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(fval_52) / static_cast<f64>(fval_49))))));
                                val_77 = (param_b - (res_75 + 0xc0000000u));
                            } else {
                                const u32 res_76 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(fval_49) / static_cast<f64>(fval_52))))));
                                val_77 = (param_b + res_76);
                            }
                            val_81 = val_77;
                        } else {
                            u32 val_80 = 0u;
                            if (static_cast<f64>(fval_52) < static_cast<f64>(fval_49)) {
                                const u32 res_78 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_52) /
                                                                      static_cast<f64>(fval_49))));
                                val_80 = (param_b - ((0x0u - res_78) + 0x40000000u));
                            } else {
                                const u32 res_79 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_49) /
                                                                      static_cast<f64>(fval_52))));
                                val_80 = (param_b - res_79);
                            }
                            val_81 = val_80;
                        }
                        val_82 = val_81;
                    }
                    val_83 = val_82;
                } else {
                    val_83 = param_b;
                }
                val_84 = val_83;
            }
            val_117 = val_84;
        } else {
            u32 val_116 = 0u;
            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) ==
                static_cast<f64>(0.0f)) {
                u32 val_100 = 0u;
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) ==
                      static_cast<f64>(0.0f))) {
                    u32 val_99 = 0u;
                    if (static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) < static_cast<f64>(0.0f)) {
                        u32 val_91 = 0u;
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                local_buf.ptr(), 0x0u))) < static_cast<f64>(0.0f)) {
                            u32 val_87 = 0u;
                            if (static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) >
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                                const u32 res_85 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))));
                                val_87 = (param_b - ((0x0u - res_85) + 0xc0000000u));
                            } else {
                                const u32 res_86 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))));
                                val_87 = (param_b - (res_86 + 0x80000000u));
                            }
                            val_91 = val_87;
                        } else {
                            u32 val_90 = 0u;
                            if (static_cast<f64>((
                                    -(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) <
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                                const u32 res_88 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
                                val_90 = (param_b - (res_88 + 0x40000000u));
                            } else {
                                const u32 res_89 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))));
                                val_90 = (param_b - ((0x0u - res_89) + 0x80000000u));
                            }
                            val_91 = val_90;
                        }
                        val_99 = val_91;
                    } else {
                        u32 val_98 = 0u;
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                local_buf.ptr(), 0x0u))) < static_cast<f64>(0.0f)) {
                            u32 val_94 = 0u;
                            if (static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                                static_cast<f64>((-(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) {
                                const u32 res_92 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
                                val_94 = (param_b - (res_92 + 0xc0000000u));
                            } else {
                                const u32 res_93 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))));
                                val_94 = (param_b + res_93);
                            }
                            val_98 = val_94;
                        } else {
                            u32 val_97 = 0u;
                            if (static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                                const u32 res_95 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))));
                                val_97 = (param_b - ((0x0u - res_95) + 0x40000000u));
                            } else {
                                const u32 res_96 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))));
                                val_97 = (param_b - res_96);
                            }
                            val_98 = val_97;
                        }
                        val_99 = val_98;
                    }
                    val_100 = val_99;
                } else {
                    val_100 = param_b;
                }
                val_116 = val_100;
            } else {
                u32 val_115 = 0u;
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                    static_cast<f64>(0.0f)) {
                    u32 val_107 = 0u;
                    if (static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) < static_cast<f64>(0.0f)) {
                        u32 val_103 = 0u;
                        if (static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) >
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                            const u32 res_101 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))));
                            val_103 = (param_b - ((0x0u - res_101) + 0xc0000000u));
                        } else {
                            const u32 res_102 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))));
                            val_103 = (param_b - (res_102 + 0x80000000u));
                        }
                        val_107 = val_103;
                    } else {
                        u32 val_106 = 0u;
                        if (static_cast<f64>(
                                (-(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) <
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                            const u32 res_104 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>((-(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
                            val_106 = (param_b - (res_104 + 0x40000000u));
                        } else {
                            const u32 res_105 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>((-(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))));
                            val_106 = (param_b - ((0x0u - res_105) + 0x80000000u));
                        }
                        val_107 = val_106;
                    }
                    val_115 = val_107;
                } else {
                    u32 val_114 = 0u;
                    if (static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) < static_cast<f64>(0.0f)) {
                        u32 val_110 = 0u;
                        if (static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                            static_cast<f64>(
                                (-(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) {
                            const u32 res_108 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>((-(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
                            val_110 = (param_b - (res_108 + 0xc0000000u));
                        } else {
                            const u32 res_109 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>((-(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))));
                            val_110 = (param_b + res_109);
                        }
                        val_114 = val_110;
                    } else {
                        u32 val_113 = 0u;
                        if (static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                            const u32 res_111 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))));
                            val_113 = (param_b - ((0x0u - res_111) + 0x40000000u));
                        } else {
                            const u32 res_112 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))));
                            val_113 = (param_b - res_112);
                        }
                        val_114 = val_113;
                    }
                    val_115 = val_114;
                }
                val_116 = val_115;
            }
            val_117 = val_116;
        }
        val_203 = val_117;
    } else {
        u32 val_202 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(0.0f) *
                  static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(fval_30) * static_cast<f64>(fval_30)) +
                       static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_32) *
                                                         static_cast<f64>(fval_32)))))))) ==
              static_cast<f64>(0.0f))) {
            u32 val_149 = 0u;
            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) ==
                static_cast<f64>(0.0f)) {
                u32 val_133 = 0u;
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) ==
                      static_cast<f64>(0.0f))) {
                    u32 val_132 = 0u;
                    if (static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) < static_cast<f64>(0.0f)) {
                        u32 val_124 = 0u;
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                local_buf.ptr(), 0x0u))) < static_cast<f64>(0.0f)) {
                            u32 val_120 = 0u;
                            if (static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) >
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                                const u32 res_118 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))));
                                val_120 = (param_b - ((0x0u - res_118) + 0xc0000000u));
                            } else {
                                const u32 res_119 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))));
                                val_120 = (param_b - (res_119 + 0x80000000u));
                            }
                            val_124 = val_120;
                        } else {
                            u32 val_123 = 0u;
                            if (static_cast<f64>((
                                    -(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) <
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                                const u32 res_121 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
                                val_123 = (param_b - (res_121 + 0x40000000u));
                            } else {
                                const u32 res_122 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))));
                                val_123 = (param_b - ((0x0u - res_122) + 0x80000000u));
                            }
                            val_124 = val_123;
                        }
                        val_132 = val_124;
                    } else {
                        u32 val_131 = 0u;
                        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                local_buf.ptr(), 0x0u))) < static_cast<f64>(0.0f)) {
                            u32 val_127 = 0u;
                            if (static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                                static_cast<f64>((-(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) {
                                const u32 res_125 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
                                val_127 = (param_b - (res_125 + 0xc0000000u));
                            } else {
                                const u32 res_126 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>((-(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))));
                                val_127 = (param_b + res_126);
                            }
                            val_131 = val_127;
                        } else {
                            u32 val_130 = 0u;
                            if (static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                                const u32 res_128 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))));
                                val_130 = (param_b - ((0x0u - res_128) + 0x40000000u));
                            } else {
                                const u32 res_129 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                        static_cast<f64>(static_cast<f32>(
                                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))));
                                val_130 = (param_b - res_129);
                            }
                            val_131 = val_130;
                        }
                        val_132 = val_131;
                    }
                    val_133 = val_132;
                } else {
                    val_133 = param_b;
                }
                val_149 = val_133;
            } else {
                u32 val_148 = 0u;
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                    static_cast<f64>(0.0f)) {
                    u32 val_140 = 0u;
                    if (static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) < static_cast<f64>(0.0f)) {
                        u32 val_136 = 0u;
                        if (static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) >
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                            const u32 res_134 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))));
                            val_136 = (param_b - ((0x0u - res_134) + 0xc0000000u));
                        } else {
                            const u32 res_135 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))));
                            val_136 = (param_b - (res_135 + 0x80000000u));
                        }
                        val_140 = val_136;
                    } else {
                        u32 val_139 = 0u;
                        if (static_cast<f64>(
                                (-(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))) <
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                            const u32 res_137 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>((-(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
                            val_139 = (param_b - (res_137 + 0x40000000u));
                        } else {
                            const u32 res_138 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>((-(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))));
                            val_139 = (param_b - ((0x0u - res_138) + 0x80000000u));
                        }
                        val_140 = val_139;
                    }
                    val_148 = val_140;
                } else {
                    u32 val_147 = 0u;
                    if (static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) < static_cast<f64>(0.0f)) {
                        u32 val_143 = 0u;
                        if (static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                            static_cast<f64>(
                                (-(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))))) {
                            const u32 res_141 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>((-(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
                            val_143 = (param_b - (res_141 + 0xc0000000u));
                        } else {
                            const u32 res_142 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>((-(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))))));
                            val_143 = (param_b + res_142);
                        }
                        val_147 = val_143;
                    } else {
                        u32 val_146 = 0u;
                        if (static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) <
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
                            const u32 res_144 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))));
                            val_146 = (param_b - ((0x0u - res_144) + 0x40000000u));
                        } else {
                            const u32 res_145 = botw::abi::call<u32>(
                                0x030ab9a0u, static_cast<f32>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) /
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))))));
                            val_146 = (param_b - res_145);
                        }
                        val_147 = val_146;
                    }
                    val_148 = val_147;
                }
                val_149 = val_148;
            }
            val_202 = val_149;
        } else {
            const f32 ftmp_150 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
            const f32 ftmp_152 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
            const f32 ftmp_154 = static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))))));
            const f32 ftmp_156 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_156);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_150);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_152);
            f32 fval_166 = ftmp_150;
            f32 fval_169 = ftmp_156;
            if (!(!(static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                         static_cast<f64>(ftmp_154)))) > static_cast<f64>(0.0f)))) {
                const f32 ftmp_160 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                         static_cast<f64>(ftmp_154))))))) *
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                         static_cast<f64>(ftmp_154))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                  static_cast<f64>(ftmp_154))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                        ((static_cast<f64>(ftmp_156) *
                                                          static_cast<f64>(ftmp_156)) +
                                                         static_cast<f64>(ftmp_154))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_161 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                         static_cast<f64>(ftmp_154))))))) *
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                         static_cast<f64>(ftmp_154))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                  static_cast<f64>(ftmp_154))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                        ((static_cast<f64>(ftmp_156) *
                                                          static_cast<f64>(ftmp_156)) +
                                                         static_cast<f64>(ftmp_154))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_164 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_160);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_161);
                fval_166 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fval_169 = static_cast<f32>(
                    static_cast<f64>(ftmp_164) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                         static_cast<f64>(ftmp_154))))))) *
                                 static_cast<f64>((
                                     1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>((
                                         (static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                         static_cast<f64>(ftmp_154))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_156) * static_cast<f64>(ftmp_156)) +
                                  static_cast<f64>(ftmp_154))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                        ((static_cast<f64>(ftmp_156) *
                                                          static_cast<f64>(ftmp_156)) +
                                                         static_cast<f64>(ftmp_154))))))) *
                            static_cast<f64>(0.5f))))));
            }
            u32 val_201 = 0u;
            if (!(static_cast<f64>(fval_169) == static_cast<f64>(0.0f))) {
                u32 val_184 = 0u;
                if (static_cast<f64>(fval_169) < static_cast<f64>(0.0f)) {
                    u32 val_176 = 0u;
                    if (static_cast<f64>(fval_166) < static_cast<f64>(0.0f)) {
                        u32 val_172 = 0u;
                        if (static_cast<f64>(fval_169) > static_cast<f64>(fval_166)) {
                            const u32 res_170 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_169) /
                                                                  static_cast<f64>(fval_166))));
                            val_172 = (param_b - ((0x0u - res_170) + 0xc0000000u));
                        } else {
                            const u32 res_171 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_166) /
                                                                  static_cast<f64>(fval_169))));
                            val_172 = (param_b - (res_171 + 0x80000000u));
                        }
                        val_176 = val_172;
                    } else {
                        u32 val_175 = 0u;
                        if (static_cast<f64>((-(fval_169))) < static_cast<f64>(fval_166)) {
                            const u32 res_173 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>((-(static_cast<f32>(
                                    static_cast<f64>(fval_169) / static_cast<f64>(fval_166))))));
                            val_175 = (param_b - (res_173 + 0x40000000u));
                        } else {
                            const u32 res_174 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>((-(static_cast<f32>(
                                    static_cast<f64>(fval_166) / static_cast<f64>(fval_169))))));
                            val_175 = (param_b - ((0x0u - res_174) + 0x80000000u));
                        }
                        val_176 = val_175;
                    }
                    val_184 = val_176;
                } else {
                    u32 val_183 = 0u;
                    if (static_cast<f64>(fval_166) < static_cast<f64>(0.0f)) {
                        u32 val_179 = 0u;
                        if (static_cast<f64>(fval_169) < static_cast<f64>((-(fval_166)))) {
                            const u32 res_177 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>((-(static_cast<f32>(
                                    static_cast<f64>(fval_169) / static_cast<f64>(fval_166))))));
                            val_179 = (param_b - (res_177 + 0xc0000000u));
                        } else {
                            const u32 res_178 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>((-(static_cast<f32>(
                                    static_cast<f64>(fval_166) / static_cast<f64>(fval_169))))));
                            val_179 = (param_b + res_178);
                        }
                        val_183 = val_179;
                    } else {
                        u32 val_182 = 0u;
                        if (static_cast<f64>(fval_169) < static_cast<f64>(fval_166)) {
                            const u32 res_180 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_169) /
                                                                  static_cast<f64>(fval_166))));
                            val_182 = (param_b - ((0x0u - res_180) + 0x40000000u));
                        } else {
                            const u32 res_181 = botw::abi::call<u32>(
                                0x030ab9a0u,
                                static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_166) /
                                                                  static_cast<f64>(fval_169))));
                            val_182 = (param_b - res_181);
                        }
                        val_183 = val_182;
                    }
                    val_184 = val_183;
                }
                val_201 = val_184;
            } else {
                u32 val_200 = 0u;
                if (!(static_cast<f64>(fval_166) == static_cast<f64>(0.0f))) {
                    u32 val_199 = 0u;
                    if (static_cast<f64>(fval_169) < static_cast<f64>(0.0f)) {
                        u32 val_191 = 0u;
                        if (static_cast<f64>(fval_166) < static_cast<f64>(0.0f)) {
                            u32 val_187 = 0u;
                            if (static_cast<f64>(fval_169) > static_cast<f64>(fval_166)) {
                                const u32 res_185 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_169) /
                                                                      static_cast<f64>(fval_166))));
                                val_187 = (param_b - ((0x0u - res_185) + 0xc0000000u));
                            } else {
                                const u32 res_186 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_166) /
                                                                      static_cast<f64>(fval_169))));
                                val_187 = (param_b - (res_186 + 0x80000000u));
                            }
                            val_191 = val_187;
                        } else {
                            u32 val_190 = 0u;
                            if (static_cast<f64>((-(fval_169))) < static_cast<f64>(fval_166)) {
                                const u32 res_188 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(
                                        (-(static_cast<f32>(static_cast<f64>(fval_169) /
                                                            static_cast<f64>(fval_166))))));
                                val_190 = (param_b - (res_188 + 0x40000000u));
                            } else {
                                const u32 res_189 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(
                                        (-(static_cast<f32>(static_cast<f64>(fval_166) /
                                                            static_cast<f64>(fval_169))))));
                                val_190 = (param_b - ((0x0u - res_189) + 0x80000000u));
                            }
                            val_191 = val_190;
                        }
                        val_199 = val_191;
                    } else {
                        u32 val_198 = 0u;
                        if (static_cast<f64>(fval_166) < static_cast<f64>(0.0f)) {
                            u32 val_194 = 0u;
                            if (static_cast<f64>(fval_169) < static_cast<f64>((-(fval_166)))) {
                                const u32 res_192 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(
                                        (-(static_cast<f32>(static_cast<f64>(fval_169) /
                                                            static_cast<f64>(fval_166))))));
                                val_194 = (param_b - (res_192 + 0xc0000000u));
                            } else {
                                const u32 res_193 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(
                                        (-(static_cast<f32>(static_cast<f64>(fval_166) /
                                                            static_cast<f64>(fval_169))))));
                                val_194 = (param_b + res_193);
                            }
                            val_198 = val_194;
                        } else {
                            u32 val_197 = 0u;
                            if (static_cast<f64>(fval_169) < static_cast<f64>(fval_166)) {
                                const u32 res_195 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_169) /
                                                                      static_cast<f64>(fval_166))));
                                val_197 = (param_b - ((0x0u - res_195) + 0x40000000u));
                            } else {
                                const u32 res_196 = botw::abi::call<u32>(
                                    0x030ab9a0u,
                                    static_cast<f32>(static_cast<f32>(static_cast<f64>(fval_166) /
                                                                      static_cast<f64>(fval_169))));
                                val_197 = (param_b - res_196);
                            }
                            val_198 = val_197;
                        }
                        val_199 = val_198;
                    }
                    val_200 = val_199;
                } else {
                    val_200 = param_b;
                }
                val_201 = val_200;
            }
            val_202 = val_201;
        }
        val_203 = val_202;
    }
    botw::abi::call<void>(0x02650b90u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu), 0u,
                          val_203, 0u);
    const f32 ftmp_205 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_206 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_207 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    const f32 ftmp_208 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u));
    const f32 ftmp_209 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu))) +
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))))));
    const f32 ftmp_210 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu))) +
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))))));
    const f32 ftmp_211 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_212 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    const f32 ftmp_215 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    const f32 ftmp_216 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_217 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))) +
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))))))));
    const f32 ftmp_218 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))) +
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))))))));
    const f32 ftmp_219 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    const f32 ftmp_220 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    const f32 ftmp_225 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    const f32 ftmp_226 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    const f32 ftmp_227 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))) +
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))))))));
    const f32 ftmp_228 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))) +
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))))))));
    const f32 ftmp_229 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
    const f32 ftmp_230 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
    const f32 ftmp_231 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
    const f32 ftmp_232 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
    const f32 ftmp_233 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_217);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_218);
    const u32 tmp_235 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const f32 ftmp_236 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
    const f32 ftmp_238 = static_cast<f32>(
        static_cast<f64>(ftmp_207) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) +
        static_cast<f64>(ftmp_209));
    const f32 ftmp_239 = static_cast<f32>(
        static_cast<f64>(ftmp_208) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))) +
        static_cast<f64>(ftmp_210));
    const f32 ftmp_240 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_238);
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_239);
    const f32 ftmp_242 =
        static_cast<f32>(static_cast<f64>(ftmp_211) * static_cast<f64>(ftmp_232) +
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_205) *
                                                           static_cast<f64>(ftmp_231))));
    const f32 ftmp_243 =
        static_cast<f32>(static_cast<f64>(ftmp_212) * static_cast<f64>(ftmp_232) +
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_206) *
                                                           static_cast<f64>(ftmp_231))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_233);
    const f32 ftmp_244 =
        static_cast<f32>(static_cast<f64>(ftmp_225) * static_cast<f64>(ftmp_236) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_219) * static_cast<f64>(ftmp_230) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_215) *
                                                               static_cast<f64>(ftmp_229))))));
    const f32 ftmp_245 =
        static_cast<f32>(static_cast<f64>(ftmp_226) * static_cast<f64>(ftmp_236) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_220) * static_cast<f64>(ftmp_230) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_216) *
                                                               static_cast<f64>(ftmp_229))))));
    const f32 ftmp_246 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
    const f32 ftmp_248 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_227);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_228);
    const f32 ftmp_250 = static_cast<f32>(static_cast<f64>(ftmp_207) * static_cast<f64>(ftmp_246) +
                                          static_cast<f64>(ftmp_242));
    const f32 ftmp_251 = static_cast<f32>(static_cast<f64>(ftmp_208) * static_cast<f64>(ftmp_246) +
                                          static_cast<f64>(ftmp_243));
    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_250);
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_251);
    const f32 ftmp_252 =
        static_cast<f32>(static_cast<f64>(ftmp_219) * static_cast<f64>(ftmp_232) +
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_215) *
                                                           static_cast<f64>(ftmp_231))));
    const f32 ftmp_253 =
        static_cast<f32>(static_cast<f64>(ftmp_220) * static_cast<f64>(ftmp_232) +
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_216) *
                                                           static_cast<f64>(ftmp_231))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_244);
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_245);
    const f32 ftmp_254 = static_cast<f32>(static_cast<f64>(ftmp_225) * static_cast<f64>(ftmp_246) +
                                          static_cast<f64>(ftmp_252));
    const f32 ftmp_255 = static_cast<f32>(static_cast<f64>(ftmp_226) * static_cast<f64>(ftmp_246) +
                                          static_cast<f64>(ftmp_253));
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_240);
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_254);
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_255);
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_248);
    botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (tmp_235 + 0x1f8u));
    botw::abi::call<void>(0x037b4ddcu);
    return;
}

u32 helper_ai_026920e8(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    if (param_b != nullptr) {
        if (static_cast<s32>(param_c) == 7) {
            const u32 res_1 = virtualCall<u32>(param_b, 0x1cu, 35u);
            const u32 res_2 = botw::abi::call<u32>(0x03396390u, res_1);
            u32 val_3 = 0u;
            if (!(res_2 == 0u)) {
                val_3 = 1u;
            }
            const u32 res_4 = botw::abi::call<u32>(0x02691274u, self, val_3);
            if (res_4 != 0u) {
                const u32 res_5 = botw::abi::call<u32>(0x025a0e1cu, self, param_b, param_c);
                return res_5;
            } else {
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                      0x20u, 0x34u, 0x269293cu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0u;
                const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010aef0u;
                const u32 res_8 = botw::abi::call<u32>(0x0294e940u, tmp_7);
                botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                      res_8, local_buf.ptr(), 0xffffffffu);
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1010af08u>("\343\202\267\343\203\247\343\203\203\343\202\257"),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010af18u;
                botw::abi::call<void>(0x0370dcfcu,
                                      static_cast<u32>(fieldAt<be<u32>>(tmp_11, 0x394u)),
                                      local_buf.ptr(), 0u, 0u, 1u, 1u);
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                      0x20u, 0x34u, 0x26929d8u, 0u);
                return 1u;
            }
        } else {
            if (static_cast<s32>(param_c) != 8) {
                if (static_cast<s32>(param_c) != 6) {
                    const u32 res_14 = botw::abi::call<u32>(0x025a0e1cu, self, param_b, param_c);
                    return res_14;
                } else {
                    const u32 res_15 = botw::abi::call<u32>(0x02690f80u, self);
                    u32 val_47 = 0u;
                    u32 val_48 = 0u;
                    u32 val_49 = 0u;
                    u32 val_50 = 0u;
                    if (res_15 == 0u) {
                        botw::abi::call<void>(0x02b32b50u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        const u32 res_16 = botw::abi::call<u32>(0x026910b0u, self);
                        val_47 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                        val_48 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                        val_49 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                        val_50 = res_16;
                    } else {
                        auto* tmp_17 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 1u;
                        const u32 tmp_18 =
                            static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>());
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 2u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0u;
                        if (!(tmp_18 != 0u)) {
                            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                            botw::global_at<be<u32>, 0x104867b8u>() = 0x1010ab24u;
                        }
                        u32 val_43 = 0u;
                        u32 val_44 = 1u;
                        u32 val_45 = 2u;
                        u32 val_46 = 0xffffffffu;
                        if (!(tmp_17 == nullptr)) {
                            const u32 res_19 = virtualCall<u32>(tmp_17, 0xe8u, 0u);
                            u32 val_42 = 0u;
                            if (res_19 == 0u) {
                                val_42 = 0xffffffffu;
                            } else {
                                u32 val_41 = 0u;
                                if (tmp_17 == nullptr) {
                                    val_41 = 0xffffffffu;
                                } else {
                                    u32 loop_val_20 = 0u;
                                    u32 loop_val_21 = 3u;
                                    u32 loop_exit_33 = 0u;
                                    while (true) {
                                        const u32 res_34 = virtualCall<u32>(tmp_17, 0xe8u, 97u);
                                        auto* ptr_res_35 = botw::abi::call<void*>(
                                            0x033bccd8u, res_34, loop_val_20);
                                        if (!(static_cast<u32>(
                                                  botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
                                            botw::global_at<be<u32>, 0x10486440u>() = 1u;
                                            botw::global_at<be<u32>, 0x104864a4u>() = 0x1010ab04u;
                                        }
                                        if (ptr_res_35 == nullptr) {
                                            if ((loop_val_21 + 0xffffffffu) != 0u) {
                                                loop_val_20 = (loop_val_20 + 0x1u);
                                                loop_val_21 = (loop_val_21 + 0xffffffffu);
                                                continue;
                                            } else {
                                                loop_val_20 = (loop_val_20 + 0x1u);
                                                loop_val_21 = (loop_val_21 + 0xffffffffu);
                                                loop_exit_33 = 2u;
                                                break;
                                            }
                                        } else {
                                            const u32 res_38 = virtualCall<u32>(ptr_res_35, 0xe8u,
                                                                                0u, 0x104864a4u);
                                            if (res_38 == 0u) {
                                                if ((loop_val_21 + 0xffffffffu) != 0u) {
                                                    loop_val_20 = (loop_val_20 + 0x1u);
                                                    loop_val_21 = (loop_val_21 + 0xffffffffu);
                                                    continue;
                                                } else {
                                                    loop_val_20 = (loop_val_20 + 0x1u);
                                                    loop_val_21 = (loop_val_21 + 0xffffffffu);
                                                    loop_exit_33 = 2u;
                                                    break;
                                                }
                                            } else {
                                                if (ptr_res_35 == nullptr) {
                                                    if ((loop_val_21 + 0xffffffffu) != 0u) {
                                                        loop_val_20 = (loop_val_20 + 0x1u);
                                                        loop_val_21 = (loop_val_21 + 0xffffffffu);
                                                        continue;
                                                    } else {
                                                        loop_val_20 = (loop_val_20 + 0x1u);
                                                        loop_val_21 = (loop_val_21 + 0xffffffffu);
                                                        loop_exit_33 = 2u;
                                                        break;
                                                    }
                                                } else {
                                                    const u32 res_39 =
                                                        botw::abi::call<u32>(0x02c19940u);
                                                    if (res_39 == 0u) {
                                                        if ((loop_val_21 + 0xffffffffu) != 0u) {
                                                            loop_val_20 = (loop_val_20 + 0x1u);
                                                            loop_val_21 =
                                                                (loop_val_21 + 0xffffffffu);
                                                            continue;
                                                        } else {
                                                            loop_val_20 = (loop_val_20 + 0x1u);
                                                            loop_val_21 =
                                                                (loop_val_21 + 0xffffffffu);
                                                            loop_exit_33 = 2u;
                                                            break;
                                                        }
                                                    } else {
                                                        loop_exit_33 = 1u;
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    u32 val_40 = 0u;
                                    if (loop_exit_33 == 1u) {
                                        val_40 = loop_val_20;
                                    } else {
                                        val_40 = 0xffffffffu;
                                    }
                                    val_41 = val_40;
                                }
                                val_42 = val_41;
                            }
                            val_43 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                            val_44 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                            val_45 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                            val_46 = val_42;
                        }
                        val_47 = val_43;
                        val_48 = val_44;
                        val_49 = val_45;
                        val_50 = val_46;
                    }
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1010aed8u;
                    botw::abi::call<void>(0x026918acu, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), val_47,
                                          val_48, val_49, val_50);
                    if (static_cast<s32>(val_50) != 1) {
                        const char* child_name_51 =
                            rodataStr<0x1010aefcu>("\345\274\276\343\201\213\343\202\214");
                        if (!(static_cast<s32>(val_50) != 2)) {
                            child_name_51 =
                                rodataStr<0x1010af2cu>("\345\276\214\343\202\215\346\211\213\345"
                                                       "\274\276\343\201\213\343\202\214");
                        }
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_51,
                                         nullptr);
                    } else {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x1010aee0u>(
                                "\345\267\246\346\211\213\345\274\276\343\201\213\343\202\214"),
                            nullptr);
                    }
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1010af40u;
                    botw::abi::call<void>(0x026917b4u, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
                    return 1u;
                }
            } else {
                const u32 res_53 = virtualCall<u32>(param_b, 0x1cu, 35u);
                const u32 res_54 = botw::abi::call<u32>(0x03396390u, res_53);
                u32 val_55 = 0u;
                if (!(res_54 == 0u)) {
                    val_55 = 1u;
                }
                const u32 res_56 = botw::abi::call<u32>(0x02691274u, self, val_55);
                if (res_56 != 0u) {
                    const u32 res_57 = botw::abi::call<u32>(0x025a0e1cu, self, param_b, param_c);
                    return res_57;
                } else {
                    botw::abi::call<void>(0x0420cbd8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                                          0x34u, 0x269293cu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0u;
                    const u32 tmp_59 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010aef0u;
                    const u32 res_60 = botw::abi::call<u32>(0x0294e940u, tmp_59);
                    botw::abi::call<void>(0x030ec7dcu,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), res_60,
                                          local_buf.ptr(), 0xffffffffu);
                    botw::abi::call<void>(
                        0x037b8284u, self,
                        rodataStr<0x1010af08u>("\343\202\267\343\203\247\343\203\203\343\202\257"),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                    auto* tmp_63 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010af18u;
                    botw::abi::call<void>(0x0370dcfcu,
                                          static_cast<u32>(fieldAt<be<u32>>(tmp_63, 0x394u)),
                                          local_buf.ptr(), 0u, 0u, 1u, 1u);
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                                          0x34u, 0x26929d8u, 0u);
                    return 1u;
                }
            }
        }
    } else {
        return 0u;
    }
}

void helper_ai_028a2124(void* self) {
    botw::GuestLocal<LocalStorage<0x50u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_1;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_2;
    botw::abi::call<void>(0x0379864cu, tmp_3, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x3cu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x38u) =
        rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
    const u32 res_5 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
    if (res_5 == 0u) {
        auto* child_6 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        if (child_6 == nullptr) {
            return;
        } else {
            const bool flag_7 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
            if (flag_7) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                    rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                const u32 res_8 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                if (res_8 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                    const u32 res_9 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                    if (!(res_9 == 0u)) {
                        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)),
                                                         0x0u)) == 0u) {
                            botw::abi::call<void>(
                                0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                            const u32 res_10 = virtualCall<u32>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                            if (!(res_10 == 0u)) {
                                botw::abi::call<void>(0x031979fcu, res_10, 0u, 3u, 0u, 1u, 0u);
                            }
                        } else {
                            botw::abi::call<void>(
                                0x037970d4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                            const u32 res_11 = virtualCall<u32>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                            if (!(res_11 == 0u)) {
                                botw::abi::call<void>(0x031979fcu, res_11, 0u, 3u, 0u, 1u, 0u);
                            }
                        }
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                    return;
                } else {
                    virtualCall<void>(self, 0xcu, 33u);
                    return;
                }
            } else {
                const bool flag_12 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
                if (flag_12) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                        rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                    const u32 res_13 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                    if (res_13 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                        const u32 res_14 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                        if (!(res_14 == 0u)) {
                            if (static_cast<u32>(fieldAt<u8>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u) {
                                botw::abi::call<void>(
                                    0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                    0u);
                                const u32 res_15 = virtualCall<u32>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                if (!(res_15 == 0u)) {
                                    botw::abi::call<void>(0x031979fcu, res_15, 0u, 3u, 0u, 1u, 0u);
                                }
                            } else {
                                botw::abi::call<void>(
                                    0x037970d4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                    0u);
                                const u32 res_16 = virtualCall<u32>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                if (!(res_16 == 0u)) {
                                    botw::abi::call<void>(0x031979fcu, res_16, 0u, 3u, 0u, 1u, 0u);
                                }
                            }
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        }
                        return;
                    } else {
                        virtualCall<void>(self, 0xcu, 33u);
                        return;
                    }
                } else {
                    const bool flag_17 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_6));
                    if (!flag_17) {
                        return;
                    } else {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                        const u32 res_18 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                        if (res_18 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                            const u32 res_19 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                            if (!(res_19 == 0u)) {
                                if (static_cast<u32>(fieldAt<u8>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u) {
                                    botw::abi::call<void>(
                                        0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        0u);
                                    const u32 res_20 = virtualCall<u32>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                    if (!(res_20 == 0u)) {
                                        botw::abi::call<void>(0x031979fcu, res_20, 0u, 3u, 0u, 1u,
                                                              0u);
                                    }
                                } else {
                                    botw::abi::call<void>(
                                        0x037970d4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        0u);
                                    const u32 res_21 = virtualCall<u32>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                    if (!(res_21 == 0u)) {
                                        botw::abi::call<void>(0x031979fcu, res_21, 0u, 3u, 0u, 1u,
                                                              0u);
                                    }
                                }
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            }
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 33u);
                            return;
                        }
                    }
                }
            }
        }
    } else {
        auto* child_22 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
        fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10153344u>("EyePos");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x28a2660u;
        void* loop_ptr_23 = child_22;
        u32 loop_exit_39 = 0u;
        while (true) {
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_23, 0xbu)) >> 7u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x028a2660u, (reinterpret_cast<u8*>(loop_ptr_23) + 0x4u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      local_buf.ptr());
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_23, 0xbu)) >> 4u) & 0x1u) == 0u) {
                    loop_exit_39 = 2u;
                    break;
                } else {
                    auto* child_40 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_23)
                                         ->vcallGetCurrentChild();
                    if (child_40 != nullptr) {
                        loop_ptr_23 = child_40;
                        continue;
                    } else {
                        loop_ptr_23 = child_40;
                        loop_exit_39 = 2u;
                        break;
                    }
                }
            } else {
                loop_exit_39 = 1u;
                break;
            }
        }
        if (loop_exit_39 == 1u) {
            const u32 res_41 = virtualCall<u32>(loop_ptr_23, 0xcu, 23u);
            if (static_cast<s32>(res_41) <= 0) {
            } else {
                u32 loop_val_42 = res_41;
                u32 loop_val_43 = 0u;
                while (true) {
                    const u32 res_55 = virtualCall<u32>(loop_ptr_23, 0xcu, 29u, loop_val_43);
                    const u32 tmp_56 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    const u32 tmp_57 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_57;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_56;
                    botw::abi::call<void>(
                        0x028a2820u, res_55, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                        local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if ((loop_val_42 + 0xffffffffu) != 0u) {
                        loop_val_42 = (loop_val_42 + 0xffffffffu);
                        loop_val_43 = (loop_val_43 + 0x1u);
                        continue;
                    } else {
                        loop_val_42 = (loop_val_42 + 0xffffffffu);
                        loop_val_43 = (loop_val_43 + 0x1u);
                        break;
                    }
                }
            }
            auto* tmp_58 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            auto* tmp_59 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
            const f32 ftmp_60 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_60);
            const u32 tmp_62 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
            const f32 ftmp_63 = static_cast<f32>(fieldAt<be<f32>>(tmp_58, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_63);
            const u32 tmp_65 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
            const f32 ftmp_66 = static_cast<f32>(fieldAt<be<f32>>(tmp_58, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_66);
            const u32 tmp_68 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_65;
            fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_68;
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_62;
            const f32 ftmp_69 = static_cast<f32>(fieldAt<be<f32>>(tmp_59, 0x0u));
            const f32 fres_71 =
                botw::abi::call<f32>(0x03c6fcc8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
            if (!(static_cast<f64>(fres_71) >
                  static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(ftmp_69) * static_cast<f64>(ftmp_69))))) {
                auto* child_72 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                if (child_72 == nullptr) {
                    return;
                } else {
                    const bool flag_73 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_72));
                    if (flag_73) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                        const u32 res_74 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                        if (res_74 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                            const u32 res_75 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                            if (!(res_75 == 0u)) {
                                if (static_cast<u32>(fieldAt<u8>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u) {
                                    botw::abi::call<void>(
                                        0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        0u);
                                    const u32 res_76 = virtualCall<u32>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                    if (!(res_76 == 0u)) {
                                        botw::abi::call<void>(0x031979fcu, res_76, 0u, 3u, 0u, 1u,
                                                              0u);
                                    }
                                } else {
                                    botw::abi::call<void>(
                                        0x037970d4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        0u);
                                    const u32 res_77 = virtualCall<u32>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                    if (!(res_77 == 0u)) {
                                        botw::abi::call<void>(0x031979fcu, res_77, 0u, 3u, 0u, 1u,
                                                              0u);
                                    }
                                }
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            }
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 33u);
                            return;
                        }
                    } else {
                        const bool flag_78 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_72));
                        if (flag_78) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                            const u32 res_79 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                            if (res_79 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                                const u32 res_80 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                                if (!(res_80 == 0u)) {
                                    if (static_cast<u32>(fieldAt<u8>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) ==
                                        0u) {
                                        botw::abi::call<void>(
                                            0x0378a24cu,
                                            static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                                        const u32 res_81 = virtualCall<u32>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                        if (!(res_81 == 0u)) {
                                            botw::abi::call<void>(0x031979fcu, res_81, 0u, 3u, 0u,
                                                                  1u, 0u);
                                        }
                                    } else {
                                        botw::abi::call<void>(
                                            0x037970d4u,
                                            static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                                        const u32 res_82 = virtualCall<u32>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                        if (!(res_82 == 0u)) {
                                            botw::abi::call<void>(0x031979fcu, res_82, 0u, 3u, 0u,
                                                                  1u, 0u);
                                        }
                                    }
                                    aiSetFinished(
                                        reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                }
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 33u);
                                return;
                            }
                        } else {
                            const bool flag_83 = aiIsChildChangeable(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_72));
                            if (!flag_83) {
                                return;
                            } else {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                    rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                                const u32 res_84 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                                if (res_84 == 0u) {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                                    const u32 res_85 = botw::abi::call<u32>(
                                        0x037b82e8u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                                    if (!(res_85 == 0u)) {
                                        if (static_cast<u32>(fieldAt<u8>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) ==
                                            0u) {
                                            botw::abi::call<void>(
                                                0x0378a24cu,
                                                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                                            const u32 res_86 = virtualCall<u32>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u,
                                                96u);
                                            if (!(res_86 == 0u)) {
                                                botw::abi::call<void>(0x031979fcu, res_86, 0u, 3u,
                                                                      0u, 1u, 0u);
                                            }
                                        } else {
                                            botw::abi::call<void>(
                                                0x037970d4u,
                                                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                                            const u32 res_87 = virtualCall<u32>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u,
                                                96u);
                                            if (!(res_87 == 0u)) {
                                                botw::abi::call<void>(0x031979fcu, res_87, 0u, 3u,
                                                                      0u, 1u, 0u);
                                            }
                                        }
                                        aiSetFinished(
                                            reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    }
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 33u);
                                    return;
                                }
                            }
                        }
                    }
                }
            } else {
                virtualCall<void>(self, 0xcu, 33u);
                return;
            }
        } else {
            auto* tmp_88 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            auto* tmp_89 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
            const f32 ftmp_90 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_90);
            const u32 tmp_92 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
            const f32 ftmp_93 = static_cast<f32>(fieldAt<be<f32>>(tmp_88, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_93);
            const u32 tmp_95 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
            const f32 ftmp_96 = static_cast<f32>(fieldAt<be<f32>>(tmp_88, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_96);
            const u32 tmp_98 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_95;
            fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_98;
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_92;
            const f32 ftmp_99 = static_cast<f32>(fieldAt<be<f32>>(tmp_89, 0x0u));
            const f32 fres_101 =
                botw::abi::call<f32>(0x03c6fcc8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
            if (!(static_cast<f64>(fres_101) >
                  static_cast<f64>(
                      static_cast<f32>(static_cast<f64>(ftmp_99) * static_cast<f64>(ftmp_99))))) {
                auto* child_102 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                if (child_102 == nullptr) {
                    return;
                } else {
                    const bool flag_103 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_102));
                    if (flag_103) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                        const u32 res_104 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                        if (res_104 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                            const u32 res_105 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                            if (!(res_105 == 0u)) {
                                if (static_cast<u32>(fieldAt<u8>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u) {
                                    botw::abi::call<void>(
                                        0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        0u);
                                    const u32 res_106 = virtualCall<u32>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                    if (!(res_106 == 0u)) {
                                        botw::abi::call<void>(0x031979fcu, res_106, 0u, 3u, 0u, 1u,
                                                              0u);
                                    }
                                } else {
                                    botw::abi::call<void>(
                                        0x037970d4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                        0u);
                                    const u32 res_107 = virtualCall<u32>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                    if (!(res_107 == 0u)) {
                                        botw::abi::call<void>(0x031979fcu, res_107, 0u, 3u, 0u, 1u,
                                                              0u);
                                    }
                                }
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            }
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 33u);
                            return;
                        }
                    } else {
                        const bool flag_108 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_102));
                        if (flag_108) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                            const u32 res_109 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                            if (res_109 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                                const u32 res_110 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                                if (!(res_110 == 0u)) {
                                    if (static_cast<u32>(fieldAt<u8>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) ==
                                        0u) {
                                        botw::abi::call<void>(
                                            0x0378a24cu,
                                            static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                                        const u32 res_111 = virtualCall<u32>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                        if (!(res_111 == 0u)) {
                                            botw::abi::call<void>(0x031979fcu, res_111, 0u, 3u, 0u,
                                                                  1u, 0u);
                                        }
                                    } else {
                                        botw::abi::call<void>(
                                            0x037970d4u,
                                            static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                                        const u32 res_112 = virtualCall<u32>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
                                        if (!(res_112 == 0u)) {
                                            botw::abi::call<void>(0x031979fcu, res_112, 0u, 3u, 0u,
                                                                  1u, 0u);
                                        }
                                    }
                                    aiSetFinished(
                                        reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                }
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 33u);
                                return;
                            }
                        } else {
                            const bool flag_113 = aiIsChildChangeable(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_102));
                            if (!flag_113) {
                                return;
                            } else {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                                    rodataStr<0x1015334cu>("\347\235\200\345\274\276\345\211\215");
                                const u32 res_114 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                                if (res_114 == 0u) {
                                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                        rodataStr<0x10263910u>("");
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10153358u;
                                    const u32 res_115 = botw::abi::call<u32>(
                                        0x037b82e8u, self,
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                                    if (!(res_115 == 0u)) {
                                        if (static_cast<u32>(fieldAt<u8>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) ==
                                            0u) {
                                            botw::abi::call<void>(
                                                0x0378a24cu,
                                                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                                            const u32 res_116 = virtualCall<u32>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u,
                                                96u);
                                            if (!(res_116 == 0u)) {
                                                botw::abi::call<void>(0x031979fcu, res_116, 0u, 3u,
                                                                      0u, 1u, 0u);
                                            }
                                        } else {
                                            botw::abi::call<void>(
                                                0x037970d4u,
                                                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
                                            const u32 res_117 = virtualCall<u32>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u,
                                                96u);
                                            if (!(res_117 == 0u)) {
                                                botw::abi::call<void>(0x031979fcu, res_117, 0u, 3u,
                                                                      0u, 1u, 0u);
                                            }
                                        }
                                        aiSetFinished(
                                            reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    }
                                    return;
                                } else {
                                    virtualCall<void>(self, 0xcu, 33u);
                                    return;
                                }
                            }
                        }
                    }
                }
            } else {
                virtualCall<void>(self, 0xcu, 33u);
                return;
            }
        }
    }
}

void helper_ai_024fba7c(void* self) {
    botw::GuestLocal<LocalStorage<0x4cu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x44u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x40u) =
        rodataStr<0x100d04c4u>("\345\245\275\347\211\251\347\231\272\350\246\213");
    const u32 res_2 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
    if (res_2 == 0u) {
        botw::abi::call<void>(0x02673088u, self);
        return;
    } else {
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2c4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x3cu) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x34u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_3) == -1) {
            botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                                  0u);
            auto* ptr_res_4 = botw::abi::call<void*>(
                0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u));
            const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0xcu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_5);
            const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x1cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_7);
            const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_4, 0x2cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
        } else {
            const u32 res_11 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x2c0u)));
            auto* ptr_res_12 = botw::abi::call<void*>(
                0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x2c0u)),
                static_cast<u32>(fieldAt<be<u32>>(self, 0x2c4u)));
            if (!(ptr_res_12 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d0124u;
                }
                const u32 res_15 = virtualCall<u32>(ptr_res_12, 0xe8u, 0u);
                void* ptr_val_16 = ptr_res_12;
                if (!(res_15 != 0u)) {
                    ptr_val_16 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                                      ptr_val_16);
            }
            if (res_11 == 0u) {
                auto* ptr_res_17 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u));
                const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_17, 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
                const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_17, 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_20);
                const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_17, 0x2cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_22);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_11);
                auto* ptr_res_24 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u));
                const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0xcu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_25);
                const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0x1cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_27);
                const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0x2cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_29);
            }
        }
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u16>>(local_buf.ptr(), 0x14u) = static_cast<u16>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x30ec3d8u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d04acu>("TargetActor");
        fieldAt<be<u16>>(local_buf.ptr(), 0x16u) = static_cast<u16>(0xffffffffu);
        void* loop_ptr_31 = child_1;
        u32 loop_exit_48 = 0u;
        while (true) {
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_31, 0xbu)) >> 7u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x030ec3d8u, (reinterpret_cast<u8*>(loop_ptr_31) + 0x4u),
                                      (reinterpret_cast<u8*>(self) + 0x2c0u), local_buf.ptr());
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_31, 0xbu)) >> 4u) & 0x1u) == 0u) {
                    loop_exit_48 = 2u;
                    break;
                } else {
                    auto* child_49 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_31)
                                         ->vcallGetCurrentChild();
                    if (child_49 != nullptr) {
                        loop_ptr_31 = child_49;
                        continue;
                    } else {
                        loop_ptr_31 = child_49;
                        loop_exit_48 = 2u;
                        break;
                    }
                }
            } else {
                loop_exit_48 = 1u;
                break;
            }
        }
        if (loop_exit_48 == 1u) {
            const u32 res_50 = virtualCall<u32>(loop_ptr_31, 0xcu, 23u);
            if (!(static_cast<s32>(res_50) <= 0)) {
                u32 loop_val_51 = res_50;
                u32 loop_val_52 = 0u;
                while (true) {
                    const u32 res_67 = virtualCall<u32>(loop_ptr_31, 0xcu, 29u, loop_val_52);
                    const u32 tmp_68 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                    const u32 tmp_69 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_68;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_69;
                    botw::abi::call<void>(0x024fdb48u, res_67,
                                          (reinterpret_cast<u8*>(self) + 0x2c0u), local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                    if ((loop_val_51 + 0xffffffffu) != 0u) {
                        loop_val_51 = (loop_val_51 + 0xffffffffu);
                        loop_val_52 = (loop_val_52 + 0x1u);
                        continue;
                    } else {
                        loop_val_51 = (loop_val_51 + 0xffffffffu);
                        loop_val_52 = (loop_val_52 + 0x1u);
                        break;
                    }
                }
            }
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u16>>(local_buf.ptr(), 0x1cu) = static_cast<u16>(0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x24fd7acu;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d04b8u;
            fieldAt<be<u16>>(local_buf.ptr(), 0x1eu) = static_cast<u16>(0xffffffffu);
            void* loop_ptr_70 = child_1;
            u32 loop_exit_87 = 0u;
            while (true) {
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_70, 0xbu)) >> 7u) & 0x1u) == 0u) {
                    botw::abi::call<void>(0x024fd7acu, (reinterpret_cast<u8*>(loop_ptr_70) + 0x4u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                          local_buf.ptr());
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_70, 0xbu)) >> 4u) & 0x1u) == 0u) {
                        loop_exit_87 = 2u;
                        break;
                    } else {
                        auto* child_88 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_70)
                                             ->vcallGetCurrentChild();
                        if (child_88 != nullptr) {
                            loop_ptr_70 = child_88;
                            continue;
                        } else {
                            loop_ptr_70 = child_88;
                            loop_exit_87 = 2u;
                            break;
                        }
                    }
                } else {
                    loop_exit_87 = 1u;
                    break;
                }
            }
            if (loop_exit_87 == 1u) {
                const u32 res_89 = virtualCall<u32>(loop_ptr_70, 0xcu, 23u);
                if (static_cast<s32>(res_89) <= 0) {
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), 2u);
                    return;
                } else {
                    u32 loop_val_90 = 0u;
                    u32 loop_val_91 = res_89;
                    while (true) {
                        const u32 res_107 = virtualCall<u32>(loop_ptr_70, 0xcu, 29u, loop_val_90);
                        const u32 tmp_108 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                        const u32 tmp_109 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_108;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_109;
                        botw::abi::call<void>(
                            0x024fd9fcu, res_107, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
                        if ((loop_val_91 + 0xffffffffu) != 0u) {
                            loop_val_90 = (loop_val_90 + 0x1u);
                            loop_val_91 = (loop_val_91 + 0xffffffffu);
                            continue;
                        } else {
                            loop_val_90 = (loop_val_90 + 0x1u);
                            loop_val_91 = (loop_val_91 + 0xffffffffu);
                            break;
                        }
                    }
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), 2u);
                    return;
                }
            } else {
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                                      2u);
                return;
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u16>>(local_buf.ptr(), 0x1cu) = static_cast<u16>(0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x24fd7acu;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d04b8u;
            fieldAt<be<u16>>(local_buf.ptr(), 0x1eu) = static_cast<u16>(0xffffffffu);
            void* loop_ptr_110 = child_1;
            u32 loop_exit_127 = 0u;
            while (true) {
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_110, 0xbu)) >> 7u) & 0x1u) == 0u) {
                    botw::abi::call<void>(0x024fd7acu, (reinterpret_cast<u8*>(loop_ptr_110) + 0x4u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                          local_buf.ptr());
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_110, 0xbu)) >> 4u) & 0x1u) == 0u) {
                        loop_exit_127 = 2u;
                        break;
                    } else {
                        auto* child_128 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_110)
                                              ->vcallGetCurrentChild();
                        if (child_128 != nullptr) {
                            loop_ptr_110 = child_128;
                            continue;
                        } else {
                            loop_ptr_110 = child_128;
                            loop_exit_127 = 2u;
                            break;
                        }
                    }
                } else {
                    loop_exit_127 = 1u;
                    break;
                }
            }
            if (loop_exit_127 == 1u) {
                const u32 res_129 = virtualCall<u32>(loop_ptr_110, 0xcu, 23u);
                if (static_cast<s32>(res_129) <= 0) {
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), 2u);
                    return;
                } else {
                    u32 loop_val_130 = 0u;
                    u32 loop_val_131 = res_129;
                    while (true) {
                        const u32 res_147 = virtualCall<u32>(loop_ptr_110, 0xcu, 29u, loop_val_130);
                        const u32 tmp_148 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                        const u32 tmp_149 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_148;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_149;
                        botw::abi::call<void>(
                            0x024fd9fcu, res_147, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
                        if ((loop_val_131 + 0xffffffffu) != 0u) {
                            loop_val_130 = (loop_val_130 + 0x1u);
                            loop_val_131 = (loop_val_131 + 0xffffffffu);
                            continue;
                        } else {
                            loop_val_130 = (loop_val_130 + 0x1u);
                            loop_val_131 = (loop_val_131 + 0xffffffffu);
                            break;
                        }
                    }
                    botw::abi::call<void>(0x031f9d70u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u), 2u);
                    return;
                }
            } else {
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                                      2u);
                return;
            }
        }
    }
}

void helper_ai_029614b8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x6c4u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x38u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) =
        rodataStr<0x1016e84cu>("\346\250\252\347\247\273\345\213\225\345\233\236\351\201\277");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u));
    if (res_1 == 0u) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu), 0x20u,
                              0x34u, 0x29625e4u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x6bcu) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) = rodataStr<0x1016e85cu>("TargetPos");
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu), res_3,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) = rodataStr<0x1016e844u>("RotDir");
        botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                              param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                              0xffffffffu);
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x1016e84cu>("\346\250\252\347\247\273\345\213\225\345\233\236\351\201\277"),
            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu), 0x20u,
                              0x34u, 0x2962680u, 0u);
        return;
    } else {
        auto* child_4 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const u32 res_5 = virtualCall<u32>(self, 0xcu, 33u);
        fieldAt<be<u16>>(local_buf.ptr(), 0xcu) = static_cast<u16>(0u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x296257cu;
        fieldAt<be<u16>>(local_buf.ptr(), 0xeu) = static_cast<u16>(0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1016e85cu>("TargetPos");
        void* loop_ptr_6 = child_4;
        u32 loop_exit_22 = 0u;
        while (true) {
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 7u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x0296257cu, (reinterpret_cast<u8*>(loop_ptr_6) + 0x4u),
                                      res_5, local_buf.ptr());
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 4u) & 0x1u) == 0u) {
                    loop_exit_22 = 2u;
                    break;
                } else {
                    auto* child_23 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_6)
                                         ->vcallGetCurrentChild();
                    if (child_23 != nullptr) {
                        loop_ptr_6 = child_23;
                        continue;
                    } else {
                        loop_ptr_6 = child_23;
                        loop_exit_22 = 2u;
                        break;
                    }
                }
            } else {
                loop_exit_22 = 1u;
                break;
            }
        }
        if (loop_exit_22 == 1u) {
            const u32 res_24 = virtualCall<u32>(loop_ptr_6, 0xcu, 23u);
            void* ptr_val_46 = nullptr;
            if (static_cast<s32>(res_24) <= 0) {
                auto* child_25 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = param_b;
                ptr_val_46 = child_25;
            } else {
                u32 loop_val_26 = res_24;
                u32 loop_val_27 = 0u;
                while (true) {
                    const u32 res_42 = virtualCall<u32>(loop_ptr_6, 0xcu, 29u, loop_val_27);
                    const u32 tmp_43 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    const u32 tmp_44 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_43;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_44;
                    botw::abi::call<void>(0x0296287cu, res_42, res_5, local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                    if ((loop_val_26 + 0xffffffffu) != 0u) {
                        loop_val_26 = (loop_val_26 + 0xffffffffu);
                        loop_val_27 = (loop_val_27 + 0x1u);
                        continue;
                    } else {
                        loop_val_26 = (loop_val_26 + 0xffffffffu);
                        loop_val_27 = (loop_val_27 + 0x1u);
                        break;
                    }
                }
                auto* child_45 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = param_b;
                ptr_val_46 = child_45;
            }
            fieldAt<be<u16>>(local_buf.ptr(), 0x14u) = static_cast<u16>(0u);
            fieldAt<be<u16>>(local_buf.ptr(), 0x16u) = static_cast<u16>(0xffffffffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x2962528u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1016e844u>("RotDir");
            void* loop_ptr_47 = ptr_val_46;
            u32 loop_exit_61 = 0u;
            while (true) {
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_47, 0xbu)) >> 7u) & 0x1u) == 0u) {
                    botw::abi::call<void>(0x02962528u, (reinterpret_cast<u8*>(loop_ptr_47) + 0x4u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                          local_buf.ptr());
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_47, 0xbu)) >> 4u) & 0x1u) == 0u) {
                        loop_exit_61 = 3u;
                        break;
                    } else {
                        auto* child_62 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_47)
                                             ->vcallGetCurrentChild();
                        if (child_62 != nullptr) {
                            loop_ptr_47 = child_62;
                            continue;
                        } else {
                            loop_ptr_47 = child_62;
                            loop_exit_61 = 2u;
                            break;
                        }
                    }
                } else {
                    loop_exit_61 = 1u;
                    break;
                }
            }
            if (loop_exit_61 == 1u) {
                const u32 res_63 = virtualCall<u32>(
                    loop_ptr_47, 0xcu, 23u, rawPtr(fieldAt<gptr<void>>(loop_ptr_47, 0xcu)),
                    static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(loop_ptr_47, 0xcu)), 0xc4u)));
                if (static_cast<s32>(res_63) <= 0) {
                    return;
                } else {
                    u32 loop_val_64 = res_63;
                    u32 loop_val_65 = 0u;
                    while (true) {
                        const u32 res_66 = virtualCall<u32>(loop_ptr_47, 0xcu, 29u, loop_val_65);
                        const u32 tmp_67 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                        const u32 tmp_68 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_67;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_68;
                        botw::abi::call<void>(
                            0x02962730u, res_66, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                        if ((loop_val_64 + 0xffffffffu) != 0u) {
                            loop_val_64 = (loop_val_64 + 0xffffffffu);
                            loop_val_65 = (loop_val_65 + 0x1u);
                            continue;
                        } else {
                            loop_val_64 = (loop_val_64 + 0xffffffffu);
                            loop_val_65 = (loop_val_65 + 0x1u);
                            break;
                        }
                    }
                    return;
                }
            } else if (loop_exit_61 == 2u) {
                return;
            } else {
                return;
            }
        } else {
            auto* child_69 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = param_b;
            fieldAt<be<u16>>(local_buf.ptr(), 0x14u) = static_cast<u16>(0u);
            fieldAt<be<u16>>(local_buf.ptr(), 0x16u) = static_cast<u16>(0xffffffffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x2962528u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1016e844u>("RotDir");
            void* loop_ptr_70 = child_69;
            u32 loop_exit_84 = 0u;
            while (true) {
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_70, 0xbu)) >> 7u) & 0x1u) == 0u) {
                    botw::abi::call<void>(0x02962528u, (reinterpret_cast<u8*>(loop_ptr_70) + 0x4u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                          local_buf.ptr());
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_70, 0xbu)) >> 4u) & 0x1u) == 0u) {
                        loop_exit_84 = 3u;
                        break;
                    } else {
                        auto* child_85 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_70)
                                             ->vcallGetCurrentChild();
                        if (child_85 != nullptr) {
                            loop_ptr_70 = child_85;
                            continue;
                        } else {
                            loop_ptr_70 = child_85;
                            loop_exit_84 = 2u;
                            break;
                        }
                    }
                } else {
                    loop_exit_84 = 1u;
                    break;
                }
            }
            if (loop_exit_84 == 1u) {
                const u32 res_86 = virtualCall<u32>(
                    loop_ptr_70, 0xcu, 23u, rawPtr(fieldAt<gptr<void>>(loop_ptr_70, 0xcu)),
                    static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(loop_ptr_70, 0xcu)), 0xc4u)));
                if (static_cast<s32>(res_86) <= 0) {
                    return;
                } else {
                    u32 loop_val_87 = res_86;
                    u32 loop_val_88 = 0u;
                    while (true) {
                        const u32 res_89 = virtualCall<u32>(loop_ptr_70, 0xcu, 29u, loop_val_88);
                        const u32 tmp_90 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
                        const u32 tmp_91 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_90;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_91;
                        botw::abi::call<void>(
                            0x02962730u, res_89, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                        if ((loop_val_87 + 0xffffffffu) != 0u) {
                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                            loop_val_88 = (loop_val_88 + 0x1u);
                            continue;
                        } else {
                            loop_val_87 = (loop_val_87 + 0xffffffffu);
                            loop_val_88 = (loop_val_88 + 0x1u);
                            break;
                        }
                    }
                    return;
                }
            } else if (loop_exit_84 == 2u) {
                return;
            } else {
                return;
            }
        }
    }
}

void helper_ai_025f7ecc(void* self) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
            rodataStr<0x100f2f54u>("\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        if (res_3 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                rodataStr<0x100f2f4cu>("\345\233\236\350\273\242");
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
            if (res_4 == 0u) {
                const u32 res_5 = virtualCall<u32>(self, 0xcu, 33u);
                if (res_5 == 0u) {
                    botw::abi::call<void>(0x025f7ce8u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025f7c28u, self);
                    return;
                }
            } else {
                const u32 res_6 = virtualCall<u32>(self, 0xcu, 34u);
                if (res_6 != 0u) {
                    botw::abi::call<void>(0x025f7c28u, self);
                    return;
                } else {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        } else {
            const bool flag_7 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_7) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    } else {
        const bool flag_8 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_8) {
            const bool flag_9 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_9) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x100f2f54u>(
                    "\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263");
                const u32 res_10 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                if ((res_10 ^ 0x1u) == 0u) {
                    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
                    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2f64u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x25f8680u;
                    void* loop_ptr_12 = child_1;
                    u32 loop_exit_26 = 0u;
                    while (true) {
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_12, 0xbu)) >> 7u) & 0x1u) ==
                            0u) {
                            botw::abi::call<void>(0x025f8680u,
                                                  (reinterpret_cast<u8*>(loop_ptr_12) + 0x4u),
                                                  tmp_11, local_buf.ptr());
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_12, 0xbu)) >> 4u) & 0x1u) ==
                                0u) {
                                loop_exit_26 = 2u;
                                break;
                            } else {
                                auto* child_27 =
                                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_12)
                                        ->vcallGetCurrentChild();
                                if (child_27 != nullptr) {
                                    loop_ptr_12 = child_27;
                                    continue;
                                } else {
                                    loop_ptr_12 = child_27;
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
                        const u32 res_28 = virtualCall<u32>(loop_ptr_12, 0xcu, 23u);
                        if (static_cast<s32>(res_28) <= 0) {
                            return;
                        } else {
                            u32 loop_val_29 = res_28;
                            u32 loop_val_30 = 0u;
                            while (true) {
                                const u32 res_31 =
                                    virtualCall<u32>(loop_ptr_12, 0xcu, 29u, loop_val_30);
                                const u32 tmp_32 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                                const u32 tmp_33 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_32;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_33;
                                botw::abi::call<void>(
                                    0x025f89d0u, res_31, tmp_11, local_buf.ptr(),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                                if ((loop_val_29 + 0xffffffffu) != 0u) {
                                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                                    loop_val_30 = (loop_val_30 + 0x1u);
                                    continue;
                                } else {
                                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                                    loop_val_30 = (loop_val_30 + 0x1u);
                                    break;
                                }
                            }
                            return;
                        }
                    } else {
                        return;
                    }
                } else {
                    const u32 res_34 = virtualCall<u32>(self, 0xcu, 34u);
                    if (res_34 == 0u) {
                        const u32 tmp_35 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
                        fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2f64u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x25f8680u;
                        void* loop_ptr_36 = child_1;
                        u32 loop_exit_50 = 0u;
                        while (true) {
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_36, 0xbu)) >> 7u) & 0x1u) ==
                                0u) {
                                botw::abi::call<void>(0x025f8680u,
                                                      (reinterpret_cast<u8*>(loop_ptr_36) + 0x4u),
                                                      tmp_35, local_buf.ptr());
                                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_36, 0xbu)) >> 4u) &
                                     0x1u) == 0u) {
                                    loop_exit_50 = 2u;
                                    break;
                                } else {
                                    auto* child_51 =
                                        reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_36)
                                            ->vcallGetCurrentChild();
                                    if (child_51 != nullptr) {
                                        loop_ptr_36 = child_51;
                                        continue;
                                    } else {
                                        loop_ptr_36 = child_51;
                                        loop_exit_50 = 2u;
                                        break;
                                    }
                                }
                            } else {
                                loop_exit_50 = 1u;
                                break;
                            }
                        }
                        if (loop_exit_50 == 1u) {
                            const u32 res_52 = virtualCall<u32>(loop_ptr_36, 0xcu, 23u);
                            if (static_cast<s32>(res_52) <= 0) {
                                return;
                            } else {
                                u32 loop_val_53 = res_52;
                                u32 loop_val_54 = 0u;
                                while (true) {
                                    const u32 res_55 =
                                        virtualCall<u32>(loop_ptr_36, 0xcu, 29u, loop_val_54);
                                    const u32 tmp_56 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                                    const u32 tmp_57 =
                                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_56;
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_57;
                                    botw::abi::call<void>(
                                        0x025f89d0u, res_55, tmp_35, local_buf.ptr(),
                                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                                    if ((loop_val_53 + 0xffffffffu) != 0u) {
                                        loop_val_53 = (loop_val_53 + 0xffffffffu);
                                        loop_val_54 = (loop_val_54 + 0x1u);
                                        continue;
                                    } else {
                                        loop_val_53 = (loop_val_53 + 0xffffffffu);
                                        loop_val_54 = (loop_val_54 + 0x1u);
                                        break;
                                    }
                                }
                                return;
                            }
                        } else {
                            return;
                        }
                    } else {
                        const u32 res_58 = virtualCall<u32>(self, 0xcu, 33u);
                        if (res_58 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) =
                                rodataStr<0x100f2f4cu>("\345\233\236\350\273\242");
                            const u32 res_59 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                            if ((res_59 ^ 0x1u) == 0u) {
                                const u32 tmp_60 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
                                fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<be<u16>>(local_buf.ptr(), 0xau) =
                                    static_cast<u16>(0xffffffffu);
                                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2f64u;
                                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x25f8680u;
                                void* loop_ptr_61 = child_1;
                                u32 loop_exit_75 = 0u;
                                while (true) {
                                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_61, 0xbu)) >> 7u) &
                                         0x1u) == 0u) {
                                        botw::abi::call<void>(
                                            0x025f8680u,
                                            (reinterpret_cast<u8*>(loop_ptr_61) + 0x4u), tmp_60,
                                            local_buf.ptr());
                                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_61, 0xbu)) >>
                                              4u) &
                                             0x1u) == 0u) {
                                            loop_exit_75 = 2u;
                                            break;
                                        } else {
                                            auto* child_76 =
                                                reinterpret_cast<const ksys::act::ai::Ai*>(
                                                    loop_ptr_61)
                                                    ->vcallGetCurrentChild();
                                            if (child_76 != nullptr) {
                                                loop_ptr_61 = child_76;
                                                continue;
                                            } else {
                                                loop_ptr_61 = child_76;
                                                loop_exit_75 = 2u;
                                                break;
                                            }
                                        }
                                    } else {
                                        loop_exit_75 = 1u;
                                        break;
                                    }
                                }
                                if (loop_exit_75 == 1u) {
                                    const u32 res_77 = virtualCall<u32>(loop_ptr_61, 0xcu, 23u);
                                    if (static_cast<s32>(res_77) <= 0) {
                                        return;
                                    } else {
                                        u32 loop_val_78 = res_77;
                                        u32 loop_val_79 = 0u;
                                        while (true) {
                                            const u32 res_80 = virtualCall<u32>(loop_ptr_61, 0xcu,
                                                                                29u, loop_val_79);
                                            const u32 tmp_81 = static_cast<u32>(
                                                fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                                            const u32 tmp_82 = static_cast<u32>(
                                                fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_81;
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_82;
                                            botw::abi::call<void>(
                                                0x025f89d0u, res_80, tmp_60, local_buf.ptr(),
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                                            if ((loop_val_78 + 0xffffffffu) != 0u) {
                                                loop_val_78 = (loop_val_78 + 0xffffffffu);
                                                loop_val_79 = (loop_val_79 + 0x1u);
                                                continue;
                                            } else {
                                                loop_val_78 = (loop_val_78 + 0xffffffffu);
                                                loop_val_79 = (loop_val_79 + 0x1u);
                                                break;
                                            }
                                        }
                                        return;
                                    }
                                } else {
                                    return;
                                }
                            } else {
                                botw::abi::call<void>(0x025f7ce8u, self);
                                return;
                            }
                        } else {
                            botw::abi::call<void>(0x025f7c28u, self);
                            return;
                        }
                    }
                }
            } else {
                const u32 tmp_83 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
                fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2f64u;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x25f8680u;
                void* loop_ptr_84 = child_1;
                u32 loop_exit_98 = 0u;
                while (true) {
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_84, 0xbu)) >> 7u) & 0x1u) == 0u) {
                        botw::abi::call<void>(0x025f8680u,
                                              (reinterpret_cast<u8*>(loop_ptr_84) + 0x4u), tmp_83,
                                              local_buf.ptr());
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_84, 0xbu)) >> 4u) & 0x1u) ==
                            0u) {
                            loop_exit_98 = 2u;
                            break;
                        } else {
                            auto* child_99 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_84)
                                                 ->vcallGetCurrentChild();
                            if (child_99 != nullptr) {
                                loop_ptr_84 = child_99;
                                continue;
                            } else {
                                loop_ptr_84 = child_99;
                                loop_exit_98 = 2u;
                                break;
                            }
                        }
                    } else {
                        loop_exit_98 = 1u;
                        break;
                    }
                }
                if (loop_exit_98 == 1u) {
                    const u32 res_100 = virtualCall<u32>(loop_ptr_84, 0xcu, 23u);
                    if (static_cast<s32>(res_100) <= 0) {
                        return;
                    } else {
                        u32 loop_val_101 = res_100;
                        u32 loop_val_102 = 0u;
                        while (true) {
                            const u32 res_103 =
                                virtualCall<u32>(loop_ptr_84, 0xcu, 29u, loop_val_102);
                            const u32 tmp_104 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                            const u32 tmp_105 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_104;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_105;
                            botw::abi::call<void>(0x025f89d0u, res_103, tmp_83, local_buf.ptr(),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                            if ((loop_val_101 + 0xffffffffu) != 0u) {
                                loop_val_101 = (loop_val_101 + 0xffffffffu);
                                loop_val_102 = (loop_val_102 + 0x1u);
                                continue;
                            } else {
                                loop_val_101 = (loop_val_101 + 0xffffffffu);
                                loop_val_102 = (loop_val_102 + 0x1u);
                                break;
                            }
                        }
                        return;
                    }
                } else {
                    return;
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x100f2f54u>(
                "\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263");
            const u32 res_106 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            if (res_106 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                    rodataStr<0x100f2f4cu>("\345\233\236\350\273\242");
                const u32 res_107 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                if (res_107 == 0u) {
                    const u32 res_108 = virtualCall<u32>(self, 0xcu, 33u);
                    if (res_108 == 0u) {
                        botw::abi::call<void>(0x025f7ce8u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x025f7c28u, self);
                        return;
                    }
                } else {
                    const u32 res_109 = virtualCall<u32>(self, 0xcu, 34u);
                    if (res_109 != 0u) {
                        botw::abi::call<void>(0x025f7c28u, self);
                        return;
                    } else {
                        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                        return;
                    }
                }
            } else {
                const bool flag_110 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!flag_110) {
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

void helper_ai_024c7e58(void* self, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x12cu>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 tmp_2 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_9);
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_11);
        const f32 ftmp_13 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))));
        const f32 ftmp_15 = static_cast<f32>(
            static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_11) * static_cast<f64>(ftmp_11)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_9) *
                                                                    static_cast<f64>(ftmp_9)))))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))))));
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_17);
        f32 fval_29 = ftmp_13;
        f32 fval_31 = static_cast<f32>(static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_9));
        if (!(!(static_cast<f64>(ftmp_15) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_21 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))))) *
                            static_cast<f64>(ftmp_15)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_22 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))))) *
                            static_cast<f64>(ftmp_15)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_23 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))))) *
                            static_cast<f64>(ftmp_15)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_21);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
            const f32 ftmp_25 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_23);
            fval_29 = static_cast<f32>(static_cast<f64>(ftmp_23) * static_cast<f64>(ftmp_23));
            fval_31 = ftmp_25;
        }
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
        if (!(!(static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(fval_31) + static_cast<f64>(fval_29))) >
                static_cast<f64>(0.0f)))) {
            const f32 ftmp_32 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(fval_31) +
                                                            static_cast<f64>(fval_29)))))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(fval_31) +
                                                            static_cast<f64>(fval_29)))))))) *
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_31) +
                                                              static_cast<f64>(fval_29)))) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(fval_31) + static_cast<f64>(fval_29)))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_34 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(fval_31) +
                                                            static_cast<f64>(fval_29)))))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(fval_31) +
                                                            static_cast<f64>(fval_29)))))))) *
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_31) +
                                                              static_cast<f64>(fval_29)))) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(fval_31) + static_cast<f64>(fval_29)))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_35 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(fval_31) +
                                                            static_cast<f64>(fval_29)))))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                            static_cast<f64>(fval_31) +
                                                            static_cast<f64>(fval_29)))))))) *
                            static_cast<f64>(static_cast<f32>(static_cast<f64>(fval_31) +
                                                              static_cast<f64>(fval_29)))) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(fval_31) + static_cast<f64>(fval_29)))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_32);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_34);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_35);
        }
        auto* ptr_res_38 = botw::abi::call<void*>(0x02b62a40u);
        const f32 ftmp_43 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        const f32 ftmp_45 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0x0u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
        const f32 ftmp_46 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0x4u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(ftmp_45);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(ftmp_46);
        const u32 tmp_47 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x48u));
        const u32 tmp_48 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4cu));
        const f32 ftmp_51 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_38, 0x8u))) -
            static_cast<f64>(ftmp_43));
        fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_47;
        fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_51);
        const u32 tmp_53 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x50u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_53;
        const f32 ftmp_54 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
        const f32 ftmp_56 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
        const f32 ftmp_58 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_56);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_54);
        fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_48;
        if (!(!(static_cast<f64>(
                    static_cast<f32>(((static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                      static_cast<f64>(ftmp_58)))) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_60 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                           static_cast<f64>(ftmp_58))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                           static_cast<f64>(ftmp_58))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                              static_cast<f64>(ftmp_58))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                        static_cast<f64>(ftmp_58))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_62 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                           static_cast<f64>(ftmp_58))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                           static_cast<f64>(ftmp_58))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                              static_cast<f64>(ftmp_58))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                        static_cast<f64>(ftmp_58))))))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_63 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                           static_cast<f64>(ftmp_58))))))) *
                             static_cast<f64>((
                                 1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                           static_cast<f64>(ftmp_58))))))))) *
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                              static_cast<f64>(ftmp_58))))) -
                        static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(ftmp_56) * static_cast<f64>(ftmp_56)) +
                                        static_cast<f64>(ftmp_58))))))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_60);
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_62);
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_63);
        }
        botw::abi::call<void>(0x037ce678u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                              local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              0x10549de8u);
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) <
              static_cast<f64>((-(fparam_1))))) {
            f32 fval_68 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) >
                    static_cast<f64>(fparam_1)))) {
                fval_68 = fparam_1;
            }
            fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(fval_68);
            botw::abi::call<void>(0x03488be0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u),
                                  tmp_2);
        } else {
            fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>((-(fparam_1)));
            botw::abi::call<void>(0x03488be0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u),
                                  tmp_2);
        }
        botw::abi::call<void>(0x03488a84u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xccu), tmp_2);
        const f32 ftmp_71 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_71);
        botw::abi::call<void>(0x020225b4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
        botw::abi::call<void>(0x03c6fe90u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xccu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xfcu));
        void* loop_ptr_73 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x98u);
        void* loop_ptr_74 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0xf8u);
        u32 loop_val_75 = 3u;
        while (true) {
            const u32 tmp_78 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_74, 0x4u));
            fieldAt<be<u32>>(loop_ptr_73, 0x4u) = tmp_78;
            const u32 tmp_79 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_74, 0x8u));
            fieldAt<be<u32>>(loop_ptr_73, 0x8u) = tmp_79;
            const u32 tmp_80 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_74, 0xcu));
            fieldAt<be<u32>>(loop_ptr_73, 0xcu) = tmp_80;
            const u32 tmp_81 = static_cast<u32>(
                fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_74) + 0x10u), 0x0u));
            fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_73) + 0x10u), 0x0u) = tmp_81;
            const u32 ctr_82 = (loop_val_75 - 1u);
            if (ctr_82 != 0u) {
                loop_ptr_73 = (reinterpret_cast<u8*>(loop_ptr_73) + 0x10u);
                loop_ptr_74 = (reinterpret_cast<u8*>(loop_ptr_74) + 0x10u);
                loop_val_75 = ctr_82;
                continue;
            } else {
                loop_ptr_73 = (reinterpret_cast<u8*>(loop_ptr_73) + 0x10u);
                loop_ptr_74 = (reinterpret_cast<u8*>(loop_ptr_74) + 0x10u);
                loop_val_75 = ctr_82;
                break;
            }
        }
        botw::abi::call<void>(0x03c6fe5cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x9cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu));
        botw::abi::call<void>(0x0348ab18u, tmp_2, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x6cu),
                              static_cast<f32>(1.1920929e-07f));
        botw::abi::call<void>(0x03488be0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), tmp_2);
        const f32 ftmp_83 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x60u));
        const f32 ftmp_85 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x68u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_83);
        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(ftmp_85);
        botw::abi::call<void>(0x03489868u, tmp_2, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
    }
    return;
}

u32 helper_ai_0275c158(void* self, u32 param_b, void* param_c, void* param_d) {
    botw::GuestLocal<LocalStorage<0x12cu>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)) == 0u) {
        return 0u;
    } else {
        auto* ptr_res_1 = botw::abi::call<void*>(0x030e3a9cu, param_b);
        void* loop_ptr_2 = (reinterpret_cast<u8*>(ptr_res_1) - 0x4u);
        void* loop_ptr_3 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u);
        u32 loop_val_4 = 3u;
        while (true) {
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0x4u));
            fieldAt<be<u32>>(loop_ptr_3, 0x4u) = tmp_7;
            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0x8u));
            fieldAt<be<u32>>(loop_ptr_3, 0x8u) = tmp_8;
            const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0xcu));
            fieldAt<be<u32>>(loop_ptr_3, 0xcu) = tmp_9;
            const u32 tmp_10 = static_cast<u32>(
                fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_2) + 0x10u), 0x0u));
            fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_3) + 0x10u), 0x0u) = tmp_10;
            const u32 ctr_11 = (loop_val_4 - 1u);
            if (ctr_11 != 0u) {
                loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
                loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x10u);
                loop_val_4 = ctr_11;
                continue;
            } else {
                loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
                loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x10u);
                loop_val_4 = ctr_11;
                break;
            }
        }
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x78u));
        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x98u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_12);
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x88u));
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u));
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_20) - static_cast<f64>(ftmp_22)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_21) - static_cast<f64>(ftmp_23)));
        const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_14) - static_cast<f64>(ftmp_18)));
        const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
        const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_24;
        fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_25;
        fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_26;
        const f32 fres_27 =
            botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
        if (!(static_cast<f64>(fres_27) > static_cast<f64>(1.1920929e-07f))) {
            return 0u;
        } else {
            const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4cu));
            const u32 tmp_29 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x48u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_28;
            const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x50u));
            const f32 ftmp_33 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_29;
            const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_30;
            f32 fval_47 = ftmp_20;
            if (!(!(static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                         static_cast<f64>(static_cast<f32>(
                             ((static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                              static_cast<f64>(ftmp_33))))))) > static_cast<f64>(0.0f)))) {
                const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                const f32 ftmp_45 = static_cast<f32>(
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
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_35) *
                                                       static_cast<f64>(ftmp_35)) +
                                                      static_cast<f64>(ftmp_33)))))))))) *
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_35) *
                                                       static_cast<f64>(ftmp_35)) +
                                                      static_cast<f64>(ftmp_33)))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                       static_cast<f64>(ftmp_33)))))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                      static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_35) * static_cast<f64>(ftmp_35)) +
                                           static_cast<f64>(ftmp_33)))))))))) *
                            static_cast<f64>(0.5f))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_45);
                fval_47 = ftmp_37;
            }
            const f32 ftmp_48 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x14u));
            const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x84u));
            const f32 ftmp_52 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u));
            const f32 ftmp_54 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_52);
            const u32 tmp_56 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_50);
            const u32 tmp_57 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
            const f32 ftmp_58 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x94u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_56;
            fieldAt<be<u32>>(local_buf.ptr(), 0x64u) = tmp_57;
            const f32 ftmp_60 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x60u));
            const f32 ftmp_61 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x64u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_58);
            const u32 tmp_62 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_60) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_48) -
                                                                       static_cast<f64>(ftmp_54))) *
                                     static_cast<f64>(0.5f)))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_61) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_48) -
                                                                       static_cast<f64>(ftmp_54))) *
                                     static_cast<f64>(0.5f)))));
            const u32 tmp_63 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x3cu));
            const u32 tmp_64 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x40u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x68u) = tmp_62;
            const f32 ftmp_65 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x68u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_64;
            fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_63;
            const f32 ftmp_67 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            const f32 ftmp_69 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
            const f32 ftmp_70 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_65) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_48) -
                                                                       static_cast<f64>(ftmp_54))) *
                                     static_cast<f64>(0.5f)))));
            const u32 tmp_71 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x44u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(fval_47) + static_cast<f64>(ftmp_69)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(1.0f) + static_cast<f64>(ftmp_70)));
            const u32 tmp_72 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_71;
            const f32 ftmp_73 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0xa8u) = tmp_72;
            const u32 tmp_75 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x9cu) = tmp_72;
            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_67) + static_cast<f64>(ftmp_73)));
            const u32 tmp_76 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0xacu) = tmp_75;
            fieldAt<be<u32>>(local_buf.ptr(), 0xa4u) = tmp_76;
            fieldAt<be<u32>>(local_buf.ptr(), 0xa0u) = tmp_75;
            fieldAt<be<u32>>(local_buf.ptr(), 0xb0u) = tmp_76;
            void* loop_ptr_77 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x68u);
            void* loop_ptr_78 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb0u);
            u32 loop_val_79 = 3u;
            while (true) {
                const u32 tmp_80 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_77, 0x4u));
                fieldAt<be<u32>>(loop_ptr_78, 0x4u) = tmp_80;
                const u32 tmp_81 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_77, 0x8u));
                fieldAt<be<u32>>(loop_ptr_78, 0x8u) = tmp_81;
                const u32 tmp_82 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_77, 0xcu));
                fieldAt<be<u32>>(loop_ptr_78, 0xcu) = tmp_82;
                const u32 tmp_83 = static_cast<u32>(
                    fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_77) + 0x10u), 0x0u));
                fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_78) + 0x10u), 0x0u) = tmp_83;
                const u32 ctr_84 = (loop_val_79 - 1u);
                if (ctr_84 != 0u) {
                    loop_ptr_77 = (reinterpret_cast<u8*>(loop_ptr_77) + 0x10u);
                    loop_ptr_78 = (reinterpret_cast<u8*>(loop_ptr_78) + 0x10u);
                    loop_val_79 = ctr_84;
                    continue;
                } else {
                    loop_ptr_77 = (reinterpret_cast<u8*>(loop_ptr_77) + 0x10u);
                    loop_ptr_78 = (reinterpret_cast<u8*>(loop_ptr_78) + 0x10u);
                    loop_val_79 = ctr_84;
                    break;
                }
            }
            fieldAt<be<f32>>(local_buf.ptr(), 0xc0u) = static_cast<f32>(0.0f);
            fieldAt<be<f32>>(local_buf.ptr(), 0xd0u) = static_cast<f32>(0.0f);
            const u32 tmp_85 = static_cast<u32>(fieldAt<be<u32>>(self, 0x60u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xe0u) = static_cast<f32>(0.0f);
            botw::abi::call<void>(0x034d1570u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xe4u),
                                  tmp_85, 0x80u, 0u, 0x10549fecu, 0u);
            botw::abi::call<void>(0x034d0640u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xe4u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xb4u));
            botw::abi::call<void>(0x034d0170u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x11cu) = 2u;
            const u32 res_89 = botw::abi::call<u32>(
                0x0275bd8cu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xe4u));
            botw::abi::call<void>(0x034d16a0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xe4u),
                                  2u);
            return res_89;
        }
    }
}

void helper_ai_028267d0(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x84u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x7cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x037b13f4u, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    botw::abi::call<void>(0x037b13f4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_6 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    const f32 ftmp_8 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    const f32 ftmp_10 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1f8u));
    const f32 ftmp_12 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_10);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x218u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_14);
    u32 val_55 = 0u;
    f32 fval_56 = 0.0f;
    f32 fval_57 = 0.0f;
    if ((param_c & 0x1u) != 0u) {
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_16);
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_18);
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_20);
        const u32 tmp_22 = (param_c - static_cast<u32>(fieldAt<be<u32>>(self, 0x4f4u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_22 ^ 0x80000000u);
        const f32 ftmp_26 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(0.5f));
        const f64 ftmp_28 =
            std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)))) *
                static_cast<f64>(0.5f))))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_28)));
        const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_32 ^ 0x80000000u);
        u32 val_34 = tmp_32;
        if (!(static_cast<f64>(static_cast<f32>(
                  (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(4503601774854144.0)))) == static_cast<f64>(ftmp_26))) {
            u32 val_33 = tmp_32;
            if (!(!(static_cast<f64>(ftmp_26) < static_cast<f64>(0.0f)))) {
                val_33 = (tmp_32 + 0xffffffffu);
            }
            val_34 = val_33;
        }
        val_55 = val_34;
        fval_56 = (-(ftmp_6));
        fval_57 = (-(ftmp_8));
    } else {
        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x6cu));
        const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x7cu));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_35);
        const f32 ftmp_39 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_37);
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_39);
        const u32 tmp_41 = (param_c - static_cast<u32>(fieldAt<be<u32>>(self, 0x4f4u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_41 ^ 0x80000000u);
        const f64 ftmp_47 =
            std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)))) *
                static_cast<f64>(0.5f))))));
        const f32 ftmp_49 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(0.5f));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_47)));
        const u32 tmp_51 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_51 ^ 0x80000000u);
        u32 val_53 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(
                  (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(4503601774854144.0)))) == static_cast<f64>(ftmp_49))) {
            u32 val_52 = tmp_51;
            if (!(!(static_cast<f64>(ftmp_49) < static_cast<f64>(0.0f)))) {
                val_52 = (tmp_51 + 0xffffffffu);
            }
            val_53 = val_52;
        } else {
            val_53 = tmp_51;
        }
        val_55 = val_53;
        fval_56 = ftmp_6;
        fval_57 = ftmp_8;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_55 ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    const f32 ftmp_60 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(fval_56) *
              static_cast<f64>(static_cast<f32>(
                  (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(4503601774854144.0))))) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(fval_57) + static_cast<f64>(90.0f)))))) *
        static_cast<f64>(0.0174532924f));
    const f32 fres_62 = botw::abi::call<f32>(
        0x04210d48u,
        static_cast<f32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(fval_56) *
                  static_cast<f64>(static_cast<f32>(
                      (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                       static_cast<f64>(4503601774854144.0))))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(fval_57) + static_cast<f64>(90.0f)))))) *
            static_cast<f64>(0.0174532924f))));
    const f32 ftmp_63 = static_cast<f32>(static_cast<f64>(fres_62) *
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))));
    const f32 fres_65 = botw::abi::call<f32>(0x04210514u, static_cast<f32>(ftmp_60));
    const f32 ftmp_67 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_68 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    const f32 ftmp_69 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_71 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_73 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(fres_65) * static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))) -
             static_cast<f64>(static_cast<f32>(
                 fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)))))) +
        static_cast<f64>(ftmp_12));
    const f32 ftmp_75 = static_cast<f32>(
        static_cast<f64>(ftmp_63) *
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_75);
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_73);
    const f32 ftmp_77 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_78 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(static_cast<f32>(
        ((static_cast<f64>(ftmp_63) * static_cast<f64>(ftmp_71)) + static_cast<f64>(ftmp_69))));
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_67) + static_cast<f64>(ftmp_77)));
    fieldAt<be<f32>>(param_b, 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_68) + static_cast<f64>(ftmp_78)));
    return;
}

void helper_ai_0262cfa0(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x8cu>> local_buf;
    void* loop_ptr_1 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f4u);
    void* loop_ptr_2 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x58u);
    u32 loop_val_3 = 3u;
    while (true) {
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0x4u));
        fieldAt<be<u32>>(loop_ptr_2, 0x4u) = tmp_6;
        const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0x8u));
        fieldAt<be<u32>>(loop_ptr_2, 0x8u) = tmp_7;
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0xcu));
        fieldAt<be<u32>>(loop_ptr_2, 0xcu) = tmp_8;
        const u32 tmp_9 =
            static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_1) + 0x10u), 0x0u));
        fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_2) + 0x10u), 0x0u) = tmp_9;
        const u32 ctr_10 = (loop_val_3 - 1u);
        if (ctr_10 != 0u) {
            loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x10u);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
            loop_val_3 = ctr_10;
            continue;
        } else {
            loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x10u);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
            loop_val_3 = ctr_10;
            break;
        }
    }
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(self, 0x90u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x88u));
    const f32 ftmp_15 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x78u))) +
        static_cast<f64>(1.20000005f));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x68u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_17);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_15);
    void* ptr_val_19 = (reinterpret_cast<u8*>(self) + 0xa8u);
    if (!(tmp_12 >= 5u)) {
        ptr_val_19 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xa8u)) +
                      static_cast<u32>(static_cast<s32>(tmp_12) * 12));
    }
    fieldAt<be<f32>>(ptr_val_19, 0x0u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(ptr_val_19, 0x4u) = static_cast<f32>(ftmp_20);
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(ptr_val_19, 0x8u) = static_cast<f32>(ftmp_22);
    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u));
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_25;
    auto* tmp_26 = rawPtr(fieldAt<gptr<void>>(self, 0x44u));
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_27;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_24;
    auto* tmp_28 = rawPtr(fieldAt<gptr<void>>(self, 0x48u));
    const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(tmp_26, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(ftmp_29);
    auto* tmp_31 = rawPtr(fieldAt<gptr<void>>(self, 0x4cu));
    const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(tmp_28, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(ftmp_32);
    auto* tmp_34 = rawPtr(fieldAt<gptr<void>>(self, 0x50u));
    const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(tmp_31, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(ftmp_35);
    auto* tmp_37 = rawPtr(fieldAt<gptr<void>>(self, 0x54u));
    const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(tmp_34, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(ftmp_38);
    const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(tmp_37, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(ftmp_40);
    u32 loop_val_42 = 5u;
    void* loop_ptr_43 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u);
    u32 loop_val_44 = 0u;
    u32 loop_exit_45 = 0u;
    while (true) {
        botw::abi::call<void>(0x0203d528u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
        const f32 ftmp_48 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
        const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
        const f32 ftmp_54 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))))))))));
        const f32 ftmp_56 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
        const f32 ftmp_58 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
        const f32 ftmp_62 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))) +
             static_cast<f64>(static_cast<f32>(
                 ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
                   static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))))))))));
        const f32 ftmp_64 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_64);
        const f32 ftmp_66 = static_cast<f32>(botw::global_at<be<f32>, 0x10463214u>());
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_62);
        const f32 ftmp_70 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
        const f32 ftmp_72 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
              static_cast<f64>(ftmp_56)) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_50) * static_cast<f64>(ftmp_48)))));
        const f32 ftmp_74 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_54);
        const f32 ftmp_76 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_77 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_74);
        const f32 ftmp_78 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        const f32 ftmp_80 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_81 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_76) * static_cast<f64>(ftmp_66)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_77) * static_cast<f64>(ftmp_66)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_70) * static_cast<f64>(ftmp_58)) +
                                  static_cast<f64>(ftmp_72)))) *
                             static_cast<f64>(ftmp_66)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_80) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_76) *
                                                               static_cast<f64>(ftmp_66)))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_81) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_77) *
                                                               static_cast<f64>(ftmp_66)))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_78) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(ftmp_70) * static_cast<f64>(ftmp_58)) +
                                      static_cast<f64>(ftmp_72)))) *
                                 static_cast<f64>(ftmp_66)))));
        if (loop_val_44 >= 5u) {
            botw::abi::call<void>(
                0x02b67b60u,
                static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x94u), 0x0u)),
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), local_buf.ptr(), 0u,
                static_cast<f32>(0.5f));
            if ((static_cast<u32>(
                     static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x90u))) * 5) +
                 loop_val_44) >= 0xfu) {
                const f32 ftmp_85 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xe4u), 0x0u) =
                    static_cast<f32>(ftmp_85);
                const f32 ftmp_87 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xe4u), 0x4u) =
                    static_cast<f32>(ftmp_87);
                const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xe4u), 0x8u) =
                    static_cast<f32>(ftmp_89);
                if ((loop_val_42 + 0xffffffffu) != 0u) {
                    loop_val_42 = (loop_val_42 + 0xffffffffu);
                    loop_ptr_43 = (reinterpret_cast<u8*>(loop_ptr_43) + 0x4u);
                    loop_val_44 = (loop_val_44 + 0x1u);
                    continue;
                } else {
                    loop_val_42 = (loop_val_42 + 0xffffffffu);
                    loop_ptr_43 = (reinterpret_cast<u8*>(loop_ptr_43) + 0x4u);
                    loop_val_44 = (loop_val_44 + 0x1u);
                    loop_exit_45 = 2u;
                    break;
                }
            } else {
                const u32 tmp_94 = static_cast<u32>(
                    static_cast<s32>((
                        static_cast<u32>(
                            static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x90u))) * 5) +
                        loop_val_44)) *
                    12);
                const f32 ftmp_95 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xe4u)) + tmp_94), 0x0u) =
                    static_cast<f32>(ftmp_95);
                const f32 ftmp_97 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xe4u)) + tmp_94), 0x4u) =
                    static_cast<f32>(ftmp_97);
                const f32 ftmp_99 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xe4u)) + tmp_94), 0x8u) =
                    static_cast<f32>(ftmp_99);
                if ((loop_val_42 + 0xffffffffu) != 0u) {
                    loop_val_42 = (loop_val_42 + 0xffffffffu);
                    loop_ptr_43 = (reinterpret_cast<u8*>(loop_ptr_43) + 0x4u);
                    loop_val_44 = (loop_val_44 + 0x1u);
                    continue;
                } else {
                    loop_val_42 = (loop_val_42 + 0xffffffffu);
                    loop_ptr_43 = (reinterpret_cast<u8*>(loop_ptr_43) + 0x4u);
                    loop_val_44 = (loop_val_44 + 0x1u);
                    loop_exit_45 = 1u;
                    break;
                }
            }
        } else {
            botw::abi::call<void>(
                0x02b67b60u,
                static_cast<u32>(
                    fieldAt<be<u32>>((reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x94u)) +
                                      (((loop_val_44 << 2u) | (loop_val_44 >> 30u)) & 0xfffffffcu)),
                                     0x0u)),
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), local_buf.ptr(), 0u,
                static_cast<f32>(0.5f));
            if ((static_cast<u32>(
                     static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x90u))) * 5) +
                 loop_val_44) < 0xfu) {
                const u32 tmp_104 = static_cast<u32>(
                    static_cast<s32>((
                        static_cast<u32>(
                            static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x90u))) * 5) +
                        loop_val_44)) *
                    12);
                const f32 ftmp_105 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xe4u)) + tmp_104),
                    0x0u) = static_cast<f32>(ftmp_105);
                const f32 ftmp_107 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xe4u)) + tmp_104),
                    0x4u) = static_cast<f32>(ftmp_107);
                const f32 ftmp_109 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xe4u)) + tmp_104),
                    0x8u) = static_cast<f32>(ftmp_109);
                if ((loop_val_42 + 0xffffffffu) != 0u) {
                    loop_val_42 = (loop_val_42 + 0xffffffffu);
                    loop_ptr_43 = (reinterpret_cast<u8*>(loop_ptr_43) + 0x4u);
                    loop_val_44 = (loop_val_44 + 0x1u);
                    continue;
                } else {
                    loop_val_42 = (loop_val_42 + 0xffffffffu);
                    loop_ptr_43 = (reinterpret_cast<u8*>(loop_ptr_43) + 0x4u);
                    loop_val_44 = (loop_val_44 + 0x1u);
                    loop_exit_45 = 1u;
                    break;
                }
            } else {
                const f32 ftmp_114 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xe4u), 0x0u) =
                    static_cast<f32>(ftmp_114);
                const f32 ftmp_116 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xe4u), 0x4u) =
                    static_cast<f32>(ftmp_116);
                const f32 ftmp_118 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xe4u), 0x8u) =
                    static_cast<f32>(ftmp_118);
                if ((loop_val_42 + 0xffffffffu) != 0u) {
                    loop_val_42 = (loop_val_42 + 0xffffffffu);
                    loop_ptr_43 = (reinterpret_cast<u8*>(loop_ptr_43) + 0x4u);
                    loop_val_44 = (loop_val_44 + 0x1u);
                    continue;
                } else {
                    loop_val_42 = (loop_val_42 + 0xffffffffu);
                    loop_ptr_43 = (reinterpret_cast<u8*>(loop_ptr_43) + 0x4u);
                    loop_val_44 = (loop_val_44 + 0x1u);
                    loop_exit_45 = 2u;
                    break;
                }
            }
        }
    }
    if (loop_exit_45 == 1u) {
        return;
    } else {
        return;
    }
}

void helper_ai_028a7a84(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x90u>> local_buf;
    void* loop_ptr_1 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f4u);
    void* loop_ptr_2 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x58u);
    u32 loop_val_3 = 3u;
    while (true) {
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0x4u));
        fieldAt<be<u32>>(loop_ptr_2, 0x4u) = tmp_5;
        const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0x8u));
        fieldAt<be<u32>>(loop_ptr_2, 0x8u) = tmp_7;
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_1, 0xcu));
        fieldAt<be<u32>>(loop_ptr_2, 0xcu) = tmp_8;
        const u32 tmp_9 =
            static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_1) + 0x10u), 0x0u));
        fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_2) + 0x10u), 0x0u) = tmp_9;
        const u32 ctr_10 = (loop_val_3 - 1u);
        if (ctr_10 != 0u) {
            loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x10u);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
            loop_val_3 = ctr_10;
            continue;
        } else {
            loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x10u);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
            loop_val_3 = ctr_10;
            break;
        }
    }
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x88u));
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x68u));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x78u))) +
        static_cast<f64>(1.20000005f));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_17);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_19);
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_15);
    void* ptr_val_21 = (reinterpret_cast<u8*>(self) + 0x78u);
    if (!(tmp_11 >= 5u)) {
        ptr_val_21 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x78u)) +
                      static_cast<u32>(static_cast<s32>(tmp_11) * 12));
    }
    fieldAt<be<f32>>(ptr_val_21, 0x0u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<f32>>(ptr_val_21, 0x4u) = static_cast<f32>(ftmp_22);
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<f32>>(ptr_val_21, 0x8u) = static_cast<f32>(ftmp_24);
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(-2.09439516f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(2.09439516f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(-0.52359879f);
    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u));
    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_28;
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(0.52359879f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_26;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_27;
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = 0u;
    u32 loop_val_29 = 5u;
    void* loop_ptr_30 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u);
    u32 loop_val_31 = 0u;
    u32 loop_exit_32 = 0u;
    while (true) {
        botw::abi::call<void>(0x0203d528u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
        const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
        const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        const f32 ftmp_39 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
        const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_33);
        const f32 ftmp_43 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) *
            static_cast<f64>(ftmp_35));
        const f32 ftmp_45 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_41) * static_cast<f64>(ftmp_35)))));
        const f32 ftmp_47 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
        const f32 ftmp_49 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_39) * static_cast<f64>(ftmp_35)))));
        const f32 ftmp_51 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
        const f32 ftmp_55 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        const f32 ftmp_57 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_55);
        const f32 ftmp_61 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
        const f32 ftmp_63 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        const f32 ftmp_65 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(static_cast<f32>(
            ((static_cast<f64>(ftmp_37) * static_cast<f64>(ftmp_47)) + static_cast<f64>(ftmp_45))));
        auto* tmp_67 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(static_cast<f32>(
            ((static_cast<f64>(ftmp_51) * static_cast<f64>(ftmp_47)) + static_cast<f64>(ftmp_49))));
        const f32 ftmp_68 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_69 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_63);
        const f32 ftmp_70 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_71 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_72 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(ftmp_61) * static_cast<f64>(ftmp_47)) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_65) * static_cast<f64>(ftmp_57)) +
                                       static_cast<f64>(ftmp_43))))))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_67, 0x0u))));
        const f32 ftmp_74 =
            static_cast<f32>(static_cast<f64>(ftmp_68) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_67, 0x0u))));
        const f32 ftmp_75 =
            static_cast<f32>(static_cast<f64>(ftmp_69) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_67, 0x0u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_74);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_75);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_72);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_70) + static_cast<f64>(ftmp_74)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_71) + static_cast<f64>(ftmp_75)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
            static_cast<f32>(static_cast<f64>(ftmp_63) + static_cast<f64>(ftmp_72)));
        if (loop_val_31 >= 5u) {
            botw::abi::call<void>(
                0x02b67b60u,
                static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x64u), 0x0u)),
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), local_buf.ptr(), 0u,
                static_cast<f32>(2.0f));
            if ((static_cast<u32>(
                     static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu))) * 5) +
                 loop_val_31) >= 0xfu) {
                const f32 ftmp_81 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xb4u), 0x0u) =
                    static_cast<f32>(ftmp_81);
                const f32 ftmp_83 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xb4u), 0x4u) =
                    static_cast<f32>(ftmp_83);
                const f32 ftmp_85 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xb4u), 0x8u) =
                    static_cast<f32>(ftmp_85);
                if ((loop_val_29 + 0xffffffffu) != 0u) {
                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                    loop_ptr_30 = (reinterpret_cast<u8*>(loop_ptr_30) + 0x4u);
                    loop_val_31 = (loop_val_31 + 0x1u);
                    continue;
                } else {
                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                    loop_ptr_30 = (reinterpret_cast<u8*>(loop_ptr_30) + 0x4u);
                    loop_val_31 = (loop_val_31 + 0x1u);
                    loop_exit_32 = 2u;
                    break;
                }
            } else {
                const u32 tmp_90 = static_cast<u32>(
                    static_cast<s32>((
                        static_cast<u32>(
                            static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu))) * 5) +
                        loop_val_31)) *
                    12);
                const f32 ftmp_91 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xb4u)) + tmp_90), 0x0u) =
                    static_cast<f32>(ftmp_91);
                const f32 ftmp_93 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xb4u)) + tmp_90), 0x4u) =
                    static_cast<f32>(ftmp_93);
                const f32 ftmp_95 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xb4u)) + tmp_90), 0x8u) =
                    static_cast<f32>(ftmp_95);
                if ((loop_val_29 + 0xffffffffu) != 0u) {
                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                    loop_ptr_30 = (reinterpret_cast<u8*>(loop_ptr_30) + 0x4u);
                    loop_val_31 = (loop_val_31 + 0x1u);
                    continue;
                } else {
                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                    loop_ptr_30 = (reinterpret_cast<u8*>(loop_ptr_30) + 0x4u);
                    loop_val_31 = (loop_val_31 + 0x1u);
                    loop_exit_32 = 1u;
                    break;
                }
            }
        } else {
            botw::abi::call<void>(
                0x02b67b60u,
                static_cast<u32>(
                    fieldAt<be<u32>>((reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x64u)) +
                                      (((loop_val_31 << 2u) | (loop_val_31 >> 30u)) & 0xfffffffcu)),
                                     0x0u)),
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), local_buf.ptr(), 0u,
                static_cast<f32>(2.0f));
            if ((static_cast<u32>(
                     static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu))) * 5) +
                 loop_val_31) < 0xfu) {
                const u32 tmp_100 = static_cast<u32>(
                    static_cast<s32>((
                        static_cast<u32>(
                            static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu))) * 5) +
                        loop_val_31)) *
                    12);
                const f32 ftmp_101 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xb4u)) + tmp_100),
                    0x0u) = static_cast<f32>(ftmp_101);
                const f32 ftmp_103 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xb4u)) + tmp_100),
                    0x4u) = static_cast<f32>(ftmp_103);
                const f32 ftmp_105 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xb4u)) + tmp_100),
                    0x8u) = static_cast<f32>(ftmp_105);
                if ((loop_val_29 + 0xffffffffu) != 0u) {
                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                    loop_ptr_30 = (reinterpret_cast<u8*>(loop_ptr_30) + 0x4u);
                    loop_val_31 = (loop_val_31 + 0x1u);
                    continue;
                } else {
                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                    loop_ptr_30 = (reinterpret_cast<u8*>(loop_ptr_30) + 0x4u);
                    loop_val_31 = (loop_val_31 + 0x1u);
                    loop_exit_32 = 1u;
                    break;
                }
            } else {
                const f32 ftmp_110 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xb4u), 0x0u) =
                    static_cast<f32>(ftmp_110);
                const f32 ftmp_112 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xb4u), 0x4u) =
                    static_cast<f32>(ftmp_112);
                const f32 ftmp_114 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xb4u), 0x8u) =
                    static_cast<f32>(ftmp_114);
                if ((loop_val_29 + 0xffffffffu) != 0u) {
                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                    loop_ptr_30 = (reinterpret_cast<u8*>(loop_ptr_30) + 0x4u);
                    loop_val_31 = (loop_val_31 + 0x1u);
                    continue;
                } else {
                    loop_val_29 = (loop_val_29 + 0xffffffffu);
                    loop_ptr_30 = (reinterpret_cast<u8*>(loop_ptr_30) + 0x4u);
                    loop_val_31 = (loop_val_31 + 0x1u);
                    loop_exit_32 = 2u;
                    break;
                }
            }
        }
    }
    if (loop_exit_32 == 1u) {
        return;
    } else {
        return;
    }
}

u32 helper_ai_029a7e18(u32 self, void* param_b, u32 param_c, f32 fparam_1, f32 fparam_2) {
    botw::GuestLocal<LocalStorage<0x110u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0xfu;
    const u32 res_1 = botw::abi::call<u32>(0x02b62ba8u);
    const u32 res_2 = botw::abi::call<u32>(0x02b74860u, res_1, 0u);
    botw::abi::call<void>(0x034cc1f8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u), res_2,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 6u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0xfu;
    botw::abi::call<void>(0x034c9d94u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 6u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xc8u) = 0u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 8u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = 0xau;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 9u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0x10u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = 2u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = 0u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = 0xcu;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(fparam_1);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(fparam_2);
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(ftmp_3);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.0f);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x64u) = tmp_7;
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(ftmp_3);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x58u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_5) + static_cast<f64>(ftmp_10)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_6) + static_cast<f64>(ftmp_11)));
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x50u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_5) + static_cast<f64>(ftmp_8)));
    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_6) + static_cast<f64>(ftmp_9)));
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x44u));
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x48u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_14;
    fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_15;
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x54u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x68u) = tmp_13;
    fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = tmp_16;
    fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = tmp_12;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x034c9df4u);
    const u32 res_17 =
        botw::abi::call<u32>(0x034cc2ccu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u));
    if (res_17 == 0u) {
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u), 2u);
        return 0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x108u)) == 0u) {
            botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                                  2u);
            return 0u;
        } else {
            const u32 res_20 = botw::abi::call<u32>(
                0x03487148u, static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x108u)));
            if (static_cast<s32>(res_20) != 6) {
                botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                                      2u);
                return 0u;
            } else {
                if (!(param_c == 0u)) {
                    botw::abi::call<void>(
                        0x034c9f68u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u), param_c);
                }
                botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x74u),
                                      2u);
                return 1u;
            }
        }
    }
}

void helper_ai_02712908(void* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
        rodataStr<0x1011b454u>("\351\244\214\347\231\272\350\246\213");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    if (res_1 == 0u) {
        botw::abi::call<void>(0x026fb470u, self);
        return;
    } else {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x2ccu));
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        if (!flag_3) {
            return;
        } else {
            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2ccu))) >
                static_cast<f64>(1.1920929e-07f)) {
                return;
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x027124a4u, self);
                const u32 res_5 = botw::abi::call<u32>(0x0378db34u, res_4);
                if (res_5 == 0u) {
                    botw::abi::call<void>(0x02711fb8u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x0271282cu, self, res_4);
                    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011b460u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x30ec3d8u;
                    void* loop_ptr_6 = child_2;
                    u32 loop_exit_23 = 0u;
                    while (true) {
                        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 7u) & 0x1u) ==
                            0u) {
                            botw::abi::call<void>(0x030ec3d8u,
                                                  (reinterpret_cast<u8*>(loop_ptr_6) + 0x4u), res_4,
                                                  local_buf.ptr());
                            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 4u) & 0x1u) ==
                                0u) {
                                loop_exit_23 = 2u;
                                break;
                            } else {
                                auto* child_24 =
                                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_6)
                                        ->vcallGetCurrentChild();
                                if (child_24 != nullptr) {
                                    loop_ptr_6 = child_24;
                                    continue;
                                } else {
                                    loop_ptr_6 = child_24;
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
                        const u32 res_25 = virtualCall<u32>(loop_ptr_6, 0xcu, 23u);
                        if (static_cast<s32>(res_25) <= 0) {
                            const u32 tmp_28 =
                                (static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x2c0u)), 0x0u)) ^
                                 0x80000000u);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x43300000u;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_28;
                            const f32 ftmp_29 =
                                static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                      fieldAt<be<f64>>(local_buf.ptr(), 0x20u))) -
                                                  static_cast<f64>(4503601774854144.0)));
                            fieldAt<be<f32>>(self, 0x2ccu) = static_cast<f32>(ftmp_29);
                            fieldAt<be<f32>>(self, 0x2d0u) = static_cast<f32>(ftmp_29);
                            fieldAt<be<f32>>(self, 0x2d4u) = static_cast<f32>(-1.0f);
                            return;
                        } else {
                            u32 loop_val_31 = 0u;
                            u32 loop_val_32 = res_25;
                            while (true) {
                                const u32 res_34 =
                                    virtualCall<u32>(loop_ptr_6, 0xcu, 29u, loop_val_31);
                                const u32 tmp_35 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                                const u32 tmp_36 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_35;
                                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_36;
                                botw::abi::call<void>(
                                    0x02713c5cu, res_34, res_4, local_buf.ptr(),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                                if ((loop_val_32 + 0xffffffffu) != 0u) {
                                    loop_val_31 = (loop_val_31 + 0x1u);
                                    loop_val_32 = (loop_val_32 + 0xffffffffu);
                                    continue;
                                } else {
                                    loop_val_31 = (loop_val_31 + 0x1u);
                                    loop_val_32 = (loop_val_32 + 0xffffffffu);
                                    break;
                                }
                            }
                            const u32 tmp_39 =
                                (static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x2c0u)), 0x0u)) ^
                                 0x80000000u);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x43300000u;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_39;
                            const f32 ftmp_40 =
                                static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                      fieldAt<be<f64>>(local_buf.ptr(), 0x20u))) -
                                                  static_cast<f64>(4503601774854144.0)));
                            fieldAt<be<f32>>(self, 0x2ccu) = static_cast<f32>(ftmp_40);
                            fieldAt<be<f32>>(self, 0x2d0u) = static_cast<f32>(ftmp_40);
                            fieldAt<be<f32>>(self, 0x2d4u) = static_cast<f32>(-1.0f);
                            return;
                        }
                    } else {
                        const u32 tmp_43 = (static_cast<u32>(fieldAt<be<u32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x2c0u)), 0x0u)) ^
                                            0x80000000u);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x43300000u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_43;
                        const f32 ftmp_45 =
                            static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x20u))) -
                                              static_cast<f64>(4503601774854144.0)));
                        fieldAt<be<f32>>(self, 0x2ccu) = static_cast<f32>(ftmp_45);
                        fieldAt<be<f32>>(self, 0x2d0u) = static_cast<f32>(ftmp_45);
                        fieldAt<be<f32>>(self, 0x2d4u) = static_cast<f32>(-1.0f);
                        return;
                    }
                }
            }
        }
    }
}

u32 helper_ai_0275b2e4(void* self, void* param_b, void* param_c, void* param_d) {
    botw::GuestLocal<LocalStorage<0x54u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr) {
        return 0u;
    } else {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
        const f32 ftmp_6 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dfcu>());
        const f32 ftmp_8 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549df4u>())) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
        const f32 ftmp_9 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549df8u>())) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(ftmp_8);
        fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_9);
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x30u));
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_10;
        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
            static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_6) * static_cast<f64>(ftmp_2)));
        const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_11;
        fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_12;
        const f32 fres_13 = botw::abi::call<f32>(
            0x03c6fd44u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u), param_c);
        if (static_cast<f64>(fres_13) > static_cast<f64>(0.00999999978f)) {
            return 0u;
        } else {
            const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
            const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x0u));
            const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_14);
            const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
            const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_19);
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_18;
            const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
            const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_21);
            const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_23;
            const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_24);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_27);
            const f32 ftmp_29 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                static_cast<f64>(ftmp_16));
            const f32 ftmp_30 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
                static_cast<f64>(ftmp_17));
            const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_26;
            const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_29);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_30);
            const f32 ftmp_37 = static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_35) - static_cast<f64>(ftmp_33)));
            if (!(!(static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                            static_cast<f64>(ftmp_33))) *
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                            static_cast<f64>(ftmp_33)))) +
                         static_cast<f64>(ftmp_37)))) > static_cast<f64>(0.0f)))) {
                const f32 ftmp_45 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(
                                                      static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                       static_cast<f64>(ftmp_33))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(ftmp_35) -
                                                      static_cast<f64>(ftmp_33)))) +
                                                 static_cast<f64>(ftmp_37))))))) *
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(
                                                      static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                       static_cast<f64>(ftmp_33))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(ftmp_35) -
                                                      static_cast<f64>(ftmp_33)))) +
                                                 static_cast<f64>(ftmp_37))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                     static_cast<f64>(ftmp_33))) *
                                   static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                     static_cast<f64>(ftmp_33)))) +
                                  static_cast<f64>(ftmp_37))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>((
                                     (static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_35) - static_cast<f64>(ftmp_33))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_35) - static_cast<f64>(ftmp_33)))) +
                                     static_cast<f64>(ftmp_37))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_47 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(
                                                      static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                       static_cast<f64>(ftmp_33))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(ftmp_35) -
                                                      static_cast<f64>(ftmp_33)))) +
                                                 static_cast<f64>(ftmp_37))))))) *
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(
                                                      static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                       static_cast<f64>(ftmp_33))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(ftmp_35) -
                                                      static_cast<f64>(ftmp_33)))) +
                                                 static_cast<f64>(ftmp_37))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                     static_cast<f64>(ftmp_33))) *
                                   static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                     static_cast<f64>(ftmp_33)))) +
                                  static_cast<f64>(ftmp_37))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>((
                                     (static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_35) - static_cast<f64>(ftmp_33))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_35) - static_cast<f64>(ftmp_33)))) +
                                     static_cast<f64>(ftmp_37))))))) *
                            static_cast<f64>(0.5f))))));
                const f32 ftmp_48 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>((-(
                            (static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(
                                                      static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                       static_cast<f64>(ftmp_33))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(ftmp_35) -
                                                      static_cast<f64>(ftmp_33)))) +
                                                 static_cast<f64>(ftmp_37))))))) *
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(
                                                      static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                       static_cast<f64>(ftmp_33))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      static_cast<f64>(ftmp_35) -
                                                      static_cast<f64>(ftmp_33)))) +
                                                 static_cast<f64>(ftmp_37))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                     static_cast<f64>(ftmp_33))) *
                                   static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_35) -
                                                                     static_cast<f64>(ftmp_33)))) +
                                  static_cast<f64>(ftmp_37))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>((
                                     (static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_35) - static_cast<f64>(ftmp_33))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(ftmp_35) - static_cast<f64>(ftmp_33)))) +
                                     static_cast<f64>(ftmp_37))))))) *
                            static_cast<f64>(0.5f))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_47);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_48);
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_45);
            }
            const f32 ftmp_50 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x18u));
            const f32 ftmp_52 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_52);
            const u32 tmp_54 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
            const f32 ftmp_55 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x28u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_50);
            const u32 tmp_57 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_55);
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_57;
            const f32 ftmp_58 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_54;
            const u32 tmp_60 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
            const f32 ftmp_61 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_60;
            if (static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(ftmp_61) * static_cast<f64>(ftmp_61)) +
                         static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_58) *
                                                           static_cast<f64>(ftmp_58))))))))) >
                static_cast<f64>(0.0f)) {
                const f32 ftmp_75 = static_cast<f32>(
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
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_61) *
                                                       static_cast<f64>(ftmp_61)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_58) *
                                                          static_cast<f64>(ftmp_58)))))))))))) *
                                 static_cast<f64>(
                                     (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                ((static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                                  static_cast<f64>(static_cast<f32>(
                                                      fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                                 static_cast<f64>(static_cast<f32>(
                                                     ((static_cast<f64>(ftmp_61) *
                                                       static_cast<f64>(ftmp_61)) +
                                                      static_cast<f64>(static_cast<f32>(
                                                          static_cast<f64>(ftmp_58) *
                                                          static_cast<f64>(ftmp_58)))))))))))))) *
                             static_cast<f64>(static_cast<f32>(
                                 ((static_cast<f64>(
                                       static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                   static_cast<f64>(static_cast<f32>(
                                       fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                  static_cast<f64>(static_cast<f32>(
                                      ((static_cast<f64>(ftmp_61) * static_cast<f64>(ftmp_61)) +
                                       static_cast<f64>(
                                           static_cast<f32>(static_cast<f64>(ftmp_58) *
                                                            static_cast<f64>(ftmp_58)))))))))) -
                            static_cast<f64>(3.0f))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
                                       static_cast<f64>(static_cast<f32>(
                                           fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                                      static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_61) * static_cast<f64>(ftmp_61)) +
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(ftmp_58) *
                                               static_cast<f64>(ftmp_58)))))))))))) *
                            static_cast<f64>(0.5f))))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_75);
                const f32 fres_81 = botw::abi::call<f32>(0x04211114u);
                if (static_cast<f64>(fres_81) > static_cast<f64>(0.0698131695f)) {
                    return 0u;
                } else {
                    return 1u;
                }
            } else {
                const f32 fres_82 = botw::abi::call<f32>(0x04211114u);
                if (!(static_cast<f64>(fres_82) > static_cast<f64>(0.0698131695f))) {
                    return 1u;
                } else {
                    return 0u;
                }
            }
        }
    }
}

void helper_ai_0282a060(void* self) {
    botw::GuestLocal<LocalStorage<0x68u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(botw::global_at<be<u32>, 0x10549e08u>());
    const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549e00u>());
    const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549e04u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_1;
    const u32 res_4 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x3cu));
    if (!(res_4 == 0u)) {
        const f32 ftmp_5 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
            static_cast<f64>(1.5f));
        const f32 ftmp_7 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(1.5f));
        const f32 ftmp_8 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(1.5f));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_5);
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_7);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_8);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        if (static_cast<s32>(tmp_11) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            const u32 res_12 = botw::abi::call<u32>(0x030e0facu, local_buf.ptr());
            if (!(res_12 != 0u)) {
                auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(1.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(1.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(1.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(0.0f);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(0.0f);
                const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_14);
                const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_17);
                const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x224u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_16;
                const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_19);
                fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_21;
                const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                const f32 ftmp_27 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu))) +
                    static_cast<f64>(0.100000001f));
                fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_22);
                fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_24;
                const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x60u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(ftmp_27);
                fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(ftmp_29);
                botw::abi::call<void>(0x030e5958u, local_buf.ptr(), tmp_13, 0u);
                botw::abi::call<void>(
                    0x030e0e24u, local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u),
                    0u, 0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0u, 0xffffffffu);
            }
        } else {
            const u32 res_31 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)));
            auto* ptr_res_32 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)));
            if (!(ptr_res_32 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1013fa68u;
                }
                const u32 res_34 = virtualCall<u32>(ptr_res_32, 0xe8u, 0u);
                void* ptr_val_35 = ptr_res_32;
                if (!(res_34 != 0u)) {
                    ptr_val_35 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_35);
            }
            if (res_31 == 0u) {
                const u32 res_36 = botw::abi::call<u32>(0x030e0facu, local_buf.ptr());
                if (!(res_36 != 0u)) {
                    auto* tmp_37 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(1.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(1.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(1.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(0.0f);
                    const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(tmp_37, 0x204u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_38);
                    const u32 tmp_40 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                    const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(tmp_37, 0x214u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_41);
                    const f32 ftmp_43 = static_cast<f32>(fieldAt<be<f32>>(tmp_37, 0x224u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_40;
                    const u32 tmp_45 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                    const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_43);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_45;
                    const u32 tmp_48 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                    const f32 ftmp_51 =
                        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x5cu))) +
                                         static_cast<f64>(0.100000001f));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_46);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_48;
                    const f32 ftmp_53 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x60u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(ftmp_51);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(ftmp_53);
                    botw::abi::call<void>(0x030e5958u, local_buf.ptr(), tmp_37, 0u);
                    botw::abi::call<void>(0x030e0e24u, local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u), 0u, 0u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0u,
                                          0xffffffffu);
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_31);
                const u32 res_55 = botw::abi::call<u32>(0x030e0facu, local_buf.ptr());
                if (!(res_55 != 0u)) {
                    auto* tmp_56 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(1.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(1.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(1.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(0.0f);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(0.0f);
                    const f32 ftmp_57 = static_cast<f32>(fieldAt<be<f32>>(tmp_56, 0x204u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_57);
                    const u32 tmp_59 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
                    const f32 ftmp_60 = static_cast<f32>(fieldAt<be<f32>>(tmp_56, 0x214u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_60);
                    const f32 ftmp_62 = static_cast<f32>(fieldAt<be<f32>>(tmp_56, 0x224u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_59;
                    const u32 tmp_64 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
                    const f32 ftmp_65 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_62);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = tmp_64;
                    const u32 tmp_67 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
                    const f32 ftmp_70 =
                        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x5cu))) +
                                         static_cast<f64>(0.100000001f));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_65);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x60u) = tmp_67;
                    const f32 ftmp_72 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x60u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(ftmp_70);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(ftmp_72);
                    botw::abi::call<void>(0x030e5958u, local_buf.ptr(), tmp_56, 0u);
                    botw::abi::call<void>(0x030e0e24u, local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u), 0u, 0u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0u,
                                          0xffffffffu);
                }
            }
        }
        const u32 tmp_74 = static_cast<u32>(fieldAt<be<u16>>(self, 0x48u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0u;
        fieldAt<be<u16>>(self, 0x48u) = static_cast<u16>((tmp_74 | 0x1u));
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    }
    return;
}

void helper_ai_0269dec0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (static_cast<f64>(-1.1920929e-07f) >
        static_cast<f64>(
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x150u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x154u)))))) {
        const f64 ftmp_5 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x150u))) *
                             static_cast<f64>(57.2957764f))))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_5)));
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const u32 tmp_10 =
            (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) -
             static_cast<u32>(
                 static_cast<s32>(
                     (static_cast<u32>(
                          static_cast<s32>(
                              (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) +
                               static_cast<u32>((static_cast<s64>(-2004318071) *
                                                 static_cast<s64>(static_cast<s32>(static_cast<u32>(
                                                     fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) >>
                                                32))) >>
                          6) -
                      static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                           fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) >>
                                       31))) *
                 120));
        const u32 res_11 = botw::abi::call<u32>(0x0269d9a0u, self);
        if (res_11 == 0u) {
            if (!(static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x154u))) -
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x150u))))) <
                  static_cast<f64>(0.0f))) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
                    (((tmp_9 - tmp_10) + 0x78u) ^ 0x80000000u);
                auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x138u));
                const f32 ftmp_19 =
                    static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                         (static_cast<f64>(static_cast<f64>(
                                              fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                          static_cast<f64>(4503601774854144.0)))) *
                                     static_cast<f64>(0.0174532924f));
                fieldAt<be<f32>>(self, 0x154u) = static_cast<f32>(ftmp_19);
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x14cu))) <
                      static_cast<f64>(0.0f))) {
                    const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(tmp_18, 0x0u));
                    fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_27);
                } else {
                    const f32 ftmp_29 = (-(static_cast<f32>(fieldAt<be<f32>>(tmp_18, 0x0u))));
                    fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_29);
                }
            } else {
                const f32 ftmp_31 = static_cast<f32>(fieldAt<be<f32>>(self, 0x150u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_10 ^ 0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                auto* tmp_37 = rawPtr(fieldAt<gptr<void>>(self, 0x138u));
                const f32 ftmp_38 =
                    static_cast<f32>((-((static_cast<f64>(static_cast<f32>(
                                             (static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(4503601774854144.0)))) *
                                         static_cast<f64>(0.0174532924f)) -
                                        static_cast<f64>(ftmp_31))));
                fieldAt<be<f32>>(self, 0x154u) = static_cast<f32>(ftmp_38);
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x14cu))) <
                      static_cast<f64>(0.0f))) {
                    const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(tmp_37, 0x0u));
                    fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_46);
                } else {
                    const f32 ftmp_48 = (-(static_cast<f32>(fieldAt<be<f32>>(tmp_37, 0x0u))));
                    fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_48);
                }
            }
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = ((tmp_9 - tmp_10) ^ 0x80000000u);
            auto* tmp_55 = rawPtr(fieldAt<gptr<void>>(self, 0x138u));
            const f32 ftmp_64 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                     static_cast<f64>(4503601774854144.0)))) *
                static_cast<f64>(0.0174532924f));
            fieldAt<be<f32>>(self, 0x154u) = static_cast<f32>(ftmp_64);
            if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x14cu))) <
                static_cast<f64>(0.0f)) {
                const f32 ftmp_66 = (-(static_cast<f32>(fieldAt<be<f32>>(tmp_55, 0x0u))));
                fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_66);
            } else {
                const f32 ftmp_68 = static_cast<f32>(fieldAt<be<f32>>(tmp_55, 0x0u));
                fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_68);
            }
        }
    } else {
        if (!(!(static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x150u))) -
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x154u))))) >
                static_cast<f64>(1.1920929e-07f)))) {
            const f64 ftmp_76 = std::bit_cast<f64>(
                static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x150u))) *
                    static_cast<f64>(57.2957764f))))));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_76)));
            const u32 tmp_80 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            const u32 tmp_81 =
                (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) -
                 static_cast<u32>(
                     static_cast<s32>(
                         (static_cast<u32>(
                              static_cast<s32>(
                                  (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) +
                                   static_cast<u32>(
                                       (static_cast<s64>(-2004318071) *
                                        static_cast<s64>(static_cast<s32>(static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) >>
                                       32))) >>
                              6) -
                          static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                               fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) >>
                                           31))) *
                     120));
            const u32 res_82 = botw::abi::call<u32>(0x0269d9a0u, self);
            if (res_82 == 0u) {
                if (!(static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x154u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x150u))))) <
                      static_cast<f64>(0.0f))) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
                        (((tmp_80 - tmp_81) + 0x78u) ^ 0x80000000u);
                    auto* tmp_89 = rawPtr(fieldAt<gptr<void>>(self, 0x138u));
                    const f32 ftmp_90 =
                        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                             (static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(4503601774854144.0)))) *
                                         static_cast<f64>(0.0174532924f));
                    fieldAt<be<f32>>(self, 0x154u) = static_cast<f32>(ftmp_90);
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x14cu))) <
                          static_cast<f64>(0.0f))) {
                        const f32 ftmp_98 = static_cast<f32>(fieldAt<be<f32>>(tmp_89, 0x0u));
                        fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_98);
                    } else {
                        const f32 ftmp_100 = (-(static_cast<f32>(fieldAt<be<f32>>(tmp_89, 0x0u))));
                        fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_100);
                    }
                } else {
                    const f32 ftmp_102 = static_cast<f32>(fieldAt<be<f32>>(self, 0x150u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_81 ^ 0x80000000u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                    auto* tmp_108 = rawPtr(fieldAt<gptr<void>>(self, 0x138u));
                    const f32 ftmp_109 =
                        static_cast<f32>((-((static_cast<f64>(static_cast<f32>(
                                                 (static_cast<f64>(static_cast<f64>(
                                                      fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                  static_cast<f64>(4503601774854144.0)))) *
                                             static_cast<f64>(0.0174532924f)) -
                                            static_cast<f64>(ftmp_102))));
                    fieldAt<be<f32>>(self, 0x154u) = static_cast<f32>(ftmp_109);
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x14cu))) <
                          static_cast<f64>(0.0f))) {
                        const f32 ftmp_117 = static_cast<f32>(fieldAt<be<f32>>(tmp_108, 0x0u));
                        fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_117);
                    } else {
                        const f32 ftmp_119 = (-(static_cast<f32>(fieldAt<be<f32>>(tmp_108, 0x0u))));
                        fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_119);
                    }
                }
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = ((tmp_80 - tmp_81) ^ 0x80000000u);
                auto* tmp_126 = rawPtr(fieldAt<gptr<void>>(self, 0x138u));
                const f32 ftmp_135 =
                    static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                         (static_cast<f64>(static_cast<f64>(
                                              fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                          static_cast<f64>(4503601774854144.0)))) *
                                     static_cast<f64>(0.0174532924f));
                fieldAt<be<f32>>(self, 0x154u) = static_cast<f32>(ftmp_135);
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x14cu))) <
                    static_cast<f64>(0.0f)) {
                    const f32 ftmp_137 = (-(static_cast<f32>(fieldAt<be<f32>>(tmp_126, 0x0u))));
                    fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_137);
                } else {
                    const f32 ftmp_139 = static_cast<f32>(fieldAt<be<f32>>(tmp_126, 0x0u));
                    fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_139);
                }
            }
        }
    }
    const u32 res_149 = botw::abi::call<u32>(0x0269de54u, self);
    if (!(res_149 == 0u)) {
        auto* ptr_res_150 =
            botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(ptr_res_150 == nullptr)) {
            const u32 res_151 = virtualCall<u32>(ptr_res_150, 0x1cu, 35u);
            const u32 res_152 = botw::abi::call<u32>(0x03396390u, res_151);
            if (!(res_152 == 0u)) {
                fieldAt<be<u32>>(self, 0x160u) =
                    (static_cast<u32>(fieldAt<be<u32>>(self, 0x160u)) + 0x1u);
            }
        }
    }
    auto* ptr_res_153 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    if (!(ptr_res_153 == nullptr)) {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_153, 0x0u))) > 0)) {
            botw::abi::call<void>(0x03796a50u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
    }
    botw::abi::call<void>(0x025e8af8u, self);
    return;
}

void helper_ai_02822bec(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x6cu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x027fe888u, self);
    if (!(res_1 == 0u)) {
        const f32 ftmp_2 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10463cf0u>())) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))));
        const f32 ftmp_4 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10463cf0u>())) -
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10463cf0u>())) *
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))));
        const f32 fres_6 = botw::abi::call<f32>(
            0x04210514u, static_cast<f32>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) *
                             static_cast<f64>(0.5f))));
        void* loop_ptr_7 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u);
        void* loop_ptr_8 =
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f4u);
        u32 loop_val_9 = 3u;
        while (true) {
            const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_8, 0x4u));
            fieldAt<be<u32>>(loop_ptr_7, 0x4u) = tmp_11;
            const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_8, 0x8u));
            fieldAt<be<u32>>(loop_ptr_7, 0x8u) = tmp_12;
            const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_8, 0xcu));
            fieldAt<be<u32>>(loop_ptr_7, 0xcu) = tmp_13;
            const u32 tmp_14 = static_cast<u32>(
                fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_8) + 0x10u), 0x0u));
            fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_7) + 0x10u), 0x0u) = tmp_14;
            const u32 ctr_15 = (loop_val_9 - 1u);
            if (ctr_15 != 0u) {
                loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x10u);
                loop_ptr_8 = (reinterpret_cast<u8*>(loop_ptr_8) + 0x10u);
                loop_val_9 = ctr_15;
                continue;
            } else {
                loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x10u);
                loop_ptr_8 = (reinterpret_cast<u8*>(loop_ptr_8) + 0x10u);
                loop_val_9 = ctr_15;
                break;
            }
        }
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x64u));
        const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_17);
        const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = (param_c ^ 0x80000000u);
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_21);
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_19);
        const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
        const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
        const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x60u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 0x43300000u;
        const f64 ftmp_31 = static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x30u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_25);
        const f32 ftmp_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_23);
        const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
        const f32 ftmp_37 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_35);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_33);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_29);
        const f32 ftmp_39 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
        const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x5cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_41);
        fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_37);
        fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(ftmp_27);
        fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_39);
        const f32 ftmp_55 = static_cast<f32>((
            (static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>((-(
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>((
                                  (static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(1.0f) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           (static_cast<f64>(ftmp_31) -
                                            static_cast<f64>(4503601774854144.0)))) /
                                       static_cast<f64>(7.0f)))) +
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) -
                              static_cast<f64>(0.5f))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>((
                                  (static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(1.0f) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) -
                                       static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           (static_cast<f64>(ftmp_31) -
                                            static_cast<f64>(4503601774854144.0)))) /
                                       static_cast<f64>(7.0f)))) +
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) -
                              static_cast<f64>(0.5f))))) *
                      static_cast<f64>(4.0f)) -
                     static_cast<f64>(1.0f))))) *
                 static_cast<f64>(static_cast<f32>(
                     fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
            static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                static_cast<f64>(ftmp_4))) +
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                static_cast<f64>(ftmp_4))))) *
                          static_cast<f64>(fres_6))) *
                      static_cast<f64>(0.5f)) -
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                   static_cast<f64>(ftmp_4))) +
                                 static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                   static_cast<f64>(ftmp_4))))) *
                             static_cast<f64>(fres_6))) *
                         static_cast<f64>(
                             static_cast<f32>(static_cast<f64>(static_cast<f32>((
                                                  static_cast<f64>(ftmp_31) -
                                                  static_cast<f64>(4503601774854144.0)))) /
                                              static_cast<f64>(7.0f)))))))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))) +
                static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>((
                         (static_cast<f64>(static_cast<f32>((-(
                              (static_cast<f64>(static_cast<f32>(
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(1.0f) -
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(
                                                                             self, 0x30u)),
                                                                         0x0u))))) -
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                    0x0u))))) *
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    (static_cast<f64>(ftmp_31) -
                                                     static_cast<f64>(4503601774854144.0)))) /
                                                static_cast<f64>(7.0f)))) +
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                               0x0u)))))) -
                                       static_cast<f64>(0.5f))) *
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>((
                                           (static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f64>(1.0f) -
                                                    static_cast<f64>(static_cast<f32>(
                                                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(
                                                                             self, 0x30u)),
                                                                         0x0u))))) -
                                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                    rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                    0x0u))))) *
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f64>(static_cast<f32>(
                                                    (static_cast<f64>(ftmp_31) -
                                                     static_cast<f64>(4503601774854144.0)))) /
                                                static_cast<f64>(7.0f)))) +
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                               0x0u)))))) -
                                       static_cast<f64>(0.5f))))) *
                               static_cast<f64>(4.0f)) -
                              static_cast<f64>(1.0f))))) *
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u)))) +
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))) +
                    static_cast<f64>(
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))))))));
        const f32 ftmp_57 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(1.0f) -
                                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                   rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                   0x0u))))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(ftmp_31) -
                                                static_cast<f64>(4503601774854144.0)))) /
                                           static_cast<f64>(7.0f)))) +
                                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) -
                                 static_cast<f64>(0.5f))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(1.0f) -
                                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                   rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                   0x0u))))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(ftmp_31) -
                                                static_cast<f64>(4503601774854144.0)))) /
                                           static_cast<f64>(7.0f)))) +
                                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) -
                                 static_cast<f64>(0.5f))))) *
                         static_cast<f64>(4.0f)) -
                        static_cast<f64>(1.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                    static_cast<f64>(ftmp_4))) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                    static_cast<f64>(ftmp_4))))) *
                              static_cast<f64>(fres_6))) *
                          static_cast<f64>(0.5f)) -
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                       static_cast<f64>(ftmp_4))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(ftmp_2) + static_cast<f64>(ftmp_4))))) *
                                 static_cast<f64>(fres_6))) *
                             static_cast<f64>(
                                 static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                      (static_cast<f64>(ftmp_31) -
                                                       static_cast<f64>(4503601774854144.0)))) /
                                                  static_cast<f64>(7.0f)))))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
                        static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(static_cast<f32>((-(
                                 (static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>((
                                              (static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(1.0f) -
                                                       static_cast<f64>(static_cast<
                                                                        f32>(fieldAt<be<f32>>(
                                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u))))) -
                                                   static_cast<f64>(
                                                       static_cast<f32>(fieldAt<be<f32>>(
                                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u))))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       (static_cast<f64>(ftmp_31) -
                                                        static_cast<f64>(4503601774854144.0)))) /
                                                   static_cast<f64>(7.0f)))) +
                                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                  0x0u)))))) -
                                          static_cast<f64>(0.5f))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>((
                                              (static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(1.0f) -
                                                       static_cast<
                                                           f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u))))) -
                                                   static_cast<f64>(
                                                       static_cast<f32>(fieldAt<be<f32>>(
                                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u))))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       (static_cast<f64>(ftmp_31) -
                                                        static_cast<f64>(4503601774854144.0)))) /
                                                   static_cast<f64>(7.0f)))) +
                                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                  0x0u)))))) -
                                          static_cast<f64>(0.5f))))) *
                                  static_cast<f64>(4.0f)) -
                                 static_cast<f64>(1.0f))))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u)))) +
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                    static_cast<f64>(
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))))))));
        const f32 ftmp_58 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>((-(
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(1.0f) -
                                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                   rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                   0x0u))))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(ftmp_31) -
                                                static_cast<f64>(4503601774854144.0)))) /
                                           static_cast<f64>(7.0f)))) +
                                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) -
                                 static_cast<f64>(0.5f))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     ((static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f64>(1.0f) -
                                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                   rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                   0x0u))))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(
                                               (static_cast<f64>(ftmp_31) -
                                                static_cast<f64>(4503601774854144.0)))) /
                                           static_cast<f64>(7.0f)))) +
                                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))))) -
                                 static_cast<f64>(0.5f))))) *
                         static_cast<f64>(4.0f)) -
                        static_cast<f64>(1.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))))) +
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                    static_cast<f64>(ftmp_4))) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                    static_cast<f64>(ftmp_4))))) *
                              static_cast<f64>(fres_6))) *
                          static_cast<f64>(0.5f)) -
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_2) +
                                                                       static_cast<f64>(ftmp_4))) +
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(ftmp_2) + static_cast<f64>(ftmp_4))))) *
                                 static_cast<f64>(fres_6))) *
                             static_cast<f64>(
                                 static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                                      (static_cast<f64>(ftmp_31) -
                                                       static_cast<f64>(4503601774854144.0)))) /
                                                  static_cast<f64>(7.0f)))))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                        static_cast<f64>(static_cast<f32>((
                            (static_cast<f64>(static_cast<f32>((-(
                                 (static_cast<f64>(static_cast<f32>(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>((
                                              (static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(1.0f) -
                                                       static_cast<f64>(static_cast<
                                                                        f32>(fieldAt<be<f32>>(
                                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u))))) -
                                                   static_cast<f64>(
                                                       static_cast<f32>(fieldAt<be<f32>>(
                                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u))))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       (static_cast<f64>(ftmp_31) -
                                                        static_cast<f64>(4503601774854144.0)))) /
                                                   static_cast<f64>(7.0f)))) +
                                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                  0x0u)))))) -
                                          static_cast<f64>(0.5f))) *
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f64>(static_cast<f32>((
                                              (static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f64>(1.0f) -
                                                       static_cast<
                                                           f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u))))) -
                                                   static_cast<f64>(
                                                       static_cast<f32>(fieldAt<be<f32>>(
                                                           rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                           0x0u))))) *
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f64>(static_cast<f32>(
                                                       (static_cast<f64>(ftmp_31) -
                                                        static_cast<f64>(4503601774854144.0)))) /
                                                   static_cast<f64>(7.0f)))) +
                                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x30u)),
                                                  0x0u)))))) -
                                          static_cast<f64>(0.5f))))) *
                                  static_cast<f64>(4.0f)) -
                                 static_cast<f64>(1.0f))))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u)))) +
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                    static_cast<f64>(
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))))));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_57);
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_58);
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_55);
    }
    return;
}

void helper_ai_0283e108(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x7cu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x037b13f4u, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    botw::abi::call<void>(0x037b13f4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x48u));
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_5 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    const f32 ftmp_7 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1f8u));
    const f32 ftmp_9 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_7);
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x218u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_11);
    f32 fval_33 = 0.0f;
    f32 fval_34 = 0.0f;
    f32 fval_35 = 0.0f;
    if ((param_c & 0x1u) != 0u) {
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_13);
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_15);
        const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_17);
        const f32 fres_19 = botw::abi::call<f32>(
            0x04210d48u, static_cast<f32>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(90.0f) -
                                                               static_cast<f64>(ftmp_5))) *
                             static_cast<f64>(0.0174532924f))));
        const f32 ftmp_20 = static_cast<f32>(static_cast<f64>(fres_19) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        const f32 fres_22 = botw::abi::call<f32>(
            0x04210514u, static_cast<f32>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(90.0f) -
                                                               static_cast<f64>(ftmp_5))) *
                             static_cast<f64>(0.0174532924f))));
        fval_33 = static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(fres_22) *
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))))) +
                                   static_cast<f64>(ftmp_9));
        fval_34 = static_cast<f32>(
            static_cast<f64>(ftmp_20) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
        fval_35 = static_cast<f32>(
            static_cast<f64>(ftmp_20) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    } else {
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x74u));
        const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
        const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x64u));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_25);
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_23);
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_27);
        const f32 fres_29 = botw::abi::call<f32>(
            0x04210d48u, static_cast<f32>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_5) +
                                                               static_cast<f64>(90.0f))) *
                             static_cast<f64>(0.0174532924f))));
        const f32 ftmp_30 = static_cast<f32>(static_cast<f64>(fres_29) *
                                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
        const f32 fres_32 = botw::abi::call<f32>(
            0x04210514u, static_cast<f32>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_5) +
                                                               static_cast<f64>(90.0f))) *
                             static_cast<f64>(0.0174532924f))));
        fval_33 = static_cast<f32>(static_cast<f64>(static_cast<f32>(
                                       ((static_cast<f64>(fres_32) *
                                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)))))) +
                                   static_cast<f64>(ftmp_9));
        fval_34 = static_cast<f32>(
            static_cast<f64>(ftmp_30) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))));
        fval_35 = static_cast<f32>(
            static_cast<f64>(ftmp_30) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    }
    const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(fval_35);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(fval_33);
    const f32 ftmp_43 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_44 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_45 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
    const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u));
    fieldAt<be<f32>>(param_b, 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_41) + static_cast<f64>(fval_34)));
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_45) + static_cast<f64>(ftmp_43)));
    fieldAt<be<f32>>(param_b, 0x4u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_46) + static_cast<f64>(ftmp_44)));
    return;
}

void helper_ai_0270d838(void* self) {
    botw::GuestLocal<LocalStorage<0x6d4u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(self) + 0xb0u));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u), 0x20u,
                              0x34u, 0x2711680u);
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0xb4u));
        fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x6d0u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        void* ptr_val_12 = nullptr;
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u);
            auto* ptr_res_3 = botw::abi::call<void*>(
                0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            ptr_val_12 = (reinterpret_cast<u8*>(ptr_res_3) - 0x4u);
        } else {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0xb0u)));
            auto* ptr_res_5 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0xb0u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0xb4u)));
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
                botw::abi::call<void>(0x031f9dc0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                      ptr_val_8);
            }
            void* ptr_val_11 = nullptr;
            if (res_4 == 0u) {
                auto* ptr_res_9 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                ptr_val_11 = (reinterpret_cast<u8*>(ptr_res_9) - 0x4u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_4);
                auto* ptr_res_10 = botw::abi::call<void*>(
                    0x030e3a9cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                ptr_val_11 = (reinterpret_cast<u8*>(ptr_res_10) - 0x4u);
            }
            ptr_val_12 = ptr_val_11;
        }
        void* loop_ptr_13 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu);
        void* loop_ptr_14 = ptr_val_12;
        u32 loop_val_15 = 3u;
        while (true) {
            const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_14, 0x4u));
            fieldAt<be<u32>>(loop_ptr_13, 0x4u) = tmp_17;
            const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_14, 0x8u));
            fieldAt<be<u32>>(loop_ptr_13, 0x8u) = tmp_18;
            const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_14, 0xcu));
            fieldAt<be<u32>>(loop_ptr_13, 0xcu) = tmp_19;
            const u32 tmp_20 = static_cast<u32>(
                fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_14) + 0x10u), 0x0u));
            fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_13) + 0x10u), 0x0u) = tmp_20;
            const u32 ctr_21 = (loop_val_15 - 1u);
            if (ctr_21 != 0u) {
                loop_ptr_13 = (reinterpret_cast<u8*>(loop_ptr_13) + 0x10u);
                loop_ptr_14 = (reinterpret_cast<u8*>(loop_ptr_14) + 0x10u);
                loop_val_15 = ctr_21;
                continue;
            } else {
                loop_ptr_13 = (reinterpret_cast<u8*>(loop_ptr_13) + 0x10u);
                loop_ptr_14 = (reinterpret_cast<u8*>(loop_ptr_14) + 0x10u);
                loop_val_15 = ctr_21;
                break;
            }
        }
        const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_22);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011aee0u>("TargetPos");
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_26);
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_24);
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                              0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011aed4u>("TargetActor");
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u),
                              (reinterpret_cast<u8*>(self) + 0xb0u), local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1011aeecu>("\345\215\261\351\231\272\345\233\236\351\201\277"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u)));
        botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 2u);
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u), 0x20u,
                              0x34u, 0x271171cu, 0u);
    }
    return;
}

void helper_ai_026a5084(void* self) {
    botw::GuestLocal<LocalStorage<0x38u>> local_buf;
    botw::abi::call<void>(0x0252e3e0u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x1010d214u;
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    if (res_1 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x1010d224u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
        if (res_2 == 0u) {
            return;
        } else {
            const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x148u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_4;
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x144u));
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x14cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_5;
            fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = tmp_6;
            botw::abi::call<void>(0x02950718u, tmp_3);
            auto* child_7 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010d208u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x26a57bcu;
            void* loop_ptr_8 = child_7;
            u32 loop_exit_22 = 0u;
            while (true) {
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_8, 0xbu)) >> 7u) & 0x1u) == 0u) {
                    botw::abi::call<void>(0x026a57bcu, (reinterpret_cast<u8*>(loop_ptr_8) + 0x4u),
                                          (reinterpret_cast<u8*>(self) + 0x144u), local_buf.ptr());
                    if (((static_cast<u32>(fieldAt<u8>(loop_ptr_8, 0xbu)) >> 4u) & 0x1u) == 0u) {
                        loop_exit_22 = 2u;
                        break;
                    } else {
                        auto* child_23 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_8)
                                             ->vcallGetCurrentChild();
                        if (child_23 != nullptr) {
                            loop_ptr_8 = child_23;
                            continue;
                        } else {
                            loop_ptr_8 = child_23;
                            loop_exit_22 = 2u;
                            break;
                        }
                    }
                } else {
                    loop_exit_22 = 1u;
                    break;
                }
            }
            if (loop_exit_22 == 1u) {
                const u32 res_24 = virtualCall<u32>(loop_ptr_8, 0xcu, 23u);
                if (static_cast<s32>(res_24) <= 0) {
                    return;
                } else {
                    u32 loop_val_25 = 0u;
                    u32 loop_val_26 = res_24;
                    while (true) {
                        const u32 res_27 = virtualCall<u32>(
                            loop_ptr_8, 0xcu, 29u, loop_val_25,
                            static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(fieldAt<gptr<void>>(loop_ptr_8, 0xcu)), 0xf4u)));
                        const u32 tmp_28 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                        const u32 tmp_29 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_28;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_29;
                        botw::abi::call<void>(
                            0x026a5870u, res_27, (reinterpret_cast<u8*>(self) + 0x144u),
                            local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                        if ((loop_val_26 + 0xffffffffu) != 0u) {
                            loop_val_25 = (loop_val_25 + 0x1u);
                            loop_val_26 = (loop_val_26 + 0xffffffffu);
                            continue;
                        } else {
                            loop_val_25 = (loop_val_25 + 0x1u);
                            loop_val_26 = (loop_val_26 + 0xffffffffu);
                            break;
                        }
                    }
                    return;
                }
            } else {
                return;
            }
        }
    } else {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u)) == 0u) {
            return;
        } else {
            const u32 res_30 =
                botw::abi::call<u32>(0x0294ecd8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            botw::abi::call<void>(0x026a4dd0u, self, res_30);
            return;
        }
    }
}

void helper_ai_029612b8(void* self) {
    botw::GuestLocal<LocalStorage<0x6b0u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x1016e830u>(
        "\345\276\214\343\201\232\343\201\225\343\202\212\345\233\236\351\201\277");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    if (res_1 == 0u) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u), 0x20u,
                              0x34u, 0x29625e4u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x1016e824u>("TargetPos");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x6a8u) = 0u;
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u), res_3,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0xffffffffu);
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x1016e830u>(
                "\345\276\214\343\201\232\343\201\225\343\202\212\345\233\236\351\201\277"),
            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u), 0x20u,
                              0x34u, 0x2962680u, 0u);
        return;
    } else {
        auto* child_4 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const u32 res_5 = virtualCall<u32>(self, 0xcu, 33u);
        fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x296257cu;
        fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1016e824u>("TargetPos");
        void* loop_ptr_6 = child_4;
        u32 loop_exit_20 = 0u;
        while (true) {
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 7u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x0296257cu, (reinterpret_cast<u8*>(loop_ptr_6) + 0x4u),
                                      res_5, local_buf.ptr());
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 4u) & 0x1u) == 0u) {
                    loop_exit_20 = 3u;
                    break;
                } else {
                    auto* child_21 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_6)
                                         ->vcallGetCurrentChild();
                    if (child_21 != nullptr) {
                        loop_ptr_6 = child_21;
                        continue;
                    } else {
                        loop_ptr_6 = child_21;
                        loop_exit_20 = 2u;
                        break;
                    }
                }
            } else {
                loop_exit_20 = 1u;
                break;
            }
        }
        if (loop_exit_20 == 1u) {
            const u32 res_22 = virtualCall<u32>(loop_ptr_6, 0xcu, 23u);
            if (static_cast<s32>(res_22) <= 0) {
                return;
            } else {
                u32 loop_val_23 = 0u;
                u32 loop_val_24 = res_22;
                while (true) {
                    const u32 res_25 = virtualCall<u32>(loop_ptr_6, 0xcu, 29u, loop_val_23);
                    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_27;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_26;
                    botw::abi::call<void>(0x0296287cu, res_25, res_5, local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if ((loop_val_24 + 0xffffffffu) != 0u) {
                        loop_val_23 = (loop_val_23 + 0x1u);
                        loop_val_24 = (loop_val_24 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_23 = (loop_val_23 + 0x1u);
                        loop_val_24 = (loop_val_24 + 0xffffffffu);
                        break;
                    }
                }
                return;
            }
        } else if (loop_exit_20 == 2u) {
            return;
        } else {
            return;
        }
    }
}

void helper_ai_025587b0(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x50u));
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x5cu));
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x94u));
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 35u);
    if (res_1 == 0u) {
        virtualCall<void>(self, 0xcu, 33u);
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        virtualCallThis<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                              self);
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x2cu));
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x28u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_3;
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_4;
        fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_5;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100de274u>("TargetPos");
        fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x2559808u;
        void* loop_ptr_6 = child_2;
        u32 loop_exit_21 = 0u;
        while (true) {
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 7u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x02559808u, (reinterpret_cast<u8*>(loop_ptr_6) + 0x4u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      local_buf.ptr());
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 4u) & 0x1u) == 0u) {
                    loop_exit_21 = 2u;
                    break;
                } else {
                    auto* child_22 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_6)
                                         ->vcallGetCurrentChild();
                    if (child_22 != nullptr) {
                        loop_ptr_6 = child_22;
                        continue;
                    } else {
                        loop_ptr_6 = child_22;
                        loop_exit_21 = 2u;
                        break;
                    }
                }
            } else {
                loop_exit_21 = 1u;
                break;
            }
        }
        if (loop_exit_21 == 1u) {
            const u32 res_23 = virtualCall<u32>(loop_ptr_6, 0xcu, 23u);
            if (static_cast<s32>(res_23) <= 0) {
                return;
            } else {
                u32 loop_val_24 = 0u;
                u32 loop_val_25 = res_23;
                while (true) {
                    const u32 res_26 = virtualCall<u32>(loop_ptr_6, 0xcu, 29u, loop_val_24);
                    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_27;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_28;
                    botw::abi::call<void>(
                        0x02559b58u, res_26, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                        local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if ((loop_val_25 + 0xffffffffu) != 0u) {
                        loop_val_24 = (loop_val_24 + 0x1u);
                        loop_val_25 = (loop_val_25 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_24 = (loop_val_24 + 0x1u);
                        loop_val_25 = (loop_val_25 + 0xffffffffu);
                        break;
                    }
                }
                return;
            }
        } else {
            return;
        }
    } else {
        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void helper_ai_026f9eb8(void* self) {
    botw::GuestLocal<LocalStorage<0x38u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
        rodataStr<0x10119c48u>("\343\202\261\343\203\237\343\202\253\343\203\253\344\273\262\351"
                               "\226\223\346\213\233\346\235\245");
    const u32 res_2 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
    u32 val_5 = 1u;
    if (!(res_2 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
            rodataStr<0x10119c64u>("\346\255\246\345\231\250\343\202\261\343\203\237\343\202\253"
                                   "\343\203\253\344\273\230\344\270\216");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
        u32 val_4 = 1u;
        if (!(res_3 != 0u)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    if (val_5 == 0u) {
        botw::abi::call<void>(0x0259578cu, self);
        return;
    } else {
        botw::abi::call<void>(0x026f7924u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10119c3cu;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x26fa6e0u;
        void* loop_ptr_6 = child_1;
        u32 loop_exit_20 = 0u;
        while (true) {
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 7u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x026fa6e0u, (reinterpret_cast<u8*>(loop_ptr_6) + 0x4u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      local_buf.ptr());
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_6, 0xbu)) >> 4u) & 0x1u) == 0u) {
                    loop_exit_20 = 3u;
                    break;
                } else {
                    auto* child_21 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_6)
                                         ->vcallGetCurrentChild();
                    if (child_21 != nullptr) {
                        loop_ptr_6 = child_21;
                        continue;
                    } else {
                        loop_ptr_6 = child_21;
                        loop_exit_20 = 2u;
                        break;
                    }
                }
            } else {
                loop_exit_20 = 1u;
                break;
            }
        }
        if (loop_exit_20 == 1u) {
            const u32 res_22 = virtualCall<u32>(loop_ptr_6, 0xcu, 23u);
            if (static_cast<s32>(res_22) <= 0) {
                return;
            } else {
                u32 loop_val_23 = 0u;
                u32 loop_val_24 = res_22;
                while (true) {
                    const u32 res_25 = virtualCall<u32>(loop_ptr_6, 0xcu, 29u, loop_val_23);
                    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_26;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_27;
                    botw::abi::call<void>(
                        0x026fa8a0u, res_25, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                        local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if ((loop_val_24 + 0xffffffffu) != 0u) {
                        loop_val_23 = (loop_val_23 + 0x1u);
                        loop_val_24 = (loop_val_24 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_23 = (loop_val_23 + 0x1u);
                        loop_val_24 = (loop_val_24 + 0xffffffffu);
                        break;
                    }
                }
                return;
            }
        } else if (loop_exit_20 == 2u) {
            return;
        } else {
            return;
        }
    }
}

void helper_ai_02801fe0(void* self, void* param_b, void* param_c, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x54u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    const f32 ftmp_5 = static_cast<f32>(botw::global_at<be<f32>, 0x1050ba94u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_4;
    const f32 ftmp_11 = static_cast<f32>(
        static_cast<f64>(ftmp_5) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))));
    const f32 ftmp_15 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x1050ba8cu>())) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))));
    const f32 ftmp_16 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x1050ba90u>())) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu))));
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(ftmp_5) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(ftmp_5) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_15);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                  static_cast<f64>(ftmp_17)))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_23 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                         static_cast<f64>(ftmp_17))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                         static_cast<f64>(ftmp_17))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                           static_cast<f64>(ftmp_17))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                    static_cast<f64>(ftmp_17))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_25 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                         static_cast<f64>(ftmp_17))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                         static_cast<f64>(ftmp_17))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                           static_cast<f64>(ftmp_17))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                    static_cast<f64>(ftmp_17))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_26 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                         static_cast<f64>(ftmp_17))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                         static_cast<f64>(ftmp_17))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                           static_cast<f64>(ftmp_17))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_19) * static_cast<f64>(ftmp_19)) +
                                    static_cast<f64>(ftmp_17))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_23);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_25);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_26);
    }
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(fparam_1);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x020344ecu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    const f32 ftmp_33 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
         static_cast<f64>(static_cast<f32>((
             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))))))));
    const f32 ftmp_35 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_41 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
    const f32 ftmp_43 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) +
         static_cast<f64>(static_cast<f32>((
             (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x30u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))))))))));
    const f32 ftmp_45 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_33);
    const f32 ftmp_47 = static_cast<f32>(botw::global_at<be<f32>, 0x1050ba94u>());
    const f32 ftmp_49 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10463cf0u>())) *
        static_cast<f64>(0.875f));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(static_cast<f32>(
        ((static_cast<f64>(ftmp_41) * static_cast<f64>(ftmp_35)) + static_cast<f64>(ftmp_45))));
    const u32 tmp_53 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_43);
    const f32 ftmp_54 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_55 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_56 = static_cast<f32>(botw::global_at<be<f32>, 0x1050ba8cu>());
    const f32 ftmp_57 = static_cast<f32>(botw::global_at<be<f32>, 0x1050ba90u>());
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(static_cast<f32>(
        ((static_cast<f64>(ftmp_49) * static_cast<f64>(static_cast<f32>(
                                          ((static_cast<f64>(ftmp_41) * static_cast<f64>(ftmp_35)) +
                                           static_cast<f64>(ftmp_45))))) +
         static_cast<f64>(ftmp_47))));
    const u32 tmp_58 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    const f32 ftmp_59 = static_cast<f32>(static_cast<f64>(ftmp_54) * static_cast<f64>(ftmp_49) +
                                         static_cast<f64>(ftmp_56));
    const f32 ftmp_60 = static_cast<f32>(static_cast<f64>(ftmp_55) * static_cast<f64>(ftmp_49) +
                                         static_cast<f64>(ftmp_57));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_59);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_60);
    const u32 tmp_61 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<u32>>(param_b, 0x0u) = tmp_61;
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(7.0f);
    const u32 tmp_62 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    fieldAt<be<u32>>(param_b, 0x8u) = tmp_58;
    fieldAt<be<u32>>(param_b, 0x4u) = tmp_62;
    const u32 tmp_63 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_64 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(param_c, 0x0u) = tmp_63;
    fieldAt<be<u32>>(param_c, 0x8u) = tmp_53;
    fieldAt<be<u32>>(param_c, 0x4u) = tmp_64;
    return;
}

void helper_ai_024ed000(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x100cdb38u>(
        "\345\276\214\351\200\200\344\270\215\350\203\275\347\247\273\345\213\225");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x100cdb4cu>(
            "\345\276\214\351\200\200\347\247\273\345\213\225\345\256\214\344\272\206");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    if (val_4 == 0u) {
        botw::abi::call<void>(0x028a36ccu, self);
        return;
    } else {
        auto* child_5 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
        fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cdb2cu;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x24ed4c0u;
        void* loop_ptr_7 = child_5;
        u32 loop_exit_21 = 0u;
        while (true) {
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_7, 0xbu)) >> 7u) & 0x1u) == 0u) {
                botw::abi::call<void>(0x024ed4c0u, (reinterpret_cast<u8*>(loop_ptr_7) + 0x4u),
                                      tmp_6, local_buf.ptr());
                if (((static_cast<u32>(fieldAt<u8>(loop_ptr_7, 0xbu)) >> 4u) & 0x1u) == 0u) {
                    loop_exit_21 = 3u;
                    break;
                } else {
                    auto* child_22 = reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_7)
                                         ->vcallGetCurrentChild();
                    if (child_22 != nullptr) {
                        loop_ptr_7 = child_22;
                        continue;
                    } else {
                        loop_ptr_7 = child_22;
                        loop_exit_21 = 2u;
                        break;
                    }
                }
            } else {
                loop_exit_21 = 1u;
                break;
            }
        }
        if (loop_exit_21 == 1u) {
            const u32 res_23 = virtualCall<u32>(loop_ptr_7, 0xcu, 23u);
            if (static_cast<s32>(res_23) <= 0) {
                return;
            } else {
                u32 loop_val_24 = 0u;
                u32 loop_val_25 = res_23;
                while (true) {
                    const u32 res_26 = virtualCall<u32>(loop_ptr_7, 0xcu, 29u, loop_val_24);
                    const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_27;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_28;
                    botw::abi::call<void>(0x024ed680u, res_26, tmp_6, local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if ((loop_val_25 + 0xffffffffu) != 0u) {
                        loop_val_24 = (loop_val_24 + 0x1u);
                        loop_val_25 = (loop_val_25 + 0xffffffffu);
                        continue;
                    } else {
                        loop_val_24 = (loop_val_24 + 0x1u);
                        loop_val_25 = (loop_val_25 + 0xffffffffu);
                        break;
                    }
                }
                return;
            }
        } else if (loop_exit_21 == 2u) {
            return;
        } else {
            return;
        }
    }
}

void helper_ai_0263e44c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x40u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    auto* ptr_res_2 = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(ptr_res_2, 0x4u, 2u);
    const u32 res_3 = botw::abi::call<u32>(0x037a7f44u, tmp_1,
                                           static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)),
                                           rodataStr<0x100fdb68u>("AtkBody"));
    u32 val_7 = res_3;
    if (!(param_b != 0u)) {
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        auto* ptr_res_5 = botw::abi::call<void*>(0x02c1960cu);
        virtualCall<void>(ptr_res_5, 0x4u, 2u);
        const u32 res_6 = botw::abi::call<u32>(0x037a7f44u, tmp_4,
                                               static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x0u)),
                                               rodataStr<0x100fdb70u>("AtkPlayerBody"));
        val_7 = res_6;
    }
    if (!(val_7 == 0u)) {
        const u32 res_8 = virtualCall<u32>(self, 0xcu, 49u);
        const u32 res_9 = virtualCall<u32>(self, 0xcu, 50u);
        auto* ptr_res_10 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
        u32 val_12 = res_9;
        if (!(ptr_res_10 == nullptr)) {
            u32 val_11 = res_9;
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<u8>(ptr_res_10, 0x88u))) != 2)) {
                val_11 = (res_9 | 0x200u);
            }
            val_12 = val_11;
        }
        void* loop_ptr_13 =
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f4u);
        void* loop_ptr_14 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u);
        u32 loop_val_15 = 3u;
        while (true) {
            const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_13, 0x4u));
            fieldAt<be<u32>>(loop_ptr_14, 0x4u) = tmp_17;
            const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_13, 0x8u));
            fieldAt<be<u32>>(loop_ptr_14, 0x8u) = tmp_18;
            const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_13, 0xcu));
            fieldAt<be<u32>>(loop_ptr_14, 0xcu) = tmp_19;
            const u32 tmp_20 = static_cast<u32>(
                fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_13) + 0x10u), 0x0u));
            fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_14) + 0x10u), 0x0u) = tmp_20;
            const u32 ctr_21 = (loop_val_15 - 1u);
            if (ctr_21 != 0u) {
                loop_ptr_13 = (reinterpret_cast<u8*>(loop_ptr_13) + 0x10u);
                loop_ptr_14 = (reinterpret_cast<u8*>(loop_ptr_14) + 0x10u);
                loop_val_15 = ctr_21;
                continue;
            } else {
                loop_ptr_13 = (reinterpret_cast<u8*>(loop_ptr_13) + 0x10u);
                loop_ptr_14 = (reinterpret_cast<u8*>(loop_ptr_14) + 0x10u);
                loop_val_15 = ctr_21;
                break;
            }
        }
        botw::abi::call<void>(0x03486cd4u, val_7, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              1u);
        const u32 res_22 = botw::abi::call<u32>(0x03485c18u, val_7);
        if (!(res_22 != 0u)) {
            botw::abi::call<void>(0x03485e4cu, val_7);
        }
        virtualCall<void>(self, 0xcu, 51u, val_7);
        const u32 res_23 = botw::abi::call<u32>(0x02c199c0u);
        const u32 tmp_25 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
        const u32 tmp_27 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xffffffffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_27;
        botw::abi::call<void>(0x02c14f90u, res_23, res_8, val_12, tmp_25, 0u, 0u, 1u, 0xffffffffu,
                              static_cast<f32>(0.0f));
    }
    return;
}

u32 helper_ai_024fcb3c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104865b4u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104865b4u>() = 1u;
        botw::global_at<be<u32>, 0x10486c48u>() = 0x100d01b4u;
    }
    if (param_b == nullptr) {
        return 0u;
    } else {
        const u32 res_3 = virtualCall<u32>(param_b, 0x0u, 0u);
        if (res_3 == 0u) {
            return 0u;
        } else {
            if (param_b == nullptr) {
                return 0u;
            } else {
                const u32 res_4 =
                    botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(param_b) + 0x4u));
                if (res_4 != 0u) {
                    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                    u32 val_18 = 0u;
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u))) == -1) {
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                        const u32 res_5 = botw::abi::call<u32>(0x030e0578u, local_buf.ptr());
                        const u32 res_6 = botw::abi::call<u32>(
                            0x036297a0u, res_5, static_cast<u32>(fieldAt<be<u32>>(self, 0x14u)),
                            0x2cu);
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        val_18 = res_6;
                    } else {
                        const u32 res_7 = botw::abi::call<u32>(
                            0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u)));
                        auto* ptr_res_8 = botw::abi::call<void*>(
                            0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u)),
                            static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u)));
                        if (!(ptr_res_8 == nullptr)) {
                            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) !=
                                  0u)) {
                                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d0124u;
                            }
                            const u32 res_11 = virtualCall<u32>(ptr_res_8, 0xe8u, 0u);
                            void* ptr_val_12 = ptr_res_8;
                            if (!(res_11 != 0u)) {
                                ptr_val_12 = nullptr;
                            }
                            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_12);
                        }
                        u32 val_17 = 0u;
                        if (res_7 == 0u) {
                            const u32 res_13 = botw::abi::call<u32>(0x030e0578u, local_buf.ptr());
                            const u32 res_14 = botw::abi::call<u32>(
                                0x036297a0u, res_13,
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x14u)), 0x2cu);
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            val_17 = res_14;
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_7);
                            const u32 res_15 = botw::abi::call<u32>(0x030e0578u, local_buf.ptr());
                            const u32 res_16 = botw::abi::call<u32>(
                                0x036297a0u, res_15,
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x14u)), 0x2cu);
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                            val_17 = res_16;
                        }
                        val_18 = val_17;
                    }
                    return val_18;
                } else {
                    return 0u;
                }
            }
        }
    }
}

void helper_ai_0283db34(void* self) {
    botw::GuestLocal<LocalStorage<0x4cu>> local_buf;
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486fbcu>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
        botw::global_at<be<u32>, 0x10486fbcu>() = 1u;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x10143004u;
        ptr_val_5 = tmp_3;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x0u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                void* loop_ptr_7 = (reinterpret_cast<u8*>(self) + 0x54u);
                u32 loop_val_8 = 8u;
                while (true) {
                    fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_7) + 0x4u), 0x0u) =
                        0xffffffffu;
                    const u32 ctr_9 = (loop_val_8 - 1u);
                    if (ctr_9 != 0u) {
                        loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x4u);
                        loop_val_8 = ctr_9;
                        continue;
                    } else {
                        loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x4u);
                        loop_val_8 = ctr_9;
                        break;
                    }
                }
                fieldAt<u8>(local_buf.ptr(), 0x30u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x38u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0u;
                u32 loop_val_10 = 0u;
                u32 loop_val_11 = 2u;
                u32 loop_val_12 = 0u;
                u32 loop_val_13 = 0u;
                while (true) {
                    const u32 res_29 =
                        botw::abi::call<u32>(0x02b481a0u, ptr_val_5, (loop_val_13 + 0x19u),
                                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                    u32 val_39 = loop_val_10;
                    u32 val_40 = loop_val_12;
                    if (!(res_29 == 0u)) {
                        virtualCall<void>(self, 0xcu, 37u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                          loop_val_13);
                        const u32 res_30 = botw::abi::call<u32>(
                            0x030e0f04u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                        u32 val_37 = loop_val_10;
                        u32 val_38 = loop_val_12;
                        if (!(res_30 == 0u)) {
                            const f32 ftmp_31 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
                            const f32 ftmp_33 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(1.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
                            const f32 ftmp_35 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_35);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(1.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(1.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_31);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_33);
                            botw::abi::call<void>(0x030e0e24u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  local_buf.ptr(), 0u, 0u, 0u, 0u, 0u, 0xffffffffu);
                            if (loop_val_10 >= 8u) {
                                fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x58u), 0x0u) =
                                    loop_val_13;
                            } else {
                                fieldAt<be<u32>>(
                                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x58u)) +
                                     loop_val_12),
                                    0x0u) = loop_val_13;
                            }
                            val_37 = (loop_val_10 + 0x1u);
                            val_38 = (loop_val_12 + 0x4u);
                        }
                        val_39 = val_37;
                        val_40 = val_38;
                    }
                    if ((loop_val_11 + 0xffffffffu) != 0u) {
                        loop_val_10 = val_39;
                        loop_val_11 = (loop_val_11 + 0xffffffffu);
                        loop_val_12 = val_40;
                        loop_val_13 = (loop_val_13 + 0x1u);
                        continue;
                    } else {
                        loop_val_10 = val_39;
                        loop_val_11 = (loop_val_11 + 0xffffffffu);
                        loop_val_12 = val_40;
                        loop_val_13 = (loop_val_13 + 0x1u);
                        break;
                    }
                }
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                      2u);
            }
        }
    }
    return;
}

void helper_ai_02850724(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1014611cu>("TargetPos");
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x2850c54u;
    fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
    void* loop_ptr_3 = child_1;
    u32 loop_exit_18 = 0u;
    while (true) {
        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_3, 0xbu)) >> 7u) & 0x1u) == 0u) {
            botw::abi::call<void>(0x02850c54u, (reinterpret_cast<u8*>(loop_ptr_3) + 0x4u), tmp_2,
                                  local_buf.ptr());
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_3, 0xbu)) >> 4u) & 0x1u) == 0u) {
                loop_exit_18 = 2u;
                break;
            } else {
                auto* child_19 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_3)->vcallGetCurrentChild();
                if (child_19 != nullptr) {
                    loop_ptr_3 = child_19;
                    continue;
                } else {
                    loop_ptr_3 = child_19;
                    loop_exit_18 = 2u;
                    break;
                }
            }
        } else {
            loop_exit_18 = 1u;
            break;
        }
    }
    if (loop_exit_18 == 1u) {
        const u32 res_20 = virtualCall<u32>(loop_ptr_3, 0xcu, 23u);
        if (static_cast<s32>(res_20) <= 0) {
            const bool flag_21 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(flag_21)) {
                const bool flag_22 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!(flag_22)) {
                    const bool flag_23 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (!(!flag_23)) {
                        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)),
                                                           0x0u)) == 0u)) {
                            virtualCall<void>(self, 0xcu, 33u);
                        }
                    }
                }
            }
        } else {
            u32 loop_val_24 = res_20;
            u32 loop_val_25 = 0u;
            while (true) {
                const u32 res_40 = virtualCall<u32>(loop_ptr_3, 0xcu, 29u, loop_val_25);
                const u32 tmp_41 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                const u32 tmp_42 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_41;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_42;
                botw::abi::call<void>(0x02850e80u, res_40, tmp_2, local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if ((loop_val_24 + 0xffffffffu) != 0u) {
                    loop_val_24 = (loop_val_24 + 0xffffffffu);
                    loop_val_25 = (loop_val_25 + 0x1u);
                    continue;
                } else {
                    loop_val_24 = (loop_val_24 + 0xffffffffu);
                    loop_val_25 = (loop_val_25 + 0x1u);
                    break;
                }
            }
            const bool flag_43 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(flag_43)) {
                const bool flag_44 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!(flag_44)) {
                    const bool flag_45 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (!(!flag_45)) {
                        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)),
                                                           0x0u)) == 0u)) {
                            virtualCall<void>(self, 0xcu, 33u);
                        }
                    }
                }
            }
        }
        return;
    } else {
        const bool flag_46 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!(flag_46)) {
            const bool flag_47 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(flag_47)) {
                const bool flag_48 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!(!flag_48)) {
                    if (!(static_cast<u32>(
                              fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u)) {
                        virtualCall<void>(self, 0xcu, 33u);
                    }
                }
            }
        }
        return;
    }
}

void helper_ai_0251ccc4(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0u) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_9);
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
        const u32 res_15 = botw::abi::call<u32>(0x0294ecd8u, tmp_1);
        const u32 res_16 = botw::abi::call<u32>(
            0x02b66938u, res_15, local_buf.ptr(),
            static_cast<f32>(
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))),
            static_cast<f32>(
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))),
            static_cast<f32>(
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))),
            static_cast<f32>(3.14159274f), static_cast<f32>(3.40282347e+38f),
            static_cast<f32>(0.0f));
        if (res_16 == 0u) {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x40u));
        } else {
            const u32 tmp_17 = (static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) ^
                                0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_17;
            const f32 ftmp_18 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_18);
            fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(ftmp_18);
            fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(-1.0f);
        }
    } else {
        auto* tmp_20 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_22 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)), 0x19cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_23);
        const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(tmp_22, 0x1acu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_25);
        const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(tmp_22, 0x1bcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_27);
        auto* tmp_29 = rawPtr(fieldAt<gptr<void>>(tmp_20, 0x38cu));
        const f32 ftmp_30 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(tmp_20, 0x38cu)), 0x208u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_30);
        const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(tmp_29, 0x20cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_32);
        const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(tmp_29, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_34);
        const u32 res_36 = botw::abi::call<u32>(0x0294ecd8u, tmp_20);
        const u32 res_37 = botw::abi::call<u32>(
            0x02b66938u, res_36, local_buf.ptr(),
            static_cast<f32>(
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))),
            static_cast<f32>(
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))),
            static_cast<f32>(
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))),
            static_cast<f32>(3.14159274f), static_cast<f32>(3.40282347e+38f),
            static_cast<f32>(0.0f));
        if (res_37 != 0u) {
            const u32 tmp_38 = (static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) ^
                                0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_38;
            const f32 ftmp_39 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_39);
            fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(ftmp_39);
            fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(-1.0f);
        } else {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x40u));
        }
    }
    return;
}

void helper_ai_02984ca8(void* self) {
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x80u)) == 0u)) {
        void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10174048u;
            ptr_val_6 = tmp_3;
        }
        if (!(ptr_val_6 == nullptr)) {
            const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u);
            if (!(res_7 == 0u)) {
                if (!(ptr_val_6 == nullptr)) {
                    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu));
                    fieldAt<be<u32>>(ptr_val_6, 0xa18u) = tmp_8;
                    botw::abi::call<void>(0x0339bd58u, ptr_val_6);
                    botw::abi::call<void>(0x0294e104u, ptr_val_6, 0u, 0u, static_cast<f32>(1.0f));
                    if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0x330u)) == 0u)) {
                        botw::abi::call<void>(0x03986fa4u,
                                              static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0x330u)),
                                              0u, 0xffffffffu);
                    }
                    const u32 res_9 = virtualCall<u32>(ptr_val_6, 0xe8u, 96u);
                    botw::abi::call<void>(0x02b17548u, res_9);
                }
            }
        }
        const u32 tmp_10 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0x364u)) & 0xfffeffffu);
        fieldAt<be<u32>>(ptr_val_6, 0x364u) = tmp_10;
        const u32 res_11 = botw::abi::call<u32>(0x037966a8u, ptr_val_6);
        if (!(res_11 == 0u)) {
            botw::abi::call<void>(0x0344e9e0u, res_11, 1u);
            botw::abi::call<void>(0x0344f0b8u, res_11, 1u);
        }
        auto* ptr_res_12 = virtualCall<void*>(ptr_val_6, 0xe8u, 126u);
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10486254u>() = 1u;
            botw::global_at<be<u32>, 0x10486510u>() = 0x10174028u;
        }
        if (!(ptr_res_12 == nullptr)) {
            const u32 res_13 = virtualCall<u32>(ptr_res_12, 0x1cu, 0u);
            if (!(res_13 == 0u)) {
                if (!(ptr_res_12 == nullptr)) {
                    const u32 tmp_14 =
                        (static_cast<u32>(fieldAt<be<u16>>(ptr_res_12, 0x18au)) & 0xffffffefu);
                    fieldAt<be<u16>>(ptr_res_12, 0x18au) = static_cast<u16>(tmp_14);
                }
            }
        }
        fieldAt<u8>(self, 0x80u) = static_cast<u8>(0u);
    }
    return;
}

void helper_ai_026e9218(void* self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0xf0u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x90u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x94u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x98u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x9cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x40u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x58u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x50u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x54u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x38u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x3cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x48u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xb8u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xbcu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xa8u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xacu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xb0u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xb4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xa0u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xa4u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x03c6fe5cu, param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x7cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x80u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x84u) = static_cast<f32>(0.0f);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x88u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8cu) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x03c700fcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x90u),
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))),
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))),
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
    botw::abi::call<void>(0x03c7006cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          static_cast<f32>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))),
                          static_cast<f32>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u))),
                          static_cast<f32>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u))));
    botw::abi::call<void>(0x03c6ff74u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc0u));
    botw::abi::call<void>(0x03c7006cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u),
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))),
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))),
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
    botw::abi::call<void>(0x03c6fe90u, local_buf.ptr(),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x90u), local_buf.ptr());
    botw::abi::call<void>(0x03c6fe90u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
    botw::abi::call<void>(0x03c6fe90u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc0u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc0u));
    botw::abi::call<void>(0x03c6fe90u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc0u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
    botw::abi::call<void>(0x0383f49cu, (reinterpret_cast<u8*>(self) + 0x44u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x60u));
    return;
}

void helper_ai_02824c2c(void* self) {
    botw::GuestLocal<LocalStorage<0x48u>> local_buf;
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486fbcu>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
        botw::global_at<be<u32>, 0x10486fbcu>() = 1u;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x1013f680u;
        ptr_val_5 = tmp_3;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x0u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                fieldAt<u8>(local_buf.ptr(), 0x30u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x38u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0u;
                u32 loop_val_7 = 8u;
                u32 loop_val_8 = 0u;
                while (true) {
                    const u32 res_24 =
                        botw::abi::call<u32>(0x02b481a0u, ptr_val_5, (loop_val_8 + 0xbu),
                                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                    if (!(res_24 == 0u)) {
                        virtualCall<void>(self, 0xcu, 34u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x3cu),
                                          loop_val_8);
                        const u32 res_25 = botw::abi::call<u32>(
                            0x030e0f04u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                        if (!(res_25 == 0u)) {
                            const f32 ftmp_26 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
                            const f32 ftmp_28 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(1.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
                            const f32 ftmp_30 =
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
                            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_30);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(1.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(1.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_26);
                            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_28);
                            botw::abi::call<void>(0x030e0e24u,
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                                  local_buf.ptr(), 0u, 0u, 0u, 0u, 0u, 0xffffffffu);
                        }
                    }
                    if ((loop_val_7 + 0xffffffffu) != 0u) {
                        loop_val_7 = (loop_val_7 + 0xffffffffu);
                        loop_val_8 = (loop_val_8 + 0x1u);
                        continue;
                    } else {
                        loop_val_7 = (loop_val_7 + 0xffffffffu);
                        loop_val_8 = (loop_val_8 + 0x1u);
                        break;
                    }
                }
                botw::abi::call<void>(0x031f9d70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u),
                                      2u);
            }
        }
    }
    return;
}

void helper_ai_0283c854(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(0u);
    auto* ptr_res_1 = botw::abi::call<void*>(0x0283c7d0u, self);
    if (!(ptr_res_1 == nullptr)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
        if (!((((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x1u) != 0u) ? 1u : 0u) ==
              0u)) {
            botw::abi::call<void>(0x02b482e0u, ptr_res_1,
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const u32 res_3 = botw::abi::call<u32>(0x02b48f1cu, ptr_res_1);
            if (!(static_cast<s32>(res_3) != 4)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10142de0u;
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_7 = 1u;
                if (!(res_4 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10142dd0u>(
                        "\350\266\205\343\202\267\343\203\247\343\203\203\343\202\257");
                    const u32 res_5 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    u32 val_6 = 1u;
                    if (!(res_5 != 0u)) {
                        val_6 = 0u;
                    }
                    val_7 = val_6;
                }
                if (!(val_7 == 0u)) {
                    auto* ptr_res_8 = botw::abi::call<void*>(
                        0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    if (!(ptr_res_8 == nullptr)) {
                        const u32 res_9 = virtualCall<u32>(ptr_res_8, 0x1cu, 7u);
                        if (static_cast<s32>(res_9) == 7) {
                            const u32 res_10 = virtualCall<u32>(ptr_res_8, 0x1cu, 35u);
                            const u32 res_11 = botw::abi::call<u32>(0x03396390u, res_10);
                            if (!(res_11 == 0u)) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xfu;
                                const u32 tmp_15 =
                                    (((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) &
                                       0x8000u) != 0u)
                                         ? 1u
                                         : 0u);
                                fieldAt<u8>(self, 0x40u) = static_cast<u8>(tmp_15);
                            }
                        } else {
                            const u32 res_16 = virtualCall<u32>(ptr_res_8, 0x1cu, 7u);
                            if (!(static_cast<s32>(res_16) != 8)) {
                                const u32 res_17 = virtualCall<u32>(ptr_res_8, 0x1cu, 35u);
                                const u32 res_18 = botw::abi::call<u32>(0x03396390u, res_17);
                                if (!(res_18 == 0u)) {
                                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xfu;
                                    const u32 tmp_22 =
                                        (((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) &
                                           0x8000u) != 0u)
                                             ? 1u
                                             : 0u);
                                    fieldAt<u8>(self, 0x40u) = static_cast<u8>(tmp_22);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

void helper_ai_0250ebfc(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0250eabcu, self);
    if (res_1 != 0u) {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 51u, param_c);
        if (static_cast<s32>(res_2) == 5) {
            fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
            return;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x100d3cf8u>("\343\203\227\343\203\254\343\202\244\343\203\244\343\203"
                                       "\274\347\231\272\350\246\213");
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_3 == 0u) {
                if (static_cast<s32>(res_2) != 1) {
                    botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
                    return;
                } else {
                    if (static_cast<u32>(fieldAt<u8>(self, 0x2c4u)) == 0u) {
                        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                        return;
                    } else {
                        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u16>>(param_b, 0x8u));
                        fieldAt<be<u32>>(param_b, 0x0u) = 1u;
                        fieldAt<be<u16>>(param_b, 0x8u) = static_cast<u16>((tmp_6 | 0x2u));
                        return;
                    }
                }
            } else {
                const u32 res_7 = botw::abi::call<u32>(
                    0x0294bf4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                const u32 res_8 = botw::abi::call<u32>(0x03396390u, res_7);
                if (res_8 == 0u) {
                    fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                    return;
                } else {
                    if (static_cast<s32>(res_2) != 1) {
                        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                        return;
                    } else {
                        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u16>>(param_b, 0x8u));
                        fieldAt<be<u32>>(param_b, 0x0u) = 1u;
                        fieldAt<be<u32>>(param_b, 0x4u) = 2u;
                        fieldAt<be<u16>>(param_b, 0x8u) = static_cast<u16>((tmp_9 | 0x284u));
                        return;
                    }
                }
            }
        }
    }
}

void helper_ai_025c492c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<gptr<void>>(self, 0x0u) = param_b;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    if (static_cast<s32>(tmp_1) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        auto* ptr_res_2 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0xcu));
        fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x1cu));
        fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x2cu));
        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_7);
        const u32 res_9 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
        botw::abi::call<void>(0x03c6fe5cu, res_9, (reinterpret_cast<u8*>(self) + 0x4u));
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    } else {
        const u32 res_10 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)));
        auto* ptr_res_11 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u)));
        if (!(ptr_res_11 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ed570u;
            }
            const u32 res_14 = virtualCall<u32>(ptr_res_11, 0xe8u, 0u);
            void* ptr_val_15 = ptr_res_11;
            if (!(res_14 != 0u)) {
                ptr_val_15 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_15);
        }
        if (res_10 == 0u) {
            auto* ptr_res_16 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_16, 0xcu));
            fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_17);
            const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_16, 0x1cu));
            fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_19);
            const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_16, 0x2cu));
            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_21);
            const u32 res_23 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
            botw::abi::call<void>(0x03c6fe5cu, res_23, (reinterpret_cast<u8*>(self) + 0x4u));
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_10);
            auto* ptr_res_24 = botw::abi::call<void*>(0x030e3a9cu, local_buf.ptr());
            const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0xcu));
            fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_25);
            const f32 ftmp_27 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0x1cu));
            fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_27);
            const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_24, 0x2cu));
            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_29);
            const u32 res_31 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
            botw::abi::call<void>(0x03c6fe5cu, res_31, (reinterpret_cast<u8*>(self) + 0x4u));
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_025df6a4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e0eecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f06bcu>("TargetActor");
    const u32 res_2 = botw::abi::call<u32>(0x0294bf4cu, tmp_1);
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f06c8u>("TargetPos");
    const u32 res_4 = botw::abi::call<u32>(0x0294e940u, tmp_3);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_4,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f06d4u>("\346\260\227\343\201\245\343\201\215"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    const u32 res_5 =
        botw::abi::call<u32>(0x0294bf4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_6 = botw::abi::call<u32>(0x03396390u, res_5);
    if (!(res_6 == 0u)) {
        void* ptr_val_10 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100f0658u;
            ptr_val_10 = tmp_7;
        }
        if (!(ptr_val_10 == nullptr)) {
            const u32 res_11 = virtualCall<u32>(ptr_val_10, 0xe8u, 0u);
            if (!(res_11 == 0u)) {
                if (!(ptr_val_10 == nullptr)) {
                    const u32 tmp_12 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_10, 0xa0cu)) | 0x2u);
                    fieldAt<be<u32>>(ptr_val_10, 0xa0cu) = tmp_12;
                }
            }
        }
    }
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e0f88u, 0u);
    return;
}

void helper_ai_02634894(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0344a2d0u, res_1, 0x10549de8u);
        const f32 ftmp_4 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>());
        const f32 ftmp_6 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>())) *
            static_cast<f64>(-29.0f));
        const f32 ftmp_7 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>())) *
            static_cast<f64>(-29.0f));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_6);
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_7);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_8;
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
            static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_4) * static_cast<f64>(-29.0f)));
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_9;
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_10;
        botw::abi::call<void>(0x0344a2fcu, res_1);
        botw::abi::call<void>(0x0344f5ccu);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x2635384u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fbff8u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_11 = static_cast<u32>(fieldAt<u8>(self, 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fc004u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), tmp_11,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100fbff4u>("\345\272\212"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x2635420u, 0u);
    return;
}

void helper_ai_027e56ac(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1013628cu;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            if (ptr_val_4 != nullptr) {
                const u32 res_6 = botw::abi::call<u32>(0x031271f0u);
                const u32 res_7 = botw::abi::call<u32>(0x0378da88u, res_6);
                if (res_7 != 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x101362ccu;
                    const u32 res_8 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (!((res_8 ^ 0x1u) == 0u)) {
                        botw::abi::call<void>(0x027e569cu, self, param_b);
                    }
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x101362bcu>("\343\203\221\343\203\274\343\203\204\347\204\241");
                    const u32 res_9 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    if ((res_9 ^ 0x1u) == 0u) {
                        return;
                    } else {
                        botw::abi::call<void>(0x027e568cu, self, param_b);
                        return;
                    }
                }
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void helper_ai_028f9bc4(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x028f9b28u, self, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b78u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486b78u>() = 1u;
        botw::global_at<be<u32>, 0x10486b7cu>() = 0x1015e42cu;
    }
    if (!(tmp_1 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(tmp_1, 0xe8u, 0u);
        if (!(res_3 == 0u)) {
            if (!(tmp_1 == nullptr)) {
                fieldAt<u8>(tmp_1, 0xeecu) = static_cast<u8>(1u);
            }
        }
    }
    const u32 res_4 = botw::abi::call<u32>(0x037966a8u, tmp_1);
    if (!(res_4 == 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
        botw::abi::call<void>(0x0344ba94u, res_4, local_buf.ptr());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        botw::abi::call<void>(0x0344ba94u, res_4, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 4u;
        botw::abi::call<void>(0x0344ba94u, res_4, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0xdu;
        botw::abi::call<void>(0x0344ba94u, res_4, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 5u;
        botw::abi::call<void>(0x0344ba94u, res_4, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 1u;
        botw::abi::call<void>(0x0344ba94u, res_4, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    }
    botw::abi::call<void>(0x0339bd70u, tmp_1);
    botw::abi::call<void>(0x02c1a924u, tmp_1);
    const u32 res_5 = virtualCall<u32>(tmp_1, 0xe8u, 96u);
    botw::abi::call<void>(0x02b17404u, res_5);
    if (!(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x388u)) == nullptr)) {
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(tmp_1, 0x388u));
        fieldAt<u8>(tmp_6, 0x54u) = static_cast<u8>(1u);
    }
    return;
}

void helper_ai_02590f24(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100e7bc0u>("TargetPos");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x25912e4u;
    fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
    void* loop_ptr_3 = child_1;
    u32 loop_exit_18 = 0u;
    while (true) {
        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_3, 0xbu)) >> 7u) & 0x1u) == 0u) {
            botw::abi::call<void>(0x025912e4u, (reinterpret_cast<u8*>(loop_ptr_3) + 0x4u), tmp_2,
                                  local_buf.ptr());
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_3, 0xbu)) >> 4u) & 0x1u) == 0u) {
                loop_exit_18 = 2u;
                break;
            } else {
                auto* child_19 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_3)->vcallGetCurrentChild();
                if (child_19 != nullptr) {
                    loop_ptr_3 = child_19;
                    continue;
                } else {
                    loop_ptr_3 = child_19;
                    loop_exit_18 = 2u;
                    break;
                }
            }
        } else {
            loop_exit_18 = 1u;
            break;
        }
    }
    if (loop_exit_18 == 1u) {
        const u32 res_20 = virtualCall<u32>(loop_ptr_3, 0xcu, 23u);
        if (static_cast<s32>(res_20) <= 0) {
            return;
        } else {
            u32 loop_val_21 = res_20;
            u32 loop_val_22 = 0u;
            while (true) {
                const u32 res_23 = virtualCall<u32>(loop_ptr_3, 0xcu, 29u, loop_val_22);
                const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_24;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_25;
                botw::abi::call<void>(0x02591634u, res_23, tmp_2, local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if ((loop_val_21 + 0xffffffffu) != 0u) {
                    loop_val_21 = (loop_val_21 + 0xffffffffu);
                    loop_val_22 = (loop_val_22 + 0x1u);
                    continue;
                } else {
                    loop_val_21 = (loop_val_21 + 0xffffffffu);
                    loop_val_22 = (loop_val_22 + 0x1u);
                    break;
                }
            }
            return;
        }
    } else {
        return;
    }
}

void helper_ai_027455a4(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1012281cu>("TargetPos");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x2745e98u;
    fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
    void* loop_ptr_3 = child_1;
    u32 loop_exit_18 = 0u;
    while (true) {
        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_3, 0xbu)) >> 7u) & 0x1u) == 0u) {
            botw::abi::call<void>(0x02745e98u, (reinterpret_cast<u8*>(loop_ptr_3) + 0x4u), tmp_2,
                                  local_buf.ptr());
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_3, 0xbu)) >> 4u) & 0x1u) == 0u) {
                loop_exit_18 = 2u;
                break;
            } else {
                auto* child_19 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_3)->vcallGetCurrentChild();
                if (child_19 != nullptr) {
                    loop_ptr_3 = child_19;
                    continue;
                } else {
                    loop_ptr_3 = child_19;
                    loop_exit_18 = 2u;
                    break;
                }
            }
        } else {
            loop_exit_18 = 1u;
            break;
        }
    }
    if (loop_exit_18 == 1u) {
        const u32 res_20 = virtualCall<u32>(loop_ptr_3, 0xcu, 23u);
        if (static_cast<s32>(res_20) <= 0) {
            return;
        } else {
            u32 loop_val_21 = res_20;
            u32 loop_val_22 = 0u;
            while (true) {
                const u32 res_23 = virtualCall<u32>(loop_ptr_3, 0xcu, 29u, loop_val_22);
                const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_24;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_25;
                botw::abi::call<void>(0x027461e8u, res_23, tmp_2, local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if ((loop_val_21 + 0xffffffffu) != 0u) {
                    loop_val_21 = (loop_val_21 + 0xffffffffu);
                    loop_val_22 = (loop_val_22 + 0x1u);
                    continue;
                } else {
                    loop_val_21 = (loop_val_21 + 0xffffffffu);
                    loop_val_22 = (loop_val_22 + 0x1u);
                    break;
                }
            }
            return;
        }
    } else {
        return;
    }
}

void helper_ai_02547378(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100db608u>("TargetPos");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x25475b8u;
    fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
    void* loop_ptr_2 = child_1;
    u32 loop_exit_17 = 0u;
    while (true) {
        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_2, 0xbu)) >> 7u) & 0x1u) == 0u) {
            botw::abi::call<void>(0x025475b8u, (reinterpret_cast<u8*>(loop_ptr_2) + 0x4u), param_b,
                                  local_buf.ptr());
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_2, 0xbu)) >> 4u) & 0x1u) == 0u) {
                loop_exit_17 = 2u;
                break;
            } else {
                auto* child_18 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_2)->vcallGetCurrentChild();
                if (child_18 != nullptr) {
                    loop_ptr_2 = child_18;
                    continue;
                } else {
                    loop_ptr_2 = child_18;
                    loop_exit_17 = 2u;
                    break;
                }
            }
        } else {
            loop_exit_17 = 1u;
            break;
        }
    }
    if (loop_exit_17 == 1u) {
        const u32 res_19 = virtualCall<u32>(loop_ptr_2, 0xcu, 23u);
        if (static_cast<s32>(res_19) <= 0) {
            return;
        } else {
            u32 loop_val_20 = res_19;
            u32 loop_val_21 = 0u;
            while (true) {
                const u32 res_22 = virtualCall<u32>(loop_ptr_2, 0xcu, 29u, loop_val_21);
                const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_23;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_24;
                botw::abi::call<void>(0x02547778u, res_22, param_b, local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if ((loop_val_20 + 0xffffffffu) != 0u) {
                    loop_val_20 = (loop_val_20 + 0xffffffffu);
                    loop_val_21 = (loop_val_21 + 0x1u);
                    continue;
                } else {
                    loop_val_20 = (loop_val_20 + 0xffffffffu);
                    loop_val_21 = (loop_val_21 + 0x1u);
                    break;
                }
            }
            return;
        }
    } else {
        return;
    }
}

void helper_ai_0288175c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(0u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1014cd54u>("TargetPos");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x2882150u;
    fieldAt<be<u16>>(local_buf.ptr(), 0xau) = static_cast<u16>(0xffffffffu);
    void* loop_ptr_2 = child_1;
    u32 loop_exit_17 = 0u;
    while (true) {
        if (((static_cast<u32>(fieldAt<u8>(loop_ptr_2, 0xbu)) >> 7u) & 0x1u) == 0u) {
            botw::abi::call<void>(0x02882150u, (reinterpret_cast<u8*>(loop_ptr_2) + 0x4u), param_b,
                                  local_buf.ptr());
            if (((static_cast<u32>(fieldAt<u8>(loop_ptr_2, 0xbu)) >> 4u) & 0x1u) == 0u) {
                loop_exit_17 = 2u;
                break;
            } else {
                auto* child_18 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(loop_ptr_2)->vcallGetCurrentChild();
                if (child_18 != nullptr) {
                    loop_ptr_2 = child_18;
                    continue;
                } else {
                    loop_ptr_2 = child_18;
                    loop_exit_17 = 2u;
                    break;
                }
            }
        } else {
            loop_exit_17 = 1u;
            break;
        }
    }
    if (loop_exit_17 == 1u) {
        const u32 res_19 = virtualCall<u32>(loop_ptr_2, 0xcu, 23u);
        if (static_cast<s32>(res_19) <= 0) {
            return;
        } else {
            u32 loop_val_20 = res_19;
            u32 loop_val_21 = 0u;
            while (true) {
                const u32 res_22 = virtualCall<u32>(loop_ptr_2, 0xcu, 29u, loop_val_21);
                const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_23;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_24;
                botw::abi::call<void>(0x028824a0u, res_22, param_b, local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if ((loop_val_20 + 0xffffffffu) != 0u) {
                    loop_val_20 = (loop_val_20 + 0xffffffffu);
                    loop_val_21 = (loop_val_21 + 0x1u);
                    continue;
                } else {
                    loop_val_20 = (loop_val_20 + 0xffffffffu);
                    loop_val_21 = (loop_val_21 + 0x1u);
                    break;
                }
            }
            return;
        }
    } else {
        return;
    }
}

void helper_ai_025c5368(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<gptr<void>>(self, 0x0u) = (reinterpret_cast<u8*>(param_b) + 0x24u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x44u));
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x48u));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4cu));
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_6);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
        const u32 res_8 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
        botw::abi::call<void>(0x03c6fe5cu, res_8, (reinterpret_cast<u8*>(self) + 0x4u));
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
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ed570u;
            }
            const u32 res_12 = virtualCall<u32>(ptr_res_10, 0xe8u, 0u);
            void* ptr_val_13 = ptr_res_10;
            if (!(res_12 != 0u)) {
                ptr_val_13 = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_13);
        }
        if (res_9 == 0u) {
            const u32 res_14 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
            botw::abi::call<void>(0x03c6fe5cu, res_14, (reinterpret_cast<u8*>(self) + 0x4u));
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_9);
            const u32 res_15 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
            botw::abi::call<void>(0x03c6fe5cu, res_15, (reinterpret_cast<u8*>(self) + 0x4u));
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        }
    }
    return;
}

void helper_ai_02822e14(void* self) {
    botw::GuestLocal<LocalStorage<0x48u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x027fe888u, self);
    if (!(res_1 == 0u)) {
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        u32 loop_val_2 = 0u;
        u32 loop_val_3 = 8u;
        while (true) {
            const u32 res_19 =
                botw::abi::call<u32>(0x02b481a0u, res_1, (loop_val_2 + 0xbu), local_buf.ptr());
            if (!(res_19 == 0u)) {
                virtualCall<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                  loop_val_2);
                const u32 res_20 = botw::abi::call<u32>(0x030e0f04u, local_buf.ptr());
                if (!(res_20 == 0u)) {
                    void* loop_ptr_21 =
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f4u);
                    void* loop_ptr_22 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u);
                    u32 loop_val_23 = 3u;
                    while (true) {
                        const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_21, 0x4u));
                        fieldAt<be<u32>>(loop_ptr_22, 0x4u) = tmp_25;
                        const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_21, 0x8u));
                        fieldAt<be<u32>>(loop_ptr_22, 0x8u) = tmp_26;
                        const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_21, 0xcu));
                        fieldAt<be<u32>>(loop_ptr_22, 0xcu) = tmp_27;
                        const u32 tmp_28 = static_cast<u32>(
                            fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_21) + 0x10u), 0x0u));
                        fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_22) + 0x10u), 0x0u) =
                            tmp_28;
                        const u32 ctr_29 = (loop_val_23 - 1u);
                        if (ctr_29 != 0u) {
                            loop_ptr_21 = (reinterpret_cast<u8*>(loop_ptr_21) + 0x10u);
                            loop_ptr_22 = (reinterpret_cast<u8*>(loop_ptr_22) + 0x10u);
                            loop_val_23 = ctr_29;
                            continue;
                        } else {
                            loop_ptr_21 = (reinterpret_cast<u8*>(loop_ptr_21) + 0x10u);
                            loop_ptr_22 = (reinterpret_cast<u8*>(loop_ptr_22) + 0x10u);
                            loop_val_23 = ctr_29;
                            break;
                        }
                    }
                    const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
                    const f32 ftmp_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
                    const f32 ftmp_34 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(ftmp_30);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x34u) = static_cast<f32>(ftmp_32);
                    fieldAt<be<f32>>(local_buf.ptr(), 0x44u) = static_cast<f32>(ftmp_34);
                    botw::abi::call<void>(0x030e0e24u, local_buf.ptr(),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0u, 0u,
                                          0u, 0u, 0u, 0xffffffffu);
                }
            }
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
        const f32 ftmp_37 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
        fieldAt<be<u32>>(self, 0x36cu) = 1u;
        fieldAt<be<f32>>(self, 0x358u) = static_cast<f32>(ftmp_37);
        fieldAt<be<f32>>(self, 0x35cu) = static_cast<f32>(ftmp_37);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    }
    return;
}

void helper_ai_029a3fd4(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    void* loop_ptr_1 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u);
    void* loop_ptr_2 = (reinterpret_cast<u8*>(param_b) + 0x1f4u);
    u32 loop_val_3 = 3u;
    while (true) {
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0x4u));
        fieldAt<be<u32>>(loop_ptr_1, 0x4u) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0x8u));
        fieldAt<be<u32>>(loop_ptr_1, 0x8u) = tmp_5;
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0xcu));
        fieldAt<be<u32>>(loop_ptr_1, 0xcu) = tmp_6;
        const u32 tmp_7 =
            static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_2) + 0x10u), 0x0u));
        fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_1) + 0x10u), 0x0u) = tmp_7;
        const u32 ctr_8 = (loop_val_3 - 1u);
        if (ctr_8 != 0u) {
            loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x10u);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
            loop_val_3 = ctr_8;
            continue;
        } else {
            loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x10u);
            loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x10u);
            loop_val_3 = ctr_8;
            break;
        }
    }
    virtualCallThis<void>(self, 0xc4u, 2u, (reinterpret_cast<u8*>(self) + 0xc0u));
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0xc0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_9;
    botw::abi::call<void>(0x029a3678u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x390u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10177610u;
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
    auto* ptr_res_17 =
        botw::abi::call<void*>(0x030ec10cu, (tmp_10 + 0xd4u), local_buf.ptr(), 3u, 1u);
    if (!(ptr_res_17 == nullptr)) {
        fieldAt<be<f32>>(ptr_res_17, 0x4u) = static_cast<f32>(ftmp_13);
        fieldAt<be<f32>>(ptr_res_17, 0x0u) = static_cast<f32>(ftmp_11);
        fieldAt<be<f32>>(ptr_res_17, 0x8u) = static_cast<f32>(ftmp_15);
    }
    return;
}

void helper_ai_025df4c8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e0eecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f0694u>("TargetPos");
    const u32 res_2 = botw::abi::call<u32>(0x0294e940u, tmp_1);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f068cu>("\347\231\272\350\246\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    const u32 res_3 =
        botw::abi::call<u32>(0x0294bf4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_4 = botw::abi::call<u32>(0x03396390u, res_3);
    if (!(res_4 == 0u)) {
        void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100f0658u;
            ptr_val_7 = tmp_5;
        }
        if (!(ptr_val_7 == nullptr)) {
            const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
            if (!(res_8 == 0u)) {
                if (!(ptr_val_7 == nullptr)) {
                    const u32 tmp_9 =
                        (static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0xa0cu)) | 0x2u);
                    fieldAt<be<u32>>(ptr_val_7, 0xa0cu) = tmp_9;
                }
            }
        }
    }
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e0f88u, 0u);
    return;
}

void helper_ai_024ca318(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1fcu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x20cu));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x20cu))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x20cu))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x21cu));
    const f32 ftmp_10 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x21cu))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x21cu)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) + static_cast<f64>(ftmp_6))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
    if (static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x21cu))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x21cu)))) +
             static_cast<f64>(
                 static_cast<f32>(((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                   static_cast<f64>(ftmp_6))))))) > static_cast<f64>(0.0f)) {
        const f32 ftmp_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))))) *
                        static_cast<f64>(ftmp_10)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_16 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))))) *
                        static_cast<f64>(ftmp_10)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_17 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))))) *
                        static_cast<f64>(ftmp_10)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_10)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_16);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_17);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_14);
        botw::abi::call<void>(0x03c6fc8cu, local_buf.ptr(), 0x10549de8u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        botw::abi::call<void>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        botw::abi::call<void>(0x04210e90u);
    } else {
        botw::abi::call<void>(0x03c6fc8cu, local_buf.ptr(), 0x10549de8u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        botw::abi::call<void>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        botw::abi::call<void>(0x04210e90u);
    }
    return;
}

void helper_ai_027fd3b0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10139a7cu;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (!(res_3 == 0u)) {
            const u32 res_4 =
                virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 130u);
            botw::abi::call<void>(0x032e1448u, res_4);
        }
        const u32 res_5 = botw::abi::call<u32>(0x027fca68u, self);
        if (res_5 == 0u) {
            botw::abi::call<void>(0x027fc0f0u, self);
            botw::abi::call<void>(0x027fcf04u, self, 0x10u, 0u);
        } else {
            botw::abi::call<void>(0x027fd37cu, self);
            botw::abi::call<void>(0x027fcf04u, self, 0x10u, 0u);
        }
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10139a74u;
        botw::abi::call<void>(0x0339bd18u, tmp_6);
        botw::abi::call<void>(0x02b72550u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    } else {
        const bool flag_7 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!(!flag_7)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10139a7cu;
            const u32 res_8 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (!(res_8 == 0u)) {
                const u32 res_9 =
                    virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 130u);
                botw::abi::call<void>(0x032e1448u, res_9);
            }
            const u32 res_10 = botw::abi::call<u32>(0x027fca68u, self);
            if (res_10 == 0u) {
                botw::abi::call<void>(0x027fc0f0u, self);
                botw::abi::call<void>(0x027fcf04u, self, 0x10u, 0u);
            } else {
                botw::abi::call<void>(0x027fd37cu, self);
                botw::abi::call<void>(0x027fcf04u, self, 0x10u, 0u);
            }
            const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10139a74u;
            botw::abi::call<void>(0x0339bd18u, tmp_11);
            botw::abi::call<void>(0x02b72550u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
    }
    return;
}

void helper_ai_0266bd8c(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x44u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
    const u32 res_5 = botw::abi::call<u32>(0x02b62a60u);
    botw::abi::call<void>(0x03c6fe08u, res_5, local_buf.ptr(), local_buf.ptr());
    auto* ptr_res_7 = botw::abi::call<void*>(0x02b62a40u);
    const f32 ftmp_10 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_7, 0x0u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))));
    const f32 ftmp_11 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_7, 0x4u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_10);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_11);
    const u32 tmp_12 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_16 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_7, 0x8u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_12;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_16);
    const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_13;
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_18;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x266f268u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10104f78u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10104f84u>(
            "\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274\350\277\275\345\276\223"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x266f304u, 0u);
    return;
}

void helper_ai_02807720(void* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x027fe888u, self);
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x027fe888u, self);
        const u32 res_3 = botw::abi::call<u32>(0x02b482e0u, res_2,
                                               static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        fieldAt<be<u32>>(self, 0x90u) = res_3;
        auto* ptr_res_4 = botw::abi::call<void*>(0x027fe888u, self);
        if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x28u)) == 1u) {
            botw::abi::call<void>(0x02807478u, self);
            auto* ptr_res_5 = botw::abi::call<void*>(0x027fe888u, self);
            const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x28u));
            auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x58u));
            fieldAt<be<u32>>(self, 0x5cu) = tmp_6;
            fieldAt<u8>(tmp_7, 0x0u) = static_cast<u8>(0u);
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x28u)) == 3u) {
                botw::abi::call<void>(0x02807670u, self);
                auto* ptr_res_8 = botw::abi::call<void*>(0x027fe888u, self);
                const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_8, 0x28u));
                auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x58u));
                fieldAt<be<u32>>(self, 0x5cu) = tmp_9;
                fieldAt<u8>(tmp_10, 0x0u) = static_cast<u8>(0u);
            } else {
                u32 val_11 = 2u;
                if (!(static_cast<u32>(
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u)) == 0u)) {
                    val_11 = 1u;
                }
                fieldAt<be<u32>>(self, 0xd0u) = val_11;
                const u32 res_14 = botw::abi::call<u32>(0x02806e78u, self);
                const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(self, 0xd0u));
                fieldAt<be<u32>>(self, 0xd4u) = res_14;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_15;
                botw::abi::call<void>(0x0280662cu, self, local_buf.ptr());
                auto* ptr_res_16 = botw::abi::call<void*>(0x027fe888u, self);
                const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_16, 0x28u));
                auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x58u));
                fieldAt<be<u32>>(self, 0x5cu) = tmp_17;
                fieldAt<u8>(tmp_18, 0x0u) = static_cast<u8>(0u);
            }
        }
    }
    return;
}

void helper_ai_02794a68(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x4cu>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u) {
        botw::abi::call<void>(0x03c6fe5cu,
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        const f32 ftmp_1 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_1);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_3);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_5);
        if (!(param_b == nullptr)) {
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
            const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
            const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
            fieldAt<be<u32>>(param_b, 0x0u) = tmp_8;
            fieldAt<be<u32>>(param_b, 0x8u) = tmp_9;
            fieldAt<be<u32>>(param_b, 0x4u) = tmp_7;
        }
    } else {
        const u32 res_10 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
        botw::abi::call<void>(0x03c6fe5cu, res_10,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x34u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_11);
        const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_13);
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_15);
        if (!(param_b == nullptr)) {
            const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
            const u32 tmp_18 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
            const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
            fieldAt<be<u32>>(param_b, 0x0u) = tmp_18;
            fieldAt<be<u32>>(param_b, 0x8u) = tmp_19;
            fieldAt<be<u32>>(param_b, 0x4u) = tmp_17;
        }
    }
    if (!(param_c == nullptr)) {
        const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(param_c, 0x0u) = tmp_21;
        fieldAt<be<u32>>(param_c, 0x8u) = tmp_22;
        fieldAt<be<u32>>(param_c, 0x4u) = tmp_20;
    }
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return;
}

void helper_ai_028d4aac(void* self, void* param_b) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u)) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        const u32 res_2 =
            botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0u) {
            auto* ptr_res_3 = botw::abi::call<void*>(0x02b62a40u);
            const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x0u));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_4);
            const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x4u));
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_6);
            const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_3, 0x8u));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_8);
            const f32 ftmp_12 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) +
                static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x104ee8f4u>())));
            const f32 ftmp_13 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) +
                static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x104ee8f8u>())));
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_12);
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_13);
            const f32 ftmp_14 = static_cast<f32>(
                static_cast<f64>(ftmp_8) +
                static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x104ee8fcu>())));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_14);
        } else {
            const u32 res_18 = botw::abi::call<u32>(0x0378da88u, res_2);
            if (res_18 == 0u) {
                auto* ptr_res_19 = botw::abi::call<void*>(0x02b62a40u);
                const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x0u));
                fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_20);
                const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x4u));
                fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_22);
                const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_19, 0x8u));
                fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_24);
                const f32 ftmp_28 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) +
                    static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x104ee8f4u>())));
                const f32 ftmp_29 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) +
                    static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x104ee8f8u>())));
                fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_28);
                fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_29);
                const f32 ftmp_30 = static_cast<f32>(
                    static_cast<f64>(ftmp_24) +
                    static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x104ee8fcu>())));
                fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_30);
            } else {
                const u32 res_34 = botw::abi::call<u32>(0x03396390u, res_2);
                if (res_34 == 0u) {
                    auto* ptr_res_35 = botw::abi::call<void*>(0x02b62a40u);
                    const f32 ftmp_36 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_35, 0x0u));
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_36);
                    const f32 ftmp_38 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_35, 0x4u));
                    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_38);
                    const f32 ftmp_40 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_35, 0x8u));
                    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_40);
                    const f32 ftmp_44 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) +
                        static_cast<f64>(
                            static_cast<f32>(botw::global_at<be<f32>, 0x104ee8f4u>())));
                    const f32 ftmp_45 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) +
                        static_cast<f64>(
                            static_cast<f32>(botw::global_at<be<f32>, 0x104ee8f8u>())));
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_44);
                    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_45);
                    const f32 ftmp_46 = static_cast<f32>(
                        static_cast<f64>(ftmp_40) + static_cast<f64>(static_cast<f32>(
                                                        botw::global_at<be<f32>, 0x104ee8fcu>())));
                    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_46);
                } else {
                    auto* ptr_res_50 = botw::abi::call<void*>(0x0294e940u, tmp_1);
                    const f32 ftmp_51 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_50, 0x0u));
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_51);
                    const f32 ftmp_53 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_50, 0x4u));
                    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_53);
                    const f32 ftmp_55 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_50, 0x8u));
                    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_55);
                    const f32 ftmp_59 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) +
                        static_cast<f64>(
                            static_cast<f32>(botw::global_at<be<f32>, 0x104ee8f4u>())));
                    const f32 ftmp_60 = static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) +
                        static_cast<f64>(
                            static_cast<f32>(botw::global_at<be<f32>, 0x104ee8f8u>())));
                    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_59);
                    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_60);
                    const f32 ftmp_61 = static_cast<f32>(
                        static_cast<f64>(ftmp_55) + static_cast<f64>(static_cast<f32>(
                                                        botw::global_at<be<f32>, 0x104ee8fcu>())));
                    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_61);
                }
            }
        }
    }
    return;
}

u32 helper_ai_026bc648(void* self, void* param_b) {
    virtualCall<void>(self, 0x4u, 2u, param_b);
    virtualCall<void>(self, 0x4u, 2u);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    virtualCall<void>(param_b, 0x4u, 2u);
    if (tmp_1 != static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u))) {
        void* loop_ptr_2 =
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u))) - 0x1u);
        void* loop_ptr_3 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) - 0x1u);
        u32 loop_val_4 = 0x80001u;
        u32 loop_exit_5 = 0u;
        while (true) {
            if (static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_3) + 0x1u), 0x0u)) !=
                static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_2) + 0x1u), 0x0u))) {
                loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                loop_exit_5 = 2u;
                break;
            } else {
                if (static_cast<u32>(
                        fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_3) + 0x1u), 0x0u)) ==
                    static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
                    loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                    loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                    loop_exit_5 = 1u;
                    break;
                } else {
                    const u32 ctr_6 = (loop_val_4 - 1u);
                    if (ctr_6 != 0u) {
                        loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                        loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                        loop_val_4 = ctr_6;
                        continue;
                    } else {
                        loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                        loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                        loop_val_4 = ctr_6;
                        loop_exit_5 = 2u;
                        break;
                    }
                }
            }
        }
        if (loop_exit_5 == 1u) {
            return 1u;
        } else {
            return 0u;
        }
    } else {
        return 1u;
    }
}

u32 helper_ai_026c0400(void* self, void* param_b) {
    virtualCall<void>(self, 0x4u, 2u, param_b);
    virtualCall<void>(self, 0x4u, 2u);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    virtualCall<void>(param_b, 0x4u, 2u);
    if (tmp_1 != static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u))) {
        void* loop_ptr_2 =
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u))) - 0x1u);
        void* loop_ptr_3 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) - 0x1u);
        u32 loop_val_4 = 0x80001u;
        u32 loop_exit_5 = 0u;
        while (true) {
            if (static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_3) + 0x1u), 0x0u)) !=
                static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_2) + 0x1u), 0x0u))) {
                loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                loop_exit_5 = 2u;
                break;
            } else {
                if (static_cast<u32>(
                        fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_3) + 0x1u), 0x0u)) ==
                    static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
                    loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                    loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                    loop_exit_5 = 1u;
                    break;
                } else {
                    const u32 ctr_6 = (loop_val_4 - 1u);
                    if (ctr_6 != 0u) {
                        loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                        loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                        loop_val_4 = ctr_6;
                        continue;
                    } else {
                        loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                        loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                        loop_val_4 = ctr_6;
                        loop_exit_5 = 2u;
                        break;
                    }
                }
            }
        }
        if (loop_exit_5 == 1u) {
            return 1u;
        } else {
            return 0u;
        }
    } else {
        return 1u;
    }
}

u32 helper_ai_027bedfc(void* self, void* param_b) {
    virtualCall<void>(self, 0x4u, 2u, param_b);
    virtualCall<void>(self, 0x4u, 2u);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    virtualCall<void>(param_b, 0x4u, 2u);
    if (tmp_1 != static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u))) {
        void* loop_ptr_2 =
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u))) - 0x1u);
        void* loop_ptr_3 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) - 0x1u);
        u32 loop_val_4 = 0x80001u;
        u32 loop_exit_5 = 0u;
        while (true) {
            if (static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_3) + 0x1u), 0x0u)) !=
                static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_2) + 0x1u), 0x0u))) {
                loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                loop_exit_5 = 2u;
                break;
            } else {
                if (static_cast<u32>(
                        fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_3) + 0x1u), 0x0u)) ==
                    static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
                    loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                    loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                    loop_exit_5 = 1u;
                    break;
                } else {
                    const u32 ctr_6 = (loop_val_4 - 1u);
                    if (ctr_6 != 0u) {
                        loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                        loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                        loop_val_4 = ctr_6;
                        continue;
                    } else {
                        loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x1u);
                        loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x1u);
                        loop_val_4 = ctr_6;
                        loop_exit_5 = 2u;
                        break;
                    }
                }
            }
        }
        if (loop_exit_5 == 1u) {
            return 1u;
        } else {
            return 0u;
        }
    } else {
        return 1u;
    }
}

void helper_ai_02632f70(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fbd3cu;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        botw::abi::call<void>(0x02632e88u, self);
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            botw::abi::call<void>(0x02632e88u, self);
            return;
        } else {
            if (ptr_val_3 == nullptr) {
                botw::abi::call<void>(0x02632e88u, self);
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x100fbdc8u>("FireBall");
                const u32 res_5 = botw::abi::call<u32>(0x031271f0u);
                const u32 res_6 = botw::abi::call<u32>(0x0378db34u, res_5);
                if (res_6 == 0u) {
                    botw::abi::call<void>(0x02632e88u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x02632dd8u, self);
                    return;
                }
            }
        }
    }
}

void helper_ai_028fa8f8(void* self) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x028fa864u, self);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b78u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486b78u>() = 1u;
        botw::global_at<be<u32>, 0x10486b7cu>() = 0x1015e42cu;
    }
    if (!(tmp_1 == nullptr)) {
        const u32 res_2 = virtualCall<u32>(tmp_1, 0xe8u, 0u);
        if (!(res_2 == 0u)) {
            if (!(tmp_1 == nullptr)) {
                fieldAt<u8>(tmp_1, 0xeecu) = static_cast<u8>(0u);
            }
        }
    }
    const u32 res_3 = botw::abi::call<u32>(0x037966a8u, tmp_1);
    if (!(res_3 == 0u)) {
        botw::abi::call<void>(0x0344bafcu, res_3);
    }
    botw::abi::call<void>(0x0339bd58u, tmp_1);
    botw::abi::call<void>(0x02c1a75cu, tmp_1);
    const u32 res_4 = virtualCall<u32>(tmp_1, 0xe8u, 96u);
    botw::abi::call<void>(0x02b17548u, res_4);
    if (!(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x388u)) == nullptr)) {
        auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(tmp_1, 0x388u));
        fieldAt<u8>(tmp_5, 0x54u) = static_cast<u8>(0u);
    }
    return;
}

u32 helper_ai_0261d5c4(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f86acu;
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
    if (!(ptr_val_6 == nullptr)) {
        u32 val_11 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_6, 0x9f4u))) >
              static_cast<f64>(1.1920929e-07f))) {
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            const u32 res_8 =
                botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const u32 res_9 = botw::abi::call<u32>(0x02b66890u, res_8, (tmp_7 + 0x1f8u));
            u32 val_10 = 0u;
            if (!(res_9 == 0u)) {
                val_10 = 1u;
            }
            val_11 = val_10;
        }
        val_12 = val_11;
    }
    return (val_12 & 0xffu);
}

u32 helper_ai_0289dc6c(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10152498u;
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
    if (!(ptr_val_6 == nullptr)) {
        u32 val_11 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_6, 0x9f4u))) >
              static_cast<f64>(1.1920929e-07f))) {
            const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            const u32 res_8 =
                botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            const u32 res_9 = botw::abi::call<u32>(0x02b66890u, res_8, (tmp_7 + 0x1f8u));
            u32 val_10 = 0u;
            if (!(res_9 == 0u)) {
                val_10 = 1u;
            }
            val_11 = val_10;
        }
        val_12 = val_11;
    }
    return (val_12 & 0xffu);
}

u32 helper_ai_027e3800(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10135968u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        const u32 res_5 = botw::abi::call<u32>(0x02757140u, self);
        return res_5;
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_6 == 0u) {
            const u32 res_7 = botw::abi::call<u32>(0x02757140u, self);
            return res_7;
        } else {
            if (ptr_val_4 == nullptr) {
                const u32 res_8 = botw::abi::call<u32>(0x02757140u, self);
                return res_8;
            } else {
                const u32 res_9 = botw::abi::call<u32>(0x031271f0u);
                const u32 res_10 = botw::abi::call<u32>(0x0378db34u, res_9);
                if (res_10 == 0u) {
                    const u32 res_11 = botw::abi::call<u32>(0x02757140u, self);
                    return res_11;
                } else {
                    return 0u;
                }
            }
        }
    }
}

void helper_ai_027fd550(void* self) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(ptr_res_1 == nullptr)) {
        const u32 res_2 = virtualCall<u32>(ptr_res_1, 0x1cu, 7u);
        const u32 res_3 = botw::abi::call<u32>(0x02b7270cu, res_2);
        if (!(res_3 != 0u)) {
            const u32 res_4 = virtualCall<u32>(ptr_res_1, 0x1cu, 6u);
            if (!(static_cast<s32>(res_4) == 15)) {
                auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(
                                       rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                                   0xf7ffffffu);
                fieldAt<be<u32>>(tmp_5, 0x364u) = tmp_6;
                const f32 ftmp_8 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
                fieldAt<be<f32>>(self, 0x13cu) = static_cast<f32>(-1.0f);
                fieldAt<be<f32>>(self, 0x138u) = static_cast<f32>(ftmp_8);
                fieldAt<be<f32>>(self, 0x134u) = static_cast<f32>(ftmp_8);
            }
        }
    }
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10139a88u>(
            "\343\203\252\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        nullptr);
    return;
}

void helper_ai_025934e0(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_6 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u));
    const f32 ftmp_8 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    const f32 ftmp_10 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u));
    const f32 ftmp_12 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_18);
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_21);
    const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_24);
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_20;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_23;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_26;
    botw::abi::call<void>(0x02b66938u, res_1, local_buf.ptr(), static_cast<f32>(ftmp_6),
                          static_cast<f32>(ftmp_12), static_cast<f32>(ftmp_10),
                          static_cast<f32>(3.14159274f), static_cast<f32>(3.40282347e+38f),
                          static_cast<f32>(0.800000012f));
    return;
}

void helper_ai_025aa718(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_6 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    const f32 ftmp_8 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    const f32 ftmp_10 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
    const f32 ftmp_12 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_8);
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_16);
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_18);
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_21);
    const u32 tmp_23 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_24);
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_20;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_23;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_26;
    botw::abi::call<void>(0x02b66938u, res_1, local_buf.ptr(), static_cast<f32>(ftmp_6),
                          static_cast<f32>(ftmp_12), static_cast<f32>(ftmp_10),
                          static_cast<f32>(3.14159274f), static_cast<f32>(3.40282347e+38f),
                          static_cast<f32>(0.800000012f));
    return;
}

void helper_ai_024c95d0(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(botw::global_at<be<u32>, 0x10463190u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_1;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!((res_2 ^ 0x1u) != 0u)) {
        if (!((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xcu)) + 0xffffffffu) >= 2u)) {
            const u32 res_3 = botw::abi::call<u32>(0x024c69b8u, self);
            auto* ptr_res_4 = botw::abi::call<void*>(0x024c49e4u, res_3);
            if (!(ptr_res_4 == nullptr)) {
                if (!(static_cast<u32>(fieldAt<u8>(ptr_res_4, 0x85u)) != 0u)) {
                    if (!(static_cast<u32>(fieldAt<u8>(ptr_res_4, 0x86u)) != 0u)) {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            static_cast<u32>(botw::global_at<be<u32>, 0x104631b0u>()), 0u);
                    }
                }
            }
        }
    }
    return;
}

u32 helper_ai_025ee268(void* self, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x0294e318u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
    if (res_2 == 0u) {
        return 0u;
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0294e940u, tmp_1);
        const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_4);
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
        const f32 fres_10 = botw::abi::call<f32>(0x03c6fd44u, res_3, local_buf.ptr());
        if (!(static_cast<f64>(fres_10) < static_cast<f64>(fparam_1))) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_02887d28(void* self, u32 param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x0339a0d0u);
    u32 val_5 = 1u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x02b62a40u);
        const f32 fres_3 = botw::abi::call<f32>(0x03c6fcc8u, res_2, param_b);
        u32 val_4 = 1u;
        if (!(static_cast<f64>(fres_3) > static_cast<f64>(1.0f))) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    const u32 res_6 = botw::abi::call<u32>(0x02884e60u, self, param_b);
    u32 val_8 = 0u;
    if (!(res_6 == 0u)) {
        u32 val_7 = 0u;
        if (!((val_5 & 0xffu) == 0u)) {
            val_7 = 1u;
        }
        val_8 = val_7;
    }
    return (val_8 & 0xffu);
}

void helper_ai_02624fd4(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x48u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(
        0x030afd4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u), param_b);
    auto* ptr_res_2 =
        botw::abi::call<void*>(0x030afc14u, res_1, rodataStr<0x100f9ee0u>("WeakPoint%d"));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = param_c;
    const u32 res_3 = botw::abi::call<u32>(0x030af5b4u, ptr_res_2,
                                           (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    if (!(res_3 == 0u)) {
        void* ptr_val_4 = nullptr;
        if (!(static_cast<u32>(fieldAt<u8>(local_buf.ptr(), 0x4u)) == 0u)) {
            ptr_val_4 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u);
        }
        botw::abi::call<void>(0x030b06f8u, local_buf.ptr(), ptr_val_4,
                              static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)));
    }
    botw::abi::call<void>(0x030af868u, ptr_res_2);
    botw::abi::call<void>(0x030af204u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
    return;
}

void helper_ai_028f7244(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x48u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(
        0x030afd4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u), param_b);
    auto* ptr_res_2 =
        botw::abi::call<void*>(0x030afc14u, res_1, rodataStr<0x1015e168u>("WeakPoint%d"));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = param_c;
    const u32 res_3 = botw::abi::call<u32>(0x030af5b4u, ptr_res_2,
                                           (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    if (!(res_3 == 0u)) {
        void* ptr_val_4 = nullptr;
        if (!(static_cast<u32>(fieldAt<u8>(local_buf.ptr(), 0x4u)) == 0u)) {
            ptr_val_4 = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u);
        }
        botw::abi::call<void>(0x030b06f8u, local_buf.ptr(), ptr_val_4,
                              static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x4u)));
    }
    botw::abi::call<void>(0x030af868u, ptr_res_2);
    botw::abi::call<void>(0x030af204u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x38u));
    return;
}

u32 helper_ai_0252ec94(void* self) {
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) < 0) {
        return 1u;
    } else {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 33u);
        const u32 res_2 = botw::abi::call<u32>(0x03396390u, res_1);
        if (res_2 != 0u) {
            const u32 res_3 = botw::abi::call<u32>(
                0x02a26484u, (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u));
            return res_3;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_02597744(void* self, u32 param_b) {
    if (static_cast<s32>(param_b) < 0) {
        return 1u;
    } else {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 34u);
        const u32 res_2 = botw::abi::call<u32>(0x03396390u, res_1);
        if (res_2 != 0u) {
            const u32 res_3 = botw::abi::call<u32>(
                0x02a26484u, (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u));
            return res_3;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_0282ff7c(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
    const u32 res_1 = botw::abi::call<u32>(0x0282feb4u, self);
    const u32 res_2 = botw::abi::call<u32>(0x02b481a0u, res_1, param_b, local_buf.ptr());
    if (!(res_2 == 0u)) {
        botw::abi::call<void>(0x030e005cu, local_buf.ptr(), param_c);
    }
    const u32 res_3 = botw::abi::call<u32>(0x0378da88u, param_c);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    return res_3;
}

void helper_ai_026e51f0(void* self) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
    virtualCallThis<u32>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    const u32 res_2 = botw::abi::call<u32>(0x02c4fe90u);
    botw::abi::call<void>(0x02e1c708u, res_2, 0xffffffffu, 0u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10116d50u>("\343\202\252\343\203\274\343\203\227\343\203\263"),
                     nullptr);
    return;
}

void helper_ai_0282ff38(u32 self, u32 param_b, u32 param_c) {
    const u32 res_1 = botw::abi::call<u32>(0x0282feb4u, self);
    botw::abi::call<void>(0x02b481a0u, res_1, param_b, param_c);
    return;
}

void helper_ai_0283516c(u32 self) {
    const u32 res_1 = botw::abi::call<u32>(0x0282feb4u, self);
    botw::abi::call<void>(0x02b491b4u, res_1);
    const u32 res_2 = botw::abi::call<u32>(0x0282feb4u, self);
    botw::abi::call<void>(0x02b4924cu, res_2);
    return;
}
BOTW_EXPORT(0x025c98b0, &helper_ai_025c98b0);
BOTW_EXPORT(0x0277d6b8, &helper_ai_0277d6b8);
BOTW_EXPORT(0x025eb7dc, &helper_ai_025eb7dc);
BOTW_EXPORT(0x02546dfc, &helper_ai_02546dfc);
BOTW_EXPORT(0x0271d8fc, &helper_ai_0271d8fc);
BOTW_EXPORT(0x02558cc0, &helper_ai_02558cc0);
BOTW_EXPORT(0x0264e99c, &helper_ai_0264e99c);
BOTW_EXPORT(0x026920e8, &helper_ai_026920e8);
BOTW_EXPORT(0x028a2124, &helper_ai_028a2124);
BOTW_EXPORT(0x024fba7c, &helper_ai_024fba7c);
BOTW_EXPORT(0x029614b8, &helper_ai_029614b8);
BOTW_EXPORT(0x025f7ecc, &helper_ai_025f7ecc);
BOTW_EXPORT(0x024c7e58, &helper_ai_024c7e58);
BOTW_EXPORT(0x0275c158, &helper_ai_0275c158);
BOTW_EXPORT(0x028267d0, &helper_ai_028267d0);
BOTW_EXPORT(0x0262cfa0, &helper_ai_0262cfa0);
BOTW_EXPORT(0x028a7a84, &helper_ai_028a7a84);
BOTW_EXPORT(0x029a7e18, &helper_ai_029a7e18);
BOTW_EXPORT(0x02712908, &helper_ai_02712908);
BOTW_EXPORT(0x0275b2e4, &helper_ai_0275b2e4);
BOTW_EXPORT(0x0282a060, &helper_ai_0282a060);
BOTW_EXPORT(0x0269dec0, &helper_ai_0269dec0);
BOTW_EXPORT(0x02822bec, &helper_ai_02822bec);
BOTW_EXPORT(0x0283e108, &helper_ai_0283e108);
BOTW_EXPORT(0x0270d838, &helper_ai_0270d838);
BOTW_EXPORT(0x026a5084, &helper_ai_026a5084);
BOTW_EXPORT(0x029612b8, &helper_ai_029612b8);
BOTW_EXPORT(0x025587b0, &helper_ai_025587b0);
BOTW_EXPORT(0x026f9eb8, &helper_ai_026f9eb8);
BOTW_EXPORT(0x02801fe0, &helper_ai_02801fe0);
BOTW_EXPORT(0x024ed000, &helper_ai_024ed000);
BOTW_EXPORT(0x0263e44c, &helper_ai_0263e44c);
BOTW_EXPORT(0x024fcb3c, &helper_ai_024fcb3c);
BOTW_EXPORT(0x0283db34, &helper_ai_0283db34);
BOTW_EXPORT(0x02850724, &helper_ai_02850724);
BOTW_EXPORT(0x0251ccc4, &helper_ai_0251ccc4);
BOTW_EXPORT(0x02984ca8, &helper_ai_02984ca8);
BOTW_EXPORT(0x026e9218, &helper_ai_026e9218);
BOTW_EXPORT(0x02824c2c, &helper_ai_02824c2c);
BOTW_EXPORT(0x0283c854, &helper_ai_0283c854);
BOTW_EXPORT(0x0250ebfc, &helper_ai_0250ebfc);
BOTW_EXPORT(0x025c492c, &helper_ai_025c492c);
BOTW_EXPORT(0x025df6a4, &helper_ai_025df6a4);
BOTW_EXPORT(0x02634894, &helper_ai_02634894);
BOTW_EXPORT(0x027e56ac, &helper_ai_027e56ac);
BOTW_EXPORT(0x028f9bc4, &helper_ai_028f9bc4);
BOTW_EXPORT(0x02590f24, &helper_ai_02590f24);
BOTW_EXPORT(0x027455a4, &helper_ai_027455a4);
BOTW_EXPORT(0x02547378, &helper_ai_02547378);
BOTW_EXPORT(0x0288175c, &helper_ai_0288175c);
BOTW_EXPORT(0x025c5368, &helper_ai_025c5368);
BOTW_EXPORT(0x02822e14, &helper_ai_02822e14);
BOTW_EXPORT(0x029a3fd4, &helper_ai_029a3fd4);
BOTW_EXPORT(0x025df4c8, &helper_ai_025df4c8);
BOTW_EXPORT(0x024ca318, &helper_ai_024ca318);
BOTW_EXPORT(0x027fd3b0, &helper_ai_027fd3b0);
BOTW_EXPORT(0x0266bd8c, &helper_ai_0266bd8c);
BOTW_EXPORT(0x02807720, &helper_ai_02807720);
BOTW_EXPORT(0x02794a68, &helper_ai_02794a68);
BOTW_EXPORT(0x028d4aac, &helper_ai_028d4aac);
BOTW_EXPORT(0x026bc648, &helper_ai_026bc648);
BOTW_EXPORT(0x026c0400, &helper_ai_026c0400);
BOTW_EXPORT(0x027bedfc, &helper_ai_027bedfc);
BOTW_EXPORT(0x02632f70, &helper_ai_02632f70);
BOTW_EXPORT(0x028fa8f8, &helper_ai_028fa8f8);
BOTW_EXPORT(0x0261d5c4, &helper_ai_0261d5c4);
BOTW_EXPORT(0x0289dc6c, &helper_ai_0289dc6c);
BOTW_EXPORT(0x027e3800, &helper_ai_027e3800);
BOTW_EXPORT(0x027fd550, &helper_ai_027fd550);
BOTW_EXPORT(0x025934e0, &helper_ai_025934e0);
BOTW_EXPORT(0x025aa718, &helper_ai_025aa718);
BOTW_EXPORT(0x024c95d0, &helper_ai_024c95d0);
BOTW_EXPORT(0x025ee268, &helper_ai_025ee268);
BOTW_EXPORT(0x02887d28, &helper_ai_02887d28);
BOTW_EXPORT(0x02624fd4, &helper_ai_02624fd4);
BOTW_EXPORT(0x028f7244, &helper_ai_028f7244);
BOTW_EXPORT(0x0252ec94, &helper_ai_0252ec94);
BOTW_EXPORT(0x02597744, &helper_ai_02597744);
BOTW_EXPORT(0x0282ff7c, &helper_ai_0282ff7c);
BOTW_EXPORT(0x026e51f0, &helper_ai_026e51f0);
BOTW_EXPORT(0x0282ff38, &helper_ai_0282ff38);
BOTW_EXPORT(0x0283516c, &helper_ai_0283516c);

} // namespace uking::ai
