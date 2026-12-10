// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_ai_02d38384(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x74u) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x78u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d383ec(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x7cu) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x80u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d38454(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x84u) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x88u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d384bc(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x8cu) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x90u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d38524(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x94u) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x98u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d3858c(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0x9cu) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0xa0u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

void helper_ai_02d385f4(void* self, u32 param_b, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0xca0u));
    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0xa4u) = param_b;
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0xca0u), 0xa8u) = static_cast<f32>(fparam_1);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0xca0u));
    return;
}

u32 helper_ai_025978cc(void* self) {
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 39u);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x025977d0u, self);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_025bf10c(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_4 = 1u;
    if (!(res_1 == 0u)) {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b68d54u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_1,
                                 static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u))));
        u32 val_3 = 1u;
        if (!(res_2 == 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_026161ac(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const f32 ftmp_1 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dfcu>());
    const f32 ftmp_5 = (-(static_cast<f32>(botw::global_at<be<f32>, 0x10549df4u>())));
    const f32 ftmp_7 = (-(static_cast<f32>(botw::global_at<be<f32>, 0x10549df8u>())));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_9;
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>((-(ftmp_1)));
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_11);
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_15;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_16);
    return;
}

void helper_ai_02619a64(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const f32 ftmp_1 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de4u>());
    const f32 ftmp_5 = (-(static_cast<f32>(botw::global_at<be<f32>, 0x10549ddcu>())));
    const f32 ftmp_7 = (-(static_cast<f32>(botw::global_at<be<f32>, 0x10549de0u>())));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_9;
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>((-(ftmp_1)));
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_11);
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_15;
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_16);
    return;
}

u32 helper_ai_026c0f70(void* self) {
    u32 val_4 = 1u;
    if (!(((static_cast<u32>(fieldAt<u8>(self, 0xbu)) >> 1u) & 0x1u) != 0u)) {
        auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_3 = 1u;
        if (!(flag_2)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_028058c0(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x02805864u, self);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        auto* ptr_res_2 = botw::abi::call<void*>(0x027fe888u, self);
        u32 val_3 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_2, 0x2cu))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u))))) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_0287800c(void* self) {
    if (!(0 >= static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xc0u))))) {
        u32 loop_val_1 = 0u;
        while (true) {
            botw::abi::call<void>(0x02877c6cu, self, loop_val_1);
            if (static_cast<s32>((loop_val_1 + 0x1u)) >=
                static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xc0u)))) {
                loop_val_1 = (loop_val_1 + 0x1u);
                break;
            } else {
                if (static_cast<s32>((loop_val_1 + 0x1u)) < 8) {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    continue;
                } else {
                    loop_val_1 = (loop_val_1 + 0x1u);
                    break;
                }
            }
        }
    }
    return;
}

u32 helper_ai_0288ed3c(void* self) {
    u32 val_4 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x2cu)) == 0u)) {
        auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_2 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_3 = 0u;
        if (!(!flag_2)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0288f4fc(void* self) {
    u32 val_4 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x38u)) == 0u)) {
        auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_2 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_3 = 0u;
        if (!(!flag_2)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_028b64d8(void* self) {
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 54u);
    u32 val_3 = 0u;
    if (!(((res_1 ^ 0x1u) & 0xffu) == 0u)) {
        u32 val_2 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x160u)) != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

void helper_ai_028d7b50(void* self, void* param_b) {
    const f32 ftmp_1 = static_cast<f32>(fieldAt<be<f32>>(self, 0x4u));
    const f32 ftmp_7 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) *
               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u)))) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))))))))));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(self, 0x0u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(self, 0x8u));
    fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_13 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x14u))) *
          static_cast<f64>(ftmp_11)) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0xcu))) *
               static_cast<f64>(ftmp_9)) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x10u))) *
                  static_cast<f64>(ftmp_1))))))));
    fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_13);
    const f32 ftmp_19 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x20u))) *
          static_cast<f64>(ftmp_11)) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x18u))) *
               static_cast<f64>(ftmp_9)) +
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x1cu))) *
                  static_cast<f64>(ftmp_1))))))));
    fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_19);
    return;
}

f32 helper_ai_029662e4(void* self) {
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u)))))))))) >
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
                                            rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)),
                                               0x8u))))))))))))) *
                     static_cast<f64>((
                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)),
                                               0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return static_cast<f32>(
        static_cast<f64>(fval_1) *
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u)))))))))));
}

f32 helper_ai_02967298(void* self) {
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                             rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u)))))))))) >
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
                                            rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)),
                                               0x8u))))))))))))) *
                     static_cast<f64>((
                         1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)),
                                               0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>(
                     ((static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                               rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(
                    (1.0 /
                     std::sqrt(static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                               static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return static_cast<f32>(
        static_cast<f64>(fval_1) *
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u))) -
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u))) -
                     static_cast<f64>(static_cast<f32>(
                         fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u)))))))))));
}

u32 helper_ai_0299c0f0(void* self) {
    u32 val_4 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) == 0u)) {
        u32 val_3 = 0u;
        if (((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
                0xffffffffu)) +
             static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
             ((static_cast<u64>(
                   static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
               0xffffffffull) >>
              32)) != 0u) {
            u32 val_1 = 0u;
            if (!(!(static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))) >
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x94u)), 0x14cu)))))) {
                val_1 = 1u;
            }
            val_3 = val_1;
        } else {
            u32 val_2 = 0u;
            if (!(!(static_cast<f64>(0.0f) >
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x94u)), 0x14cu)))))) {
                val_2 = 1u;
            }
            val_3 = val_2;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02519464(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02b67054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294ee18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        u32 val_3 = 1u;
        if (!(static_cast<s32>(res_2) == 3)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_0259572c(void* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02b67054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u);
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294ee18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        u32 val_3 = 0u;
        if (!(static_cast<s32>(res_2) == 4)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02644a18(u32 self, void* param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x02475ae0u, param_b, static_cast<f32>(0.5f));
    u32 val_3 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_2 = 0u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xea4u)) >> 5u) & 0x1u) != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_028bf794(u32 self, void* param_b) {
    const u32 res_1 = botw::abi::call<u32>(0x02b7a89cu, param_b, static_cast<f32>(0.5f));
    u32 val_3 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_2 = 0u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xf00u)) >> 9u) & 0x1u) != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

void helper_ai_02d0e084(void* self) {
    if (!(!(static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1a08u))) <
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1ae4u))) -
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1a08u))))) *
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x78u)), 0x0u)))))))) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_5 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1ae4u))) -
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1a08u))))) *
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x78u)), 0x0u))));
        fieldAt<be<f32>>(tmp_1, 0x1a08u) = static_cast<f32>(ftmp_5);
        if (!(!(static_cast<f64>(ftmp_5) >
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x0u)))))) {
            auto* tmp_10 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_11 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x0u));
            fieldAt<be<f32>>(tmp_10, 0x1a08u) = static_cast<f32>(ftmp_11);
        }
    }
    auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_15 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x80u)), 0x0u));
    fieldAt<be<f32>>(tmp_13, 0x1a0cu) = static_cast<f32>(ftmp_15);
    auto* tmp_17 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_18 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1694u));
    fieldAt<be<u32>>(tmp_17, 0x16c4u) = tmp_18;
    return;
}

void helper_ai_02d37dd8(void* self, f32 fparam_1) {
    botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(self) + 0x10f0u));
    fieldAt<be<f32>>((reinterpret_cast<u8*>(self) + 0x10f0u), 0x40u) = static_cast<f32>(fparam_1);
    fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x10f0u), 0x3cu) = static_cast<u8>(1u);
    botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(self) + 0x10f0u));
    return;
}

u32 helper_ai_02650eb8() {
    auto* ptr_res_1 = botw::abi::call<void*>(
        0x02d497c4u, static_cast<u32>(botw::global_at<be<u32>, 0x10463f38u>()));
    u32 val_4 = 1u;
    if (!(ptr_res_1 == nullptr)) {
        const u32 res_2 = virtualCall<u32>(ptr_res_1, 0xe8u, 269u);
        u32 val_3 = 1u;
        if (!(res_2 == 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return val_4;
}

u32 helper_ai_02651534(void* self) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 =
        botw::abi::call<u32>(0x02b74b98u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_5 = 1u;
    if (!(res_2 != 0u)) {
        const u32 res_3 = botw::abi::call<u32>(0x02b74af0u, tmp_1);
        u32 val_4 = 1u;
        if (!(res_3 != 0u)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    return (val_5 & 0xffu);
}

f32 helper_ai_027d5ee0(void* self, void* param_b) {
    f32 fval_1 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))))))))) >
            static_cast<f64>(0.0f)))) {
        fval_1 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))))) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(param_b, 0x8u))))))))))))) *
                     static_cast<f64>((
                         1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>((
                             (static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))))) +
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))) *
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(
                                         static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                                     static_cast<f64>(static_cast<f32>(
                                         fieldAt<be<f32>>(param_b, 0x8u))))))))))))))) *
                 static_cast<f64>(static_cast<f32>((
                     (static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))))))))) -
                static_cast<f64>(3.0f))))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>((
                    1.0 /
                    std::sqrt(static_cast<f64>(static_cast<f32>((
                        (static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))))) +
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))) *
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                                static_cast<f64>(
                                    static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))))))))))) *
                static_cast<f64>(0.5f))));
    }
    return static_cast<f32>(
        static_cast<f64>(fval_1) *
        static_cast<f64>(static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) *
              static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u)))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))))))))));
}

