// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void calc_EnemyWatchKeepingWait_02603ac0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    u32 val_4 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x4eu)) != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x100f49ecu>("\345\276\205\346\251\237");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    if (!(val_4 == 0u)) {
        if (static_cast<u32>(fieldAt<u8>(self, 0x44u)) != 0u) {
            const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) ^ 0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_5;
            const f64 ftmp_9 =
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0));
            fieldAt<u8>(self, 0x4eu) = static_cast<u8>(1u);
            fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
            fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(static_cast<f32>(ftmp_9));
        } else {
            const u32 tmp_12 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) ^ 0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_12;
            if (!(!(static_cast<f64>(static_cast<f32>(
                        (static_cast<f64>(
                             static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                         static_cast<f64>(4503601774854144.0)))) > static_cast<f64>(0.0f)))) {
                botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x38u),
                                      static_cast<f32>(-1.0f));
                if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x38u))) >
                    static_cast<f64>(0.0f)) {
                    if (!(static_cast<u32>(fieldAt<u8>(self, 0x44u)) == 0u)) {
                        const u32 tmp_15 =
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) ^ 0x80000000u);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_15;
                        const f64 ftmp_20 = (static_cast<f64>(static_cast<f64>(
                                                 fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                             static_cast<f64>(4503601774854144.0));
                        fieldAt<u8>(self, 0x4eu) = static_cast<u8>(1u);
                        fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
                        fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(static_cast<f32>(ftmp_20));
                    }
                } else {
                    const u32 res_23 = botw::abi::call<u32>(
                        0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                    const u32 tmp_24 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
                        ((((res_23 << 23u) | (res_23 >> 9u)) & 0x7fffffu) | 0x3f800000u);
                    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_24 ^ 0x80000000u);
                    fieldAt<u8>(self, 0x44u) = static_cast<u8>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_25) -
                                                                static_cast<f64>(1.0f))) *
                              static_cast<f64>(100.0f))) <
                          static_cast<f64>(
                              static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                    fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                static_cast<f64>(4503601774854144.0)))))
                             ? 1u
                             : 0u));
                    if (((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_25) -
                                                                static_cast<f64>(1.0f))) *
                              static_cast<f64>(100.0f))) <
                          static_cast<f64>(
                              static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                    fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                static_cast<f64>(4503601774854144.0)))))
                             ? 1u
                             : 0u) != 0u) {
                        const u32 tmp_32 =
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) ^ 0x80000000u);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_32;
                        const f64 ftmp_33 = (static_cast<f64>(static_cast<f64>(
                                                 fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                             static_cast<f64>(4503601774854144.0));
                        fieldAt<u8>(self, 0x4eu) = static_cast<u8>(1u);
                        fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
                        fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(static_cast<f32>(ftmp_33));
                    } else {
                        const u32 tmp_37 =
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) ^ 0x80000000u);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_37;
                        const f32 ftmp_43 =
                            static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                                  fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(4503601774854144.0)));
                        fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_43);
                        if (!(static_cast<u32>(fieldAt<u8>(self, 0x44u)) == 0u)) {
                            const u32 tmp_47 =
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) ^ 0x80000000u);
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_47;
                            const f64 ftmp_48 = (static_cast<f64>(static_cast<f64>(
                                                     fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                                                 static_cast<f64>(4503601774854144.0));
                            fieldAt<u8>(self, 0x4eu) = static_cast<u8>(1u);
                            fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
                            fieldAt<be<f32>>(self, 0x38u) =
                                static_cast<f32>(static_cast<f32>(ftmp_48));
                        }
                    }
                }
            }
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
        rodataStr<0x100f49ecu>("\345\276\205\346\251\237");
    const u32 res_65 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    if (!(res_65 == 0u)) {
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x48u))) >
                static_cast<f64>(0.0f)))) {
            botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x48u),
                                  static_cast<f32>(-1.0f));
        }
    }
    auto* child_66 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_67 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_66));
    if (flag_67) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
            rodataStr<0x100f49ecu>("\345\276\205\346\251\237");
        const u32 res_68 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        if ((res_68 ^ 0x1u) == 0u) {
            botw::abi::call<void>(0x02603414u, self);
            return;
        } else {
            botw::abi::call<void>(0x02603388u, self);
            return;
        }
    } else {
        const bool flag_69 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_66));
        if (!flag_69) {
            const bool flag_70 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_66));
            if (!flag_70) {
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                    rodataStr<0x100f49ecu>("\345\276\205\346\251\237");
                const u32 res_71 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
                if (res_71 == 0u) {
                    return;
                } else {
                    if (!(static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))) >
                          static_cast<f64>(0.0f))) {
                        return;
                    } else {
                        if (!(static_cast<f64>(std::fabs(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)))) >
                              static_cast<f64>(0.0f))) {
                            return;
                        } else {
                            botw::abi::call<void>(0x0379241cu,
                                                  (reinterpret_cast<u8*>(self) + 0x20u),
                                                  static_cast<f32>(-1.0f));
                            if (!(static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(self, 0x20u))) < static_cast<f64>(0.0f))) {
                                if (!(static_cast<u32>(fieldAt<u8>(self, 0x4eu)) == 0u)) {
                                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                              self, 0x48u))) > static_cast<f64>(0.0f))) {
                                        botw::abi::call<void>(0x02603aacu, self);
                                    }
                                }
                                return;
                            } else {
                                botw::abi::call<void>(0x02603414u, self);
                                return;
                            }
                        }
                    }
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                rodataStr<0x100f49ecu>("\345\276\205\346\251\237");
            const u32 res_72 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
            if ((res_72 ^ 0x1u) == 0u) {
                botw::abi::call<void>(0x02603414u, self);
                return;
            } else {
                botw::abi::call<void>(0x02603388u, self);
                return;
            }
        }
    }
}

