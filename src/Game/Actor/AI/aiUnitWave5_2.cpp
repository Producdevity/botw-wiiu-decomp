// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

u32 helper_ai_02519818(void* self) {
    return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x98u))) >
              static_cast<f64>(1.1920929e-07f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

void helper_ai_02534254(void* self) {
    fieldAt<u8>(self, 0x34u) =
        static_cast<u8>(((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x78u))) >
                          static_cast<f64>(1.1920929e-07f))
                             ? 1u
                             : 0u));
    return;
}

u32 helper_ai_025758f0(void* self) {
    return ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                 rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u))) > static_cast<f64>(0.0f))
                ? 1u
                : 0u);
}

u32 helper_ai_02631b34(void* self) {
    return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) >
              static_cast<f64>(1.1920929e-07f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_026d6064(void* self) {
    return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x58u))) >
              static_cast<f64>(0.0f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_0276b470(void* self) {
    return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x44u))) >
              static_cast<f64>(1.1920929e-07f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_0276e7e0(void* self) {
    return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x44u))) >
              static_cast<f64>(1.1920929e-07f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_02901a94(void* self) {
    return (((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) >
              static_cast<f64>(0.0f))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_025ede38(void* self) {
    return (((static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x8u))) <
              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x14u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_0265b0a8(void* self) {
    return ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x50u))) >
             static_cast<f64>(1.1920929e-07f))
                ? 1u
                : 0u);
}

u32 helper_ai_02711afc(void* self) {
    return (((static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x8u))) <
              static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x14u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_02754aec(void* self, f32 fparam_1) {
    return (((static_cast<f64>(fparam_1) > static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))
                 ? 1u
                 : 0u) ^
            0x1u);
}

u32 helper_ai_027e23f8(u32 self, void* param_b) {
    return ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x14u))) <
             static_cast<f64>(0.99000001f))
                ? 1u
                : 0u);
}

void helper_ai_02712ca8(u32 self, u32 param_b, u32 param_c) {
    if (static_cast<s32>(param_b) != 11) {
        botw::abi::call<void>(0x026fbbb4u, self, param_b, param_c);
        return;
    } else {
        botw::abi::call<void>(0x02712b64u, self, param_c);
        return;
    }
}
BOTW_EXPORT(0x02519818, &helper_ai_02519818);
BOTW_EXPORT(0x02534254, &helper_ai_02534254);
BOTW_EXPORT(0x025758f0, &helper_ai_025758f0);
BOTW_EXPORT(0x02631b34, &helper_ai_02631b34);
BOTW_EXPORT(0x026d6064, &helper_ai_026d6064);
BOTW_EXPORT(0x0276b470, &helper_ai_0276b470);
BOTW_EXPORT(0x0276e7e0, &helper_ai_0276e7e0);
BOTW_EXPORT(0x02901a94, &helper_ai_02901a94);
BOTW_EXPORT(0x025ede38, &helper_ai_025ede38);
BOTW_EXPORT(0x0265b0a8, &helper_ai_0265b0a8);
BOTW_EXPORT(0x02711afc, &helper_ai_02711afc);
BOTW_EXPORT(0x02754aec, &helper_ai_02754aec);
BOTW_EXPORT(0x027e23f8, &helper_ai_027e23f8);
BOTW_EXPORT(0x02712ca8, &helper_ai_02712ca8);

} // namespace uking::ai