u32 helper_ai_02805864(u32 self) {
    const u32 res_1 = botw::abi::call<u32>(0x027fe888u, self);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        auto* ptr_res_2 = botw::abi::call<void*>(0x027fe888u, self);
        u32 val_3 = 0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x28u)) != 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

u32 helper_ai_02807050(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x02805924u, self);
    u32 val_3 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(
            0x02a26a9cu, (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u),
            static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        val_3 = res_2;
    }
    return val_3;
}

void helper_ai_0283aa24(u32 self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0282feb4u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
    if (!(((((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x1u) + 0xffffffffu)) +
             (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x1u) +
             ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x1u)) +
               0xffffffffull) >>
              32)) ^
            0x1u) &
           0xffu) == 0u)) {
        botw::abi::call<void>(0x02835544u, self);
    }
    return;
}

f32 helper_ai_02966348(void* self) {
    const f32 ftmp_1 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) +
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))));
    const f32 fres_3 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return static_cast<f32>(static_cast<f64>(ftmp_1) + static_cast<f64>(fres_3));
}

u32 helper_ai_02d33db0(u32 self) {
    const u32 res_1 = botw::abi::call<u32>(0x02d33da4u);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        auto* ptr_res_2 = botw::abi::call<void*>(0x02d33da8u);
        u32 val_3 = 0u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x18u)) >> 1u) & 0x1u) == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_02501eb8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<s32>(param_b) < 0)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
            const f32 ftmp_2 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(tmp_1, 0x9f4u) = static_cast<f32>(ftmp_2);
            fieldAt<be<f32>>(tmp_1, 0x9f8u) = static_cast<f32>(ftmp_2);
            fieldAt<be<f32>>(tmp_1, 0x9fcu) = static_cast<f32>(-1.0f);
        }
    }
    return;
}

void helper_ai_0252eb98(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<s32>(param_b) < 0)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
            const f32 ftmp_2 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(tmp_1, 0x9f4u) = static_cast<f32>(ftmp_2);
            fieldAt<be<f32>>(tmp_1, 0x9f8u) = static_cast<f32>(ftmp_2);
            fieldAt<be<f32>>(tmp_1, 0x9fcu) = static_cast<f32>(-1.0f);
        }
    }
    return;
}

void helper_ai_025966b8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<s32>(param_b) < 0)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
            const f32 ftmp_2 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(tmp_1, 0x9f4u) = static_cast<f32>(ftmp_2);
            fieldAt<be<f32>>(tmp_1, 0x9f8u) = static_cast<f32>(ftmp_2);
            fieldAt<be<f32>>(tmp_1, 0x9fcu) = static_cast<f32>(-1.0f);
        }
    }
    return;
}

u32 helper_ai_02641d44(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) == 0u)) {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 54u);
        u32 val_2 = 0u;
        if (!(res_1 != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

void helper_ai_0267c93c(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x10cu));
    fieldAt<be<u32>>(self, 0x110u) = 0u;
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f64 ftmp_3 =
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0));
    fieldAt<u8>(self, 0x114u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x118u) = static_cast<f32>(static_cast<f32>(ftmp_3));
    fieldAt<be<f32>>(self, 0x11cu) = static_cast<f32>(static_cast<f32>(ftmp_3));
    fieldAt<be<f32>>(self, 0x120u) = static_cast<f32>(-1.0f);
    return;
}

u32 helper_ai_0274226c(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x02565d70u, self);
    u32 val_3 = 0u;
    if (!(res_1 == 0u)) {
        u32 val_2 = 0u;
        if (!((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)) &
               0x10u) != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_0276af10(u32 self) {
    const u32 res_1 = botw::abi::call<u32>(0x0276a7b4u, self);
    u32 val_4 = 0u;
    if (!(res_1 == 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x0276ad94u, self);
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_027e13f8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<s32>(param_b) < 0)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
            const f32 ftmp_2 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(tmp_1, 0x9f4u) = static_cast<f32>(ftmp_2);
            fieldAt<be<f32>>(tmp_1, 0x9f8u) = static_cast<f32>(ftmp_2);
            fieldAt<be<f32>>(tmp_1, 0x9fcu) = static_cast<f32>(-1.0f);
        }
    }
    return;
}

u32 helper_ai_028abce0(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) == 0u)) {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 54u);
        u32 val_2 = 0u;
        if (!(res_1 != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_028b2770(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) == 0u)) {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 54u);
        u32 val_2 = 0u;
        if (!(res_1 != 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_02900e94(u32 self) {
    const u32 res_1 = botw::abi::call<u32>(0x0289dc5cu, self);
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        const u32 res_2 = botw::abi::call<u32>(0x02900af8u, self);
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (val_4 & 0xffu);
}

void helper_ai_0297c290(void* self) {
    botw::abi::call<void>(0x0297be28u, self);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x0339a0e0u);
    if (res_2 == 0u) {
        botw::abi::call<void>(0x0339a080u, tmp_1);
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0339a0d0u);
        if (!(res_3 == 0u)) {
            botw::abi::call<void>(0x0339a080u, tmp_1);
        }
    }
    return;
}

void helper_ai_03271dec(void* self) {
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x0339a0d0u);
    if (res_2 == 0u) {
        botw::abi::call<void>(0x0339a0c4u);
        return;
    } else {
        botw::abi::call<void>(0x0339a080u, tmp_1);
        return;
    }
}

void helper_ai_02551664(void* self) {
    botw::abi::call<void>(0x02550ce4u, self);
    virtualCall<void>(self, 0xcu, 33u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100dd39cu>("\351\200\232\345\270\270"), nullptr);
    return;
}

u32 helper_ai_028c7bbc(void* self, void* param_b) {
    u32 val_3 = 0u;
    if (!(((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xf00u)) >> 9u) & 0x1u) == 0u)) {
        const u32 res_1 =
            botw::abi::call<u32>(0x02b7a89cu, param_b,
                                 static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u))));
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_028c7c10(void* self, void* param_b) {
    u32 val_3 = 0u;
    if (!(((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xf00u)) >> 9u) & 0x1u) == 0u)) {
        const u32 res_1 =
            botw::abi::call<u32>(0x02b7a89cu, param_b,
                                 static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u))));
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_028f4ff8(void* self) {
    u32 val_3 = 0u;
    if (!((((static_cast<u32>(fieldAt<u8>(self, 0x214u)) & 0x1u) ^ 0x1u) & 0xffu) == 0u)) {
        const u32 res_1 =
            botw::abi::call<u32>(0x0294bb94u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_02d358d4(void* self) {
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
                  32)) == 0u) {
                const u32 res_1 =
                    botw::abi::call<u32>(0x02de42bcu, rawPtr(fieldAt<gptr<void>>(self, 0x1298u)));
                return res_1;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02d4329c(void* self) {
    u32 val_3 = 1u;
    if (!(((static_cast<u32>(fieldAt<be<u32>>(self, 0x8e0u)) >> 25u) & 0x1u) != 0u)) {
        const u32 res_1 = virtualCall<u32>(self, 0xe8u, 179u);
        u32 val_2 = 1u;
        if (!(res_1 != 0u)) {
            val_2 = 0u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

void helper_ai_032c2800() {
    botw::global_at<be<u32>, 0x1054d228u>() = 0u;
    botw::global_at<be<f32>, 0x1054d22cu>() = static_cast<f32>(std::bit_cast<f32>(0x7f800000u));
    botw::global_at<u8, 0x1054d239u>() = static_cast<u8>(0xfeu);
    botw::global_at<be<u32>, 0x1054d234u>() = 0x8004efu;
    botw::global_at<u8, 0x1054d238u>() = static_cast<u8>(0u);
    botw::global_at<be<f32>, 0x1054d230u>() = static_cast<f32>(3.40282347e+38f);
    return;
}

void helper_ai_032d6fec() {
    botw::global_at<be<u32>, 0x1054d434u>() = 0u;
    botw::global_at<be<f32>, 0x1054d438u>() = static_cast<f32>(std::bit_cast<f32>(0x7f800000u));
    botw::global_at<u8, 0x1054d445u>() = static_cast<u8>(0xfeu);
    botw::global_at<be<u32>, 0x1054d440u>() = 0x8004efu;
    botw::global_at<u8, 0x1054d444u>() = static_cast<u8>(0u);
    botw::global_at<be<f32>, 0x1054d43cu>() = static_cast<f32>(3.40282347e+38f);
    return;
}

f32 helper_ai_02654b98(void* self) {
    const f32 fres_1 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return static_cast<f32>(
        static_cast<f64>(((fres_1 >= 0.0) ? static_cast<f64>(fres_1) : static_cast<f64>(0.0f))) +
        static_cast<f64>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
}

void helper_ai_0269b150(void* self, f32 fparam_1) {
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0344eb70u, res_1, static_cast<f32>(fparam_1));
    }
    return;
}

u32 helper_ai_026da6b4() {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()) == 0u)) {
        const u32 res_1 = botw::abi::call<u32>(
            0x02a2d920u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 3u);
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_026da704() {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()) == 0u)) {
        const u32 res_1 = botw::abi::call<u32>(
            0x02a2d920u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 4u);
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_026da754() {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()) == 0u)) {
        const u32 res_1 = botw::abi::call<u32>(
            0x02a2d920u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 2u);
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_026da7a4() {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()) == 0u)) {
        const u32 res_1 = botw::abi::call<u32>(
            0x02a2d920u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 7u);
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_026da7f4() {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()) == 0u)) {
        const u32 res_1 = botw::abi::call<u32>(
            0x02a2d920u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()), 6u);
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_026df070(u32 self, u32 param_b, u32 param_c) {
    if (param_c >= 5u) {
        u32 val_5 = 0u;
        if (param_c == 0xffffffffu) {
            u32 val_1 = 1u;
            if (!((param_b + 0xfffffff7u) <= 2u)) {
                val_1 = 0u;
            }
            val_5 = val_1;
        } else {
            u32 val_4 = 1u;
            if (!(param_c == 0x12u)) {
                u32 val_3 = 0u;
                if (param_c != 5u) {
                    val_3 = 0u;
                } else {
                    u32 val_2 = 1u;
                    if (!((param_b + 0xfffffff7u) <= 2u)) {
                        val_2 = 0u;
                    }
                    val_3 = val_2;
                }
                val_4 = val_3;
            }
            val_5 = val_4;
        }
        return (val_5 & 0xffu);
    } else {
        if (param_c <= 2u) {
            u32 val_6 = 1u;
            if (!((param_b + 0xfffffff7u) <= 2u)) {
                val_6 = 0u;
            }
            return (val_6 & 0xffu);
        } else {
            return (1u & 0xffu);
        }
    }
}