void dtor_GerudoQueenBattle_0264e49c(ksys::act::ai::Ai* self, u32 delete_flags) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(self == nullptr)) {
        fieldAt<be<u32>>(self, 0xcu) = 0x101001e0u;
        const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x2cu));
        if (!(res_1 == 0u)) {
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
            fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
            if (static_cast<s32>(tmp_2) == -1) {
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                const u32 res_3 = botw::abi::call<u32>(
                    0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
                auto* ptr_res_4 = botw::abi::call<void*>(
                    0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)),
                    static_cast<u32>(fieldAt<u8>(self, 0x34u)));
                if (!(ptr_res_4 == nullptr)) {
                    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100fff70u;
                    }
                    const u32 res_5 = virtualCall<u32>(ptr_res_4, 0xe8u, 0u, 0x10485cdcu);
                    void* ptr_val_6 = ptr_res_4;
                    if (!(res_5 != 0u)) {
                        ptr_val_6 = nullptr;
                    }
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_6);
                }
                if (res_3 == 0u) {
                    botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_3);
                    botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                }
            }
        }
        const u32 res_7 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x38u));
        if (!(res_7 == 0u)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x38u));
        }
        const u32 res_8 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x44u));
        if (!(res_8 == 0u)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x50u)) == 0u)) {
            botw::abi::call<void>(0x03363150u, static_cast<u32>(fieldAt<be<u32>>(self, 0x50u)));
            fieldAt<be<u32>>(self, 0x50u) = 0u;
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xe4u)) == 0u)) {
            u32 loop_val_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0xe4u));
            u32 loop_val_10 = 3u;
            u32 loop_val_11 = 0u;
            while (true) {
                botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      (loop_val_9 + loop_val_11));
                if ((loop_val_10 + 0xffffffffu) != 0u) {
                    loop_val_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0xe4u));
                    loop_val_10 = (loop_val_10 + 0xffffffffu);
                    loop_val_11 = (loop_val_11 + 0x74u);
                    continue;
                } else {
                    loop_val_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0xe4u));
                    loop_val_10 = (loop_val_10 + 0xffffffffu);
                    loop_val_11 = (loop_val_11 + 0x74u);
                    break;
                }
            }
            botw::abi::call<void>(0x0420cd64u, loop_val_9, 0xffffffffu, 0x74u, 0x2650a80u, 1u);
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x38u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
        botw::abi::call<void>(0x037b7d90u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_PriestBossPhaseFourth_02838608(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    botw::abi::call<void>(0x02834c48u, self, params);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
    fieldAt<u8>(local_buf.ptr(), 0x1cu) = static_cast<u8>(0u);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
    const u32 res_1 = botw::abi::call<u32>(0x0282feb4u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = res_1;
    fieldAt<u8>(local_buf.ptr(), 0x1cu) = static_cast<u8>(0u);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.5f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(7.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(10.0f);
    botw::abi::call<void>(0x02b4ec8cu, (reinterpret_cast<u8*>(self) + 0x5cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    botw::abi::call<void>(0x02b4edf8u, (reinterpret_cast<u8*>(self) + 0x5cu), 1u);
    u32 loop_val_2 = 9u;
    u32 loop_val_3 = 0u;
    while (true) {
        if (!(static_cast<s32>((loop_val_3 + 0x2u)) == 2)) {
            botw::abi::call<void>(0x02b4edf8u, (reinterpret_cast<u8*>(self) + 0x5cu),
                                  (loop_val_3 + 0x2u));
        }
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
    auto* ptr_res_19 = botw::abi::call<void*>(0x0282feb4u, self);
    fieldAt<gptr<void>>(ptr_res_19, 0x74u) = (reinterpret_cast<u8*>(self) + 0x5cu);
    fieldAt<u8>(local_buf.ptr(), 0xau) = static_cast<u8>(0u);
    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(1u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(-1.0f);
    const u32 res_20 = botw::abi::call<u32>(0x0282feb4u, self);
    auto* tmp_21 = rawPtr(fieldAt<gptr<void>>(self, 0x58u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_20;
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(tmp_21, 0x0u));
    fieldAt<u8>(local_buf.ptr(), 0xau) = static_cast<u8>(1u);
    fieldAt<be<u16>>(local_buf.ptr(), 0x8u) = static_cast<u16>(2u);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
    botw::abi::call<void>(0x02b4e528u, (reinterpret_cast<u8*>(self) + 0x2f8u), local_buf.ptr());
    auto* ptr_res_24 = botw::abi::call<void*>(0x0282feb4u, self);
    const u32 tmp_27 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u));
    const u32 tmp_28 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u));
    fieldAt<be<u32>>(ptr_res_24, 0x78u) = tmp_27;
    fieldAt<be<u32>>(ptr_res_24, 0x124u) = tmp_28;
    fieldAt<u8>(self, 0x458u) = static_cast<u8>(0u);
    return;
}

bool init_NPCGerudoQueenRoot_0279ff58(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x027b83f0u, self);
    if (res_1 != 0u) {
        const u32 res_2 = botw::abi::call<u32>(
            0x0308e5b4u, (static_cast<u32>(botw::global_at<be<u32>, 0x104809b8u>()) + 0x15cu), heap,
            0x4u);
        if (res_2 == 0u) {
            fieldAt<be<u32>>(self, 0x1a4u) = 0u;
            botw::abi::call<void>(0x02b2c200u, 0u);
        } else {
            const u32 res_3 = botw::abi::call<u32>(
                0x0420cb94u, (res_2 + static_cast<u32>(botw::global_at<be<u32>, 0x104809b8u>())),
                3u, 0x74u, 0x312496cu, 0u);
            fieldAt<be<u32>>(self, 0x1a4u) = res_3;
            botw::abi::call<void>(0x02b2c200u, res_3);
        }
        u32 loop_val_4 = 3u;
        u32 loop_val_5 = 0u;
        while (true) {
            botw::abi::call<void>(0x0379888cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u)) + loop_val_5),
                                  0u);
            if ((loop_val_4 + 0xffffffffu) != 0u) {
                loop_val_4 = (loop_val_4 + 0xffffffffu);
                loop_val_5 = (loop_val_5 + 0x74u);
                continue;
            } else {
                loop_val_4 = (loop_val_4 + 0xffffffffu);
                loop_val_5 = (loop_val_5 + 0x74u);
                break;
            }
        }
        botw::abi::call<void>(
            0x02b2c298u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
            static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u)),
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x1a0u)), 0x0u)));
        return true;
    } else {
        return false;
    }
}

