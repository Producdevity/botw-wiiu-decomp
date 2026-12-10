// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool init_SiteBossShootArrowRoot_028c7374(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0u) {
        fieldAt<be<u16>>(self, 0xa4u) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u16>>(self, 0xa6u) = static_cast<u16>(0xffffffffu);
        fieldAt<u8>(self, 0x9eu) = static_cast<u8>(0u);
    } else {
        const u32 tmp_2 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10158494u;
        botw::abi::call<void>(0x0398863cu, (reinterpret_cast<u8*>(self) + 0xa8u), tmp_2,
                              local_buf.ptr());
        fieldAt<u8>(self, 0x9eu) = static_cast<u8>(0u);
    }
    void* loop_ptr_3 = const_cast<void*>(static_cast<const void*>(rodataStr<0x1015885cu>("ixed")));
    u32 loop_val_4 = 0xcu;
    u32 loop_val_5 = 0u;
    u32 loop_val_6 = 0u;
    while (true) {
        u32 loop_val_7 = 0u;
        void* loop_ptr_8 =
            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(loop_ptr_3) + 0x20u)) - 0x4u);
        u32 loop_val_9 = 0u;
        u32 loop_val_10 = 8u;
        while (true) {
            void* ptr_val_13 = nullptr;
            if (loop_val_5 >= 0xcu) {
                void* ptr_val_11 = nullptr;
                if (loop_val_9 >= 8u) {
                    ptr_val_11 = (reinterpret_cast<u8*>(self) + 0xc4u);
                } else {
                    ptr_val_11 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xc4u)) + loop_val_7);
                }
                ptr_val_13 = ptr_val_11;
            } else {
                void* ptr_val_12 = nullptr;
                if (loop_val_9 < 8u) {
                    ptr_val_12 = (reinterpret_cast<u8*>((
                                      reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xc4u)) +
                                      loop_val_6)) +
                                  loop_val_7);
                } else {
                    ptr_val_12 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xc4u)) + loop_val_6);
                }
                ptr_val_13 = ptr_val_12;
            }
            const u32 tmp_14 = static_cast<u32>(
                fieldAt<be<u32>>((reinterpret_cast<u8*>(loop_ptr_8) + 0x4u), 0x0u));
            fieldAt<be<u32>>(ptr_val_13, 0x0u) = tmp_14;
            const u32 ctr_15 = (loop_val_10 - 1u);
            if (ctr_15 != 0u) {
                loop_val_7 = (loop_val_7 + 0x4u);
                loop_ptr_8 = (reinterpret_cast<u8*>(loop_ptr_8) + 0x4u);
                loop_val_9 = (loop_val_9 + 0x1u);
                loop_val_10 = ctr_15;
                continue;
            } else {
                loop_val_7 = (loop_val_7 + 0x4u);
                loop_ptr_8 = (reinterpret_cast<u8*>(loop_ptr_8) + 0x4u);
                loop_val_9 = (loop_val_9 + 0x1u);
                loop_val_10 = ctr_15;
                break;
            }
        }
        if ((loop_val_4 + 0xffffffffu) != 0u) {
            loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x20u);
            loop_val_4 = (loop_val_4 + 0xffffffffu);
            loop_val_5 = (loop_val_5 + 0x1u);
            loop_val_6 = (loop_val_6 + 0x20u);
            continue;
        } else {
            loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x20u);
            loop_val_4 = (loop_val_4 + 0xffffffffu);
            loop_val_5 = (loop_val_5 + 0x1u);
            loop_val_6 = (loop_val_6 + 0x20u);
            break;
        }
    }
    return true;
}

void enter_PriestBossActorNormalMode_028095c8(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x54u));
    fieldAt<be<f32>>(self, 0x84u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0x88u) = static_cast<f32>(0.0f);
    const u32 res_3 = botw::abi::call<u32>(0x02b50c2cu, tmp_1);
    fieldAt<be<u32>>(tmp_2, 0x0u) = res_3;
    auto* ptr_res_4 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x0u));
    fieldAt<be<u32>>(self, 0x6cu) = tmp_5;
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x4u));
    fieldAt<be<u32>>(self, 0x70u) = tmp_6;
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_4, 0x8u));
    fieldAt<be<u32>>(self, 0x7cu) = tmp_6;
    fieldAt<be<u32>>(self, 0x80u) = tmp_7;
    fieldAt<be<u32>>(self, 0x74u) = tmp_7;
    auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x40u));
    fieldAt<be<u32>>(self, 0x78u) = tmp_5;
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_8, 0x0u));
    fieldAt<be<f32>>(self, 0x64u) = static_cast<f32>(ftmp_9);
    fieldAt<be<f32>>(self, 0x60u) = static_cast<f32>(ftmp_9);
    botw::abi::call<void>(0x02807720u, self);
    return;
}
BOTW_EXPORT(0x028c7374, &init_SiteBossShootArrowRoot_028c7374);
BOTW_EXPORT(0x028095c8, &enter_PriestBossActorNormalMode_028095c8);

} // namespace uking::ai