f32 helper_ai_0277fb34(void* self) {
    const f32 ftmp_1 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    const f32 fres_3 = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return static_cast<f32>(static_cast<f64>(ftmp_1) + static_cast<f64>(fres_3));
}

u32 helper_ai_025b0598(void* self) {
    u32 val_5 = 1u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x224u)) != 0u)) {
        u32 val_4 = 1u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x48u)) != 0u)) {
            u32 val_3 = 1u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x7cu)) != 0u)) {
                u32 val_2 = 1u;
                if (!(static_cast<u32>(fieldAt<u8>(self, 0xb0u)) != 0u)) {
                    u32 val_1 = 1u;
                    if (!(static_cast<u32>(fieldAt<u8>(self, 0x104u)) != 0u)) {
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
    return (val_5 & 0xffu);
}

void helper_ai_02747a98(void* self, u32 param_b) {
    botw::abi::call<void>(0x026fbbd8u, self, param_b);
    if (!(param_b > 1u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2c8u));
        fieldAt<be<u32>>(tmp_1, 0x0u) = 0u;
    }
    return;
}

u32 helper_ai_027d8898(void* self) {
    u32 val_3 = 1u;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x0u)) != 0u)) {
        const u32 res_1 = botw::abi::call<u32>(0x0289d8a8u, self);
        u32 val_2 = 1u;
        if (!(res_1 != 0u)) {
            val_2 = 0u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_027f70dc(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)) == 0u) {
        return 0u;
    } else {
        if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) <
            static_cast<f64>(1000.0f)) {
            return 0u;
        } else {
            const f32 ftmp_7 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                static_cast<f64>(
                    ((static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))) >= 0.0)
                         ? static_cast<f64>(static_cast<f32>(
                               fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))
                         : static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x9cu))))));
            fieldAt<be<f32>>(self, 0x9cu) = static_cast<f32>(ftmp_7);
            return 1u;
        }
    }
}

u32 helper_ai_029a0d18(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<s32>(static_cast<u32>(
              fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))) == 4)) {
        const u32 res_1 = botw::abi::call<u32>(0x02b83f20u);
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_024fd814(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

void helper_ai_02550f40(void* self) {
    botw::abi::call<void>(0x02550ce4u, self);
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100dd2f4u>("\346\266\210\346\273\205"), nullptr);
    return;
}

u32 helper_ai_025efdc4(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

u32 helper_ai_02644768(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

u32 helper_ai_02667028(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

u32 helper_ai_02793830(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

u32 helper_ai_0279ef30(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

u32 helper_ai_027c4180(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

void helper_ai_02820064(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x1cu)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_1;
    const f32 ftmp_2 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x20u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(-1.0f);
    return;
}

u32 helper_ai_02840cbc(u32 self, u32 param_b, u32 param_c) {
    u32 val_5 = 0u;
    if (param_b < 1u) {
        val_5 = 4u;
    } else {
        u32 val_4 = 0u;
        if (param_b == 1u) {
            u32 val_1 = param_c;
            if (!(static_cast<s32>(param_c) == 1)) {
                val_1 = 3u;
            }
            val_4 = val_1;
        } else {
            u32 val_3 = 0u;
            if (param_b < 3u) {
                val_3 = 0u;
            } else {
                u32 val_2 = 0u;
                if (param_b == 3u) {
                    val_2 = 2u;
                } else {
                    val_2 = 4u;
                }
                val_3 = val_2;
            }
            val_4 = val_3;
        }
        val_5 = val_4;
    }
    return val_5;
}

u32 helper_ai_0286dbdc(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

u32 helper_ai_028ab23c(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

u32 helper_ai_028c49ac(u32 self) {
    u32 val_2 = 0u;
    if (self != 0u) {
        botw::abi::call<void>(0x0378dca0u, self);
        val_2 = self;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x0378dca0u, res_1);
        }
        val_2 = res_1;
    }
    return val_2;
}

u32 helper_ai_028e57bc(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0xb0u)) == 0u)) {
        const u32 res_1 = botw::abi::call<u32>(0x0253e5b4u, self);
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_028e5804(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0xb0u)) == 0u)) {
        const u32 res_1 = botw::abi::call<u32>(0x0253e718u, self);
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_0327c40c(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0u)) {
        const u32 res_1 =
            botw::abi::call<u32>(0x0339a2b4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        u32 val_2 = 0u;
        if (!(res_1 == 0u)) {
            val_2 = 1u;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

void helper_ai_0254a704(void* self, void* param_b) {
    void* ptr_val_8 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_2 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df4u>());
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_2);
        const f32 ftmp_4 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df8u>());
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_4);
        const f32 ftmp_6 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dfcu>());
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_6);
        ptr_val_8 = tmp_1;
    }
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_8, 0x200u));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_9);
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_8, 0x210u));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_8, 0x220u));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_13);
    return;
}

void helper_ai_027fb8b0(void* self) {
    fieldAt<u8>(self, 0x149u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x144u) = static_cast<f32>(0.0f);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485d38u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485d38u>() = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const f32 ftmp_1 = static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>());
    fieldAt<be<f32>>(self, 0x140u) = static_cast<f32>(ftmp_1);
    return;
}

void helper_ai_028d7c54(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const f32 ftmp_1 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_5 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(self, 0x0u) = tmp_9;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_1) + static_cast<f64>(ftmp_7)));
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(self, 0x4u) = tmp_10;
    fieldAt<be<u32>>(self, 0x8u) = tmp_11;
    return;
}

void helper_ai_028d7c98(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const f32 ftmp_1 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_5 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(self, 0x0u) = tmp_9;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_1) - static_cast<f64>(ftmp_7)));
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(self, 0x4u) = tmp_10;
    fieldAt<be<u32>>(self, 0x8u) = tmp_11;
    return;
}

void helper_ai_028f1f14(void* self, u32 param_b, u32 param_c) {
    if (param_b == 0u) {
        if (param_c == 0u) {
            const u32 tmp_3 = ((static_cast<u32>(fieldAt<u8>(self, 0x214u)) & 0xbfu) & 0xffffff7fu);
            fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x214u), 0x0u) = static_cast<u8>(tmp_3);
            return;
        } else {
            const u32 tmp_6 = ((static_cast<u32>(fieldAt<u8>(self, 0x214u)) & 0xbfu) | 0x80u);
            fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x214u), 0x0u) = static_cast<u8>(tmp_6);
            return;
        }
    } else {
        if (param_c != 0u) {
            const u32 tmp_10 =
                (((static_cast<u32>(fieldAt<u8>(self, 0x214u)) | 0x40u) & 0xffu) | 0x80u);
            fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x214u), 0x0u) = static_cast<u8>(tmp_10);
            return;
        } else {
            const u32 tmp_14 =
                (((static_cast<u32>(fieldAt<u8>(self, 0x214u)) | 0x40u) & 0xffu) & 0xffffff7fu);
            fieldAt<u8>((reinterpret_cast<u8*>(self) + 0x214u), 0x0u) = static_cast<u8>(tmp_14);
            return;
        }
    }
}