void leave_PriestBossIronBall_02826568(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486fbcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
        botw::global_at<be<u32>, 0x10486fbcu>() = 1u;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x1013f680u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0x0u, 0u, 0x1048712cu);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                u32 loop_val_5 = 8u;
                u32 loop_val_6 = 0u;
                while (true) {
                    const u32 res_22 = botw::abi::call<u32>(0x02b481a0u, ptr_val_3,
                                                            (loop_val_6 + 0xbu), local_buf.ptr());
                    if (!(res_22 == 0u)) {
                        botw::abi::call<void>(0x02b38a20u, (reinterpret_cast<u8*>(self) + 0x4d4u),
                                              local_buf.ptr(), 1u);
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
                botw::abi::call<void>(0x02825874u, self);
                botw::abi::call<void>(0x02825bc4u, self);
                fieldAt<u8>(ptr_val_3, 0x2ecu) = static_cast<u8>(0u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    return;
}

void dtor_NPCGerudoQueenRoot_0279fe98(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (!(self == nullptr)) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u));
        fieldAt<be<u32>>(self, 0xcu) = 0x1012ec9cu;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u)) == 0u)) {
            u32 loop_val_2 = tmp_1;
            u32 loop_val_3 = 3u;
            u32 loop_val_4 = 0u;
            while (true) {
                botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      (loop_val_2 + loop_val_4));
                if ((loop_val_3 + 0xffffffffu) != 0u) {
                    loop_val_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u));
                    loop_val_3 = (loop_val_3 + 0xffffffffu);
                    loop_val_4 = (loop_val_4 + 0x74u);
                    continue;
                } else {
                    loop_val_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u));
                    loop_val_3 = (loop_val_3 + 0xffffffffu);
                    loop_val_4 = (loop_val_4 + 0x74u);
                    break;
                }
            }
            botw::abi::call<void>(0x0420cd64u, loop_val_2, 0xffffffffu, 0x74u, 0x27a08b4u, 1u);
        }
        botw::abi::call<void>(0x027b8364u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_ExceededImpulseCheck_0260a34c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100f5fd8u>("\343\202\252\343\203\225");
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_2 == 0u)) {
        if (!(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x488u)) == nullptr)) {
            if (!(((static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x488u)), 0x14u))) >
                    static_cast<f64>(0.0f))
                       ? 1u
                       : 0u) == 0u)) {
                if (!(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x488u)) == nullptr)) {
                    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                rawPtr(fieldAt<gptr<void>>(tmp_1, 0x488u)), 0x10u))) >
                            static_cast<f64>(0.0f)))) {
                        botw::abi::call<void>(0x0260a33cu, self);
                    }
                }
            }
        }
    }
    return;
}

