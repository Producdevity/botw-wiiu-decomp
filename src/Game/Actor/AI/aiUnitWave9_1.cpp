// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_ai_028ad2dc(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x48u));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        if (static_cast<s32>(tmp_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000057u;
            const u32 msg_9 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
            botw::abi::call<void>(0x03799f3cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  msg_9, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                  (reinterpret_cast<u8*>(self) + 0x2cu), 1u);
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
        } else {
            const u32 res_4 =
                botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)));
            auto* ptr_res_5 =
                botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)),
                                       static_cast<u32>(fieldAt<u8>(self, 0x50u)));
            if (!(ptr_res_5 == nullptr)) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x101550acu;
                }
                const u32 res_7 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u, 0x10485cdcu);
                void* ptr_val_8 = ptr_res_5;
                if (!(res_7 != 0u)) {
                    ptr_val_8 = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_8);
            }
            if (res_4 == 0u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000057u;
                const u32 msg_10 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x03799f3cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      msg_10, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      (reinterpret_cast<u8*>(self) + 0x2cu), 1u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_4);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8000057u;
                const u32 msg_11 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                botw::abi::call<void>(0x03799f3cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      msg_11, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      (reinterpret_cast<u8*>(self) + 0x2cu), 1u);
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    const u32 res_11 = botw::abi::call<u32>(0x028ad288u, self, 0x1u);
    aiChangeChildRaw(ptrFromGuest<ksys::act::ai::Ai>(res_11),
                     rodataStr<0x10155118u>("\347\240\264\345\243\212"), nullptr);
    return;
}

void helper_ai_028fd264(void* self) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<u8>(self, 0x9du) = static_cast<u8>(0u);
    if (static_cast<u32>(botw::global_at<u8, 0x1015ecc0u>()) ==
        static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
        const u32 res_2 = botw::abi::call<u32>(0x02e19444u, 0u);
        fieldAt<u8>(self, 0x9du) = static_cast<u8>(res_2);
    } else {
        u32 loop_val_3 = 0u;
        u32 loop_val_4 = static_cast<u32>(botw::global_at<u8, 0x1015ecc0u>());
        void* loop_ptr_5 = const_cast<void*>(
            static_cast<const void*>(rodataStr<0x1015ecc0u>("Enemy_Giant_Bone_Eye")));
        u32 loop_exit_6 = 0u;
        while (true) {
            if (static_cast<u32>(fieldAt<u8>(
                    (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x4u))) + loop_val_3),
                    0x0u)) != loop_val_4) {
                loop_exit_6 = 2u;
                break;
            } else {
                if (static_cast<u32>(
                        fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_5) + 0x1u), 0x0u)) !=
                    static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
                    loop_val_3 = (loop_val_3 + 0x1u);
                    loop_val_4 = static_cast<u32>(
                        fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_5) + 0x1u), 0x0u));
                    loop_ptr_5 = (reinterpret_cast<u8*>(loop_ptr_5) + 0x1u);
                    continue;
                } else {
                    loop_val_3 = (loop_val_3 + 0x1u);
                    loop_val_4 = static_cast<u32>(
                        fieldAt<u8>((reinterpret_cast<u8*>(loop_ptr_5) + 0x1u), 0x0u));
                    loop_ptr_5 = (reinterpret_cast<u8*>(loop_ptr_5) + 0x1u);
                    loop_exit_6 = 1u;
                    break;
                }
            }
        }
        if (loop_exit_6 == 1u) {
            const u32 res_7 = botw::abi::call<u32>(0x02e19444u, 0u);
            fieldAt<u8>(self, 0x9du) = static_cast<u8>(res_7);
        } else {
        }
    }
    return;
}

u32 helper_ai_026bc730(void* self, void* param_b) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u)), 0x0u)) ==
        static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
        return 1u;
    } else {
        u32 loop_val_1 =
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u)), 0x0u));
        u32 loop_val_2 = 0u;
        u32 loop_exit_3 = 0u;
        while (true) {
            if (static_cast<u32>(fieldAt<u8>(
                    (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + loop_val_2),
                    0x0u)) == loop_val_1) {
                if (static_cast<u32>(fieldAt<u8>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u))) +
                         (loop_val_2 + 0x1u)),
                        0x0u)) != static_cast<u32>(botw::global_at<u8, 0x10263a00u>())) {
                    loop_val_1 = static_cast<u32>(fieldAt<u8>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u))) +
                         (loop_val_2 + 0x1u)),
                        0x0u));
                    loop_val_2 = (loop_val_2 + 0x1u);
                    continue;
                } else {
                    loop_val_1 = static_cast<u32>(fieldAt<u8>(
                        (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u))) +
                         (loop_val_2 + 0x1u)),
                        0x0u));
                    loop_val_2 = (loop_val_2 + 0x1u);
                    loop_exit_3 = 2u;
                    break;
                }
            } else {
                loop_exit_3 = 1u;
                break;
            }
        }
        if (loop_exit_3 == 1u) {
            return 0u;
        } else {
            return 1u;
        }
    }
}
BOTW_EXPORT(0x028ad2dc, &helper_ai_028ad2dc);
BOTW_EXPORT(0x028fd264, &helper_ai_028fd264);
BOTW_EXPORT(0x026bc730, &helper_ai_026bc730);

} // namespace uking::ai