f32 helper_ai_029816cc(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    return static_cast<f32>(
        ((static_cast<f64>(
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u))) *
          static_cast<f64>(static_cast<f32>(
              (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
               static_cast<f64>(4503601774854144.0))))) +
         static_cast<f64>(
             static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x4u)))));
}

f32 helper_ai_02986f28(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (param_b ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    return static_cast<f32>(
        ((static_cast<f64>(
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u))) *
          static_cast<f64>(static_cast<f32>(
              (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
               static_cast<f64>(4503601774854144.0))))) +
         static_cast<f64>(
             static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x4u)))));
}

u32 helper_ai_0252bf1c(u32 self) {
    if (self < 1u) {
        return 8u;
    } else {
        if (self == 1u) {
            return 0xcu;
        } else {
            if (self == 2u) {
                return 0xbu;
            } else {
                if (self <= 4u) {
                } else {
                }
                return 8u;
            }
        }
    }
}

u32 helper_ai_025e8d30(u32 self, u32 param_b) {
    if (param_b < 1u) {
        return (self + 0x44u);
    } else {
        if (param_b == 1u) {
            return (self + 0x4cu);
        } else {
            if (param_b < 3u) {
                return (self + 0x54u);
            } else {
                if (param_b == 3u) {
                    return (self + 0x5cu);
                } else {
                    return (self + 0x44u);
                }
            }
        }
    }
}

void helper_ai_027308dc(u32 self) {
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1011fd20u>("\343\202\252\343\203\263"), nullptr);
    botw::abi::call<void>(0x027307ccu, self);
    return;
}

void helper_ai_0287aea8(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x74u) = static_cast<f32>(ftmp_3);
    return;
}

void helper_ai_032c1d6c() {
    botw::global_at<be<u32>, 0x1054d224u>() = 0x8004efu;
    botw::global_at<be<f32>, 0x1054d21cu>() = static_cast<f32>(std::bit_cast<f32>(0x7f800000u));
    botw::global_at<be<u32>, 0x1054d218u>() = 0u;
    botw::global_at<be<f32>, 0x1054d220u>() = static_cast<f32>(3.40282347e+38f);
    return;
}

void helper_ai_032c36e8() {
    botw::global_at<be<u32>, 0x1054d248u>() = 0x8004efu;
    botw::global_at<be<f32>, 0x1054d240u>() = static_cast<f32>(std::bit_cast<f32>(0x7f800000u));
    botw::global_at<be<u32>, 0x1054d23cu>() = 0u;
    botw::global_at<be<f32>, 0x1054d244u>() = static_cast<f32>(3.40282347e+38f);
    return;
}

void helper_ai_032d7c18() {
    botw::global_at<be<u32>, 0x1054d454u>() = 0x8004efu;
    botw::global_at<be<f32>, 0x1054d44cu>() = static_cast<f32>(std::bit_cast<f32>(0x7f800000u));
    botw::global_at<be<u32>, 0x1054d448u>() = 0u;
    botw::global_at<be<f32>, 0x1054d450u>() = static_cast<f32>(3.40282347e+38f);
    return;
}

void helper_ai_0332a998() {
    botw::global_at<be<u32>, 0x1054dfc4u>() = 0x8004efu;
    botw::global_at<be<f32>, 0x1054dfbcu>() = static_cast<f32>(std::bit_cast<f32>(0x7f800000u));
    botw::global_at<be<u32>, 0x1054dfb8u>() = 0u;
    botw::global_at<be<f32>, 0x1054dfc0u>() = static_cast<f32>(3.40282347e+38f);
    return;
}

u32 helper_ai_0252dcc4(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048657cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048657cu>() = 1u;
        botw::global_at<be<u32>, 0x104896f0u>() = 0x100d6e84u;
    }
    return (((param_b ^ 0x104896f0u) == 0u) ? 1u : 0u);
}

void helper_ai_025d0a8c(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_1 ^ 0x80000000u);
    const f32 ftmp_2 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(ftmp_2);
    return;
}

void helper_ai_02744ee4(u32 self) {
    botw::abi::call<void>(0x02744b50u, self);
    botw::abi::call<void>(0x02744dd4u, self);
    botw::abi::call<void>(0x02744e3cu, self);
    return;
}

u32 helper_ai_02830840(void* self, u32 param_b) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u)) < 1u) {
        const u32 res_1 = botw::abi::call<u32>(0x028307b0u, self, 0u);
        return res_1;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u)) == 1u) {
            const u32 res_2 = botw::abi::call<u32>(0x028307b0u, self, 2u);
            return res_2;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u)) <= 3u) {
                const u32 res_3 = botw::abi::call<u32>(0x028307b0u, self, 1u);
                return res_3;
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_028d7cdc(void* self, void* param_b, f32 fparam_1) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u));
    const f32 ftmp_5 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) *
                         static_cast<f64>(fparam_1));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) *
                         static_cast<f64>(fparam_1));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(self, 0x0u) = tmp_7;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_3) * static_cast<f64>(fparam_1)));
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(self, 0x4u) = tmp_8;
    fieldAt<be<u32>>(self, 0x8u) = tmp_9;
    return;
}

void helper_ai_029a7de0(void* self) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485d38u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485d38u>() = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const f32 ftmp_2 = static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>());
    fieldAt<be<f32>>(self, 0x80u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x84u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x88u) = static_cast<f32>(ftmp_2);
    return;
}

u32 helper_ai_024f5b2c(void* self) {
    u32 val_3 = 1u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x1d2u)) != 0u)) {
        u32 val_2 = 1u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x1d1u)) != 0u)) {
            u32 val_1 = 1u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x1d0u)) != 0u)) {
                val_1 = 0u;
            }
            val_2 = val_1;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_02601480(void* self, u32 param_b) {
    u32 val_3 = 1u;
    if (!(static_cast<s32>(param_b) == 2)) {
        u32 val_2 = 1u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0xccu)) != 0u)) {
            u32 val_1 = 1u;
            if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)) !=
                  0u)) {
                val_1 = 0u;
            }
            val_2 = val_1;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_026c0a24(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_1;
    return (((static_cast<u32>(fieldAt<u8>(self, 0x0u)) &
              (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) & 0x20u)
                    ? 0u
                    : (1u << (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) & 0x1fu))) &
               0xffu)) == 0u)
                ? 1u
                : 0u);
}

u32 helper_ai_02702368(void* self) {
    u32 val_3 = 0u;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x10cu)) == nullptr)) {
        u32 val_2 = 0u;
        if (!(((static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x10cu)), 0x0u)) >>
                7u) &
               0x1u) != 0u)) {
            u32 val_1 = 0u;
            if (!(((static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x10cu)), 0x0u)) >>
                    3u) &
                   0x1u) != 0u)) {
                val_1 = 1u;
            }
            val_2 = val_1;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_02730764(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) < 1u) {
        const u32 res_1 = botw::abi::call<u32>(0x0339a0e0u);
        return res_1;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
            1u) {
            const u32 res_2 = botw::abi::call<u32>(0x0339a308u);
            return res_2;
        } else {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 2u) {
                const u32 res_3 = botw::abi::call<u32>(0x0339a16cu);
                return res_3;
            } else {
                return 0u;
            }
        }
    }
}

u32 helper_ai_02915078(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x2bu)) != 0u)) {
        u32 val_2 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
            u32 val_1 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) == 0u)) {
                val_1 = 1u;
            }
            val_2 = val_1;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_0291529c(void* self) {
    u32 val_3 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x2bu)) == 0u)) {
        u32 val_2 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
            u32 val_1 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x29u)) == 0u)) {
                val_1 = 1u;
            }
            val_2 = val_1;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

u32 helper_ai_024dd278(void* self, f32 fparam_1) {
    u32 val_2 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u))) > static_cast<f64>(fparam_1))) {
        u32 val_1 = 0u;
        if (!(static_cast<f64>(fparam_1) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x94u)), 0x0u))))) {
            val_1 = 1u;
        }
        val_2 = val_1;
    }
    return (val_2 & 0xffu);
}

u32 helper_ai_024eaf0c(void* self) {
    u32 val_2 = 0u;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        u32 val_1 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x9f4u))) >
              static_cast<f64>(1.1920929e-07f))) {
            val_1 = 1u;
        }
        val_2 = val_1;
    }
    return (val_2 & 0xffu);
}