void leave_CreateActorWithTarget_02558990(ksys::act::ai::Ai* self) {
    void* loop_ptr_1 = (reinterpret_cast<u8*>(self) + 0x74u);
    u32 loop_val_2 = 0u;
    while (true) {
        void* loop_ptr_3 = loop_ptr_1;
        void* loop_ptr_4 = loop_ptr_1;
        u32 loop_val_5 = loop_val_2;
        u32 loop_exit_21 = 0u;
        while (true) {
            botw::abi::call<void>(0x0378c734u, loop_ptr_3);
            if (static_cast<s32>((loop_val_5 + 0x1u)) < 3) {
                if ((loop_val_5 + 0x1u) >= 3u) {
                    loop_ptr_3 = (reinterpret_cast<u8*>(self) + 0x74u);
                    loop_ptr_4 = (reinterpret_cast<u8*>(loop_ptr_4) + 0x8u);
                    loop_val_5 = (loop_val_5 + 0x1u);
                    continue;
                } else {
                    loop_ptr_4 = (reinterpret_cast<u8*>(loop_ptr_4) + 0x8u);
                    loop_val_5 = (loop_val_5 + 0x1u);
                    loop_exit_21 = 1u;
                    break;
                }
            } else {
                loop_ptr_4 = (reinterpret_cast<u8*>(loop_ptr_4) + 0x8u);
                loop_val_5 = (loop_val_5 + 0x1u);
                loop_exit_21 = 2u;
                break;
            }
        }
        if (loop_exit_21 == 1u) {
            loop_ptr_1 = loop_ptr_4;
            loop_val_2 = loop_val_5;
            continue;
        } else {
            loop_ptr_1 = loop_ptr_4;
            loop_val_2 = loop_val_5;
            break;
        }
    }
    auto* tmp_23 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u));
    const u32 tmp_24 =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x10u)) &
         0xffffffbfu);
    fieldAt<be<u32>>(tmp_23, 0x10u) = tmp_24;
    return;
}