u32 helper_ai_0271df50(void* self) {
    u32 val_2 = 0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
          0u)) {
        u32 val_1 = 0u;
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u))) <
              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x34u))))) {
            val_1 = 1u;
        }
        val_2 = val_1;
    }
    return (val_2 & 0xffu);
}

u32 helper_ai_02754b08(void* self, f32 fparam_1) {
    u32 val_2 = 0u;
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) > static_cast<f64>(0.0f)))) {
        u32 val_1 = 0u;
        if (!(static_cast<f64>(fparam_1) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) {
            val_1 = 1u;
        }
        val_2 = val_1;
    }
    return (val_2 & 0xffu);
}

void helper_ai_028f6018(void* self, u32 param_b, u32 param_c) {
    if (param_c == 0u) {
        const u32 tmp_1 = (static_cast<u32>(fieldAt<u8>(self, 0x0u)) &
                           ~(((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))) & 0xffu));
        fieldAt<u8>(self, 0x0u) = static_cast<u8>(tmp_1);
        return;
    } else {
        const u32 tmp_2 = (static_cast<u32>(fieldAt<u8>(self, 0x0u)) |
                           (((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))) & 0xffu));
        fieldAt<u8>(self, 0x0u) = static_cast<u8>(tmp_2);
        return;
    }
}

f32 helper_ai_02994e10(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_1;
    void* ptr_val_2 = (reinterpret_cast<u8*>(self) + 0x130u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >= 3u)) {
        ptr_val_2 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x130u)) +
                     (((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) << 2u) |
                       (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) >> 30u)) &
                      0xfffffffcu));
    }
    return static_cast<f32>(fieldAt<be<f32>>(ptr_val_2, 0x0u));
}

u32 helper_ai_02523f7c(void* self) {
    u32 val_2 = 1u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) != 0u)) {
        u32 val_1 = 1u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x24u)) != 0u)) {
            val_1 = 0u;
        }
        val_2 = val_1;
    }
    return ((val_2 == 0u) ? 1u : 0u);
}

void helper_ai_026bcee0(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_1;
    const u32 tmp_4 =
        (static_cast<u32>(fieldAt<u8>(self, 0x0u)) &
         ~((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) & 0x20u)
               ? 0u
               : (1u << (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) & 0x1fu))));
    fieldAt<u8>(self, 0x0u) = static_cast<u8>(tmp_4);
    return;
}

void helper_ai_027b0548(void* self, u32 param_b, u32 param_c) {
    if (param_c == 0u) {
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) &
                           ~((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))));
        fieldAt<be<u32>>(self, 0x0u) = tmp_2;
        return;
    } else {
        const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) |
                           ((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))));
        fieldAt<be<u32>>(self, 0x0u) = tmp_4;
        return;
    }
}

void helper_ai_027beff0(void* self, u32 param_b, u32 param_c) {
    if (param_c == 0u) {
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) &
                           ~((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))));
        fieldAt<be<u32>>(self, 0x0u) = tmp_2;
        return;
    } else {
        const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) |
                           ((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))));
        fieldAt<be<u32>>(self, 0x0u) = tmp_4;
        return;
    }
}

f32 helper_ai_027f5150(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)) == 0u) {
        return 0.0f;
    }
    const f32 fres_1 =
        botw::abi::call<f32>(0x02b11a3cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             (reinterpret_cast<u8*>(self) + 0x1c4u),
                             (reinterpret_cast<u8*>(self) + 0x74u), 3u, static_cast<f32>(30.0f));
    return fres_1;
}

u32 helper_ai_028a6bd8(u32 self, u32 param_b) {
    u32 val_3 = 1u;
    if (!(static_cast<s32>(param_b) == 2)) {
        u32 val_2 = 1u;
        if (!(static_cast<s32>(param_b) == 3)) {
            u32 val_1 = 1u;
            if (!(static_cast<s32>(param_b) == 5)) {
                val_1 = 0u;
            }
            val_2 = val_1;
        }
        val_3 = val_2;
    }
    return ((val_3 == 0u) ? 1u : 0u);
}

void helper_ai_0298fab4(void* self, void* param_b) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) >= 0xau) {
        return;
    }
    void* ptr_val_1 = (reinterpret_cast<u8*>(self) + 0x44u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) >= 0xau)) {
        ptr_val_1 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x44u)) +
                     (((static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) << 2u) |
                       (static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) >> 30u)) &
                      0xfffffffcu));
    }
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(ptr_val_1, 0x0u) = tmp_3;
    return;
}

u32 helper_ai_032c2288(void* self) {
    u32 val_2 = 0u;
    if (!(static_cast<s32>(static_cast<u32>(
              fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) < 0)) {
        u32 val_1 = 0u;
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) <=
              static_cast<s32>(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
            val_1 = 1u;
        }
        val_2 = val_1;
    }
    return (val_2 & 0xffu);
}

u32 helper_ai_02595704(u32 self, u32 param_b) {
    u32 val_3 = 0u;
    if (!(static_cast<s32>(param_b) == 2)) {
        u32 val_2 = 0u;
        if (!(static_cast<s32>(param_b) == 3)) {
            u32 val_1 = 0u;
            if (!(static_cast<s32>(param_b) == 5)) {
                val_1 = 1u;
            }
            val_2 = val_1;
        }
        val_3 = val_2;
    }
    return (val_3 & 0xffu);
}

void helper_ai_0285dbf0(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) < 1u) {
        botw::abi::call<void>(0x0285dbb0u);
        return;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 1u) {
            botw::abi::call<void>(0x0285dbc0u);
            return;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 2u) {
                botw::abi::call<void>(0x0285dbd0u);
                return;
            } else {
                botw::abi::call<void>(0x0285dbe0u);
                return;
            }
        }
    }
}

void helper_ai_0289dc34(void* self) {
    if (static_cast<u32>(fieldAt<u8>(self, 0x60u)) != 0u) {
        botw::abi::call<void>(0x0259766cu, self);
        return;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu))) <
            static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)))) {
            botw::abi::call<void>(0x0289db38u);
            return;
        } else {
            botw::abi::call<void>(0x0259766cu, self);
            return;
        }
    }
}

u32 helper_ai_029150ac(void* self) {
    u32 val_2 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x28u)) == 0u)) {
        u32 val_1 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x2au)) == 0u)) {
            val_1 = 1u;
        }
        val_2 = val_1;
    }
    return (val_2 & 0xffu);
}

f32 helper_ai_02d38844(void* self) {
    void* ptr_val_1 = rawPtr(fieldAt<gptr<void>>(
        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x39cu)), 0x78u)), 0x244u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(
              rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x39cu)), 0x78u)),
              0x240u)) <= 0x15u)) {
        ptr_val_1 =
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x39cu)), 0x78u)),
                 0x244u))) +
             0x54u);
    }
    return static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(ptr_val_1, 0x0u)), 0x4cu));
}

f32 helper_ai_024c8c00(void* self, void* param_b) {
    if (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) >> 1u) & 0x1u) != 0u) {
        return 0.0f;
    }
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0xcu))) <
        static_cast<f64>(0.0f)) {
        return static_cast<f32>(fieldAt<be<f32>>(param_b, 0xcu));
    }
    const f32 fres_1 = botw::abi::call<f32>(0x024c8a28u);
    return fres_1;
}

void helper_ai_026fbbb4(u32 self, u32 param_b, u32 param_c) {
    if (param_b == 9u) {
        botw::abi::call<void>(0x026fb8dcu);
        return;
    } else {
        if (param_b == 0xau) {
            botw::abi::call<void>(0x026fb9d4u);
            return;
        } else {
            return;
        }
    }
}

u32 helper_ai_02802f5c(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_1;
    return ((~((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) ^ 0x2u) + 0xffffffffu)) +
            (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) ^ 0x2u) +
            ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) ^ 0x2u)) +
              0xffffffffull) >>
             32));
}

u32 helper_ai_028be6a4(void* self) {
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == nullptr) {
        return 0u;
    }
    return (
        (~(static_cast<u32>(fieldAt<be<u32>>(
               rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
               0x238u)) +
           0xffffffffu)) +
        static_cast<u32>(fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)), 0x238u)) +
        ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(
              rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
              0x238u))) +
          0xffffffffull) >>
         32));
}

f32 helper_ai_028d7c30(void* self, void* param_b) {
    return static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))))) +
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) *
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u)))))))));
}

void helper_ai_028d7d18(void* self, void* param_b) {
    const f32 ftmp_3 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))));
    const f32 ftmp_4 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(self, 0x8u));
    fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_9 =
        static_cast<f32>(static_cast<f64>(ftmp_5) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))));
    fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_9);
    return;
}

void helper_ai_028d7d3c(void* self, void* param_b) {
    const f32 ftmp_3 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x0u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))));
    const f32 ftmp_4 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x4u))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(self, 0x8u));
    fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_9 =
        static_cast<f32>(static_cast<f64>(ftmp_5) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))));
    fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_9);
    return;
}

u32 helper_ai_02d42f48(void* self, u32 param_b) {
    void* ptr_val_1 = (reinterpret_cast<u8*>(self) + 0x78u);
    if (!(param_b >= 7u)) {
        ptr_val_1 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x78u)) +
                     (((param_b << 2u) | (param_b >> 30u)) & 0xfffffffcu));
    }
    return (
        (~(static_cast<u32>(fieldAt<be<u32>>(ptr_val_1, 0x0u)) + 0xffffffffu)) +
        static_cast<u32>(fieldAt<be<u32>>(ptr_val_1, 0x0u)) +
        ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_1, 0x0u))) + 0xffffffffull) >>
         32));
}

u32 helper_ai_02d43348(void* self) {
    u32 val_2 = 1u;
    if (!(((static_cast<u32>(fieldAt<be<u32>>(self, 0x8e4u)) >> 8u) & 0x1u) != 0u)) {
        u32 val_1 = 1u;
        if (!(((static_cast<u32>(fieldAt<be<u32>>(self, 0x8e4u)) >> 11u) & 0x1u) != 0u)) {
            val_1 = 0u;
        }
        val_2 = val_1;
    }
    return (val_2 & 0xffu);
}

u32 helper_ai_032710ec(void* self, u32 param_b) {
    void* ptr_val_1 = (reinterpret_cast<u8*>(self) + 0x78u);
    if (!(param_b >= 7u)) {
        ptr_val_1 = (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x78u)) +
                     (((param_b << 2u) | (param_b >> 30u)) & 0xfffffffcu));
    }
    return (
        (~(static_cast<u32>(fieldAt<be<u32>>(ptr_val_1, 0x0u)) + 0xffffffffu)) +
        static_cast<u32>(fieldAt<be<u32>>(ptr_val_1, 0x0u)) +
        ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_1, 0x0u))) + 0xffffffffull) >>
         32));
}

u32 helper_ai_024db228(void* self) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)) == 0u) {
        return 0u;
    }
    const u32 res_1 =
        botw::abi::call<u32>(0x02b11d10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return res_1;
}

void helper_ai_025492b0(void* self, void* param_b) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x90u));
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u));
    fieldAt<be<u32>>(param_b, 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4u));
    fieldAt<be<u32>>(param_b, 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x8u));
    fieldAt<be<u32>>(param_b, 0x8u) = tmp_4;
    return;
}

u32 helper_ai_025f0d98(void* self, u32 param_b) {
    if (param_b == 0u) {
        return 0u;
    }
    const u32 res_1 = botw::abi::call<u32>(
        0x02b68ca0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<f32>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x120u)), 0x0u))));
    return res_1;
}

u32 helper_ai_025f2378(void* self, u32 param_b) {
    if (param_b == 0u) {
        return 0u;
    }
    const u32 res_1 = botw::abi::call<u32>(
        0x02b68ca0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<f32>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))));
    return res_1;
}

void helper_ai_0261926c(u32 self, void* param_b) {
    const f32 ftmp_1 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df4u>());
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_1);
    const f32 ftmp_3 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df8u>());
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dfcu>());
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_5);
    return;
}

void helper_ai_02619a44(u32 self, void* param_b) {
    const f32 ftmp_1 = static_cast<f32>(botw::global_at<be<f32>, 0x10549ddcu>());
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_1);
    const f32 ftmp_3 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de0u>());
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(botw::global_at<be<f32>, 0x10549de4u>());
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_5);
    return;
}

u32 helper_ai_027f7fd0(void* self) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x68u)), 0x0u)) == 0u) {
        return 0u;
    }
    const u32 res_1 =
        botw::abi::call<u32>(0x02b11d10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return res_1;
}

void helper_ai_028ccd7c(void* self, void* param_b) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x90u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u));
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x4u));
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x8u));
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_6);
    return;
}

u32 helper_ai_028f58a4(void* self, u32 param_b) {
    return ((~((static_cast<u32>(fieldAt<be<u16>>(self, 0x0u)) &
                (((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))) & 0xffffu)) +
               0xffffffffu)) +
            (static_cast<u32>(fieldAt<be<u16>>(self, 0x0u)) &
             (((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))) & 0xffffu)) +
            ((static_cast<u64>((static_cast<u32>(fieldAt<be<u16>>(self, 0x0u)) &
                                (((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))) & 0xffffu))) +
              0xffffffffull) >>
             32));
}

u32 helper_ai_028f6048(void* self, u32 param_b) {
    return ((~((static_cast<u32>(fieldAt<u8>(self, 0x0u)) &
                (((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))) & 0xffu)) +
               0xffffffffu)) +
            (static_cast<u32>(fieldAt<u8>(self, 0x0u)) &
             (((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))) & 0xffu)) +
            ((static_cast<u64>((static_cast<u32>(fieldAt<u8>(self, 0x0u)) &
                                (((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))) & 0xffu))) +
              0xffffffffull) >>
             32));
}

u32 helper_ai_026d9f98(void* self, u32 param_b) {
    if (param_b >= static_cast<u32>(fieldAt<be<u32>>(self, 0x0u))) {
        return static_cast<u32>(fieldAt<be<u32>>(self, 0x4u));
    }
    return (static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)) +
            (((param_b << 2u) | (param_b >> 30u)) & 0xfffffffcu));
}

u32 helper_ai_027b0574(void* self, u32 param_b) {
    return ((~((static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) &
                ((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu)))) +
               0xffffffffu)) +
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) &
             ((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu)))) +
            ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) &
                                ((param_b & 0x20u) ? 0u : (1u << (param_b & 0x1fu))))) +
              0xffffffffull) >>
             32));
}

void helper_ai_03895398() {
    botw::global_at<u8, 0x1058d112u>() = static_cast<u8>(0u);
    botw::global_at<u8, 0x1058d113u>() = static_cast<u8>(0xfeu);
    return;
}

void helper_ai_024c94a4(void* self) {
    if (((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) >> 7u) & 0x1u) != 0u) {
        return;
    }
    const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) | 0x80u);
    fieldAt<be<u32>>(self, 0x1acu) = tmp_3;
    botw::abi::call<void>(0x024c9448u);
    return;
}

u32 helper_ai_024d8708(void* self) {
    return (
        (~((static_cast<u32>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x1014u)) &
            0x2000u) +
           0xffffffffu)) +
        (static_cast<u32>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x1014u)) &
         0x2000u) +
        ((static_cast<u64>((static_cast<u32>(fieldAt<be<u16>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x1014u)) &
                            0x2000u)) +
          0xffffffffull) >>
         32));
}

void helper_ai_02545424(void* self) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x150u)), 0x0u)) == 0u) {
        botw::abi::call<void>(0x025e8908u, self);
        return;
    } else {
        botw::abi::call<void>(0x02545350u);
        return;
    }
}

u32 helper_ai_027fb758(void* self, u32 param_b) {
    return (
        (~((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd4u)), 0xa0cu)) &
            param_b) +
           0xffffffffu)) +
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd4u)), 0xa0cu)) &
         param_b) +
        ((static_cast<u64>((
              static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd4u)), 0xa0cu)) &
              param_b)) +
          0xffffffffull) >>
         32));
}

u32 helper_ai_0298d99c(void* self) {
    return (
        (~((static_cast<u32>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x1014u)) &
            0x2000u) +
           0xffffffffu)) +
        (static_cast<u32>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x1014u)) &
         0x2000u) +
        ((static_cast<u64>((static_cast<u32>(fieldAt<be<u16>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x1014u)) &
                            0x2000u)) +
          0xffffffffull) >>
         32));
}

u32 helper_ai_02c001ec(void* self, u32 param_b) {
    return ((~((static_cast<u32>(fieldAt<u8>(self, 0x0u)) & (param_b & 0xffu)) + 0xffffffffu)) +
            (static_cast<u32>(fieldAt<u8>(self, 0x0u)) & (param_b & 0xffu)) +
            ((static_cast<u64>((static_cast<u32>(fieldAt<u8>(self, 0x0u)) & (param_b & 0xffu))) +
              0xffffffffull) >>
             32));
}

u32 helper_ai_02d428cc(void* self) {
    return (((~((static_cast<u32>(fieldAt<be<u32>>(self, 0x854u)) & 0x80u) + 0xffffffffu)) +
             (static_cast<u32>(fieldAt<be<u32>>(self, 0x854u)) & 0x80u) +
             ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(self, 0x854u)) & 0x80u)) +
               0xffffffffull) >>
              32)) &
            0xffu);
}

void helper_ai_024fc04c(u32 self, u32 param_b, void* param_c) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u))) != 12) {
        botw::abi::call<void>(0x02673becu, self, param_b, param_c);
        return;
    } else {
        botw::abi::call<void>(0x024fbfdcu);
        return;
    }
}