void enter_DungeonMoveTag_02583588(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) > static_cast<f64>(0.0f))
             ? 1u
             : 0u));
    botw::abi::call<void>(0x02583578u, self);
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0u);
    return;
}

bool init_GuardianMiniReaction_0268fa78(ksys::act::ai::Ai* self, sead::Heap* heap) {
    u32 loop_val_1 = 0u;
    while (true) {
        fieldAt<u8>((reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x84u)) + loop_val_1),
                    0x0u) = static_cast<u8>(0u);
        if (static_cast<s32>((loop_val_1 + 0x1u)) >= 3) {
            loop_val_1 = (loop_val_1 + 0x1u);
            break;
        } else {
            u32 loop_val_2 = (loop_val_1 + 0x1u);
            u32 loop_exit_3 = 0u;
            while (true) {
                if (loop_val_2 < 3u) {
                    loop_exit_3 = 1u;
                    break;
                } else {
                    fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x84u), 0x0u) = static_cast<u8>(0u);
                    if (static_cast<s32>((loop_val_2 + 0x1u)) < 3) {
                        loop_val_2 = (loop_val_2 + 0x1u);
                        continue;
                    } else {
                        loop_val_2 = (loop_val_2 + 0x1u);
                        loop_exit_3 = 2u;
                        break;
                    }
                }
            }
            if (loop_exit_3 == 1u) {
                loop_val_1 = loop_val_2;
                continue;
            } else {
                loop_val_1 = loop_val_2;
                break;
            }
        }
    }
    return true;
}

void leave_EnemyMoveBattle_025bd4a8(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02596e60u, self);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return;
}
BOTW_EXPORT(0x02603ac0, &calc_EnemyWatchKeepingWait_02603ac0);
BOTW_EXPORT(0x0264e49c, &dtor_GerudoQueenBattle_0264e49c);
BOTW_EXPORT(0x02838608, &enter_PriestBossPhaseFourth_02838608);
BOTW_EXPORT(0x0279ff58, &init_NPCGerudoQueenRoot_0279ff58);
BOTW_EXPORT(0x02826568, &leave_PriestBossIronBall_02826568);
BOTW_EXPORT(0x0279fe98, &dtor_NPCGerudoQueenRoot_0279fe98);
BOTW_EXPORT(0x0260a34c, &calc_ExceededImpulseCheck_0260a34c);
BOTW_EXPORT(0x02558990, &leave_CreateActorWithTarget_02558990);
BOTW_EXPORT(0x02583588, &enter_DungeonMoveTag_02583588);
BOTW_EXPORT(0x0268fa78, &init_GuardianMiniReaction_0268fa78);
BOTW_EXPORT(0x025bd4a8, &leave_EnemyMoveBattle_025bd4a8);

} // namespace uking::ai