u32 helper_ai_0260e7f8(void* self) {
    return ((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
               0xffffffffu)) +
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
            ((static_cast<u64>(
                  static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
              0xffffffffull) >>
             32));
}

u32 helper_ai_026f726c(void* self) {
    const u32 res_1 = botw::abi::call<u32>(
        0x02a26c34u, (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u),
        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return res_1;
}

u32 helper_ai_026f8144(void* self) {
    const u32 res_1 = botw::abi::call<u32>(
        0x02a26d0cu, (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u),
        static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return res_1;
}

u32 helper_ai_026ff1b8(void* self) {
    return ((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
               0xffffffffu)) +
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
            ((static_cast<u64>(
                  static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
              0xffffffffull) >>
             32));
}

u32 helper_ai_02802f48(void* self) {
    return ((~((static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) ^ 0x7u) + 0xffffffffu)) +
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) ^ 0x7u) +
            ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) ^ 0x7u)) +
              0xffffffffull) >>
             32));
}

void helper_ai_024c95c0(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) & 0x300u) != 0u) {
        return;
    }
    botw::abi::call<void>(0x024c94bcu);
    return;
}

u32 helper_ai_024e4c78(void* self) {
    return (
        (~(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) + 0xffffffffu)) +
        static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) +
        ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu))) + 0xffffffffull) >> 32));
}

u32 helper_ai_02550c28(void* self) {
    return ((~(static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) + 0xffffffffu)) +
            static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) +
            ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(self, 0x80u))) + 0xffffffffull) >>
             32));
}

u32 helper_ai_0262fbf4(void* self, u32 param_b) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02476ab8u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return res_1;
}

u32 helper_ai_02632dc8(void* self, u32 param_b) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02476ab8u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return res_1;
}

u32 helper_ai_02646678(void* self, u32 param_b) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02476ab8u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return res_1;
}

f32 helper_ai_026603ac(void* self) {
    const f32 fres_1 = botw::abi::call<f32>(
        0x02957b84u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<f32>(
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x10u)), 0x0u))));
    return fres_1;
}

void helper_ai_026fd094(u32 self, u32 param_b) {
    if ((param_b & 0x6u) == 0u) {
        botw::abi::call<void>(0x026fd03cu);
        return;
    } else {
        botw::abi::call<void>(0x026fcfe4u);
        return;
    }
}

u32 helper_ai_02878a9c(void* self) {
    return (
        (~(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) + 0xffffffffu)) +
        static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) +
        ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu))) + 0xffffffffull) >> 32));
}

u32 helper_ai_02d00d40(void* self) {
    return (
        (~(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) + 0xffffffffu)) +
        static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) +
        ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu))) + 0xffffffffull) >> 32));
}

u32 helper_ai_02d218dc(void* self) {
    return (
        (~(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) + 0xffffffffu)) +
        static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) +
        ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu))) + 0xffffffffull) >> 32));
}

u32 helper_ai_02d2b88c(void* self) {
    return (
        (~(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) + 0xffffffffu)) +
        static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)) +
        ((static_cast<u64>(static_cast<u32>(fieldAt<be<u32>>(self, 0xcu))) + 0xffffffffull) >> 32));
}

u32 helper_ai_0327657c(void* self) {
    const u32 res_1 = botw::abi::call<u32>(
        0x032751c8u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4u)), 0x0u)), self);
    return res_1;
}
BOTW_EXPORT(0x02d38384, &helper_ai_02d38384);
BOTW_EXPORT(0x02d383ec, &helper_ai_02d383ec);
BOTW_EXPORT(0x02d38454, &helper_ai_02d38454);
BOTW_EXPORT(0x02d384bc, &helper_ai_02d384bc);
BOTW_EXPORT(0x02d38524, &helper_ai_02d38524);
BOTW_EXPORT(0x02d3858c, &helper_ai_02d3858c);
BOTW_EXPORT(0x02d385f4, &helper_ai_02d385f4);
BOTW_EXPORT(0x025978cc, &helper_ai_025978cc);
BOTW_EXPORT(0x025bf10c, &helper_ai_025bf10c);
BOTW_EXPORT(0x026161ac, &helper_ai_026161ac);
BOTW_EXPORT(0x02619a64, &helper_ai_02619a64);
BOTW_EXPORT(0x026c0f70, &helper_ai_026c0f70);
BOTW_EXPORT(0x028058c0, &helper_ai_028058c0);
BOTW_EXPORT(0x0287800c, &helper_ai_0287800c);
BOTW_EXPORT(0x0288ed3c, &helper_ai_0288ed3c);
BOTW_EXPORT(0x0288f4fc, &helper_ai_0288f4fc);
BOTW_EXPORT(0x028b64d8, &helper_ai_028b64d8);
BOTW_EXPORT(0x028d7b50, &helper_ai_028d7b50);
BOTW_EXPORT(0x029662e4, &helper_ai_029662e4);
BOTW_EXPORT(0x02967298, &helper_ai_02967298);
BOTW_EXPORT(0x0299c0f0, &helper_ai_0299c0f0);
BOTW_EXPORT(0x02519464, &helper_ai_02519464);
BOTW_EXPORT(0x0259572c, &helper_ai_0259572c);
BOTW_EXPORT(0x02644a18, &helper_ai_02644a18);
BOTW_EXPORT(0x028bf794, &helper_ai_028bf794);
BOTW_EXPORT(0x02d0e084, &helper_ai_02d0e084);
BOTW_EXPORT(0x02d37dd8, &helper_ai_02d37dd8);
BOTW_EXPORT(0x02650eb8, &helper_ai_02650eb8);
BOTW_EXPORT(0x02651534, &helper_ai_02651534);
BOTW_EXPORT(0x027d5ee0, &helper_ai_027d5ee0);
BOTW_EXPORT(0x02805864, &helper_ai_02805864);
BOTW_EXPORT(0x02807050, &helper_ai_02807050);
BOTW_EXPORT(0x0283aa24, &helper_ai_0283aa24);
BOTW_EXPORT(0x02966348, &helper_ai_02966348);
BOTW_EXPORT(0x02d33db0, &helper_ai_02d33db0);
BOTW_EXPORT(0x02501eb8, &helper_ai_02501eb8);
BOTW_EXPORT(0x0252eb98, &helper_ai_0252eb98);
BOTW_EXPORT(0x025966b8, &helper_ai_025966b8);
BOTW_EXPORT(0x02641d44, &helper_ai_02641d44);
BOTW_EXPORT(0x0267c93c, &helper_ai_0267c93c);
BOTW_EXPORT(0x0274226c, &helper_ai_0274226c);
BOTW_EXPORT(0x0276af10, &helper_ai_0276af10);
BOTW_EXPORT(0x027e13f8, &helper_ai_027e13f8);
BOTW_EXPORT(0x028abce0, &helper_ai_028abce0);
BOTW_EXPORT(0x028b2770, &helper_ai_028b2770);
BOTW_EXPORT(0x02900e94, &helper_ai_02900e94);
BOTW_EXPORT(0x0297c290, &helper_ai_0297c290);
BOTW_EXPORT(0x03271dec, &helper_ai_03271dec);
BOTW_EXPORT(0x02551664, &helper_ai_02551664);
BOTW_EXPORT(0x028c7bbc, &helper_ai_028c7bbc);
BOTW_EXPORT(0x028c7c10, &helper_ai_028c7c10);
BOTW_EXPORT(0x028f4ff8, &helper_ai_028f4ff8);
BOTW_EXPORT(0x02d358d4, &helper_ai_02d358d4);
BOTW_EXPORT(0x02d4329c, &helper_ai_02d4329c);
BOTW_EXPORT(0x032c2800, &helper_ai_032c2800);
BOTW_EXPORT(0x032d6fec, &helper_ai_032d6fec);
BOTW_EXPORT(0x02654b98, &helper_ai_02654b98);
BOTW_EXPORT(0x0269b150, &helper_ai_0269b150);
BOTW_EXPORT(0x026da6b4, &helper_ai_026da6b4);
BOTW_EXPORT(0x026da704, &helper_ai_026da704);
BOTW_EXPORT(0x026da754, &helper_ai_026da754);
BOTW_EXPORT(0x026da7a4, &helper_ai_026da7a4);
BOTW_EXPORT(0x026da7f4, &helper_ai_026da7f4);
BOTW_EXPORT(0x026df070, &helper_ai_026df070);
BOTW_EXPORT(0x0277fb34, &helper_ai_0277fb34);
BOTW_EXPORT(0x025b0598, &helper_ai_025b0598);
BOTW_EXPORT(0x02747a98, &helper_ai_02747a98);
BOTW_EXPORT(0x027d8898, &helper_ai_027d8898);
BOTW_EXPORT(0x027f70dc, &helper_ai_027f70dc);
BOTW_EXPORT(0x029a0d18, &helper_ai_029a0d18);
BOTW_EXPORT(0x024fd814, &helper_ai_024fd814);
BOTW_EXPORT(0x02550f40, &helper_ai_02550f40);
BOTW_EXPORT(0x025efdc4, &helper_ai_025efdc4);
BOTW_EXPORT(0x02644768, &helper_ai_02644768);
BOTW_EXPORT(0x02667028, &helper_ai_02667028);
BOTW_EXPORT(0x02793830, &helper_ai_02793830);
BOTW_EXPORT(0x0279ef30, &helper_ai_0279ef30);
BOTW_EXPORT(0x027c4180, &helper_ai_027c4180);
BOTW_EXPORT(0x02820064, &helper_ai_02820064);
BOTW_EXPORT(0x02840cbc, &helper_ai_02840cbc);
BOTW_EXPORT(0x0286dbdc, &helper_ai_0286dbdc);
BOTW_EXPORT(0x028ab23c, &helper_ai_028ab23c);
BOTW_EXPORT(0x028c49ac, &helper_ai_028c49ac);
BOTW_EXPORT(0x028e57bc, &helper_ai_028e57bc);
BOTW_EXPORT(0x028e5804, &helper_ai_028e5804);
BOTW_EXPORT(0x0327c40c, &helper_ai_0327c40c);
BOTW_EXPORT(0x0254a704, &helper_ai_0254a704);
BOTW_EXPORT(0x027fb8b0, &helper_ai_027fb8b0);
BOTW_EXPORT(0x028d7c54, &helper_ai_028d7c54);
BOTW_EXPORT(0x028d7c98, &helper_ai_028d7c98);
BOTW_EXPORT(0x028f1f14, &helper_ai_028f1f14);
BOTW_EXPORT(0x029816cc, &helper_ai_029816cc);
BOTW_EXPORT(0x02986f28, &helper_ai_02986f28);
BOTW_EXPORT(0x0252bf1c, &helper_ai_0252bf1c);
BOTW_EXPORT(0x025e8d30, &helper_ai_025e8d30);
BOTW_EXPORT(0x027308dc, &helper_ai_027308dc);
BOTW_EXPORT(0x0287aea8, &helper_ai_0287aea8);
BOTW_EXPORT(0x032c1d6c, &helper_ai_032c1d6c);
BOTW_EXPORT(0x032c36e8, &helper_ai_032c36e8);
BOTW_EXPORT(0x032d7c18, &helper_ai_032d7c18);
BOTW_EXPORT(0x0332a998, &helper_ai_0332a998);
BOTW_EXPORT(0x0252dcc4, &helper_ai_0252dcc4);
BOTW_EXPORT(0x025d0a8c, &helper_ai_025d0a8c);
BOTW_EXPORT(0x02744ee4, &helper_ai_02744ee4);
BOTW_EXPORT(0x02830840, &helper_ai_02830840);
BOTW_EXPORT(0x028d7cdc, &helper_ai_028d7cdc);
BOTW_EXPORT(0x029a7de0, &helper_ai_029a7de0);
BOTW_EXPORT(0x024f5b2c, &helper_ai_024f5b2c);
BOTW_EXPORT(0x02601480, &helper_ai_02601480);
BOTW_EXPORT(0x026c0a24, &helper_ai_026c0a24);
BOTW_EXPORT(0x02702368, &helper_ai_02702368);
BOTW_EXPORT(0x02730764, &helper_ai_02730764);
BOTW_EXPORT(0x02915078, &helper_ai_02915078);
BOTW_EXPORT(0x0291529c, &helper_ai_0291529c);
BOTW_EXPORT(0x024dd278, &helper_ai_024dd278);
BOTW_EXPORT(0x024eaf0c, &helper_ai_024eaf0c);
BOTW_EXPORT(0x0271df50, &helper_ai_0271df50);
BOTW_EXPORT(0x02754b08, &helper_ai_02754b08);
BOTW_EXPORT(0x028f6018, &helper_ai_028f6018);
BOTW_EXPORT(0x02994e10, &helper_ai_02994e10);
BOTW_EXPORT(0x02523f7c, &helper_ai_02523f7c);
BOTW_EXPORT(0x026bcee0, &helper_ai_026bcee0);
BOTW_EXPORT(0x027b0548, &helper_ai_027b0548);
BOTW_EXPORT(0x027beff0, &helper_ai_027beff0);
BOTW_EXPORT(0x027f5150, &helper_ai_027f5150);
BOTW_EXPORT(0x028a6bd8, &helper_ai_028a6bd8);
BOTW_EXPORT(0x0298fab4, &helper_ai_0298fab4);
BOTW_EXPORT(0x032c2288, &helper_ai_032c2288);
BOTW_EXPORT(0x02595704, &helper_ai_02595704);
BOTW_EXPORT(0x0285dbf0, &helper_ai_0285dbf0);
BOTW_EXPORT(0x0289dc34, &helper_ai_0289dc34);
BOTW_EXPORT(0x029150ac, &helper_ai_029150ac);
BOTW_EXPORT(0x02d38844, &helper_ai_02d38844);
BOTW_EXPORT(0x024c8c00, &helper_ai_024c8c00);
BOTW_EXPORT(0x026fbbb4, &helper_ai_026fbbb4);
BOTW_EXPORT(0x02802f5c, &helper_ai_02802f5c);
BOTW_EXPORT(0x028be6a4, &helper_ai_028be6a4);
BOTW_EXPORT(0x028d7c30, &helper_ai_028d7c30);
BOTW_EXPORT(0x028d7d18, &helper_ai_028d7d18);
BOTW_EXPORT(0x028d7d3c, &helper_ai_028d7d3c);
BOTW_EXPORT(0x02d42f48, &helper_ai_02d42f48);
BOTW_EXPORT(0x02d43348, &helper_ai_02d43348);
BOTW_EXPORT(0x032710ec, &helper_ai_032710ec);
BOTW_EXPORT(0x024db228, &helper_ai_024db228);
BOTW_EXPORT(0x025492b0, &helper_ai_025492b0);
BOTW_EXPORT(0x025f0d98, &helper_ai_025f0d98);
BOTW_EXPORT(0x025f2378, &helper_ai_025f2378);
BOTW_EXPORT(0x0261926c, &helper_ai_0261926c);
BOTW_EXPORT(0x02619a44, &helper_ai_02619a44);
BOTW_EXPORT(0x027f7fd0, &helper_ai_027f7fd0);
BOTW_EXPORT(0x028ccd7c, &helper_ai_028ccd7c);
BOTW_EXPORT(0x028f58a4, &helper_ai_028f58a4);
BOTW_EXPORT(0x028f6048, &helper_ai_028f6048);
BOTW_EXPORT(0x026d9f98, &helper_ai_026d9f98);
BOTW_EXPORT(0x027b0574, &helper_ai_027b0574);
BOTW_EXPORT(0x03895398, &helper_ai_03895398);
BOTW_EXPORT(0x024c94a4, &helper_ai_024c94a4);
BOTW_EXPORT(0x024d8708, &helper_ai_024d8708);
BOTW_EXPORT(0x02545424, &helper_ai_02545424);
BOTW_EXPORT(0x027fb758, &helper_ai_027fb758);
BOTW_EXPORT(0x0298d99c, &helper_ai_0298d99c);
BOTW_EXPORT(0x02c001ec, &helper_ai_02c001ec);
BOTW_EXPORT(0x02d428cc, &helper_ai_02d428cc);
BOTW_EXPORT(0x024fc04c, &helper_ai_024fc04c);
BOTW_EXPORT(0x0260e7f8, &helper_ai_0260e7f8);
BOTW_EXPORT(0x026f726c, &helper_ai_026f726c);
BOTW_EXPORT(0x026f8144, &helper_ai_026f8144);
BOTW_EXPORT(0x026ff1b8, &helper_ai_026ff1b8);
BOTW_EXPORT(0x02802f48, &helper_ai_02802f48);
BOTW_EXPORT(0x024c95c0, &helper_ai_024c95c0);
BOTW_EXPORT(0x024e4c78, &helper_ai_024e4c78);
BOTW_EXPORT(0x02550c28, &helper_ai_02550c28);
BOTW_EXPORT(0x0262fbf4, &helper_ai_0262fbf4);
BOTW_EXPORT(0x02632dc8, &helper_ai_02632dc8);
BOTW_EXPORT(0x02646678, &helper_ai_02646678);
BOTW_EXPORT(0x026603ac, &helper_ai_026603ac);
BOTW_EXPORT(0x026fd094, &helper_ai_026fd094);
BOTW_EXPORT(0x02878a9c, &helper_ai_02878a9c);
BOTW_EXPORT(0x02d00d40, &helper_ai_02d00d40);
BOTW_EXPORT(0x02d218dc, &helper_ai_02d218dc);
BOTW_EXPORT(0x02d2b88c, &helper_ai_02d2b88c);
BOTW_EXPORT(0x0327657c, &helper_ai_0327657c);

} // namespace uking::ai
