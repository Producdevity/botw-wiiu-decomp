// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
namespace uking::action {

ksys::act::ai::ActionBase* action_helper_023b65b0(void* param_p0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x1f8);
    detail::writeField<f32>(param_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x208);
    f32 fval_4 = static_cast<f32>(static_cast<f64>(fval_3) * static_cast<f64>(fval_3));
    detail::writeField<f32>(param_p1, 0x4, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x218);
    f32 fval_6 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2), static_cast<f64>(fval_4)));
    f32 fval_7 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5), static_cast<f64>(fval_6)));
    detail::writeField<f32>(param_p1, 0x8, fval_5);
    if (!(!((static_cast<f64>(fval_7) > static_cast<f64>(0.0f))))) {
        f64 dval_8 = (1.0 / std::sqrt(static_cast<f64>(fval_7)));
        f32 fval_9 = static_cast<f32>(dval_8 * dval_8);
        f32 fval_10 = static_cast<f32>(dval_8 * static_cast<f64>(0.5f));
        f32 fval_11 = static_cast<f32>(-std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_7),
                                                 -(static_cast<f64>(3.0f))));
        f32 fval_12 = static_cast<f32>(static_cast<f64>(fval_11) * static_cast<f64>(fval_10));
        f32 fval_13 = detail::readField<f32>(param_p1, 0x8);
        f32 ps0_14 = detail::readField<f32>(param_p1, 0x0);
        f32 ps1_15 = detail::readField<f32>(param_p1, 0x4);
        f32 fval_16 = static_cast<f32>(static_cast<f64>(fval_13) * static_cast<f64>(fval_12));
        f32 ps0_17 = static_cast<f32>(static_cast<f64>(ps0_14) * static_cast<f64>(fval_12));
        f32 ps1_18 = static_cast<f32>(static_cast<f64>(ps1_15) * static_cast<f64>(fval_12));
        detail::writeField<f32>(param_p1, 0x8, fval_16);
        detail::writeField<f32>(param_p1, 0x0, ps0_17);
        detail::writeField<f32>(param_p1, 0x4, ps1_18);
    }
    u32 val_19 = detail::readField<u32>(param_p0, 0x90);
    u8 flag_20 = detail::readField<u8>(detail::globalPtr(val_19), 0x0);
    if (!((static_cast<s32>(static_cast<u32>(flag_20)) == 0))) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    f32 fval_21 = detail::readField<f32>(param_p1, 0x0);
    f32 fval_22 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_23 = (-(fval_21));
    f32 fval_24 = detail::readField<f32>(param_p1, 0x8);
    f32 fval_25 = (-(fval_22));
    f32 fval_26 = (-(fval_24));
    detail::writeField<f32>(param_p1, 0x0, fval_23);
    detail::writeField<f32>(param_p1, 0x4, fval_25);
    detail::writeField<f32>(param_p1, 0x8, fval_26);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x023b65b0, &action_helper_023b65b0);

ksys::act::ai::ActionBase* action_helper_023be0a8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c0becu, 0.0f);
    u32 val_1 = (0x104c0000u + 0xbecu);
    detail::writeGuest<f32>(0x104c0be0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c0be8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c0bdcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c0be4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0c0cu, 0.5f);
    u32 val_2 = (0x104c0000u + 0xc0cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c0be9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c0bfcu, 0.0f);
    u32 val_3 = (0x104c0000u + 0xbfcu);
    detail::writeGuest<f32>(0x104c0c28u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0c38u, 1.0f);
    detail::writeGuest<f32>(0x104c0c60u, 0.0f);
    detail::writeGuest<f32>(0x104c0c5cu, 1.0f);
    detail::writeGuest<f32>(0x104c0c48u, 0.5f);
    detail::writeGuest<u32>(0x104c0bd8u, 0x0u);
    detail::writeGuest<f32>(0x104c0c64u, 0.0f);
    detail::writeGuest<f32>(0x104c0c68u, 0.5f);
    detail::writeGuest<f32>(0x104c0c8cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0xc8cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0c3cu, 1.0f);
    detail::writeGuest<f32>(0x104c0c34u, 1.0f);
    detail::writeGuest<f32>(0x104c0c9cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0xc9cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0c70u, 1.0f);
    detail::writeGuest<f32>(0x104c0c74u, 0.0f);
    detail::writeGuest<f32>(0x104c0c40u, 1.0f);
    detail::writeGuest<f32>(0x104c0c44u, 1.0f);
    detail::writeGuest<f32>(0x104c0c2cu, 1.0f);
    detail::writeGuest<f32>(0x104c0c30u, 1.0f);
    detail::writeGuest<f32>(0x104c0c24u, 0.5f);
    detail::writeGuest<f32>(0x104c0c78u, 1.0f);
    detail::writeGuest<f32>(0x104c0c20u, 0.5f);
    detail::writeGuest<f32>(0x104c0c58u, 1.0f);
    detail::writeGuest<f32>(0x104c0c4cu, 1.0f);
    detail::writeGuest<f32>(0x104c0c54u, 0.0f);
    detail::writeGuest<f32>(0x104c0c6cu, 0.0f);
    detail::writeGuest<f32>(0x104c0c50u, 0.0f);
    detail::writeGuest<f32>(0x104c0c7cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0xc7cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c0cacu, 1.0f);
    u32 val_7 = (0x104c0000u + 0xcacu);
    detail::writeGuest<f32>(0x104c0c1cu, 0.5f);
    detail::writeGuest<f32>(0x104c0cf8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0d04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0d0cu, 0.0f);
    u32 val_8 = (0x104c0000u + 0xd0cu);
    detail::writeGuest<f32>(0x104c0ce8u, 0.5f);
    detail::writeGuest<f32>(0x104c0d24u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c0cdcu, 1.0f);
    detail::writeGuest<f32>(0x104c0ce0u, 0.0f);
    detail::writeGuest<f32>(0x104c0ce4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c0d20u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c0d1cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c0d00u, 1.0f);
    detail::writeGuest<f32>(0x104c0cfcu, 0.0f);
    detail::writeGuest<f32>(0x104c0d08u, 0.5f);
    detail::writeGuest<f32>(0x104c0cc8u, 0.5f);
    detail::writeGuest<f32>(0x104c0cbcu, 1.0f);
    detail::writeGuest<f32>(0x104c0cc0u, 1.0f);
    detail::writeGuest<f32>(0x104c0cc4u, 0.0f);
    detail::writeGuest<f32>(0x104c0cf4u, 1.0f);
    detail::writeGuest<f32>(0x104c0cf0u, 1.0f);
    detail::writeGuest<f32>(0x104c0cecu, 0.0f);
    detail::writeGuest<f32>(0x104c0cd8u, 1.0f);
    detail::writeGuest<f32>(0x104c0cccu, 1.0f);
    detail::writeGuest<f32>(0x104c0cd4u, 1.0f);
    detail::writeGuest<f32>(0x104c0cd0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023be0a8, &action_helper_023be0a8);

ksys::act::ai::ActionBase* action_helper_023bede0(u32 param_u0, void* param_p1) {
    f32 fval_1 = detail::readField<f32>(param_p1, 0x8);
    f32 fval_2 = detail::readField<f32>(param_p1, 0x0);
    f32 fval_3 = static_cast<f32>(static_cast<f64>(fval_1) * static_cast<f64>(fval_1));
    f32 fval_4 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2), static_cast<f64>(fval_3)));
    detail::writeField<f32>(param_p1, 0x4, 0.0f);
    if (!((static_cast<f64>(fval_4) > static_cast<f64>(0.0f)))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    f64 dval_5 = (1.0 / std::sqrt(static_cast<f64>(fval_4)));
    f32 fval_6 = static_cast<f32>(dval_5 * dval_5);
    f32 fval_7 = static_cast<f32>(dval_5 * static_cast<f64>(0.5f));
    f32 fval_8 = static_cast<f32>(
        -std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_4), -(static_cast<f64>(3.0f))));
    f32 fval_9 = static_cast<f32>(static_cast<f64>(fval_8) * static_cast<f64>(fval_7));
    f32 fval_10 = detail::readField<f32>(param_p1, 0x8);
    f32 ps0_11 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_12 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_10) * static_cast<f64>(fval_9));
    f32 ps0_14 = static_cast<f32>(static_cast<f64>(ps0_11) * static_cast<f64>(fval_9));
    f32 ps1_15 = static_cast<f32>(static_cast<f64>(ps1_12) * static_cast<f64>(fval_9));
    detail::writeField<f32>(param_p1, 0x8, fval_13);
    detail::writeField<f32>(param_p1, 0x0, ps0_14);
    detail::writeField<f32>(param_p1, 0x4, ps1_15);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023bede0, &action_helper_023bede0);

ksys::act::ai::ActionBase* action_helper_023bee44() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023bee44, &action_helper_023bee44);

ksys::act::ai::ActionBase* action_helper_023bfddc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c0d78u, 0.0f);
    u32 val_1 = (0x104c0000u + 0xd78u);
    detail::writeGuest<f32>(0x104c0d6cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c0d74u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c0d68u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c0d70u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0d98u, 0.5f);
    u32 val_2 = (0x104c0000u + 0xd98u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c0d75u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c0d88u, 0.0f);
    u32 val_3 = (0x104c0000u + 0xd88u);
    detail::writeGuest<f32>(0x104c0db4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0dc4u, 1.0f);
    detail::writeGuest<f32>(0x104c0decu, 0.0f);
    detail::writeGuest<f32>(0x104c0de8u, 1.0f);
    detail::writeGuest<f32>(0x104c0dd4u, 0.5f);
    detail::writeGuest<u32>(0x104c0d64u, 0x0u);
    detail::writeGuest<f32>(0x104c0df0u, 0.0f);
    detail::writeGuest<f32>(0x104c0df4u, 0.5f);
    detail::writeGuest<f32>(0x104c0e18u, 0.0f);
    u32 val_4 = (0x104c0000u + 0xe18u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0dc8u, 1.0f);
    detail::writeGuest<f32>(0x104c0dc0u, 1.0f);
    detail::writeGuest<f32>(0x104c0e28u, 0.0f);
    u32 val_5 = (0x104c0000u + 0xe28u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0dfcu, 1.0f);
    detail::writeGuest<f32>(0x104c0e00u, 0.0f);
    detail::writeGuest<f32>(0x104c0dccu, 1.0f);
    detail::writeGuest<f32>(0x104c0dd0u, 1.0f);
    detail::writeGuest<f32>(0x104c0db8u, 1.0f);
    detail::writeGuest<f32>(0x104c0dbcu, 1.0f);
    detail::writeGuest<f32>(0x104c0db0u, 0.5f);
    detail::writeGuest<f32>(0x104c0e04u, 1.0f);
    detail::writeGuest<f32>(0x104c0dacu, 0.5f);
    detail::writeGuest<f32>(0x104c0de4u, 1.0f);
    detail::writeGuest<f32>(0x104c0dd8u, 1.0f);
    detail::writeGuest<f32>(0x104c0de0u, 0.0f);
    detail::writeGuest<f32>(0x104c0df8u, 0.0f);
    detail::writeGuest<f32>(0x104c0ddcu, 0.0f);
    detail::writeGuest<f32>(0x104c0e08u, 0.0f);
    u32 val_6 = (0x104c0000u + 0xe08u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c0e38u, 1.0f);
    u32 val_7 = (0x104c0000u + 0xe38u);
    detail::writeGuest<f32>(0x104c0da8u, 0.5f);
    detail::writeGuest<f32>(0x104c0e84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0e90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0e98u, 0.0f);
    u32 val_8 = (0x104c0000u + 0xe98u);
    detail::writeGuest<f32>(0x104c0e74u, 0.5f);
    detail::writeGuest<f32>(0x104c0eb0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c0e68u, 1.0f);
    detail::writeGuest<f32>(0x104c0e6cu, 0.0f);
    detail::writeGuest<f32>(0x104c0e70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c0eacu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c0ea8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c0e8cu, 1.0f);
    detail::writeGuest<f32>(0x104c0e88u, 0.0f);
    detail::writeGuest<f32>(0x104c0e94u, 0.5f);
    detail::writeGuest<f32>(0x104c0e54u, 0.5f);
    detail::writeGuest<f32>(0x104c0e48u, 1.0f);
    detail::writeGuest<f32>(0x104c0e4cu, 1.0f);
    detail::writeGuest<f32>(0x104c0e50u, 0.0f);
    detail::writeGuest<f32>(0x104c0e80u, 1.0f);
    detail::writeGuest<f32>(0x104c0e7cu, 1.0f);
    detail::writeGuest<f32>(0x104c0e78u, 0.0f);
    detail::writeGuest<f32>(0x104c0e64u, 1.0f);
    detail::writeGuest<f32>(0x104c0e58u, 1.0f);
    detail::writeGuest<f32>(0x104c0e60u, 1.0f);
    detail::writeGuest<f32>(0x104c0e5cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023bfddc, &action_helper_023bfddc);

ksys::act::ai::ActionBase* action_helper_023c0334(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    if (static_cast<s32>(val_2) == 0) {
        u32 val_3 = (val_1 + 0x1f8u);
        u32 res_4 = botw::abi::call<u32>(0x03c6fe5cu, val_3, param_u1);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_4);
    } else {
        u32 res_5 = botw::abi::call<u32>(0x023c030cu, param_p0, param_u2);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, res_5);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        u32 res_6 =
            botw::abi::call<u32>(0x03985f28u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
        u32 val_8 = static_cast<u32>(static_cast<s32>(res_6) >> 16);
        u32 mval_9 = 0x0u;
        if (!(!((val_8 < val_7)))) {
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_2), 0x24);
            u32 val_11 = (val_8 << 2u);
            u32 val_12 = detail::readGuest<u32>((val_11 + val_10));
            mval_9 = val_12;
        }
        u32 val_13 = detail::readField<u32>(detail::globalPtr(mval_9), 0x0);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x74);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x74);
        u32 val_16 = static_cast<u32>(static_cast<s32>(static_cast<s16>(res_6)));
        u32 res_17 = botw::abi::call<u32>(val_15, val_13, param_u1, val_16);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_17);
    }
}
BOTW_EXPORT(0x023c0334, &action_helper_023c0334);

ksys::act::ai::ActionBase* action_helper_023c13c8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c0ec8u, 0.0f);
    u32 val_1 = (0x104c0000u + 0xec8u);
    detail::writeGuest<f32>(0x104c0ebcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c0ec4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c0eb8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c0ec0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0ee8u, 0.5f);
    u32 val_2 = (0x104c0000u + 0xee8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c0ec5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c0ed8u, 0.0f);
    u32 val_3 = (0x104c0000u + 0xed8u);
    detail::writeGuest<f32>(0x104c0f04u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0f14u, 1.0f);
    detail::writeGuest<f32>(0x104c0f3cu, 0.0f);
    detail::writeGuest<f32>(0x104c0f38u, 1.0f);
    detail::writeGuest<f32>(0x104c0f24u, 0.5f);
    detail::writeGuest<u32>(0x104c0eb4u, 0x0u);
    detail::writeGuest<f32>(0x104c0f40u, 0.0f);
    detail::writeGuest<f32>(0x104c0f44u, 0.5f);
    detail::writeGuest<f32>(0x104c0f68u, 0.0f);
    u32 val_4 = (0x104c0000u + 0xf68u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0f18u, 1.0f);
    detail::writeGuest<f32>(0x104c0f10u, 1.0f);
    detail::writeGuest<f32>(0x104c0f78u, 0.0f);
    u32 val_5 = (0x104c0000u + 0xf78u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0f4cu, 1.0f);
    detail::writeGuest<f32>(0x104c0f50u, 0.0f);
    detail::writeGuest<f32>(0x104c0f1cu, 1.0f);
    detail::writeGuest<f32>(0x104c0f20u, 1.0f);
    detail::writeGuest<f32>(0x104c0f08u, 1.0f);
    detail::writeGuest<f32>(0x104c0f0cu, 1.0f);
    detail::writeGuest<f32>(0x104c0f00u, 0.5f);
    detail::writeGuest<f32>(0x104c0f54u, 1.0f);
    detail::writeGuest<f32>(0x104c0efcu, 0.5f);
    detail::writeGuest<f32>(0x104c0f34u, 1.0f);
    detail::writeGuest<f32>(0x104c0f28u, 1.0f);
    detail::writeGuest<f32>(0x104c0f30u, 0.0f);
    detail::writeGuest<f32>(0x104c0f48u, 0.0f);
    detail::writeGuest<f32>(0x104c0f2cu, 0.0f);
    detail::writeGuest<f32>(0x104c0f58u, 0.0f);
    u32 val_6 = (0x104c0000u + 0xf58u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c0f88u, 1.0f);
    u32 val_7 = (0x104c0000u + 0xf88u);
    detail::writeGuest<f32>(0x104c0ef8u, 0.5f);
    detail::writeGuest<f32>(0x104c0fd4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c0fe0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c0fe8u, 0.0f);
    u32 val_8 = (0x104c0000u + 0xfe8u);
    detail::writeGuest<f32>(0x104c0fc4u, 0.5f);
    detail::writeGuest<f32>(0x104c1000u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c0fb8u, 1.0f);
    detail::writeGuest<f32>(0x104c0fbcu, 0.0f);
    detail::writeGuest<f32>(0x104c0fc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c0ffcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c0ff8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c0fdcu, 1.0f);
    detail::writeGuest<f32>(0x104c0fd8u, 0.0f);
    detail::writeGuest<f32>(0x104c0fe4u, 0.5f);
    detail::writeGuest<f32>(0x104c0fa4u, 0.5f);
    detail::writeGuest<f32>(0x104c0f98u, 1.0f);
    detail::writeGuest<f32>(0x104c0f9cu, 1.0f);
    detail::writeGuest<f32>(0x104c0fa0u, 0.0f);
    detail::writeGuest<f32>(0x104c0fd0u, 1.0f);
    detail::writeGuest<f32>(0x104c0fccu, 1.0f);
    detail::writeGuest<f32>(0x104c0fc8u, 0.0f);
    detail::writeGuest<f32>(0x104c0fb4u, 1.0f);
    detail::writeGuest<f32>(0x104c0fa8u, 1.0f);
    detail::writeGuest<f32>(0x104c0fb0u, 1.0f);
    detail::writeGuest<f32>(0x104c0facu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023c13c8, &action_helper_023c13c8);

ksys::act::ai::ActionBase* action_helper_023c2278(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1018u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1018u);
    detail::writeGuest<f32>(0x104c100cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1014u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c1008u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1010u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1038u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1038u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1015u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1028u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1028u);
    detail::writeGuest<f32>(0x104c1054u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1064u, 1.0f);
    detail::writeGuest<f32>(0x104c108cu, 0.0f);
    detail::writeGuest<f32>(0x104c1088u, 1.0f);
    detail::writeGuest<f32>(0x104c1074u, 0.5f);
    detail::writeGuest<u32>(0x104c1004u, 0x0u);
    detail::writeGuest<f32>(0x104c1090u, 0.0f);
    detail::writeGuest<f32>(0x104c1094u, 0.5f);
    detail::writeGuest<f32>(0x104c10b8u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x10b8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1068u, 1.0f);
    detail::writeGuest<f32>(0x104c1060u, 1.0f);
    detail::writeGuest<f32>(0x104c10c8u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x10c8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c109cu, 1.0f);
    detail::writeGuest<f32>(0x104c10a0u, 0.0f);
    detail::writeGuest<f32>(0x104c106cu, 1.0f);
    detail::writeGuest<f32>(0x104c1070u, 1.0f);
    detail::writeGuest<f32>(0x104c1058u, 1.0f);
    detail::writeGuest<f32>(0x104c105cu, 1.0f);
    detail::writeGuest<f32>(0x104c1050u, 0.5f);
    detail::writeGuest<f32>(0x104c10a4u, 1.0f);
    detail::writeGuest<f32>(0x104c104cu, 0.5f);
    detail::writeGuest<f32>(0x104c1084u, 1.0f);
    detail::writeGuest<f32>(0x104c1078u, 1.0f);
    detail::writeGuest<f32>(0x104c1080u, 0.0f);
    detail::writeGuest<f32>(0x104c1098u, 0.0f);
    detail::writeGuest<f32>(0x104c107cu, 0.0f);
    detail::writeGuest<f32>(0x104c10a8u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x10a8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c10d8u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x10d8u);
    detail::writeGuest<f32>(0x104c1048u, 0.5f);
    detail::writeGuest<f32>(0x104c1124u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1130u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1138u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1138u);
    detail::writeGuest<f32>(0x104c1114u, 0.5f);
    detail::writeGuest<f32>(0x104c1150u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1108u, 1.0f);
    detail::writeGuest<f32>(0x104c110cu, 0.0f);
    detail::writeGuest<f32>(0x104c1110u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c114cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1148u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c112cu, 1.0f);
    detail::writeGuest<f32>(0x104c1128u, 0.0f);
    detail::writeGuest<f32>(0x104c1134u, 0.5f);
    detail::writeGuest<f32>(0x104c10f4u, 0.5f);
    detail::writeGuest<f32>(0x104c10e8u, 1.0f);
    detail::writeGuest<f32>(0x104c10ecu, 1.0f);
    detail::writeGuest<f32>(0x104c10f0u, 0.0f);
    detail::writeGuest<f32>(0x104c1120u, 1.0f);
    detail::writeGuest<f32>(0x104c111cu, 1.0f);
    detail::writeGuest<f32>(0x104c1118u, 0.0f);
    detail::writeGuest<f32>(0x104c1104u, 1.0f);
    detail::writeGuest<f32>(0x104c10f8u, 1.0f);
    detail::writeGuest<f32>(0x104c1100u, 1.0f);
    detail::writeGuest<f32>(0x104c10fcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023c2278, &action_helper_023c2278);

ksys::act::ai::ActionBase* action_helper_023c2fc8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1158u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1154u, 0x0u);
    detail::writeGuest<f32>(0x104c1198u, 0.5f);
    u32 val_1 = (0x104c0000u + 0x1198u);
    detail::writeGuest<u32>(0x104c1160u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1168u, 0.0f);
    u32 val_2 = (0x104c0000u + 0x1168u);
    detail::writeGuest<f32>(0x104c115cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c11b4u, 1.0f);
    detail::writeGuest<f32>(0x104c11a8u, 1.0f);
    detail::writeGuest<f32>(0x104c11d0u, 0.0f);
    detail::writeGuest<f32>(0x104c11ccu, 0.0f);
    detail::writeGuest<f32>(0x104c1180u, 0.0f);
    detail::writeGuest<f32>(0x104c11c0u, 1.0f);
    detail::writeGuest<f32>(0x104c11c8u, 1.0f);
    detail::writeGuest<f32>(0x104c11bcu, 1.0f);
    detail::writeGuest<f32>(0x104c117cu, 0.0f);
    detail::writeGuest<f32>(0x104c11b8u, 1.0f);
    detail::writeGuest<u8>(0x104c1165u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c11b0u, 1.0f);
    detail::writeGuest<f32>(0x104c11acu, 1.0f);
    detail::writeGuest<f32>(0x104c1178u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104c1164u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1194u, 1.0f);
    detail::writeGuest<f32>(0x104c1190u, 0.5f);
    detail::writeGuest<f32>(0x104c118cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c11d8u, 1.0f);
    u32 val_3 = (0x104c0000u + 0x11d8u);
    detail::writeGuest<f32>(0x104c1188u, 0.5f);
    detail::writeGuest<f32>(0x104c11c4u, 0.5f);
    detail::writeGuest<f32>(0x104c1184u, 0.5f);
    detail::writeGuest<f32>(0x104c1214u, 1.0f);
    detail::writeGuest<f32>(0x104c11e8u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x11e8u);
    detail::writeGuest<f32>(0x104c1234u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1248u, 1.0f);
    u32 val_5 = (0x104c0000u + 0x1248u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c11d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1204u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c11f8u, 0.0f);
    detail::writeGuest<f32>(0x104c1270u, 1.0f);
    detail::writeGuest<f32>(0x104c126cu, 1.0f);
    detail::writeGuest<f32>(0x104c1268u, 0.0f);
    detail::writeGuest<f32>(0x104c1278u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1278u);
    detail::writeGuest<f32>(0x104c1230u, 0.0f);
    detail::writeGuest<f32>(0x104c11fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c1200u, 0.0f);
    detail::writeGuest<f32>(0x104c1224u, 0.5f);
    detail::writeGuest<f32>(0x104c122cu, 1.0f);
    detail::writeGuest<f32>(0x104c1290u, 0.0f);
    detail::writeGuest<f32>(0x104c1228u, 1.0f);
    detail::writeGuest<f32>(0x104c1208u, 0.0f);
    detail::writeGuest<f32>(0x104c120cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1240u, 0.0f);
    detail::writeGuest<f32>(0x104c123cu, 1.0f);
    detail::writeGuest<f32>(0x104c1238u, 1.0f);
    detail::writeGuest<f32>(0x104c1244u, 0.5f);
    detail::writeGuest<f32>(0x104c1210u, 1.0f);
    detail::writeGuest<f32>(0x104c128cu, 0.0f);
    detail::writeGuest<f32>(0x104c1288u, 0.0f);
    detail::writeGuest<f32>(0x104c1218u, 0.0f);
    detail::writeGuest<f32>(0x104c1220u, 1.0f);
    detail::writeGuest<f32>(0x104c1294u, 0.0f);
    detail::writeGuest<f32>(0x104c1264u, 0.5f);
    detail::writeGuest<f32>(0x104c1298u, 3.4028235e+38f);
    u32 val_7 = (0x104c0000u + 0x1298u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c121cu, 0.0f);
    detail::writeGuest<f32>(0x104c1260u, 1.0f);
    detail::writeGuest<f32>(0x104c125cu, 0.0f);
    detail::writeGuest<f32>(0x104c1258u, 1.0f);
    detail::writeGuest<f32>(0x104c1274u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023c2fc8, &action_helper_023c2fc8);

ksys::act::ai::ActionBase* action_helper_023c3560(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c12b8u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x12b8u);
    detail::writeGuest<f32>(0x104c12acu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c12b4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c12a8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c12b0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c12d8u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x12d8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c12b5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c12c8u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x12c8u);
    detail::writeGuest<f32>(0x104c12f4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1304u, 1.0f);
    detail::writeGuest<f32>(0x104c132cu, 0.0f);
    detail::writeGuest<f32>(0x104c1328u, 1.0f);
    detail::writeGuest<f32>(0x104c1314u, 0.5f);
    detail::writeGuest<u32>(0x104c12a4u, 0x0u);
    detail::writeGuest<f32>(0x104c1330u, 0.0f);
    detail::writeGuest<f32>(0x104c1334u, 0.5f);
    detail::writeGuest<f32>(0x104c1358u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x1358u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1308u, 1.0f);
    detail::writeGuest<f32>(0x104c1300u, 1.0f);
    detail::writeGuest<f32>(0x104c1368u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x1368u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c133cu, 1.0f);
    detail::writeGuest<f32>(0x104c1340u, 0.0f);
    detail::writeGuest<f32>(0x104c130cu, 1.0f);
    detail::writeGuest<f32>(0x104c1310u, 1.0f);
    detail::writeGuest<f32>(0x104c12f8u, 1.0f);
    detail::writeGuest<f32>(0x104c12fcu, 1.0f);
    detail::writeGuest<f32>(0x104c12f0u, 0.5f);
    detail::writeGuest<f32>(0x104c1344u, 1.0f);
    detail::writeGuest<f32>(0x104c12ecu, 0.5f);
    detail::writeGuest<f32>(0x104c1324u, 1.0f);
    detail::writeGuest<f32>(0x104c1318u, 1.0f);
    detail::writeGuest<f32>(0x104c1320u, 0.0f);
    detail::writeGuest<f32>(0x104c1338u, 0.0f);
    detail::writeGuest<f32>(0x104c131cu, 0.0f);
    detail::writeGuest<f32>(0x104c1348u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1348u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1378u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x1378u);
    detail::writeGuest<f32>(0x104c12e8u, 0.5f);
    detail::writeGuest<f32>(0x104c13c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c13d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c13d8u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x13d8u);
    detail::writeGuest<f32>(0x104c13b4u, 0.5f);
    detail::writeGuest<f32>(0x104c13f0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c13a8u, 1.0f);
    detail::writeGuest<f32>(0x104c13acu, 0.0f);
    detail::writeGuest<f32>(0x104c13b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c13ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c13e8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c13ccu, 1.0f);
    detail::writeGuest<f32>(0x104c13c8u, 0.0f);
    detail::writeGuest<f32>(0x104c13d4u, 0.5f);
    detail::writeGuest<f32>(0x104c1394u, 0.5f);
    detail::writeGuest<f32>(0x104c1388u, 1.0f);
    detail::writeGuest<f32>(0x104c138cu, 1.0f);
    detail::writeGuest<f32>(0x104c1390u, 0.0f);
    detail::writeGuest<f32>(0x104c13c0u, 1.0f);
    detail::writeGuest<f32>(0x104c13bcu, 1.0f);
    detail::writeGuest<f32>(0x104c13b8u, 0.0f);
    detail::writeGuest<f32>(0x104c13a4u, 1.0f);
    detail::writeGuest<f32>(0x104c1398u, 1.0f);
    detail::writeGuest<f32>(0x104c13a0u, 1.0f);
    detail::writeGuest<f32>(0x104c139cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023c3560, &action_helper_023c3560);

ksys::act::ai::ActionBase* action_helper_023c4110(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1408u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1408u);
    detail::writeGuest<f32>(0x104c13fcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1404u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c13f8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1400u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1428u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1428u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1405u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1418u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1418u);
    detail::writeGuest<f32>(0x104c1444u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1454u, 1.0f);
    detail::writeGuest<f32>(0x104c147cu, 0.0f);
    detail::writeGuest<f32>(0x104c1478u, 1.0f);
    detail::writeGuest<f32>(0x104c1464u, 0.5f);
    detail::writeGuest<u32>(0x104c13f4u, 0x0u);
    detail::writeGuest<f32>(0x104c1480u, 0.0f);
    detail::writeGuest<f32>(0x104c1484u, 0.5f);
    detail::writeGuest<f32>(0x104c14a8u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x14a8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1458u, 1.0f);
    detail::writeGuest<f32>(0x104c1450u, 1.0f);
    detail::writeGuest<f32>(0x104c14b8u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x14b8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c148cu, 1.0f);
    detail::writeGuest<f32>(0x104c1490u, 0.0f);
    detail::writeGuest<f32>(0x104c145cu, 1.0f);
    detail::writeGuest<f32>(0x104c1460u, 1.0f);
    detail::writeGuest<f32>(0x104c1448u, 1.0f);
    detail::writeGuest<f32>(0x104c144cu, 1.0f);
    detail::writeGuest<f32>(0x104c1440u, 0.5f);
    detail::writeGuest<f32>(0x104c1494u, 1.0f);
    detail::writeGuest<f32>(0x104c143cu, 0.5f);
    detail::writeGuest<f32>(0x104c1474u, 1.0f);
    detail::writeGuest<f32>(0x104c1468u, 1.0f);
    detail::writeGuest<f32>(0x104c1470u, 0.0f);
    detail::writeGuest<f32>(0x104c1488u, 0.0f);
    detail::writeGuest<f32>(0x104c146cu, 0.0f);
    detail::writeGuest<f32>(0x104c1498u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1498u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c14c8u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x14c8u);
    detail::writeGuest<f32>(0x104c1438u, 0.5f);
    detail::writeGuest<f32>(0x104c1514u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1520u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1528u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1528u);
    detail::writeGuest<f32>(0x104c1504u, 0.5f);
    detail::writeGuest<f32>(0x104c1540u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c14f8u, 1.0f);
    detail::writeGuest<f32>(0x104c14fcu, 0.0f);
    detail::writeGuest<f32>(0x104c1500u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c153cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1538u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c151cu, 1.0f);
    detail::writeGuest<f32>(0x104c1518u, 0.0f);
    detail::writeGuest<f32>(0x104c1524u, 0.5f);
    detail::writeGuest<f32>(0x104c14e4u, 0.5f);
    detail::writeGuest<f32>(0x104c14d8u, 1.0f);
    detail::writeGuest<f32>(0x104c14dcu, 1.0f);
    detail::writeGuest<f32>(0x104c14e0u, 0.0f);
    detail::writeGuest<f32>(0x104c1510u, 1.0f);
    detail::writeGuest<f32>(0x104c150cu, 1.0f);
    detail::writeGuest<f32>(0x104c1508u, 0.0f);
    detail::writeGuest<f32>(0x104c14f4u, 1.0f);
    detail::writeGuest<f32>(0x104c14e8u, 1.0f);
    detail::writeGuest<f32>(0x104c14f0u, 1.0f);
    detail::writeGuest<f32>(0x104c14ecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023c4110, &action_helper_023c4110);

ksys::act::ai::ActionBase* action_helper_023c61d0(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1568u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1568u);
    detail::writeGuest<f32>(0x104c155cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1564u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c1558u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1560u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1588u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1588u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1565u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c15a4u, 0.5f);
    detail::writeGuest<f32>(0x104c1578u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1578u);
    detail::writeGuest<f32>(0x104c15b4u, 1.0f);
    detail::writeGuest<f32>(0x104c15dcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c15c4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c15d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c1544u, 0x0u);
    detail::writeGuest<f32>(0x104c15b8u, 1.0f);
    detail::writeGuest<f32>(0x104c15f8u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x15f8u);
    detail::writeGuest<f32>(0x104c15ecu, 1.0f);
    detail::writeGuest<f32>(0x104c15f0u, 0.0f);
    detail::writeGuest<f32>(0x104c15f4u, 1.0f);
    detail::writeGuest<f32>(0x104c15e0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1608u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x1608u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c15bcu, 1.0f);
    detail::writeGuest<f32>(0x104c15c0u, 1.0f);
    detail::writeGuest<f32>(0x104c1618u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1618u);
    detail::writeGuest<f32>(0x104c15b0u, 1.0f);
    detail::writeGuest<f32>(0x104c15e4u, 0.5f);
    detail::writeGuest<f32>(0x104c15a8u, 1.0f);
    detail::writeGuest<f32>(0x104c15acu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c15e8u, 0.0f);
    detail::writeGuest<f32>(0x104c15a0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c15d4u, 1.0f);
    detail::writeGuest<f32>(0x104c1628u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x1628u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c159cu, 0.5f);
    detail::writeGuest<f32>(0x104c15c8u, 1.0f);
    detail::writeGuest<f32>(0x104c15d0u, 0.0f);
    detail::writeGuest<f32>(0x104c15ccu, 0.0f);
    detail::writeGuest<f32>(0x104c1644u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c1674u, 1.0f);
    detail::writeGuest<f32>(0x104c1598u, 0.5f);
    detail::writeGuest<f32>(0x104c1664u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1688u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1688u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c1654u, 1.0f);
    detail::writeGuest<f32>(0x104c1680u, 1.0f);
    detail::writeGuest<u32>(0x104c1550u, 0x0u);
    detail::writeGuest<f32>(0x104c16a0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c154cu, 0x0u);
    detail::writeGuest<f32>(0x104c169cu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c1548u, 0x0u);
    detail::writeGuest<f32>(0x104c1670u, 1.0f);
    detail::writeGuest<f32>(0x104c167cu, 1.0f);
    detail::writeGuest<f32>(0x104c1684u, 0.5f);
    detail::writeGuest<f32>(0x104c1650u, 1.0f);
    detail::writeGuest<f32>(0x104c164cu, 0.0f);
    detail::writeGuest<f32>(0x104c1658u, 1.0f);
    detail::writeGuest<f32>(0x104c165cu, 0.0f);
    detail::writeGuest<f32>(0x104c1660u, 1.0f);
    detail::writeGuest<f32>(0x104c166cu, 1.0f);
    detail::writeGuest<f32>(0x104c1668u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c1638u, 1.0f);
    detail::writeGuest<f32>(0x104c163cu, 1.0f);
    detail::writeGuest<f32>(0x104c1640u, 0.0f);
    detail::writeGuest<f32>(0x104c1698u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1678u, 0.0f);
    detail::writeGuest<u32>(0x104c1554u, 0x0u);
    detail::writeGuest<f32>(0x104c1648u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023c61d0, &action_helper_023c61d0);

ksys::act::ai::ActionBase* action_helper_023c6910() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x2u);
}
BOTW_EXPORT(0x023c6910, &action_helper_023c6910);

ksys::act::ai::ActionBase* action_helper_023c8000(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c16c8u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x16c8u);
    detail::writeGuest<f32>(0x104c16bcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c16c4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c16b8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c16c0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c16e8u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x16e8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c16c5u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c1704u, 0.5f);
    detail::writeGuest<f32>(0x104c16d8u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x16d8u);
    detail::writeGuest<f32>(0x104c1714u, 1.0f);
    detail::writeGuest<f32>(0x104c173cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c1724u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1738u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c16a4u, 0x0u);
    detail::writeGuest<f32>(0x104c1718u, 1.0f);
    detail::writeGuest<f32>(0x104c1758u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x1758u);
    detail::writeGuest<f32>(0x104c174cu, 1.0f);
    detail::writeGuest<f32>(0x104c1750u, 0.0f);
    detail::writeGuest<f32>(0x104c1754u, 1.0f);
    detail::writeGuest<f32>(0x104c1740u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1768u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x1768u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c171cu, 1.0f);
    detail::writeGuest<f32>(0x104c1720u, 1.0f);
    detail::writeGuest<f32>(0x104c1778u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1778u);
    detail::writeGuest<f32>(0x104c1710u, 1.0f);
    detail::writeGuest<f32>(0x104c1744u, 0.5f);
    detail::writeGuest<f32>(0x104c1708u, 1.0f);
    detail::writeGuest<f32>(0x104c170cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1748u, 0.0f);
    detail::writeGuest<f32>(0x104c1700u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1734u, 1.0f);
    detail::writeGuest<f32>(0x104c1788u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x1788u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c16fcu, 0.5f);
    detail::writeGuest<f32>(0x104c1728u, 1.0f);
    detail::writeGuest<f32>(0x104c1730u, 0.0f);
    detail::writeGuest<f32>(0x104c172cu, 0.0f);
    detail::writeGuest<f32>(0x104c17a4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c17d4u, 1.0f);
    detail::writeGuest<f32>(0x104c16f8u, 0.5f);
    detail::writeGuest<f32>(0x104c17c4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c17e8u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x17e8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c17b4u, 1.0f);
    detail::writeGuest<f32>(0x104c17e0u, 1.0f);
    detail::writeGuest<u32>(0x104c16b0u, 0x0u);
    detail::writeGuest<f32>(0x104c1800u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c16acu, 0x0u);
    detail::writeGuest<f32>(0x104c17fcu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c16a8u, 0x0u);
    detail::writeGuest<f32>(0x104c17d0u, 1.0f);
    detail::writeGuest<f32>(0x104c17dcu, 1.0f);
    detail::writeGuest<f32>(0x104c17e4u, 0.5f);
    detail::writeGuest<f32>(0x104c17b0u, 1.0f);
    detail::writeGuest<f32>(0x104c17acu, 0.0f);
    detail::writeGuest<f32>(0x104c17b8u, 1.0f);
    detail::writeGuest<f32>(0x104c17bcu, 0.0f);
    detail::writeGuest<f32>(0x104c17c0u, 1.0f);
    detail::writeGuest<f32>(0x104c17ccu, 1.0f);
    detail::writeGuest<f32>(0x104c17c8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c1798u, 1.0f);
    detail::writeGuest<f32>(0x104c179cu, 1.0f);
    detail::writeGuest<f32>(0x104c17a0u, 0.0f);
    detail::writeGuest<f32>(0x104c17f8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c17d8u, 0.0f);
    detail::writeGuest<u32>(0x104c16b4u, 0x0u);
    detail::writeGuest<f32>(0x104c17a8u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023c8000, &action_helper_023c8000);

ksys::act::ai::ActionBase* action_helper_023c8574() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x100u);
}
BOTW_EXPORT(0x023c8574, &action_helper_023c8574);

ksys::act::ai::ActionBase* action_helper_023c8f5c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1818u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1818u);
    detail::writeGuest<f32>(0x104c180cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1814u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c1808u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1810u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1838u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1838u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1815u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1828u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1828u);
    detail::writeGuest<f32>(0x104c1854u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1864u, 1.0f);
    detail::writeGuest<f32>(0x104c188cu, 0.0f);
    detail::writeGuest<f32>(0x104c1888u, 1.0f);
    detail::writeGuest<f32>(0x104c1874u, 0.5f);
    detail::writeGuest<u32>(0x104c1804u, 0x0u);
    detail::writeGuest<f32>(0x104c1890u, 0.0f);
    detail::writeGuest<f32>(0x104c1894u, 0.5f);
    detail::writeGuest<f32>(0x104c18b8u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x18b8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1868u, 1.0f);
    detail::writeGuest<f32>(0x104c1860u, 1.0f);
    detail::writeGuest<f32>(0x104c18c8u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x18c8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c189cu, 1.0f);
    detail::writeGuest<f32>(0x104c18a0u, 0.0f);
    detail::writeGuest<f32>(0x104c186cu, 1.0f);
    detail::writeGuest<f32>(0x104c1870u, 1.0f);
    detail::writeGuest<f32>(0x104c1858u, 1.0f);
    detail::writeGuest<f32>(0x104c185cu, 1.0f);
    detail::writeGuest<f32>(0x104c1850u, 0.5f);
    detail::writeGuest<f32>(0x104c18a4u, 1.0f);
    detail::writeGuest<f32>(0x104c184cu, 0.5f);
    detail::writeGuest<f32>(0x104c1884u, 1.0f);
    detail::writeGuest<f32>(0x104c1878u, 1.0f);
    detail::writeGuest<f32>(0x104c1880u, 0.0f);
    detail::writeGuest<f32>(0x104c1898u, 0.0f);
    detail::writeGuest<f32>(0x104c187cu, 0.0f);
    detail::writeGuest<f32>(0x104c18a8u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x18a8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c18d8u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x18d8u);
    detail::writeGuest<f32>(0x104c1848u, 0.5f);
    detail::writeGuest<f32>(0x104c1924u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1930u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1938u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1938u);
    detail::writeGuest<f32>(0x104c1914u, 0.5f);
    detail::writeGuest<f32>(0x104c1950u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1908u, 1.0f);
    detail::writeGuest<f32>(0x104c190cu, 0.0f);
    detail::writeGuest<f32>(0x104c1910u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c194cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1948u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c192cu, 1.0f);
    detail::writeGuest<f32>(0x104c1928u, 0.0f);
    detail::writeGuest<f32>(0x104c1934u, 0.5f);
    detail::writeGuest<f32>(0x104c18f4u, 0.5f);
    detail::writeGuest<f32>(0x104c18e8u, 1.0f);
    detail::writeGuest<f32>(0x104c18ecu, 1.0f);
    detail::writeGuest<f32>(0x104c18f0u, 0.0f);
    detail::writeGuest<f32>(0x104c1920u, 1.0f);
    detail::writeGuest<f32>(0x104c191cu, 1.0f);
    detail::writeGuest<f32>(0x104c1918u, 0.0f);
    detail::writeGuest<f32>(0x104c1904u, 1.0f);
    detail::writeGuest<f32>(0x104c18f8u, 1.0f);
    detail::writeGuest<f32>(0x104c1900u, 1.0f);
    detail::writeGuest<f32>(0x104c18fcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023c8f5c, &action_helper_023c8f5c);

ksys::act::ai::ActionBase* action_helper_023c9bc4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1968u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1968u);
    detail::writeGuest<f32>(0x104c195cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1964u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c1958u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1960u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1988u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1988u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1965u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1978u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1978u);
    detail::writeGuest<f32>(0x104c19a4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c19b4u, 1.0f);
    detail::writeGuest<f32>(0x104c19dcu, 0.0f);
    detail::writeGuest<f32>(0x104c19d8u, 1.0f);
    detail::writeGuest<f32>(0x104c19c4u, 0.5f);
    detail::writeGuest<u32>(0x104c1954u, 0x0u);
    detail::writeGuest<f32>(0x104c19e0u, 0.0f);
    detail::writeGuest<f32>(0x104c19e4u, 0.5f);
    detail::writeGuest<f32>(0x104c1a08u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x1a08u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c19b8u, 1.0f);
    detail::writeGuest<f32>(0x104c19b0u, 1.0f);
    detail::writeGuest<f32>(0x104c1a18u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x1a18u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c19ecu, 1.0f);
    detail::writeGuest<f32>(0x104c19f0u, 0.0f);
    detail::writeGuest<f32>(0x104c19bcu, 1.0f);
    detail::writeGuest<f32>(0x104c19c0u, 1.0f);
    detail::writeGuest<f32>(0x104c19a8u, 1.0f);
    detail::writeGuest<f32>(0x104c19acu, 1.0f);
    detail::writeGuest<f32>(0x104c19a0u, 0.5f);
    detail::writeGuest<f32>(0x104c19f4u, 1.0f);
    detail::writeGuest<f32>(0x104c199cu, 0.5f);
    detail::writeGuest<f32>(0x104c19d4u, 1.0f);
    detail::writeGuest<f32>(0x104c19c8u, 1.0f);
    detail::writeGuest<f32>(0x104c19d0u, 0.0f);
    detail::writeGuest<f32>(0x104c19e8u, 0.0f);
    detail::writeGuest<f32>(0x104c19ccu, 0.0f);
    detail::writeGuest<f32>(0x104c19f8u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x19f8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1a28u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x1a28u);
    detail::writeGuest<f32>(0x104c1998u, 0.5f);
    detail::writeGuest<f32>(0x104c1a74u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1a80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1a88u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1a88u);
    detail::writeGuest<f32>(0x104c1a64u, 0.5f);
    detail::writeGuest<f32>(0x104c1aa0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1a58u, 1.0f);
    detail::writeGuest<f32>(0x104c1a5cu, 0.0f);
    detail::writeGuest<f32>(0x104c1a60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c1a9cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1a98u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c1a7cu, 1.0f);
    detail::writeGuest<f32>(0x104c1a78u, 0.0f);
    detail::writeGuest<f32>(0x104c1a84u, 0.5f);
    detail::writeGuest<f32>(0x104c1a44u, 0.5f);
    detail::writeGuest<f32>(0x104c1a38u, 1.0f);
    detail::writeGuest<f32>(0x104c1a3cu, 1.0f);
    detail::writeGuest<f32>(0x104c1a40u, 0.0f);
    detail::writeGuest<f32>(0x104c1a70u, 1.0f);
    detail::writeGuest<f32>(0x104c1a6cu, 1.0f);
    detail::writeGuest<f32>(0x104c1a68u, 0.0f);
    detail::writeGuest<f32>(0x104c1a54u, 1.0f);
    detail::writeGuest<f32>(0x104c1a48u, 1.0f);
    detail::writeGuest<f32>(0x104c1a50u, 1.0f);
    detail::writeGuest<f32>(0x104c1a4cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023c9bc4, &action_helper_023c9bc4);

ksys::act::ai::ActionBase* action_helper_023ca328() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x022d9a58u);
}
BOTW_EXPORT(0x023ca328, &action_helper_023ca328);

ksys::act::ai::ActionBase* action_helper_023ca32c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1ab8u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1ab8u);
    detail::writeGuest<f32>(0x104c1aacu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1ab4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c1aa8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1ab0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1ad8u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1ad8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1ab5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1ac8u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1ac8u);
    detail::writeGuest<f32>(0x104c1af4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1b04u, 1.0f);
    detail::writeGuest<f32>(0x104c1b2cu, 0.0f);
    detail::writeGuest<f32>(0x104c1b28u, 1.0f);
    detail::writeGuest<f32>(0x104c1b14u, 0.5f);
    detail::writeGuest<u32>(0x104c1aa4u, 0x0u);
    detail::writeGuest<f32>(0x104c1b30u, 0.0f);
    detail::writeGuest<f32>(0x104c1b34u, 0.5f);
    detail::writeGuest<f32>(0x104c1b58u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x1b58u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1b08u, 1.0f);
    detail::writeGuest<f32>(0x104c1b00u, 1.0f);
    detail::writeGuest<f32>(0x104c1b68u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x1b68u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1b3cu, 1.0f);
    detail::writeGuest<f32>(0x104c1b40u, 0.0f);
    detail::writeGuest<f32>(0x104c1b0cu, 1.0f);
    detail::writeGuest<f32>(0x104c1b10u, 1.0f);
    detail::writeGuest<f32>(0x104c1af8u, 1.0f);
    detail::writeGuest<f32>(0x104c1afcu, 1.0f);
    detail::writeGuest<f32>(0x104c1af0u, 0.5f);
    detail::writeGuest<f32>(0x104c1b44u, 1.0f);
    detail::writeGuest<f32>(0x104c1aecu, 0.5f);
    detail::writeGuest<f32>(0x104c1b24u, 1.0f);
    detail::writeGuest<f32>(0x104c1b18u, 1.0f);
    detail::writeGuest<f32>(0x104c1b20u, 0.0f);
    detail::writeGuest<f32>(0x104c1b38u, 0.0f);
    detail::writeGuest<f32>(0x104c1b1cu, 0.0f);
    detail::writeGuest<f32>(0x104c1b48u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1b48u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1b78u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x1b78u);
    detail::writeGuest<f32>(0x104c1ae8u, 0.5f);
    detail::writeGuest<f32>(0x104c1bc4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1bd0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1bd8u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1bd8u);
    detail::writeGuest<f32>(0x104c1bb4u, 0.5f);
    detail::writeGuest<f32>(0x104c1bf0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1ba8u, 1.0f);
    detail::writeGuest<f32>(0x104c1bacu, 0.0f);
    detail::writeGuest<f32>(0x104c1bb0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c1becu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1be8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c1bccu, 1.0f);
    detail::writeGuest<f32>(0x104c1bc8u, 0.0f);
    detail::writeGuest<f32>(0x104c1bd4u, 0.5f);
    detail::writeGuest<f32>(0x104c1b94u, 0.5f);
    detail::writeGuest<f32>(0x104c1b88u, 1.0f);
    detail::writeGuest<f32>(0x104c1b8cu, 1.0f);
    detail::writeGuest<f32>(0x104c1b90u, 0.0f);
    detail::writeGuest<f32>(0x104c1bc0u, 1.0f);
    detail::writeGuest<f32>(0x104c1bbcu, 1.0f);
    detail::writeGuest<f32>(0x104c1bb8u, 0.0f);
    detail::writeGuest<f32>(0x104c1ba4u, 1.0f);
    detail::writeGuest<f32>(0x104c1b98u, 1.0f);
    detail::writeGuest<f32>(0x104c1ba0u, 1.0f);
    detail::writeGuest<f32>(0x104c1b9cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023ca32c, &action_helper_023ca32c);

ksys::act::ai::ActionBase* action_helper_023caa00() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x022dadc8u);
}
BOTW_EXPORT(0x023caa00, &action_helper_023caa00);

ksys::act::ai::ActionBase* action_helper_023caa04(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1c08u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1c08u);
    detail::writeGuest<f32>(0x104c1bfcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1c04u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c1bf8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1c00u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1c28u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1c28u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1c05u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1c18u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1c18u);
    detail::writeGuest<f32>(0x104c1c44u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1c54u, 1.0f);
    detail::writeGuest<f32>(0x104c1c7cu, 0.0f);
    detail::writeGuest<f32>(0x104c1c78u, 1.0f);
    detail::writeGuest<f32>(0x104c1c64u, 0.5f);
    detail::writeGuest<u32>(0x104c1bf4u, 0x0u);
    detail::writeGuest<f32>(0x104c1c80u, 0.0f);
    detail::writeGuest<f32>(0x104c1c84u, 0.5f);
    detail::writeGuest<f32>(0x104c1ca8u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x1ca8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1c58u, 1.0f);
    detail::writeGuest<f32>(0x104c1c50u, 1.0f);
    detail::writeGuest<f32>(0x104c1cb8u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x1cb8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1c8cu, 1.0f);
    detail::writeGuest<f32>(0x104c1c90u, 0.0f);
    detail::writeGuest<f32>(0x104c1c5cu, 1.0f);
    detail::writeGuest<f32>(0x104c1c60u, 1.0f);
    detail::writeGuest<f32>(0x104c1c48u, 1.0f);
    detail::writeGuest<f32>(0x104c1c4cu, 1.0f);
    detail::writeGuest<f32>(0x104c1c40u, 0.5f);
    detail::writeGuest<f32>(0x104c1c94u, 1.0f);
    detail::writeGuest<f32>(0x104c1c3cu, 0.5f);
    detail::writeGuest<f32>(0x104c1c74u, 1.0f);
    detail::writeGuest<f32>(0x104c1c68u, 1.0f);
    detail::writeGuest<f32>(0x104c1c70u, 0.0f);
    detail::writeGuest<f32>(0x104c1c88u, 0.0f);
    detail::writeGuest<f32>(0x104c1c6cu, 0.0f);
    detail::writeGuest<f32>(0x104c1c98u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1c98u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1cc8u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x1cc8u);
    detail::writeGuest<f32>(0x104c1c38u, 0.5f);
    detail::writeGuest<f32>(0x104c1d14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1d20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1d28u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1d28u);
    detail::writeGuest<f32>(0x104c1d04u, 0.5f);
    detail::writeGuest<f32>(0x104c1d40u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1cf8u, 1.0f);
    detail::writeGuest<f32>(0x104c1cfcu, 0.0f);
    detail::writeGuest<f32>(0x104c1d00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c1d3cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c1d38u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c1d1cu, 1.0f);
    detail::writeGuest<f32>(0x104c1d18u, 0.0f);
    detail::writeGuest<f32>(0x104c1d24u, 0.5f);
    detail::writeGuest<f32>(0x104c1ce4u, 0.5f);
    detail::writeGuest<f32>(0x104c1cd8u, 1.0f);
    detail::writeGuest<f32>(0x104c1cdcu, 1.0f);
    detail::writeGuest<f32>(0x104c1ce0u, 0.0f);
    detail::writeGuest<f32>(0x104c1d10u, 1.0f);
    detail::writeGuest<f32>(0x104c1d0cu, 1.0f);
    detail::writeGuest<f32>(0x104c1d08u, 0.0f);
    detail::writeGuest<f32>(0x104c1cf4u, 1.0f);
    detail::writeGuest<f32>(0x104c1ce8u, 1.0f);
    detail::writeGuest<f32>(0x104c1cf0u, 1.0f);
    detail::writeGuest<f32>(0x104c1cecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023caa04, &action_helper_023caa04);

ksys::act::ai::ActionBase* action_helper_023cb0f0(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x14, param_u2);
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(detail::guestAddrOf(param_p1)) == 0))) {
        u32 val_2 = detail::readField<u32>(param_p1, 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        if (static_cast<s32>(val_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            if (!((param_u3 < 0x15u))) {
            } else {
            }
        } else {
            u32 val_31 = detail::readField<u32>(param_p1, 0x0);
            u32 res_32 = botw::abi::call<u32>(0x0378d87cu, val_31);
            (void)detail::readField<u8>(param_p1, 0x8);
            u32 val_34 = detail::readField<u32>(param_p1, 0x0);
            u32 val_35 = detail::readField<u32>(param_p1, 0x4);
            u32 res_36 = botw::abi::call<u32>(0x0378d8dcu, val_34, val_35);
            if (!((static_cast<s32>(res_36) == 0))) {
                u32 gval_37 = detail::readGlobal<u32>(0x10485cd8u);
                u32 val_38 = (0x10480000u + 0x5cd8u);
                if (!(!((static_cast<s32>(gval_37) == 0)))) {
                    detail::writeField<u32>(detail::globalPtr(val_38), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10485cdcu, 0x100a2614u);
                }
                u32 val_39 = detail::readField<u32>(detail::globalPtr(res_36), 0xe8);
                (void)detail::readField<u32>(detail::globalPtr(val_39), 0xc);
                u32 res_41 = detail::vcallWithThis<u32>(detail::globalPtr(res_36), 0xe8, 0xc,
                                                        res_36, 0x10485cdcu);
                u32 mval_42 = res_36;
                if (!(!((static_cast<s32>(res_41) == 0)))) {
                    mval_42 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_42);
            }
            if (static_cast<s32>(res_32) == 0) {
                if (!((param_u3 < 0x15u))) {
                } else {
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_32);
                if (param_u3 < 0x15u) {
                } else {
                }
            }
        }
        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_76 = detail::readField<u32>(param_p0, 0x0);
        botw::abi::call<void>(0x03799f3cu, val_76);
        u32 res_78 =
            botw::abi::call<u32>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        mval_1 = res_78;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023cb0f0, &action_helper_023cb0f0);

ksys::act::ai::ActionBase* action_helper_023cb548(void* param_p0, u32 param_u1, void* param_p2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  void* param_p6, void* param_p7, f32 param_f0) {
    (void)param_u4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(param_u1) == 0))) {
        f32 fval_2 = detail::readField<f32>(param_p2, 0x0);
        u32 mval_15 = 0u;
        if (!((param_u3 < 0x15u))) {
            detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x0, fval_2);
            f32 fval_24 = detail::readField<f32>(param_p2, 0x4);
            detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x4, fval_24);
            f32 fval_25 = detail::readField<f32>(param_p2, 0x8);
            detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x8, fval_25);
            u32 mval_38 = 0u;
            if (!((param_u3 < 0x15u))) {
                f32 gfval_47 = detail::readGlobal<f32>(0x10549dd0u);
                u32 val_48 = (0x10550000u + 0xffff9dd0u);
                detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0xc, gfval_47);
                f32 fval_49 = detail::readField<f32>(detail::globalPtr(val_48), 0x4);
                detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x10, fval_49);
                f32 fval_50 = detail::readField<f32>(detail::globalPtr(val_48), 0x8);
                detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x14, fval_50);
                u32 val_51 = detail::readField<u32>(param_p0, 0x3c);
                u32 mval_64 = 0u;
                if (!((param_u3 < 0x15u))) {
                    botw::abi::call<void>(
                        0x0378dc60u, detail::addOffset(detail::addOffset(param_p0, 0x44), 0x18),
                        val_51);
                    u32 val_74 = detail::readField<u32>(param_p0, 0x10);
                    f32 fval_75 = detail::readField<f32>(detail::globalPtr(val_74), 0x0);
                    u32 mval_77 = 0u;
                    if (!((param_u3 < 0x15u))) {
                        f32 fval_78 = static_cast<f32>(static_cast<f64>(fval_75) *
                                                       static_cast<f64>(param_f0));
                        detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x24, fval_78);
                        u32 mval_80 = 0u;
                        if (!((param_u3 < 0x15u))) {
                            mval_80 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        } else {
                            u32 val_81 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_82 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_81);
                            mval_80 = val_82;
                        }
                        mval_77 = mval_80;
                    } else {
                        u32 val_83 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                        f32 fval_84 = static_cast<f32>(static_cast<f64>(fval_75) *
                                                       static_cast<f64>(param_f0));
                        u32 val_85 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_83);
                        detail::writeField<f32>(detail::globalPtr(val_85), 0x24, fval_84);
                        u32 mval_87 = 0u;
                        if (param_u3 < 0x15u) {
                            u32 val_88 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_89 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_88);
                            mval_87 = val_89;
                        } else {
                            mval_87 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        }
                        mval_77 = mval_87;
                    }
                    mval_64 = mval_77;
                } else {
                    u32 val_90 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                    u32 val_91 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_90);
                    u32 val_92 = (val_91 + 0x18u);
                    botw::abi::call<void>(0x0378dc60u, val_92, val_51);
                    u32 val_94 = detail::readField<u32>(param_p0, 0x10);
                    f32 fval_95 = detail::readField<f32>(detail::globalPtr(val_94), 0x0);
                    u32 mval_97 = 0u;
                    if (param_u3 < 0x15u) {
                        u32 val_98 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                        f32 fval_99 = static_cast<f32>(static_cast<f64>(fval_95) *
                                                       static_cast<f64>(param_f0));
                        u32 val_100 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_98);
                        detail::writeField<f32>(detail::globalPtr(val_100), 0x24, fval_99);
                        u32 mval_102 = 0u;
                        if (param_u3 < 0x15u) {
                            u32 val_103 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_104 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_103);
                            mval_102 = val_104;
                        } else {
                            mval_102 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        }
                        mval_97 = mval_102;
                    } else {
                        f32 fval_105 = static_cast<f32>(static_cast<f64>(fval_95) *
                                                        static_cast<f64>(param_f0));
                        detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x24, fval_105);
                        u32 mval_107 = 0u;
                        if (!((param_u3 < 0x15u))) {
                            mval_107 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        } else {
                            u32 val_108 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_109 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_108);
                            mval_107 = val_109;
                        }
                        mval_97 = mval_107;
                    }
                    mval_64 = mval_97;
                }
                mval_38 = mval_64;
            } else {
                u32 val_110 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                f32 gfval_111 = detail::readGlobal<f32>(0x10549dd0u);
                u32 val_112 = (0x10550000u + 0xffff9dd0u);
                u32 val_113 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_110);
                detail::writeField<f32>(detail::globalPtr(val_113), 0xc, gfval_111);
                f32 fval_114 = detail::readField<f32>(detail::globalPtr(val_112), 0x4);
                detail::writeField<f32>(detail::globalPtr(val_113), 0x10, fval_114);
                f32 fval_115 = detail::readField<f32>(detail::globalPtr(val_112), 0x8);
                detail::writeField<f32>(detail::globalPtr(val_113), 0x14, fval_115);
                u32 val_116 = detail::readField<u32>(param_p0, 0x3c);
                u32 mval_129 = 0u;
                if (param_u3 < 0x15u) {
                    u32 val_138 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                    u32 val_139 =
                        (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_138);
                    u32 val_140 = (val_139 + 0x18u);
                    botw::abi::call<void>(0x0378dc60u, val_140, val_116);
                    u32 val_142 = detail::readField<u32>(param_p0, 0x10);
                    f32 fval_143 = detail::readField<f32>(detail::globalPtr(val_142), 0x0);
                    u32 mval_145 = 0u;
                    if (param_u3 < 0x15u) {
                        u32 val_146 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                        f32 fval_147 = static_cast<f32>(static_cast<f64>(fval_143) *
                                                        static_cast<f64>(param_f0));
                        u32 val_148 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_146);
                        detail::writeField<f32>(detail::globalPtr(val_148), 0x24, fval_147);
                        u32 mval_150 = 0u;
                        if (param_u3 < 0x15u) {
                            u32 val_151 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_152 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_151);
                            mval_150 = val_152;
                        } else {
                            mval_150 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        }
                        mval_145 = mval_150;
                    } else {
                        f32 fval_153 = static_cast<f32>(static_cast<f64>(fval_143) *
                                                        static_cast<f64>(param_f0));
                        detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x24, fval_153);
                        u32 mval_155 = 0u;
                        if (!((param_u3 < 0x15u))) {
                            mval_155 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        } else {
                            u32 val_156 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_157 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_156);
                            mval_155 = val_157;
                        }
                        mval_145 = mval_155;
                    }
                    mval_129 = mval_145;
                } else {
                    botw::abi::call<void>(
                        0x0378dc60u, detail::addOffset(detail::addOffset(param_p0, 0x44), 0x18),
                        val_116);
                    u32 val_159 = detail::readField<u32>(param_p0, 0x10);
                    f32 fval_160 = detail::readField<f32>(detail::globalPtr(val_159), 0x0);
                    u32 mval_162 = 0u;
                    if (!((param_u3 < 0x15u))) {
                        f32 fval_163 = static_cast<f32>(static_cast<f64>(fval_160) *
                                                        static_cast<f64>(param_f0));
                        detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x24, fval_163);
                        u32 mval_165 = 0u;
                        if (!((param_u3 < 0x15u))) {
                            mval_165 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        } else {
                            u32 val_166 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_167 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_166);
                            mval_165 = val_167;
                        }
                        mval_162 = mval_165;
                    } else {
                        u32 val_168 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                        f32 fval_169 = static_cast<f32>(static_cast<f64>(fval_160) *
                                                        static_cast<f64>(param_f0));
                        u32 val_170 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_168);
                        detail::writeField<f32>(detail::globalPtr(val_170), 0x24, fval_169);
                        u32 mval_172 = 0u;
                        if (param_u3 < 0x15u) {
                            u32 val_173 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_174 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_173);
                            mval_172 = val_174;
                        } else {
                            mval_172 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        }
                        mval_162 = mval_172;
                    }
                    mval_129 = mval_162;
                }
                mval_38 = mval_129;
            }
            mval_15 = mval_38;
        } else {
            u32 val_175 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
            detail::writeGuest<f32>(
                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_175), fval_2);
            f32 fval_176 = detail::readField<f32>(param_p2, 0x4);
            u32 val_177 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_175);
            detail::writeField<f32>(detail::globalPtr(val_177), 0x4, fval_176);
            f32 fval_178 = detail::readField<f32>(param_p2, 0x8);
            detail::writeField<f32>(detail::globalPtr(val_177), 0x8, fval_178);
            u32 mval_191 = 0u;
            if (param_u3 < 0x15u) {
                u32 val_200 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                f32 gfval_201 = detail::readGlobal<f32>(0x10549dd0u);
                u32 val_202 = (0x10550000u + 0xffff9dd0u);
                u32 val_203 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_200);
                detail::writeField<f32>(detail::globalPtr(val_203), 0xc, gfval_201);
                f32 fval_204 = detail::readField<f32>(detail::globalPtr(val_202), 0x4);
                detail::writeField<f32>(detail::globalPtr(val_203), 0x10, fval_204);
                f32 fval_205 = detail::readField<f32>(detail::globalPtr(val_202), 0x8);
                detail::writeField<f32>(detail::globalPtr(val_203), 0x14, fval_205);
                u32 val_206 = detail::readField<u32>(param_p0, 0x3c);
                u32 mval_219 = 0u;
                if (param_u3 < 0x15u) {
                    u32 val_228 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                    u32 val_229 =
                        (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_228);
                    u32 val_230 = (val_229 + 0x18u);
                    botw::abi::call<void>(0x0378dc60u, val_230, val_206);
                    u32 val_232 = detail::readField<u32>(param_p0, 0x10);
                    f32 fval_233 = detail::readField<f32>(detail::globalPtr(val_232), 0x0);
                    u32 mval_235 = 0u;
                    if (param_u3 < 0x15u) {
                        u32 val_236 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                        f32 fval_237 = static_cast<f32>(static_cast<f64>(fval_233) *
                                                        static_cast<f64>(param_f0));
                        u32 val_238 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_236);
                        detail::writeField<f32>(detail::globalPtr(val_238), 0x24, fval_237);
                        u32 mval_240 = 0u;
                        if (param_u3 < 0x15u) {
                            u32 val_241 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_242 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_241);
                            mval_240 = val_242;
                        } else {
                            mval_240 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        }
                        mval_235 = mval_240;
                    } else {
                        f32 fval_243 = static_cast<f32>(static_cast<f64>(fval_233) *
                                                        static_cast<f64>(param_f0));
                        detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x24, fval_243);
                        u32 mval_245 = 0u;
                        if (!((param_u3 < 0x15u))) {
                            mval_245 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        } else {
                            u32 val_246 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_247 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_246);
                            mval_245 = val_247;
                        }
                        mval_235 = mval_245;
                    }
                    mval_219 = mval_235;
                } else {
                    botw::abi::call<void>(
                        0x0378dc60u, detail::addOffset(detail::addOffset(param_p0, 0x44), 0x18),
                        val_206);
                    u32 val_249 = detail::readField<u32>(param_p0, 0x10);
                    f32 fval_250 = detail::readField<f32>(detail::globalPtr(val_249), 0x0);
                    u32 mval_252 = 0u;
                    if (!((param_u3 < 0x15u))) {
                        f32 fval_253 = static_cast<f32>(static_cast<f64>(fval_250) *
                                                        static_cast<f64>(param_f0));
                        detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x24, fval_253);
                        u32 mval_255 = 0u;
                        if (!((param_u3 < 0x15u))) {
                            mval_255 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        } else {
                            u32 val_256 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_257 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_256);
                            mval_255 = val_257;
                        }
                        mval_252 = mval_255;
                    } else {
                        u32 val_258 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                        f32 fval_259 = static_cast<f32>(static_cast<f64>(fval_250) *
                                                        static_cast<f64>(param_f0));
                        u32 val_260 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_258);
                        detail::writeField<f32>(detail::globalPtr(val_260), 0x24, fval_259);
                        u32 mval_262 = 0u;
                        if (param_u3 < 0x15u) {
                            u32 val_263 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_264 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_263);
                            mval_262 = val_264;
                        } else {
                            mval_262 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        }
                        mval_252 = mval_262;
                    }
                    mval_219 = mval_252;
                }
                mval_191 = mval_219;
            } else {
                f32 gfval_265 = detail::readGlobal<f32>(0x10549dd0u);
                u32 val_266 = (0x10550000u + 0xffff9dd0u);
                detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0xc, gfval_265);
                f32 fval_267 = detail::readField<f32>(detail::globalPtr(val_266), 0x4);
                detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x10, fval_267);
                f32 fval_268 = detail::readField<f32>(detail::globalPtr(val_266), 0x8);
                detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x14, fval_268);
                u32 val_269 = detail::readField<u32>(param_p0, 0x3c);
                u32 mval_282 = 0u;
                if (!((param_u3 < 0x15u))) {
                    botw::abi::call<void>(
                        0x0378dc60u, detail::addOffset(detail::addOffset(param_p0, 0x44), 0x18),
                        val_269);
                    u32 val_292 = detail::readField<u32>(param_p0, 0x10);
                    f32 fval_293 = detail::readField<f32>(detail::globalPtr(val_292), 0x0);
                    u32 mval_295 = 0u;
                    if (!((param_u3 < 0x15u))) {
                        f32 fval_296 = static_cast<f32>(static_cast<f64>(fval_293) *
                                                        static_cast<f64>(param_f0));
                        detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x24, fval_296);
                        u32 mval_298 = 0u;
                        if (!((param_u3 < 0x15u))) {
                            mval_298 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        } else {
                            u32 val_299 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_300 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_299);
                            mval_298 = val_300;
                        }
                        mval_295 = mval_298;
                    } else {
                        u32 val_301 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                        f32 fval_302 = static_cast<f32>(static_cast<f64>(fval_293) *
                                                        static_cast<f64>(param_f0));
                        u32 val_303 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_301);
                        detail::writeField<f32>(detail::globalPtr(val_303), 0x24, fval_302);
                        u32 mval_305 = 0u;
                        if (param_u3 < 0x15u) {
                            u32 val_306 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_307 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_306);
                            mval_305 = val_307;
                        } else {
                            mval_305 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        }
                        mval_295 = mval_305;
                    }
                    mval_282 = mval_295;
                } else {
                    u32 val_308 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                    u32 val_309 =
                        (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_308);
                    u32 val_310 = (val_309 + 0x18u);
                    botw::abi::call<void>(0x0378dc60u, val_310, val_269);
                    u32 val_312 = detail::readField<u32>(param_p0, 0x10);
                    f32 fval_313 = detail::readField<f32>(detail::globalPtr(val_312), 0x0);
                    u32 mval_315 = 0u;
                    if (param_u3 < 0x15u) {
                        u32 val_316 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                        f32 fval_317 = static_cast<f32>(static_cast<f64>(fval_313) *
                                                        static_cast<f64>(param_f0));
                        u32 val_318 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_316);
                        detail::writeField<f32>(detail::globalPtr(val_318), 0x24, fval_317);
                        u32 mval_320 = 0u;
                        if (param_u3 < 0x15u) {
                            u32 val_321 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_322 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_321);
                            mval_320 = val_322;
                        } else {
                            mval_320 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        }
                        mval_315 = mval_320;
                    } else {
                        f32 fval_323 = static_cast<f32>(static_cast<f64>(fval_313) *
                                                        static_cast<f64>(param_f0));
                        detail::writeField<f32>(detail::addOffset(param_p0, 0x44), 0x24, fval_323);
                        u32 mval_325 = 0u;
                        if (!((param_u3 < 0x15u))) {
                            mval_325 = detail::guestAddrOf(detail::addOffset(param_p0, 0x44));
                        } else {
                            u32 val_326 = static_cast<u32>(static_cast<s32>(param_u3) * 84);
                            u32 val_327 =
                                (detail::guestAddrOf(detail::addOffset(param_p0, 0x44)) + val_326);
                            mval_325 = val_327;
                        }
                        mval_315 = mval_325;
                    }
                    mval_282 = mval_315;
                }
                mval_191 = mval_282;
            }
            mval_15 = mval_191;
        }
        u32 val_328 = detail::readField<u32>(detail::globalPtr(mval_15), 0x28);
        u8 gflag_329 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<u8>(detail::globalPtr(val_328), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_329)));
        u32 res_330 = botw::abi::call<u32>(0x023cb0f0u, param_p0, param_u1, 0x800003au, param_u3);
        mval_1 = res_330;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023cb548, &action_helper_023cb548);

ksys::act::ai::ActionBase* action_helper_023cc4ac(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1d68u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1d68u);
    detail::writeGuest<f32>(0x104c1d5cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1d64u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c1d58u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1d60u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1d88u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1d88u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1d65u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c1da4u, 0.5f);
    detail::writeGuest<f32>(0x104c1d78u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1d78u);
    detail::writeGuest<f32>(0x104c1db4u, 1.0f);
    detail::writeGuest<f32>(0x104c1ddcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c1dc4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1dd8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c1d44u, 0x0u);
    detail::writeGuest<f32>(0x104c1db8u, 1.0f);
    detail::writeGuest<f32>(0x104c1df8u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x1df8u);
    detail::writeGuest<f32>(0x104c1decu, 1.0f);
    detail::writeGuest<f32>(0x104c1df0u, 0.0f);
    detail::writeGuest<f32>(0x104c1df4u, 1.0f);
    detail::writeGuest<f32>(0x104c1de0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1e08u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x1e08u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c1dbcu, 1.0f);
    detail::writeGuest<f32>(0x104c1dc0u, 1.0f);
    detail::writeGuest<f32>(0x104c1e18u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1e18u);
    detail::writeGuest<f32>(0x104c1db0u, 1.0f);
    detail::writeGuest<f32>(0x104c1de4u, 0.5f);
    detail::writeGuest<f32>(0x104c1da8u, 1.0f);
    detail::writeGuest<f32>(0x104c1dacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1de8u, 0.0f);
    detail::writeGuest<f32>(0x104c1da0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1dd4u, 1.0f);
    detail::writeGuest<f32>(0x104c1e28u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x1e28u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1d9cu, 0.5f);
    detail::writeGuest<f32>(0x104c1dc8u, 1.0f);
    detail::writeGuest<f32>(0x104c1dd0u, 0.0f);
    detail::writeGuest<f32>(0x104c1dccu, 0.0f);
    detail::writeGuest<f32>(0x104c1e44u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c1e74u, 1.0f);
    detail::writeGuest<f32>(0x104c1d98u, 0.5f);
    detail::writeGuest<f32>(0x104c1e64u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1e88u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1e88u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c1e54u, 1.0f);
    detail::writeGuest<f32>(0x104c1e80u, 1.0f);
    detail::writeGuest<u32>(0x104c1d50u, 0x0u);
    detail::writeGuest<f32>(0x104c1ea0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c1d4cu, 0x0u);
    detail::writeGuest<f32>(0x104c1e9cu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c1d48u, 0x0u);
    detail::writeGuest<f32>(0x104c1e70u, 1.0f);
    detail::writeGuest<f32>(0x104c1e7cu, 1.0f);
    detail::writeGuest<f32>(0x104c1e84u, 0.5f);
    detail::writeGuest<f32>(0x104c1e50u, 1.0f);
    detail::writeGuest<f32>(0x104c1e4cu, 0.0f);
    detail::writeGuest<f32>(0x104c1e58u, 1.0f);
    detail::writeGuest<f32>(0x104c1e5cu, 0.0f);
    detail::writeGuest<f32>(0x104c1e60u, 1.0f);
    detail::writeGuest<f32>(0x104c1e6cu, 1.0f);
    detail::writeGuest<f32>(0x104c1e68u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c1e38u, 1.0f);
    detail::writeGuest<f32>(0x104c1e3cu, 1.0f);
    detail::writeGuest<f32>(0x104c1e40u, 0.0f);
    detail::writeGuest<f32>(0x104c1e98u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1e78u, 0.0f);
    detail::writeGuest<u32>(0x104c1d54u, 0x0u);
    detail::writeGuest<f32>(0x104c1e48u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023cc4ac, &action_helper_023cc4ac);

ksys::act::ai::ActionBase* action_helper_023cde58(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c1ec8u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x1ec8u);
    detail::writeGuest<f32>(0x104c1eacu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c1ec4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c1ea8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c1eb0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1ee8u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x1ee8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c1ec5u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c1f04u, 0.5f);
    detail::writeGuest<f32>(0x104c1ed8u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x1ed8u);
    detail::writeGuest<f32>(0x104c1f14u, 1.0f);
    detail::writeGuest<f32>(0x104c1f3cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c1f24u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c1f38u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c1ea4u, 0x0u);
    detail::writeGuest<f32>(0x104c1f18u, 1.0f);
    detail::writeGuest<f32>(0x104c1f58u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x1f58u);
    detail::writeGuest<f32>(0x104c1f4cu, 1.0f);
    detail::writeGuest<f32>(0x104c1f50u, 0.0f);
    detail::writeGuest<f32>(0x104c1f54u, 1.0f);
    detail::writeGuest<f32>(0x104c1f40u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c1f68u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x1f68u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c1f1cu, 1.0f);
    detail::writeGuest<f32>(0x104c1f20u, 1.0f);
    detail::writeGuest<f32>(0x104c1f78u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x1f78u);
    detail::writeGuest<f32>(0x104c1f10u, 1.0f);
    detail::writeGuest<f32>(0x104c1f44u, 0.5f);
    detail::writeGuest<f32>(0x104c1f08u, 1.0f);
    detail::writeGuest<f32>(0x104c1f0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1f48u, 0.0f);
    detail::writeGuest<f32>(0x104c1f00u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1f34u, 1.0f);
    detail::writeGuest<f32>(0x104c1f88u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x1f88u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c1efcu, 0.5f);
    detail::writeGuest<f32>(0x104c1f28u, 1.0f);
    detail::writeGuest<f32>(0x104c1f30u, 0.0f);
    detail::writeGuest<f32>(0x104c1f2cu, 0.0f);
    detail::writeGuest<f32>(0x104c1fa4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c1fd4u, 1.0f);
    detail::writeGuest<f32>(0x104c1ef8u, 0.5f);
    detail::writeGuest<f32>(0x104c1fc4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1fe8u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x1fe8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c1fb4u, 1.0f);
    detail::writeGuest<f32>(0x104c1fe0u, 1.0f);
    detail::writeGuest<u32>(0x104c1ebcu, 0x0u);
    detail::writeGuest<f32>(0x104c2000u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c1eb8u, 0x0u);
    detail::writeGuest<f32>(0x104c1ffcu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c1eb4u, 0x0u);
    detail::writeGuest<f32>(0x104c1fd0u, 1.0f);
    detail::writeGuest<f32>(0x104c1fdcu, 1.0f);
    detail::writeGuest<f32>(0x104c1fe4u, 0.5f);
    detail::writeGuest<f32>(0x104c1fb0u, 1.0f);
    detail::writeGuest<f32>(0x104c1facu, 0.0f);
    detail::writeGuest<f32>(0x104c1fb8u, 1.0f);
    detail::writeGuest<f32>(0x104c1fbcu, 0.0f);
    detail::writeGuest<f32>(0x104c1fc0u, 1.0f);
    detail::writeGuest<f32>(0x104c1fccu, 1.0f);
    detail::writeGuest<f32>(0x104c1fc8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c1f98u, 1.0f);
    detail::writeGuest<f32>(0x104c1f9cu, 1.0f);
    detail::writeGuest<f32>(0x104c1fa0u, 0.0f);
    detail::writeGuest<f32>(0x104c1ff8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c1fd8u, 0.0f);
    detail::writeGuest<u32>(0x104c1ec0u, 0x0u);
    detail::writeGuest<f32>(0x104c1fa8u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023cde58, &action_helper_023cde58);

ksys::act::ai::ActionBase* action_helper_023ce570(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c2018u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x2018u);
    detail::writeGuest<f32>(0x104c200cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c2014u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c2008u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2010u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2038u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x2038u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c2015u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c2028u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x2028u);
    detail::writeGuest<f32>(0x104c2054u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2064u, 1.0f);
    detail::writeGuest<f32>(0x104c208cu, 0.0f);
    detail::writeGuest<f32>(0x104c2088u, 1.0f);
    detail::writeGuest<f32>(0x104c2074u, 0.5f);
    detail::writeGuest<u32>(0x104c2004u, 0x0u);
    detail::writeGuest<f32>(0x104c2090u, 0.0f);
    detail::writeGuest<f32>(0x104c2094u, 0.5f);
    detail::writeGuest<f32>(0x104c20b8u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x20b8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2068u, 1.0f);
    detail::writeGuest<f32>(0x104c2060u, 1.0f);
    detail::writeGuest<f32>(0x104c20c8u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x20c8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c209cu, 1.0f);
    detail::writeGuest<f32>(0x104c20a0u, 0.0f);
    detail::writeGuest<f32>(0x104c206cu, 1.0f);
    detail::writeGuest<f32>(0x104c2070u, 1.0f);
    detail::writeGuest<f32>(0x104c2058u, 1.0f);
    detail::writeGuest<f32>(0x104c205cu, 1.0f);
    detail::writeGuest<f32>(0x104c2050u, 0.5f);
    detail::writeGuest<f32>(0x104c20a4u, 1.0f);
    detail::writeGuest<f32>(0x104c204cu, 0.5f);
    detail::writeGuest<f32>(0x104c2084u, 1.0f);
    detail::writeGuest<f32>(0x104c2078u, 1.0f);
    detail::writeGuest<f32>(0x104c2080u, 0.0f);
    detail::writeGuest<f32>(0x104c2098u, 0.0f);
    detail::writeGuest<f32>(0x104c207cu, 0.0f);
    detail::writeGuest<f32>(0x104c20a8u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x20a8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c20d8u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x20d8u);
    detail::writeGuest<f32>(0x104c2048u, 0.5f);
    detail::writeGuest<f32>(0x104c2124u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2130u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2138u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x2138u);
    detail::writeGuest<f32>(0x104c2114u, 0.5f);
    detail::writeGuest<f32>(0x104c2150u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c2108u, 1.0f);
    detail::writeGuest<f32>(0x104c210cu, 0.0f);
    detail::writeGuest<f32>(0x104c2110u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c214cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c2148u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c212cu, 1.0f);
    detail::writeGuest<f32>(0x104c2128u, 0.0f);
    detail::writeGuest<f32>(0x104c2134u, 0.5f);
    detail::writeGuest<f32>(0x104c20f4u, 0.5f);
    detail::writeGuest<f32>(0x104c20e8u, 1.0f);
    detail::writeGuest<f32>(0x104c20ecu, 1.0f);
    detail::writeGuest<f32>(0x104c20f0u, 0.0f);
    detail::writeGuest<f32>(0x104c2120u, 1.0f);
    detail::writeGuest<f32>(0x104c211cu, 1.0f);
    detail::writeGuest<f32>(0x104c2118u, 0.0f);
    detail::writeGuest<f32>(0x104c2104u, 1.0f);
    detail::writeGuest<f32>(0x104c20f8u, 1.0f);
    detail::writeGuest<f32>(0x104c2100u, 1.0f);
    detail::writeGuest<f32>(0x104c20fcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023ce570, &action_helper_023ce570);

ksys::act::ai::ActionBase* action_helper_023cee90(void* param_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = (0x10260000u + 0x3910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_1);
    u32 val_2 = detail::readField<u32>(param_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
    u32 res_3 = botw::abi::call<u32>(0x02953354u, val_2, 0xeu,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
    if (static_cast<s32>(res_3) == 0) {
        u32 res_4 = botw::abi::call<u32>(0x023c8574u, param_p0);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_4);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x023cee90, &action_helper_023cee90);

ksys::act::ai::ActionBase* action_helper_023cf16c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023cf16c, &action_helper_023cf16c);

ksys::act::ai::ActionBase* action_helper_023d0300(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c219cu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x219cu);
    detail::writeGuest<f32>(0x104c2190u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c2198u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c218cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2194u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c21bcu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x21bcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c2199u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c21d8u, 0.5f);
    detail::writeGuest<f32>(0x104c21acu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x21acu);
    detail::writeGuest<f32>(0x104c21e8u, 1.0f);
    detail::writeGuest<f32>(0x104c2210u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c21f8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c220cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c2178u, 0x0u);
    detail::writeGuest<f32>(0x104c21ecu, 1.0f);
    detail::writeGuest<f32>(0x104c222cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x222cu);
    detail::writeGuest<f32>(0x104c2220u, 1.0f);
    detail::writeGuest<f32>(0x104c2224u, 0.0f);
    detail::writeGuest<f32>(0x104c2228u, 1.0f);
    detail::writeGuest<f32>(0x104c2214u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c223cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x223cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c21f0u, 1.0f);
    detail::writeGuest<f32>(0x104c21f4u, 1.0f);
    detail::writeGuest<f32>(0x104c224cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x224cu);
    detail::writeGuest<f32>(0x104c21e4u, 1.0f);
    detail::writeGuest<f32>(0x104c2218u, 0.5f);
    detail::writeGuest<f32>(0x104c21dcu, 1.0f);
    detail::writeGuest<f32>(0x104c21e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c221cu, 0.0f);
    detail::writeGuest<f32>(0x104c21d4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2208u, 1.0f);
    detail::writeGuest<f32>(0x104c225cu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x225cu);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c21d0u, 0.5f);
    detail::writeGuest<f32>(0x104c21fcu, 1.0f);
    detail::writeGuest<f32>(0x104c2204u, 0.0f);
    detail::writeGuest<f32>(0x104c2200u, 0.0f);
    detail::writeGuest<f32>(0x104c2278u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c22a8u, 1.0f);
    detail::writeGuest<f32>(0x104c21ccu, 0.5f);
    detail::writeGuest<f32>(0x104c2298u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c22bcu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x22bcu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c2288u, 1.0f);
    detail::writeGuest<f32>(0x104c22b4u, 1.0f);
    detail::writeGuest<u32>(0x104c2184u, 0x0u);
    detail::writeGuest<f32>(0x104c22d4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c2180u, 0x0u);
    detail::writeGuest<f32>(0x104c22d0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c217cu, 0x0u);
    detail::writeGuest<f32>(0x104c22a4u, 1.0f);
    detail::writeGuest<f32>(0x104c22b0u, 1.0f);
    detail::writeGuest<f32>(0x104c22b8u, 0.5f);
    detail::writeGuest<f32>(0x104c2284u, 1.0f);
    detail::writeGuest<f32>(0x104c2280u, 0.0f);
    detail::writeGuest<f32>(0x104c228cu, 1.0f);
    detail::writeGuest<f32>(0x104c2290u, 0.0f);
    detail::writeGuest<f32>(0x104c2294u, 1.0f);
    detail::writeGuest<f32>(0x104c22a0u, 1.0f);
    detail::writeGuest<f32>(0x104c229cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c226cu, 1.0f);
    detail::writeGuest<f32>(0x104c2270u, 1.0f);
    detail::writeGuest<f32>(0x104c2274u, 0.0f);
    detail::writeGuest<f32>(0x104c22ccu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c22acu, 0.0f);
    detail::writeGuest<u32>(0x104c2188u, 0x0u);
    detail::writeGuest<f32>(0x104c227cu, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023d0300, &action_helper_023d0300);

ksys::act::ai::ActionBase* action_helper_023d0878(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x2c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x023d0878, &action_helper_023d0878);

ksys::act::ai::ActionBase* action_helper_023d0b08(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c22ecu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x22ecu);
    detail::writeGuest<f32>(0x104c22e0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c22e8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c22dcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c22e4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c230cu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x230cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c22e9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c22fcu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x22fcu);
    detail::writeGuest<f32>(0x104c2328u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2338u, 1.0f);
    detail::writeGuest<f32>(0x104c2360u, 0.0f);
    detail::writeGuest<f32>(0x104c235cu, 1.0f);
    detail::writeGuest<f32>(0x104c2348u, 0.5f);
    detail::writeGuest<u32>(0x104c22d8u, 0x0u);
    detail::writeGuest<f32>(0x104c2364u, 0.0f);
    detail::writeGuest<f32>(0x104c2368u, 0.5f);
    detail::writeGuest<f32>(0x104c238cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x238cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c233cu, 1.0f);
    detail::writeGuest<f32>(0x104c2334u, 1.0f);
    detail::writeGuest<f32>(0x104c239cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x239cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2370u, 1.0f);
    detail::writeGuest<f32>(0x104c2374u, 0.0f);
    detail::writeGuest<f32>(0x104c2340u, 1.0f);
    detail::writeGuest<f32>(0x104c2344u, 1.0f);
    detail::writeGuest<f32>(0x104c232cu, 1.0f);
    detail::writeGuest<f32>(0x104c2330u, 1.0f);
    detail::writeGuest<f32>(0x104c2324u, 0.5f);
    detail::writeGuest<f32>(0x104c2378u, 1.0f);
    detail::writeGuest<f32>(0x104c2320u, 0.5f);
    detail::writeGuest<f32>(0x104c2358u, 1.0f);
    detail::writeGuest<f32>(0x104c234cu, 1.0f);
    detail::writeGuest<f32>(0x104c2354u, 0.0f);
    detail::writeGuest<f32>(0x104c236cu, 0.0f);
    detail::writeGuest<f32>(0x104c2350u, 0.0f);
    detail::writeGuest<f32>(0x104c237cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x237cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c23acu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x23acu);
    detail::writeGuest<f32>(0x104c231cu, 0.5f);
    detail::writeGuest<f32>(0x104c23f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2404u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c240cu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x240cu);
    detail::writeGuest<f32>(0x104c23e8u, 0.5f);
    detail::writeGuest<f32>(0x104c2424u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c23dcu, 1.0f);
    detail::writeGuest<f32>(0x104c23e0u, 0.0f);
    detail::writeGuest<f32>(0x104c23e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c2420u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c241cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c2400u, 1.0f);
    detail::writeGuest<f32>(0x104c23fcu, 0.0f);
    detail::writeGuest<f32>(0x104c2408u, 0.5f);
    detail::writeGuest<f32>(0x104c23c8u, 0.5f);
    detail::writeGuest<f32>(0x104c23bcu, 1.0f);
    detail::writeGuest<f32>(0x104c23c0u, 1.0f);
    detail::writeGuest<f32>(0x104c23c4u, 0.0f);
    detail::writeGuest<f32>(0x104c23f4u, 1.0f);
    detail::writeGuest<f32>(0x104c23f0u, 1.0f);
    detail::writeGuest<f32>(0x104c23ecu, 0.0f);
    detail::writeGuest<f32>(0x104c23d8u, 1.0f);
    detail::writeGuest<f32>(0x104c23ccu, 1.0f);
    detail::writeGuest<f32>(0x104c23d4u, 1.0f);
    detail::writeGuest<f32>(0x104c23d0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023d0b08, &action_helper_023d0b08);

ksys::act::ai::ActionBase* action_helper_023d0dd0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x2c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x023d0dd0, &action_helper_023d0dd0);

ksys::act::ai::ActionBase* action_helper_023d1edc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c258cu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x258cu);
    detail::writeGuest<f32>(0x104c2580u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c2588u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c257cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2584u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c25acu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x25acu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c2589u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c259cu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x259cu);
    detail::writeGuest<f32>(0x104c25c8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c25d8u, 1.0f);
    detail::writeGuest<f32>(0x104c2600u, 0.0f);
    detail::writeGuest<f32>(0x104c25fcu, 1.0f);
    detail::writeGuest<f32>(0x104c25e8u, 0.5f);
    detail::writeGuest<u32>(0x104c2578u, 0x0u);
    detail::writeGuest<f32>(0x104c2604u, 0.0f);
    detail::writeGuest<f32>(0x104c2608u, 0.5f);
    detail::writeGuest<f32>(0x104c262cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x262cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c25dcu, 1.0f);
    detail::writeGuest<f32>(0x104c25d4u, 1.0f);
    detail::writeGuest<f32>(0x104c263cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x263cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2610u, 1.0f);
    detail::writeGuest<f32>(0x104c2614u, 0.0f);
    detail::writeGuest<f32>(0x104c25e0u, 1.0f);
    detail::writeGuest<f32>(0x104c25e4u, 1.0f);
    detail::writeGuest<f32>(0x104c25ccu, 1.0f);
    detail::writeGuest<f32>(0x104c25d0u, 1.0f);
    detail::writeGuest<f32>(0x104c25c4u, 0.5f);
    detail::writeGuest<f32>(0x104c2618u, 1.0f);
    detail::writeGuest<f32>(0x104c25c0u, 0.5f);
    detail::writeGuest<f32>(0x104c25f8u, 1.0f);
    detail::writeGuest<f32>(0x104c25ecu, 1.0f);
    detail::writeGuest<f32>(0x104c25f4u, 0.0f);
    detail::writeGuest<f32>(0x104c260cu, 0.0f);
    detail::writeGuest<f32>(0x104c25f0u, 0.0f);
    detail::writeGuest<f32>(0x104c261cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x261cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c264cu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x264cu);
    detail::writeGuest<f32>(0x104c25bcu, 0.5f);
    detail::writeGuest<f32>(0x104c2698u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c26a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c26acu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x26acu);
    detail::writeGuest<f32>(0x104c2688u, 0.5f);
    detail::writeGuest<f32>(0x104c26c4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c267cu, 1.0f);
    detail::writeGuest<f32>(0x104c2680u, 0.0f);
    detail::writeGuest<f32>(0x104c2684u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c26c0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c26bcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c26a0u, 1.0f);
    detail::writeGuest<f32>(0x104c269cu, 0.0f);
    detail::writeGuest<f32>(0x104c26a8u, 0.5f);
    detail::writeGuest<f32>(0x104c2668u, 0.5f);
    detail::writeGuest<f32>(0x104c265cu, 1.0f);
    detail::writeGuest<f32>(0x104c2660u, 1.0f);
    detail::writeGuest<f32>(0x104c2664u, 0.0f);
    detail::writeGuest<f32>(0x104c2694u, 1.0f);
    detail::writeGuest<f32>(0x104c2690u, 1.0f);
    detail::writeGuest<f32>(0x104c268cu, 0.0f);
    detail::writeGuest<f32>(0x104c2678u, 1.0f);
    detail::writeGuest<f32>(0x104c266cu, 1.0f);
    detail::writeGuest<f32>(0x104c2674u, 1.0f);
    detail::writeGuest<f32>(0x104c2670u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023d1edc, &action_helper_023d1edc);

ksys::act::ai::ActionBase* action_helper_023d2ab0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c26dcu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x26dcu);
    detail::writeGuest<f32>(0x104c26d0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c26d8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c26ccu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c26d4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c26fcu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x26fcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c26d9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c26ecu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x26ecu);
    detail::writeGuest<f32>(0x104c2718u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2728u, 1.0f);
    detail::writeGuest<f32>(0x104c2750u, 0.0f);
    detail::writeGuest<f32>(0x104c274cu, 1.0f);
    detail::writeGuest<f32>(0x104c2738u, 0.5f);
    detail::writeGuest<u32>(0x104c26c8u, 0x0u);
    detail::writeGuest<f32>(0x104c2754u, 0.0f);
    detail::writeGuest<f32>(0x104c2758u, 0.5f);
    detail::writeGuest<f32>(0x104c277cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x277cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c272cu, 1.0f);
    detail::writeGuest<f32>(0x104c2724u, 1.0f);
    detail::writeGuest<f32>(0x104c278cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x278cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2760u, 1.0f);
    detail::writeGuest<f32>(0x104c2764u, 0.0f);
    detail::writeGuest<f32>(0x104c2730u, 1.0f);
    detail::writeGuest<f32>(0x104c2734u, 1.0f);
    detail::writeGuest<f32>(0x104c271cu, 1.0f);
    detail::writeGuest<f32>(0x104c2720u, 1.0f);
    detail::writeGuest<f32>(0x104c2714u, 0.5f);
    detail::writeGuest<f32>(0x104c2768u, 1.0f);
    detail::writeGuest<f32>(0x104c2710u, 0.5f);
    detail::writeGuest<f32>(0x104c2748u, 1.0f);
    detail::writeGuest<f32>(0x104c273cu, 1.0f);
    detail::writeGuest<f32>(0x104c2744u, 0.0f);
    detail::writeGuest<f32>(0x104c275cu, 0.0f);
    detail::writeGuest<f32>(0x104c2740u, 0.0f);
    detail::writeGuest<f32>(0x104c276cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x276cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c279cu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x279cu);
    detail::writeGuest<f32>(0x104c270cu, 0.5f);
    detail::writeGuest<f32>(0x104c27e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c27f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c27fcu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x27fcu);
    detail::writeGuest<f32>(0x104c27d8u, 0.5f);
    detail::writeGuest<f32>(0x104c2814u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c27ccu, 1.0f);
    detail::writeGuest<f32>(0x104c27d0u, 0.0f);
    detail::writeGuest<f32>(0x104c27d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c2810u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c280cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c27f0u, 1.0f);
    detail::writeGuest<f32>(0x104c27ecu, 0.0f);
    detail::writeGuest<f32>(0x104c27f8u, 0.5f);
    detail::writeGuest<f32>(0x104c27b8u, 0.5f);
    detail::writeGuest<f32>(0x104c27acu, 1.0f);
    detail::writeGuest<f32>(0x104c27b0u, 1.0f);
    detail::writeGuest<f32>(0x104c27b4u, 0.0f);
    detail::writeGuest<f32>(0x104c27e4u, 1.0f);
    detail::writeGuest<f32>(0x104c27e0u, 1.0f);
    detail::writeGuest<f32>(0x104c27dcu, 0.0f);
    detail::writeGuest<f32>(0x104c27c8u, 1.0f);
    detail::writeGuest<f32>(0x104c27bcu, 1.0f);
    detail::writeGuest<f32>(0x104c27c4u, 1.0f);
    detail::writeGuest<f32>(0x104c27c0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023d2ab0, &action_helper_023d2ab0);

ksys::act::ai::ActionBase* action_helper_023d3178(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x14, param_u2);
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(detail::guestAddrOf(param_p1)) == 0))) {
        u32 val_2 = detail::readField<u32>(param_p1, 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        if (static_cast<s32>(val_2) == -1) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            if (!((param_u3 < 0x9u))) {
            } else {
            }
        } else {
            u32 val_31 = detail::readField<u32>(param_p1, 0x0);
            u32 res_32 = botw::abi::call<u32>(0x0378d87cu, val_31);
            (void)detail::readField<u8>(param_p1, 0x8);
            u32 val_34 = detail::readField<u32>(param_p1, 0x0);
            u32 val_35 = detail::readField<u32>(param_p1, 0x4);
            u32 res_36 = botw::abi::call<u32>(0x0378d8dcu, val_34, val_35);
            if (!((static_cast<s32>(res_36) == 0))) {
                u32 gval_37 = detail::readGlobal<u32>(0x10485cd8u);
                u32 val_38 = (0x10480000u + 0x5cd8u);
                if (!(!((static_cast<s32>(gval_37) == 0)))) {
                    detail::writeField<u32>(detail::globalPtr(val_38), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10485cdcu, 0x100a36a0u);
                }
                u32 val_39 = detail::readField<u32>(detail::globalPtr(res_36), 0xe8);
                (void)detail::readField<u32>(detail::globalPtr(val_39), 0xc);
                u32 res_41 = detail::vcallWithThis<u32>(detail::globalPtr(res_36), 0xe8, 0xc,
                                                        res_36, 0x10485cdcu);
                u32 mval_42 = res_36;
                if (!(!((static_cast<s32>(res_41) == 0)))) {
                    mval_42 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_42);
            }
            if (static_cast<s32>(res_32) == 0) {
                if (!((param_u3 < 0x9u))) {
                } else {
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_32);
                if (param_u3 < 0x9u) {
                } else {
                }
            }
        }
        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_76 = detail::readField<u32>(param_p0, 0x0);
        botw::abi::call<void>(0x03799f3cu, val_76);
        u32 res_78 =
            botw::abi::call<u32>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        mval_1 = res_78;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023d3178, &action_helper_023d3178);

ksys::act::ai::ActionBase* action_helper_023d32cc(void* param_p0, u32 param_u1, void* param_p2,
                                                  void* param_p3, u32 param_u4, void* param_p5,
                                                  void* param_p6, void* param_p7, f32 param_f0) {
    (void)param_u4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(param_u1) == 0))) {
        f32 fval_2 = detail::readField<f32>(param_p2, 0x0);
        u32 mval_13 = 0u;
        if (!((detail::guestAddrOf(param_p3) < 0x9u))) {
            detail::writeField<f32>(detail::addOffset(param_p0, 0x38), 0x0, fval_2);
            f32 fval_22 = detail::readField<f32>(param_p2, 0x4);
            detail::writeField<f32>(detail::addOffset(param_p0, 0x38), 0x4, fval_22);
            f32 fval_23 = detail::readField<f32>(param_p2, 0x8);
            detail::writeField<f32>(detail::addOffset(param_p0, 0x38), 0x8, fval_23);
            u32 val_24 = detail::readField<u32>(param_p0, 0x2c);
            u32 mval_35 = 0u;
            if (!((detail::guestAddrOf(param_p3) < 0x9u))) {
                botw::abi::call<void>(0x0378dc60u,
                                      detail::addOffset(detail::addOffset(param_p0, 0x38), 0x18),
                                      val_24);
                u32 val_45 = detail::readField<u32>(param_p0, 0x14);
                f32 fval_46 = detail::readField<f32>(detail::globalPtr(val_45), 0x0);
                u32 mval_48 = 0u;
                if (!((detail::guestAddrOf(param_p3) < 0x9u))) {
                    f32 fval_49 =
                        static_cast<f32>(static_cast<f64>(fval_46) * static_cast<f64>(param_f0));
                    detail::writeField<f32>(detail::addOffset(param_p0, 0x38), 0x24, fval_49);
                    u32 mval_50 = 0u;
                    if (!((detail::guestAddrOf(param_p3) < 0x9u))) {
                        mval_50 = detail::guestAddrOf(detail::addOffset(param_p0, 0x38));
                    } else {
                        u32 val_51 =
                            static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                        u32 val_52 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_51);
                        mval_50 = val_52;
                    }
                    mval_48 = mval_50;
                } else {
                    u32 val_53 =
                        static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                    f32 fval_54 =
                        static_cast<f32>(static_cast<f64>(fval_46) * static_cast<f64>(param_f0));
                    u32 val_55 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_53);
                    detail::writeField<f32>(detail::globalPtr(val_55), 0x24, fval_54);
                    u32 mval_56 = 0u;
                    if (detail::guestAddrOf(param_p3) < 0x9u) {
                        u32 val_57 =
                            static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                        u32 val_58 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_57);
                        mval_56 = val_58;
                    } else {
                        mval_56 = detail::guestAddrOf(detail::addOffset(param_p0, 0x38));
                    }
                    mval_48 = mval_56;
                }
                mval_35 = mval_48;
            } else {
                u32 val_59 = static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                u32 val_60 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_59);
                u32 val_61 = (val_60 + 0x18u);
                botw::abi::call<void>(0x0378dc60u, val_61, val_24);
                u32 val_63 = detail::readField<u32>(param_p0, 0x14);
                f32 fval_64 = detail::readField<f32>(detail::globalPtr(val_63), 0x0);
                u32 mval_66 = 0u;
                if (detail::guestAddrOf(param_p3) < 0x9u) {
                    u32 val_67 =
                        static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                    f32 fval_68 =
                        static_cast<f32>(static_cast<f64>(fval_64) * static_cast<f64>(param_f0));
                    u32 val_69 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_67);
                    detail::writeField<f32>(detail::globalPtr(val_69), 0x24, fval_68);
                    u32 mval_70 = 0u;
                    if (detail::guestAddrOf(param_p3) < 0x9u) {
                        u32 val_71 =
                            static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                        u32 val_72 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_71);
                        mval_70 = val_72;
                    } else {
                        mval_70 = detail::guestAddrOf(detail::addOffset(param_p0, 0x38));
                    }
                    mval_66 = mval_70;
                } else {
                    f32 fval_73 =
                        static_cast<f32>(static_cast<f64>(fval_64) * static_cast<f64>(param_f0));
                    detail::writeField<f32>(detail::addOffset(param_p0, 0x38), 0x24, fval_73);
                    u32 mval_74 = 0u;
                    if (!((detail::guestAddrOf(param_p3) < 0x9u))) {
                        mval_74 = detail::guestAddrOf(detail::addOffset(param_p0, 0x38));
                    } else {
                        u32 val_75 =
                            static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                        u32 val_76 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_75);
                        mval_74 = val_76;
                    }
                    mval_66 = mval_74;
                }
                mval_35 = mval_66;
            }
            mval_13 = mval_35;
        } else {
            u32 val_77 = static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
            detail::writeGuest<f32>(
                (val_77 + detail::guestAddrOf(detail::addOffset(param_p0, 0x38))), fval_2);
            u32 val_78 = (val_77 + detail::guestAddrOf(detail::addOffset(param_p0, 0x38)));
            f32 fval_79 = detail::readField<f32>(param_p2, 0x4);
            detail::writeField<f32>(detail::globalPtr(val_78), 0x4, fval_79);
            f32 fval_80 = detail::readField<f32>(param_p2, 0x8);
            detail::writeField<f32>(detail::globalPtr(val_78), 0x8, fval_80);
            u32 val_81 = detail::readField<u32>(param_p0, 0x2c);
            u32 mval_92 = 0u;
            if (detail::guestAddrOf(param_p3) < 0x9u) {
                u32 val_101 =
                    static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                u32 val_102 = (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_101);
                u32 val_103 = (val_102 + 0x18u);
                botw::abi::call<void>(0x0378dc60u, val_103, val_81);
                u32 val_105 = detail::readField<u32>(param_p0, 0x14);
                f32 fval_106 = detail::readField<f32>(detail::globalPtr(val_105), 0x0);
                u32 mval_108 = 0u;
                if (detail::guestAddrOf(param_p3) < 0x9u) {
                    u32 val_109 =
                        static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                    f32 fval_110 =
                        static_cast<f32>(static_cast<f64>(fval_106) * static_cast<f64>(param_f0));
                    u32 val_111 =
                        (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_109);
                    detail::writeField<f32>(detail::globalPtr(val_111), 0x24, fval_110);
                    u32 mval_112 = 0u;
                    if (detail::guestAddrOf(param_p3) < 0x9u) {
                        u32 val_113 =
                            static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                        u32 val_114 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_113);
                        mval_112 = val_114;
                    } else {
                        mval_112 = detail::guestAddrOf(detail::addOffset(param_p0, 0x38));
                    }
                    mval_108 = mval_112;
                } else {
                    f32 fval_115 =
                        static_cast<f32>(static_cast<f64>(fval_106) * static_cast<f64>(param_f0));
                    detail::writeField<f32>(detail::addOffset(param_p0, 0x38), 0x24, fval_115);
                    u32 mval_116 = 0u;
                    if (!((detail::guestAddrOf(param_p3) < 0x9u))) {
                        mval_116 = detail::guestAddrOf(detail::addOffset(param_p0, 0x38));
                    } else {
                        u32 val_117 =
                            static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                        u32 val_118 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_117);
                        mval_116 = val_118;
                    }
                    mval_108 = mval_116;
                }
                mval_92 = mval_108;
            } else {
                botw::abi::call<void>(0x0378dc60u,
                                      detail::addOffset(detail::addOffset(param_p0, 0x38), 0x18),
                                      val_81);
                u32 val_120 = detail::readField<u32>(param_p0, 0x14);
                f32 fval_121 = detail::readField<f32>(detail::globalPtr(val_120), 0x0);
                u32 mval_123 = 0u;
                if (!((detail::guestAddrOf(param_p3) < 0x9u))) {
                    f32 fval_124 =
                        static_cast<f32>(static_cast<f64>(fval_121) * static_cast<f64>(param_f0));
                    detail::writeField<f32>(detail::addOffset(param_p0, 0x38), 0x24, fval_124);
                    u32 mval_125 = 0u;
                    if (!((detail::guestAddrOf(param_p3) < 0x9u))) {
                        mval_125 = detail::guestAddrOf(detail::addOffset(param_p0, 0x38));
                    } else {
                        u32 val_126 =
                            static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                        u32 val_127 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_126);
                        mval_125 = val_127;
                    }
                    mval_123 = mval_125;
                } else {
                    u32 val_128 =
                        static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                    f32 fval_129 =
                        static_cast<f32>(static_cast<f64>(fval_121) * static_cast<f64>(param_f0));
                    u32 val_130 =
                        (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_128);
                    detail::writeField<f32>(detail::globalPtr(val_130), 0x24, fval_129);
                    u32 mval_131 = 0u;
                    if (detail::guestAddrOf(param_p3) < 0x9u) {
                        u32 val_132 =
                            static_cast<u32>(static_cast<s32>(detail::guestAddrOf(param_p3)) * 84);
                        u32 val_133 =
                            (detail::guestAddrOf(detail::addOffset(param_p0, 0x38)) + val_132);
                        mval_131 = val_133;
                    } else {
                        mval_131 = detail::guestAddrOf(detail::addOffset(param_p0, 0x38));
                    }
                    mval_123 = mval_131;
                }
                mval_92 = mval_123;
            }
            mval_13 = mval_92;
        }
        u32 val_134 = detail::readField<u32>(detail::globalPtr(mval_13), 0x28);
        u8 gflag_135 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<u8>(detail::globalPtr(val_134), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_135)));
        u32 res_136 = botw::abi::call<u32>(0x023d3178u, param_p0, param_u1, 0x800003au, param_p3);
        mval_1 = res_136;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023d32cc, &action_helper_023d32cc);

ksys::act::ai::ActionBase* action_helper_023d3a34(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c282cu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x282cu);
    detail::writeGuest<f32>(0x104c2820u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c2828u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c281cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2824u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c284cu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x284cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c2829u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c283cu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x283cu);
    detail::writeGuest<f32>(0x104c2868u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2878u, 1.0f);
    detail::writeGuest<f32>(0x104c28a0u, 0.0f);
    detail::writeGuest<f32>(0x104c289cu, 1.0f);
    detail::writeGuest<f32>(0x104c2888u, 0.5f);
    detail::writeGuest<u32>(0x104c2818u, 0x0u);
    detail::writeGuest<f32>(0x104c28a4u, 0.0f);
    detail::writeGuest<f32>(0x104c28a8u, 0.5f);
    detail::writeGuest<f32>(0x104c28ccu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x28ccu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c287cu, 1.0f);
    detail::writeGuest<f32>(0x104c2874u, 1.0f);
    detail::writeGuest<f32>(0x104c28dcu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x28dcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c28b0u, 1.0f);
    detail::writeGuest<f32>(0x104c28b4u, 0.0f);
    detail::writeGuest<f32>(0x104c2880u, 1.0f);
    detail::writeGuest<f32>(0x104c2884u, 1.0f);
    detail::writeGuest<f32>(0x104c286cu, 1.0f);
    detail::writeGuest<f32>(0x104c2870u, 1.0f);
    detail::writeGuest<f32>(0x104c2864u, 0.5f);
    detail::writeGuest<f32>(0x104c28b8u, 1.0f);
    detail::writeGuest<f32>(0x104c2860u, 0.5f);
    detail::writeGuest<f32>(0x104c2898u, 1.0f);
    detail::writeGuest<f32>(0x104c288cu, 1.0f);
    detail::writeGuest<f32>(0x104c2894u, 0.0f);
    detail::writeGuest<f32>(0x104c28acu, 0.0f);
    detail::writeGuest<f32>(0x104c2890u, 0.0f);
    detail::writeGuest<f32>(0x104c28bcu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x28bcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c28ecu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x28ecu);
    detail::writeGuest<f32>(0x104c285cu, 0.5f);
    detail::writeGuest<f32>(0x104c2938u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2944u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c294cu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x294cu);
    detail::writeGuest<f32>(0x104c2928u, 0.5f);
    detail::writeGuest<f32>(0x104c2964u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c291cu, 1.0f);
    detail::writeGuest<f32>(0x104c2920u, 0.0f);
    detail::writeGuest<f32>(0x104c2924u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c2960u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c295cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c2940u, 1.0f);
    detail::writeGuest<f32>(0x104c293cu, 0.0f);
    detail::writeGuest<f32>(0x104c2948u, 0.5f);
    detail::writeGuest<f32>(0x104c2908u, 0.5f);
    detail::writeGuest<f32>(0x104c28fcu, 1.0f);
    detail::writeGuest<f32>(0x104c2900u, 1.0f);
    detail::writeGuest<f32>(0x104c2904u, 0.0f);
    detail::writeGuest<f32>(0x104c2934u, 1.0f);
    detail::writeGuest<f32>(0x104c2930u, 1.0f);
    detail::writeGuest<f32>(0x104c292cu, 0.0f);
    detail::writeGuest<f32>(0x104c2918u, 1.0f);
    detail::writeGuest<f32>(0x104c290cu, 1.0f);
    detail::writeGuest<f32>(0x104c2914u, 1.0f);
    detail::writeGuest<f32>(0x104c2910u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023d3a34, &action_helper_023d3a34);

ksys::act::ai::ActionBase* action_helper_023d7b74(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c29a0u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x29a0u);
    detail::writeGuest<f32>(0x104c2994u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c299cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c2990u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2998u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c29c0u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x29c0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c299du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c29b0u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x29b0u);
    detail::writeGuest<f32>(0x104c29dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c29ecu, 1.0f);
    detail::writeGuest<f32>(0x104c2a14u, 0.0f);
    detail::writeGuest<f32>(0x104c2a10u, 1.0f);
    detail::writeGuest<f32>(0x104c29fcu, 0.5f);
    detail::writeGuest<u32>(0x104c298cu, 0x0u);
    detail::writeGuest<f32>(0x104c2a18u, 0.0f);
    detail::writeGuest<f32>(0x104c2a1cu, 0.5f);
    detail::writeGuest<f32>(0x104c2a40u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x2a40u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c29f0u, 1.0f);
    detail::writeGuest<f32>(0x104c29e8u, 1.0f);
    detail::writeGuest<f32>(0x104c2a50u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x2a50u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2a24u, 1.0f);
    detail::writeGuest<f32>(0x104c2a28u, 0.0f);
    detail::writeGuest<f32>(0x104c29f4u, 1.0f);
    detail::writeGuest<f32>(0x104c29f8u, 1.0f);
    detail::writeGuest<f32>(0x104c29e0u, 1.0f);
    detail::writeGuest<f32>(0x104c29e4u, 1.0f);
    detail::writeGuest<f32>(0x104c29d8u, 0.5f);
    detail::writeGuest<f32>(0x104c2a2cu, 1.0f);
    detail::writeGuest<f32>(0x104c29d4u, 0.5f);
    detail::writeGuest<f32>(0x104c2a0cu, 1.0f);
    detail::writeGuest<f32>(0x104c2a00u, 1.0f);
    detail::writeGuest<f32>(0x104c2a08u, 0.0f);
    detail::writeGuest<f32>(0x104c2a20u, 0.0f);
    detail::writeGuest<f32>(0x104c2a04u, 0.0f);
    detail::writeGuest<f32>(0x104c2a30u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x2a30u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c2a60u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x2a60u);
    detail::writeGuest<f32>(0x104c29d0u, 0.5f);
    detail::writeGuest<f32>(0x104c2aacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2ab8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2ac0u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x2ac0u);
    detail::writeGuest<f32>(0x104c2a9cu, 0.5f);
    detail::writeGuest<f32>(0x104c2ad8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c2a90u, 1.0f);
    detail::writeGuest<f32>(0x104c2a94u, 0.0f);
    detail::writeGuest<f32>(0x104c2a98u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c2ad4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c2ad0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c2ab4u, 1.0f);
    detail::writeGuest<f32>(0x104c2ab0u, 0.0f);
    detail::writeGuest<f32>(0x104c2abcu, 0.5f);
    detail::writeGuest<f32>(0x104c2a7cu, 0.5f);
    detail::writeGuest<f32>(0x104c2a70u, 1.0f);
    detail::writeGuest<f32>(0x104c2a74u, 1.0f);
    detail::writeGuest<f32>(0x104c2a78u, 0.0f);
    detail::writeGuest<f32>(0x104c2aa8u, 1.0f);
    detail::writeGuest<f32>(0x104c2aa4u, 1.0f);
    detail::writeGuest<f32>(0x104c2aa0u, 0.0f);
    detail::writeGuest<f32>(0x104c2a8cu, 1.0f);
    detail::writeGuest<f32>(0x104c2a80u, 1.0f);
    detail::writeGuest<f32>(0x104c2a88u, 1.0f);
    detail::writeGuest<f32>(0x104c2a84u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023d7b74, &action_helper_023d7b74);

ksys::act::ai::ActionBase* action_helper_023d80cc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x142u);
}
BOTW_EXPORT(0x023d80cc, &action_helper_023d80cc);

ksys::act::ai::ActionBase* action_helper_023d86d8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c2af0u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x2af0u);
    detail::writeGuest<f32>(0x104c2ae4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c2aecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c2ae0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2ae8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2b10u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x2b10u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c2aedu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c2b00u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x2b00u);
    detail::writeGuest<f32>(0x104c2b2cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2b3cu, 1.0f);
    detail::writeGuest<f32>(0x104c2b64u, 0.0f);
    detail::writeGuest<f32>(0x104c2b60u, 1.0f);
    detail::writeGuest<f32>(0x104c2b4cu, 0.5f);
    detail::writeGuest<u32>(0x104c2adcu, 0x0u);
    detail::writeGuest<f32>(0x104c2b68u, 0.0f);
    detail::writeGuest<f32>(0x104c2b6cu, 0.5f);
    detail::writeGuest<f32>(0x104c2b90u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x2b90u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2b40u, 1.0f);
    detail::writeGuest<f32>(0x104c2b38u, 1.0f);
    detail::writeGuest<f32>(0x104c2ba0u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x2ba0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2b74u, 1.0f);
    detail::writeGuest<f32>(0x104c2b78u, 0.0f);
    detail::writeGuest<f32>(0x104c2b44u, 1.0f);
    detail::writeGuest<f32>(0x104c2b48u, 1.0f);
    detail::writeGuest<f32>(0x104c2b30u, 1.0f);
    detail::writeGuest<f32>(0x104c2b34u, 1.0f);
    detail::writeGuest<f32>(0x104c2b28u, 0.5f);
    detail::writeGuest<f32>(0x104c2b7cu, 1.0f);
    detail::writeGuest<f32>(0x104c2b24u, 0.5f);
    detail::writeGuest<f32>(0x104c2b5cu, 1.0f);
    detail::writeGuest<f32>(0x104c2b50u, 1.0f);
    detail::writeGuest<f32>(0x104c2b58u, 0.0f);
    detail::writeGuest<f32>(0x104c2b70u, 0.0f);
    detail::writeGuest<f32>(0x104c2b54u, 0.0f);
    detail::writeGuest<f32>(0x104c2b80u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x2b80u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c2bb0u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x2bb0u);
    detail::writeGuest<f32>(0x104c2b20u, 0.5f);
    detail::writeGuest<f32>(0x104c2bfcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2c08u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2c10u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x2c10u);
    detail::writeGuest<f32>(0x104c2becu, 0.5f);
    detail::writeGuest<f32>(0x104c2c28u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c2be0u, 1.0f);
    detail::writeGuest<f32>(0x104c2be4u, 0.0f);
    detail::writeGuest<f32>(0x104c2be8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c2c24u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c2c20u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c2c04u, 1.0f);
    detail::writeGuest<f32>(0x104c2c00u, 0.0f);
    detail::writeGuest<f32>(0x104c2c0cu, 0.5f);
    detail::writeGuest<f32>(0x104c2bccu, 0.5f);
    detail::writeGuest<f32>(0x104c2bc0u, 1.0f);
    detail::writeGuest<f32>(0x104c2bc4u, 1.0f);
    detail::writeGuest<f32>(0x104c2bc8u, 0.0f);
    detail::writeGuest<f32>(0x104c2bf8u, 1.0f);
    detail::writeGuest<f32>(0x104c2bf4u, 1.0f);
    detail::writeGuest<f32>(0x104c2bf0u, 0.0f);
    detail::writeGuest<f32>(0x104c2bdcu, 1.0f);
    detail::writeGuest<f32>(0x104c2bd0u, 1.0f);
    detail::writeGuest<f32>(0x104c2bd8u, 1.0f);
    detail::writeGuest<f32>(0x104c2bd4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023d86d8, &action_helper_023d86d8);

ksys::act::ai::ActionBase* action_helper_023d9804(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c2c54u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x2c54u);
    detail::writeGuest<f32>(0x104c2c48u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c2c50u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c2c44u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2c4cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2c74u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x2c74u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c2c51u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c2c64u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x2c64u);
    detail::writeGuest<f32>(0x104c2c90u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2ca0u, 1.0f);
    detail::writeGuest<f32>(0x104c2cc8u, 0.0f);
    detail::writeGuest<f32>(0x104c2cc4u, 1.0f);
    detail::writeGuest<f32>(0x104c2cb0u, 0.5f);
    detail::writeGuest<u32>(0x104c2c40u, 0x0u);
    detail::writeGuest<f32>(0x104c2cccu, 0.0f);
    detail::writeGuest<f32>(0x104c2cd0u, 0.5f);
    detail::writeGuest<f32>(0x104c2cf4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x2cf4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2ca4u, 1.0f);
    detail::writeGuest<f32>(0x104c2c9cu, 1.0f);
    detail::writeGuest<f32>(0x104c2d04u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x2d04u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2cd8u, 1.0f);
    detail::writeGuest<f32>(0x104c2cdcu, 0.0f);
    detail::writeGuest<f32>(0x104c2ca8u, 1.0f);
    detail::writeGuest<f32>(0x104c2cacu, 1.0f);
    detail::writeGuest<f32>(0x104c2c94u, 1.0f);
    detail::writeGuest<f32>(0x104c2c98u, 1.0f);
    detail::writeGuest<f32>(0x104c2c8cu, 0.5f);
    detail::writeGuest<f32>(0x104c2ce0u, 1.0f);
    detail::writeGuest<f32>(0x104c2c88u, 0.5f);
    detail::writeGuest<f32>(0x104c2cc0u, 1.0f);
    detail::writeGuest<f32>(0x104c2cb4u, 1.0f);
    detail::writeGuest<f32>(0x104c2cbcu, 0.0f);
    detail::writeGuest<f32>(0x104c2cd4u, 0.0f);
    detail::writeGuest<f32>(0x104c2cb8u, 0.0f);
    detail::writeGuest<f32>(0x104c2ce4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x2ce4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c2d14u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x2d14u);
    detail::writeGuest<f32>(0x104c2c84u, 0.5f);
    detail::writeGuest<f32>(0x104c2d60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2d6cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2d74u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x2d74u);
    detail::writeGuest<f32>(0x104c2d50u, 0.5f);
    detail::writeGuest<f32>(0x104c2d8cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c2d44u, 1.0f);
    detail::writeGuest<f32>(0x104c2d48u, 0.0f);
    detail::writeGuest<f32>(0x104c2d4cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c2d88u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c2d84u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c2d68u, 1.0f);
    detail::writeGuest<f32>(0x104c2d64u, 0.0f);
    detail::writeGuest<f32>(0x104c2d70u, 0.5f);
    detail::writeGuest<f32>(0x104c2d30u, 0.5f);
    detail::writeGuest<f32>(0x104c2d24u, 1.0f);
    detail::writeGuest<f32>(0x104c2d28u, 1.0f);
    detail::writeGuest<f32>(0x104c2d2cu, 0.0f);
    detail::writeGuest<f32>(0x104c2d5cu, 1.0f);
    detail::writeGuest<f32>(0x104c2d58u, 1.0f);
    detail::writeGuest<f32>(0x104c2d54u, 0.0f);
    detail::writeGuest<f32>(0x104c2d40u, 1.0f);
    detail::writeGuest<f32>(0x104c2d34u, 1.0f);
    detail::writeGuest<f32>(0x104c2d3cu, 1.0f);
    detail::writeGuest<f32>(0x104c2d38u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023d9804, &action_helper_023d9804);

ksys::act::ai::ActionBase* action_helper_023da960(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x1048a7b0u);
    u32 val_2 = (0x10490000u + 0xffffa7b0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x100a0000u + 0x46c8u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x1048a7b4u, val_3);
    }
    if (!((param_u1 == 0x1048a7b4u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x100a4678u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x023da960, &action_helper_023da960);

ksys::act::ai::ActionBase* action_helper_023db930(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c2dd4u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x2dd4u);
    detail::writeGuest<f32>(0x104c2dc8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c2dd0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c2dc4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2dccu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2df4u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x2df4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c2dd1u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c2e10u, 0.5f);
    detail::writeGuest<f32>(0x104c2de4u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x2de4u);
    detail::writeGuest<f32>(0x104c2e20u, 1.0f);
    detail::writeGuest<f32>(0x104c2e48u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c2e30u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c2e44u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c2db0u, 0x0u);
    detail::writeGuest<f32>(0x104c2e24u, 1.0f);
    detail::writeGuest<f32>(0x104c2e64u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x2e64u);
    detail::writeGuest<f32>(0x104c2e58u, 1.0f);
    detail::writeGuest<f32>(0x104c2e5cu, 0.0f);
    detail::writeGuest<f32>(0x104c2e60u, 1.0f);
    detail::writeGuest<f32>(0x104c2e4cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c2e74u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x2e74u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c2e28u, 1.0f);
    detail::writeGuest<f32>(0x104c2e2cu, 1.0f);
    detail::writeGuest<f32>(0x104c2e84u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x2e84u);
    detail::writeGuest<f32>(0x104c2e1cu, 1.0f);
    detail::writeGuest<f32>(0x104c2e50u, 0.5f);
    detail::writeGuest<f32>(0x104c2e14u, 1.0f);
    detail::writeGuest<f32>(0x104c2e18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2e54u, 0.0f);
    detail::writeGuest<f32>(0x104c2e0cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2e40u, 1.0f);
    detail::writeGuest<f32>(0x104c2e94u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x2e94u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2e08u, 0.5f);
    detail::writeGuest<f32>(0x104c2e34u, 1.0f);
    detail::writeGuest<f32>(0x104c2e3cu, 0.0f);
    detail::writeGuest<f32>(0x104c2e38u, 0.0f);
    detail::writeGuest<f32>(0x104c2eb0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c2ee0u, 1.0f);
    detail::writeGuest<f32>(0x104c2e04u, 0.5f);
    detail::writeGuest<f32>(0x104c2ed0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2ef4u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x2ef4u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c2ec0u, 1.0f);
    detail::writeGuest<f32>(0x104c2eecu, 1.0f);
    detail::writeGuest<u32>(0x104c2dbcu, 0x0u);
    detail::writeGuest<f32>(0x104c2f0cu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c2db8u, 0x0u);
    detail::writeGuest<f32>(0x104c2f08u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c2db4u, 0x0u);
    detail::writeGuest<f32>(0x104c2edcu, 1.0f);
    detail::writeGuest<f32>(0x104c2ee8u, 1.0f);
    detail::writeGuest<f32>(0x104c2ef0u, 0.5f);
    detail::writeGuest<f32>(0x104c2ebcu, 1.0f);
    detail::writeGuest<f32>(0x104c2eb8u, 0.0f);
    detail::writeGuest<f32>(0x104c2ec4u, 1.0f);
    detail::writeGuest<f32>(0x104c2ec8u, 0.0f);
    detail::writeGuest<f32>(0x104c2eccu, 1.0f);
    detail::writeGuest<f32>(0x104c2ed8u, 1.0f);
    detail::writeGuest<f32>(0x104c2ed4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c2ea4u, 1.0f);
    detail::writeGuest<f32>(0x104c2ea8u, 1.0f);
    detail::writeGuest<f32>(0x104c2eacu, 0.0f);
    detail::writeGuest<f32>(0x104c2f04u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2ee4u, 0.0f);
    detail::writeGuest<u32>(0x104c2dc0u, 0x0u);
    detail::writeGuest<f32>(0x104c2eb4u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023db930, &action_helper_023db930);

ksys::act::ai::ActionBase* action_helper_023dbea4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x42u);
}
BOTW_EXPORT(0x023dbea4, &action_helper_023dbea4);

ksys::act::ai::ActionBase* action_helper_023dbf84(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c2f24u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x2f24u);
    detail::writeGuest<f32>(0x104c2f18u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c2f20u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c2f14u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c2f1cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2f44u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x2f44u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c2f21u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c2f34u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x2f34u);
    detail::writeGuest<f32>(0x104c2f60u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c2f70u, 1.0f);
    detail::writeGuest<f32>(0x104c2f98u, 0.0f);
    detail::writeGuest<f32>(0x104c2f94u, 1.0f);
    detail::writeGuest<f32>(0x104c2f80u, 0.5f);
    detail::writeGuest<u32>(0x104c2f10u, 0x0u);
    detail::writeGuest<f32>(0x104c2f9cu, 0.0f);
    detail::writeGuest<f32>(0x104c2fa0u, 0.5f);
    detail::writeGuest<f32>(0x104c2fc4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x2fc4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2f74u, 1.0f);
    detail::writeGuest<f32>(0x104c2f6cu, 1.0f);
    detail::writeGuest<f32>(0x104c2fd4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x2fd4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c2fa8u, 1.0f);
    detail::writeGuest<f32>(0x104c2facu, 0.0f);
    detail::writeGuest<f32>(0x104c2f78u, 1.0f);
    detail::writeGuest<f32>(0x104c2f7cu, 1.0f);
    detail::writeGuest<f32>(0x104c2f64u, 1.0f);
    detail::writeGuest<f32>(0x104c2f68u, 1.0f);
    detail::writeGuest<f32>(0x104c2f5cu, 0.5f);
    detail::writeGuest<f32>(0x104c2fb0u, 1.0f);
    detail::writeGuest<f32>(0x104c2f58u, 0.5f);
    detail::writeGuest<f32>(0x104c2f90u, 1.0f);
    detail::writeGuest<f32>(0x104c2f84u, 1.0f);
    detail::writeGuest<f32>(0x104c2f8cu, 0.0f);
    detail::writeGuest<f32>(0x104c2fa4u, 0.0f);
    detail::writeGuest<f32>(0x104c2f88u, 0.0f);
    detail::writeGuest<f32>(0x104c2fb4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x2fb4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c2fe4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x2fe4u);
    detail::writeGuest<f32>(0x104c2f54u, 0.5f);
    detail::writeGuest<f32>(0x104c3030u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c303cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3044u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3044u);
    detail::writeGuest<f32>(0x104c3020u, 0.5f);
    detail::writeGuest<f32>(0x104c305cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3014u, 1.0f);
    detail::writeGuest<f32>(0x104c3018u, 0.0f);
    detail::writeGuest<f32>(0x104c301cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3058u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3054u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3038u, 1.0f);
    detail::writeGuest<f32>(0x104c3034u, 0.0f);
    detail::writeGuest<f32>(0x104c3040u, 0.5f);
    detail::writeGuest<f32>(0x104c3000u, 0.5f);
    detail::writeGuest<f32>(0x104c2ff4u, 1.0f);
    detail::writeGuest<f32>(0x104c2ff8u, 1.0f);
    detail::writeGuest<f32>(0x104c2ffcu, 0.0f);
    detail::writeGuest<f32>(0x104c302cu, 1.0f);
    detail::writeGuest<f32>(0x104c3028u, 1.0f);
    detail::writeGuest<f32>(0x104c3024u, 0.0f);
    detail::writeGuest<f32>(0x104c3010u, 1.0f);
    detail::writeGuest<f32>(0x104c3004u, 1.0f);
    detail::writeGuest<f32>(0x104c300cu, 1.0f);
    detail::writeGuest<f32>(0x104c3008u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023dbf84, &action_helper_023dbf84);

ksys::act::ai::ActionBase* action_helper_023dc4e8(void* param_p0) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x1a);
    u32 mval_2 = 0x100a4d98u;
    if (!((static_cast<s32>(static_cast<u32>(flag_1)) == 0))) {
        mval_2 = 0x100a4d88u;
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x037946f0u, param_p0, mval_2, 0x0u, 0x0u,
                                                       0x0u, -1.0f);
}
BOTW_EXPORT(0x023dc4e8, &action_helper_023dc4e8);

ksys::act::ai::ActionBase* action_helper_023dc7f0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c3074u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x3074u);
    detail::writeGuest<f32>(0x104c3068u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c3070u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c3064u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c306cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3094u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x3094u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c3071u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3084u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x3084u);
    detail::writeGuest<f32>(0x104c30b0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c30c0u, 1.0f);
    detail::writeGuest<f32>(0x104c30e8u, 0.0f);
    detail::writeGuest<f32>(0x104c30e4u, 1.0f);
    detail::writeGuest<f32>(0x104c30d0u, 0.5f);
    detail::writeGuest<u32>(0x104c3060u, 0x0u);
    detail::writeGuest<f32>(0x104c30ecu, 0.0f);
    detail::writeGuest<f32>(0x104c30f0u, 0.5f);
    detail::writeGuest<f32>(0x104c3114u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3114u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c30c4u, 1.0f);
    detail::writeGuest<f32>(0x104c30bcu, 1.0f);
    detail::writeGuest<f32>(0x104c3124u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3124u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c30f8u, 1.0f);
    detail::writeGuest<f32>(0x104c30fcu, 0.0f);
    detail::writeGuest<f32>(0x104c30c8u, 1.0f);
    detail::writeGuest<f32>(0x104c30ccu, 1.0f);
    detail::writeGuest<f32>(0x104c30b4u, 1.0f);
    detail::writeGuest<f32>(0x104c30b8u, 1.0f);
    detail::writeGuest<f32>(0x104c30acu, 0.5f);
    detail::writeGuest<f32>(0x104c3100u, 1.0f);
    detail::writeGuest<f32>(0x104c30a8u, 0.5f);
    detail::writeGuest<f32>(0x104c30e0u, 1.0f);
    detail::writeGuest<f32>(0x104c30d4u, 1.0f);
    detail::writeGuest<f32>(0x104c30dcu, 0.0f);
    detail::writeGuest<f32>(0x104c30f4u, 0.0f);
    detail::writeGuest<f32>(0x104c30d8u, 0.0f);
    detail::writeGuest<f32>(0x104c3104u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x3104u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3134u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3134u);
    detail::writeGuest<f32>(0x104c30a4u, 0.5f);
    detail::writeGuest<f32>(0x104c3180u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c318cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3194u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3194u);
    detail::writeGuest<f32>(0x104c3170u, 0.5f);
    detail::writeGuest<f32>(0x104c31acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3164u, 1.0f);
    detail::writeGuest<f32>(0x104c3168u, 0.0f);
    detail::writeGuest<f32>(0x104c316cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c31a8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c31a4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3188u, 1.0f);
    detail::writeGuest<f32>(0x104c3184u, 0.0f);
    detail::writeGuest<f32>(0x104c3190u, 0.5f);
    detail::writeGuest<f32>(0x104c3150u, 0.5f);
    detail::writeGuest<f32>(0x104c3144u, 1.0f);
    detail::writeGuest<f32>(0x104c3148u, 1.0f);
    detail::writeGuest<f32>(0x104c314cu, 0.0f);
    detail::writeGuest<f32>(0x104c317cu, 1.0f);
    detail::writeGuest<f32>(0x104c3178u, 1.0f);
    detail::writeGuest<f32>(0x104c3174u, 0.0f);
    detail::writeGuest<f32>(0x104c3160u, 1.0f);
    detail::writeGuest<f32>(0x104c3154u, 1.0f);
    detail::writeGuest<f32>(0x104c315cu, 1.0f);
    detail::writeGuest<f32>(0x104c3158u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023dc7f0, &action_helper_023dc7f0);

ksys::act::ai::ActionBase* action_helper_023deb24(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c31c4u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x31c4u);
    detail::writeGuest<f32>(0x104c31b8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c31c0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c31b4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c31bcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c31e4u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x31e4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c31c1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c31d4u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x31d4u);
    detail::writeGuest<f32>(0x104c3200u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3210u, 1.0f);
    detail::writeGuest<f32>(0x104c3238u, 0.0f);
    detail::writeGuest<f32>(0x104c3234u, 1.0f);
    detail::writeGuest<f32>(0x104c3220u, 0.5f);
    detail::writeGuest<u32>(0x104c31b0u, 0x0u);
    detail::writeGuest<f32>(0x104c323cu, 0.0f);
    detail::writeGuest<f32>(0x104c3240u, 0.5f);
    detail::writeGuest<f32>(0x104c3264u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3264u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3214u, 1.0f);
    detail::writeGuest<f32>(0x104c320cu, 1.0f);
    detail::writeGuest<f32>(0x104c3274u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3274u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3248u, 1.0f);
    detail::writeGuest<f32>(0x104c324cu, 0.0f);
    detail::writeGuest<f32>(0x104c3218u, 1.0f);
    detail::writeGuest<f32>(0x104c321cu, 1.0f);
    detail::writeGuest<f32>(0x104c3204u, 1.0f);
    detail::writeGuest<f32>(0x104c3208u, 1.0f);
    detail::writeGuest<f32>(0x104c31fcu, 0.5f);
    detail::writeGuest<f32>(0x104c3250u, 1.0f);
    detail::writeGuest<f32>(0x104c31f8u, 0.5f);
    detail::writeGuest<f32>(0x104c3230u, 1.0f);
    detail::writeGuest<f32>(0x104c3224u, 1.0f);
    detail::writeGuest<f32>(0x104c322cu, 0.0f);
    detail::writeGuest<f32>(0x104c3244u, 0.0f);
    detail::writeGuest<f32>(0x104c3228u, 0.0f);
    detail::writeGuest<f32>(0x104c3254u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x3254u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3284u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3284u);
    detail::writeGuest<f32>(0x104c31f4u, 0.5f);
    detail::writeGuest<f32>(0x104c32d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c32dcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c32e4u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x32e4u);
    detail::writeGuest<f32>(0x104c32c0u, 0.5f);
    detail::writeGuest<f32>(0x104c32fcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c32b4u, 1.0f);
    detail::writeGuest<f32>(0x104c32b8u, 0.0f);
    detail::writeGuest<f32>(0x104c32bcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c32f8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c32f4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c32d8u, 1.0f);
    detail::writeGuest<f32>(0x104c32d4u, 0.0f);
    detail::writeGuest<f32>(0x104c32e0u, 0.5f);
    detail::writeGuest<f32>(0x104c32a0u, 0.5f);
    detail::writeGuest<f32>(0x104c3294u, 1.0f);
    detail::writeGuest<f32>(0x104c3298u, 1.0f);
    detail::writeGuest<f32>(0x104c329cu, 0.0f);
    detail::writeGuest<f32>(0x104c32ccu, 1.0f);
    detail::writeGuest<f32>(0x104c32c8u, 1.0f);
    detail::writeGuest<f32>(0x104c32c4u, 0.0f);
    detail::writeGuest<f32>(0x104c32b0u, 1.0f);
    detail::writeGuest<f32>(0x104c32a4u, 1.0f);
    detail::writeGuest<f32>(0x104c32acu, 1.0f);
    detail::writeGuest<f32>(0x104c32a8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023deb24, &action_helper_023deb24);

ksys::act::ai::ActionBase* action_helper_023df964(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c3314u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x3314u);
    detail::writeGuest<f32>(0x104c3308u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c3310u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c3304u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c330cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3334u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x3334u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c3311u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3324u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x3324u);
    detail::writeGuest<f32>(0x104c3350u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3360u, 1.0f);
    detail::writeGuest<f32>(0x104c3388u, 0.0f);
    detail::writeGuest<f32>(0x104c3384u, 1.0f);
    detail::writeGuest<f32>(0x104c3370u, 0.5f);
    detail::writeGuest<u32>(0x104c3300u, 0x0u);
    detail::writeGuest<f32>(0x104c338cu, 0.0f);
    detail::writeGuest<f32>(0x104c3390u, 0.5f);
    detail::writeGuest<f32>(0x104c33b4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x33b4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3364u, 1.0f);
    detail::writeGuest<f32>(0x104c335cu, 1.0f);
    detail::writeGuest<f32>(0x104c33c4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x33c4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3398u, 1.0f);
    detail::writeGuest<f32>(0x104c339cu, 0.0f);
    detail::writeGuest<f32>(0x104c3368u, 1.0f);
    detail::writeGuest<f32>(0x104c336cu, 1.0f);
    detail::writeGuest<f32>(0x104c3354u, 1.0f);
    detail::writeGuest<f32>(0x104c3358u, 1.0f);
    detail::writeGuest<f32>(0x104c334cu, 0.5f);
    detail::writeGuest<f32>(0x104c33a0u, 1.0f);
    detail::writeGuest<f32>(0x104c3348u, 0.5f);
    detail::writeGuest<f32>(0x104c3380u, 1.0f);
    detail::writeGuest<f32>(0x104c3374u, 1.0f);
    detail::writeGuest<f32>(0x104c337cu, 0.0f);
    detail::writeGuest<f32>(0x104c3394u, 0.0f);
    detail::writeGuest<f32>(0x104c3378u, 0.0f);
    detail::writeGuest<f32>(0x104c33a4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x33a4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c33d4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x33d4u);
    detail::writeGuest<f32>(0x104c3344u, 0.5f);
    detail::writeGuest<f32>(0x104c3420u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c342cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3434u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3434u);
    detail::writeGuest<f32>(0x104c3410u, 0.5f);
    detail::writeGuest<f32>(0x104c344cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3404u, 1.0f);
    detail::writeGuest<f32>(0x104c3408u, 0.0f);
    detail::writeGuest<f32>(0x104c340cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3448u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3444u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3428u, 1.0f);
    detail::writeGuest<f32>(0x104c3424u, 0.0f);
    detail::writeGuest<f32>(0x104c3430u, 0.5f);
    detail::writeGuest<f32>(0x104c33f0u, 0.5f);
    detail::writeGuest<f32>(0x104c33e4u, 1.0f);
    detail::writeGuest<f32>(0x104c33e8u, 1.0f);
    detail::writeGuest<f32>(0x104c33ecu, 0.0f);
    detail::writeGuest<f32>(0x104c341cu, 1.0f);
    detail::writeGuest<f32>(0x104c3418u, 1.0f);
    detail::writeGuest<f32>(0x104c3414u, 0.0f);
    detail::writeGuest<f32>(0x104c3400u, 1.0f);
    detail::writeGuest<f32>(0x104c33f4u, 1.0f);
    detail::writeGuest<f32>(0x104c33fcu, 1.0f);
    detail::writeGuest<f32>(0x104c33f8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023df964, &action_helper_023df964);

ksys::act::ai::ActionBase* action_helper_023dff78() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023dff78, &action_helper_023dff78);

ksys::act::ai::ActionBase* action_helper_023e0320(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c3464u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x3464u);
    detail::writeGuest<f32>(0x104c3458u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c3460u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c3454u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c345cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3484u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x3484u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c3461u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3474u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x3474u);
    detail::writeGuest<f32>(0x104c34a0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c34b0u, 1.0f);
    detail::writeGuest<f32>(0x104c34d8u, 0.0f);
    detail::writeGuest<f32>(0x104c34d4u, 1.0f);
    detail::writeGuest<f32>(0x104c34c0u, 0.5f);
    detail::writeGuest<u32>(0x104c3450u, 0x0u);
    detail::writeGuest<f32>(0x104c34dcu, 0.0f);
    detail::writeGuest<f32>(0x104c34e0u, 0.5f);
    detail::writeGuest<f32>(0x104c3504u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3504u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c34b4u, 1.0f);
    detail::writeGuest<f32>(0x104c34acu, 1.0f);
    detail::writeGuest<f32>(0x104c3514u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3514u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c34e8u, 1.0f);
    detail::writeGuest<f32>(0x104c34ecu, 0.0f);
    detail::writeGuest<f32>(0x104c34b8u, 1.0f);
    detail::writeGuest<f32>(0x104c34bcu, 1.0f);
    detail::writeGuest<f32>(0x104c34a4u, 1.0f);
    detail::writeGuest<f32>(0x104c34a8u, 1.0f);
    detail::writeGuest<f32>(0x104c349cu, 0.5f);
    detail::writeGuest<f32>(0x104c34f0u, 1.0f);
    detail::writeGuest<f32>(0x104c3498u, 0.5f);
    detail::writeGuest<f32>(0x104c34d0u, 1.0f);
    detail::writeGuest<f32>(0x104c34c4u, 1.0f);
    detail::writeGuest<f32>(0x104c34ccu, 0.0f);
    detail::writeGuest<f32>(0x104c34e4u, 0.0f);
    detail::writeGuest<f32>(0x104c34c8u, 0.0f);
    detail::writeGuest<f32>(0x104c34f4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x34f4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3524u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3524u);
    detail::writeGuest<f32>(0x104c3494u, 0.5f);
    detail::writeGuest<f32>(0x104c3570u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c357cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3584u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3584u);
    detail::writeGuest<f32>(0x104c3560u, 0.5f);
    detail::writeGuest<f32>(0x104c359cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3554u, 1.0f);
    detail::writeGuest<f32>(0x104c3558u, 0.0f);
    detail::writeGuest<f32>(0x104c355cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3598u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3594u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3578u, 1.0f);
    detail::writeGuest<f32>(0x104c3574u, 0.0f);
    detail::writeGuest<f32>(0x104c3580u, 0.5f);
    detail::writeGuest<f32>(0x104c3540u, 0.5f);
    detail::writeGuest<f32>(0x104c3534u, 1.0f);
    detail::writeGuest<f32>(0x104c3538u, 1.0f);
    detail::writeGuest<f32>(0x104c353cu, 0.0f);
    detail::writeGuest<f32>(0x104c356cu, 1.0f);
    detail::writeGuest<f32>(0x104c3568u, 1.0f);
    detail::writeGuest<f32>(0x104c3564u, 0.0f);
    detail::writeGuest<f32>(0x104c3550u, 1.0f);
    detail::writeGuest<f32>(0x104c3544u, 1.0f);
    detail::writeGuest<f32>(0x104c354cu, 1.0f);
    detail::writeGuest<f32>(0x104c3548u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023e0320, &action_helper_023e0320);

ksys::act::ai::ActionBase* action_helper_023e1d48(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c35c4u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x35c4u);
    detail::writeGuest<f32>(0x104c35b8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c35c0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c35b4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c35bcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c35e4u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x35e4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c35c1u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c3600u, 0.5f);
    detail::writeGuest<f32>(0x104c35d4u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x35d4u);
    detail::writeGuest<f32>(0x104c3610u, 1.0f);
    detail::writeGuest<f32>(0x104c3638u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c3620u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3634u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c35a0u, 0x0u);
    detail::writeGuest<f32>(0x104c3614u, 1.0f);
    detail::writeGuest<f32>(0x104c3654u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3654u);
    detail::writeGuest<f32>(0x104c3648u, 1.0f);
    detail::writeGuest<f32>(0x104c364cu, 0.0f);
    detail::writeGuest<f32>(0x104c3650u, 1.0f);
    detail::writeGuest<f32>(0x104c363cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3664u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3664u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c3618u, 1.0f);
    detail::writeGuest<f32>(0x104c361cu, 1.0f);
    detail::writeGuest<f32>(0x104c3674u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x3674u);
    detail::writeGuest<f32>(0x104c360cu, 1.0f);
    detail::writeGuest<f32>(0x104c3640u, 0.5f);
    detail::writeGuest<f32>(0x104c3604u, 1.0f);
    detail::writeGuest<f32>(0x104c3608u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3644u, 0.0f);
    detail::writeGuest<f32>(0x104c35fcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3630u, 1.0f);
    detail::writeGuest<f32>(0x104c3684u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3684u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c35f8u, 0.5f);
    detail::writeGuest<f32>(0x104c3624u, 1.0f);
    detail::writeGuest<f32>(0x104c362cu, 0.0f);
    detail::writeGuest<f32>(0x104c3628u, 0.0f);
    detail::writeGuest<f32>(0x104c36a0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c36d0u, 1.0f);
    detail::writeGuest<f32>(0x104c35f4u, 0.5f);
    detail::writeGuest<f32>(0x104c36c0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c36e4u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x36e4u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c36b0u, 1.0f);
    detail::writeGuest<f32>(0x104c36dcu, 1.0f);
    detail::writeGuest<u32>(0x104c35acu, 0x0u);
    detail::writeGuest<f32>(0x104c36fcu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c35a8u, 0x0u);
    detail::writeGuest<f32>(0x104c36f8u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c35a4u, 0x0u);
    detail::writeGuest<f32>(0x104c36ccu, 1.0f);
    detail::writeGuest<f32>(0x104c36d8u, 1.0f);
    detail::writeGuest<f32>(0x104c36e0u, 0.5f);
    detail::writeGuest<f32>(0x104c36acu, 1.0f);
    detail::writeGuest<f32>(0x104c36a8u, 0.0f);
    detail::writeGuest<f32>(0x104c36b4u, 1.0f);
    detail::writeGuest<f32>(0x104c36b8u, 0.0f);
    detail::writeGuest<f32>(0x104c36bcu, 1.0f);
    detail::writeGuest<f32>(0x104c36c8u, 1.0f);
    detail::writeGuest<f32>(0x104c36c4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3694u, 1.0f);
    detail::writeGuest<f32>(0x104c3698u, 1.0f);
    detail::writeGuest<f32>(0x104c369cu, 0.0f);
    detail::writeGuest<f32>(0x104c36f4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c36d4u, 0.0f);
    detail::writeGuest<u32>(0x104c35b0u, 0x0u);
    detail::writeGuest<f32>(0x104c36a4u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023e1d48, &action_helper_023e1d48);

ksys::act::ai::ActionBase* action_helper_023e29a0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c3714u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x3714u);
    detail::writeGuest<f32>(0x104c3708u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c3710u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c3704u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c370cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3734u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x3734u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c3711u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3724u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x3724u);
    detail::writeGuest<f32>(0x104c3750u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3760u, 1.0f);
    detail::writeGuest<f32>(0x104c3788u, 0.0f);
    detail::writeGuest<f32>(0x104c3784u, 1.0f);
    detail::writeGuest<f32>(0x104c3770u, 0.5f);
    detail::writeGuest<u32>(0x104c3700u, 0x0u);
    detail::writeGuest<f32>(0x104c378cu, 0.0f);
    detail::writeGuest<f32>(0x104c3790u, 0.5f);
    detail::writeGuest<f32>(0x104c37b4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x37b4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3764u, 1.0f);
    detail::writeGuest<f32>(0x104c375cu, 1.0f);
    detail::writeGuest<f32>(0x104c37c4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x37c4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3798u, 1.0f);
    detail::writeGuest<f32>(0x104c379cu, 0.0f);
    detail::writeGuest<f32>(0x104c3768u, 1.0f);
    detail::writeGuest<f32>(0x104c376cu, 1.0f);
    detail::writeGuest<f32>(0x104c3754u, 1.0f);
    detail::writeGuest<f32>(0x104c3758u, 1.0f);
    detail::writeGuest<f32>(0x104c374cu, 0.5f);
    detail::writeGuest<f32>(0x104c37a0u, 1.0f);
    detail::writeGuest<f32>(0x104c3748u, 0.5f);
    detail::writeGuest<f32>(0x104c3780u, 1.0f);
    detail::writeGuest<f32>(0x104c3774u, 1.0f);
    detail::writeGuest<f32>(0x104c377cu, 0.0f);
    detail::writeGuest<f32>(0x104c3794u, 0.0f);
    detail::writeGuest<f32>(0x104c3778u, 0.0f);
    detail::writeGuest<f32>(0x104c37a4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x37a4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c37d4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x37d4u);
    detail::writeGuest<f32>(0x104c3744u, 0.5f);
    detail::writeGuest<f32>(0x104c3820u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c382cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3834u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3834u);
    detail::writeGuest<f32>(0x104c3810u, 0.5f);
    detail::writeGuest<f32>(0x104c384cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3804u, 1.0f);
    detail::writeGuest<f32>(0x104c3808u, 0.0f);
    detail::writeGuest<f32>(0x104c380cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3848u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3844u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3828u, 1.0f);
    detail::writeGuest<f32>(0x104c3824u, 0.0f);
    detail::writeGuest<f32>(0x104c3830u, 0.5f);
    detail::writeGuest<f32>(0x104c37f0u, 0.5f);
    detail::writeGuest<f32>(0x104c37e4u, 1.0f);
    detail::writeGuest<f32>(0x104c37e8u, 1.0f);
    detail::writeGuest<f32>(0x104c37ecu, 0.0f);
    detail::writeGuest<f32>(0x104c381cu, 1.0f);
    detail::writeGuest<f32>(0x104c3818u, 1.0f);
    detail::writeGuest<f32>(0x104c3814u, 0.0f);
    detail::writeGuest<f32>(0x104c3800u, 1.0f);
    detail::writeGuest<f32>(0x104c37f4u, 1.0f);
    detail::writeGuest<f32>(0x104c37fcu, 1.0f);
    detail::writeGuest<f32>(0x104c37f8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023e29a0, &action_helper_023e29a0);

ksys::act::ai::ActionBase* action_helper_023e40cc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c3864u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x3864u);
    detail::writeGuest<f32>(0x104c3858u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c3860u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c3854u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c385cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3884u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x3884u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c3861u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3874u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x3874u);
    detail::writeGuest<f32>(0x104c38a0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c38b0u, 1.0f);
    detail::writeGuest<f32>(0x104c38d8u, 0.0f);
    detail::writeGuest<f32>(0x104c38d4u, 1.0f);
    detail::writeGuest<f32>(0x104c38c0u, 0.5f);
    detail::writeGuest<u32>(0x104c3850u, 0x0u);
    detail::writeGuest<f32>(0x104c38dcu, 0.0f);
    detail::writeGuest<f32>(0x104c38e0u, 0.5f);
    detail::writeGuest<f32>(0x104c3904u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3904u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c38b4u, 1.0f);
    detail::writeGuest<f32>(0x104c38acu, 1.0f);
    detail::writeGuest<f32>(0x104c3914u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3914u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c38e8u, 1.0f);
    detail::writeGuest<f32>(0x104c38ecu, 0.0f);
    detail::writeGuest<f32>(0x104c38b8u, 1.0f);
    detail::writeGuest<f32>(0x104c38bcu, 1.0f);
    detail::writeGuest<f32>(0x104c38a4u, 1.0f);
    detail::writeGuest<f32>(0x104c38a8u, 1.0f);
    detail::writeGuest<f32>(0x104c389cu, 0.5f);
    detail::writeGuest<f32>(0x104c38f0u, 1.0f);
    detail::writeGuest<f32>(0x104c3898u, 0.5f);
    detail::writeGuest<f32>(0x104c38d0u, 1.0f);
    detail::writeGuest<f32>(0x104c38c4u, 1.0f);
    detail::writeGuest<f32>(0x104c38ccu, 0.0f);
    detail::writeGuest<f32>(0x104c38e4u, 0.0f);
    detail::writeGuest<f32>(0x104c38c8u, 0.0f);
    detail::writeGuest<f32>(0x104c38f4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x38f4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3924u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3924u);
    detail::writeGuest<f32>(0x104c3894u, 0.5f);
    detail::writeGuest<f32>(0x104c3970u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c397cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3984u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3984u);
    detail::writeGuest<f32>(0x104c3960u, 0.5f);
    detail::writeGuest<f32>(0x104c399cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3954u, 1.0f);
    detail::writeGuest<f32>(0x104c3958u, 0.0f);
    detail::writeGuest<f32>(0x104c395cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3998u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3994u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3978u, 1.0f);
    detail::writeGuest<f32>(0x104c3974u, 0.0f);
    detail::writeGuest<f32>(0x104c3980u, 0.5f);
    detail::writeGuest<f32>(0x104c3940u, 0.5f);
    detail::writeGuest<f32>(0x104c3934u, 1.0f);
    detail::writeGuest<f32>(0x104c3938u, 1.0f);
    detail::writeGuest<f32>(0x104c393cu, 0.0f);
    detail::writeGuest<f32>(0x104c396cu, 1.0f);
    detail::writeGuest<f32>(0x104c3968u, 1.0f);
    detail::writeGuest<f32>(0x104c3964u, 0.0f);
    detail::writeGuest<f32>(0x104c3950u, 1.0f);
    detail::writeGuest<f32>(0x104c3944u, 1.0f);
    detail::writeGuest<f32>(0x104c394cu, 1.0f);
    detail::writeGuest<f32>(0x104c3948u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023e40cc, &action_helper_023e40cc);

ksys::act::ai::ActionBase* action_helper_023e519c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c39b4u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x39b4u);
    detail::writeGuest<f32>(0x104c39a8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c39b0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c39a4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c39acu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c39d4u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x39d4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c39b1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c39c4u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x39c4u);
    detail::writeGuest<f32>(0x104c39f0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3a00u, 1.0f);
    detail::writeGuest<f32>(0x104c3a28u, 0.0f);
    detail::writeGuest<f32>(0x104c3a24u, 1.0f);
    detail::writeGuest<f32>(0x104c3a10u, 0.5f);
    detail::writeGuest<u32>(0x104c39a0u, 0x0u);
    detail::writeGuest<f32>(0x104c3a2cu, 0.0f);
    detail::writeGuest<f32>(0x104c3a30u, 0.5f);
    detail::writeGuest<f32>(0x104c3a54u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3a54u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3a04u, 1.0f);
    detail::writeGuest<f32>(0x104c39fcu, 1.0f);
    detail::writeGuest<f32>(0x104c3a64u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3a64u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3a38u, 1.0f);
    detail::writeGuest<f32>(0x104c3a3cu, 0.0f);
    detail::writeGuest<f32>(0x104c3a08u, 1.0f);
    detail::writeGuest<f32>(0x104c3a0cu, 1.0f);
    detail::writeGuest<f32>(0x104c39f4u, 1.0f);
    detail::writeGuest<f32>(0x104c39f8u, 1.0f);
    detail::writeGuest<f32>(0x104c39ecu, 0.5f);
    detail::writeGuest<f32>(0x104c3a40u, 1.0f);
    detail::writeGuest<f32>(0x104c39e8u, 0.5f);
    detail::writeGuest<f32>(0x104c3a20u, 1.0f);
    detail::writeGuest<f32>(0x104c3a14u, 1.0f);
    detail::writeGuest<f32>(0x104c3a1cu, 0.0f);
    detail::writeGuest<f32>(0x104c3a34u, 0.0f);
    detail::writeGuest<f32>(0x104c3a18u, 0.0f);
    detail::writeGuest<f32>(0x104c3a44u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x3a44u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3a74u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3a74u);
    detail::writeGuest<f32>(0x104c39e4u, 0.5f);
    detail::writeGuest<f32>(0x104c3ac0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3accu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3ad4u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3ad4u);
    detail::writeGuest<f32>(0x104c3ab0u, 0.5f);
    detail::writeGuest<f32>(0x104c3aecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3aa4u, 1.0f);
    detail::writeGuest<f32>(0x104c3aa8u, 0.0f);
    detail::writeGuest<f32>(0x104c3aacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3ae8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3ae4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3ac8u, 1.0f);
    detail::writeGuest<f32>(0x104c3ac4u, 0.0f);
    detail::writeGuest<f32>(0x104c3ad0u, 0.5f);
    detail::writeGuest<f32>(0x104c3a90u, 0.5f);
    detail::writeGuest<f32>(0x104c3a84u, 1.0f);
    detail::writeGuest<f32>(0x104c3a88u, 1.0f);
    detail::writeGuest<f32>(0x104c3a8cu, 0.0f);
    detail::writeGuest<f32>(0x104c3abcu, 1.0f);
    detail::writeGuest<f32>(0x104c3ab8u, 1.0f);
    detail::writeGuest<f32>(0x104c3ab4u, 0.0f);
    detail::writeGuest<f32>(0x104c3aa0u, 1.0f);
    detail::writeGuest<f32>(0x104c3a94u, 1.0f);
    detail::writeGuest<f32>(0x104c3a9cu, 1.0f);
    detail::writeGuest<f32>(0x104c3a98u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023e519c, &action_helper_023e519c);

ksys::act::ai::ActionBase* action_helper_023e5464(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x40);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x023e5464, &action_helper_023e5464);

ksys::act::ai::ActionBase* action_helper_023e5680() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x023e6be8u);
}
BOTW_EXPORT(0x023e5680, &action_helper_023e5680);

ksys::act::ai::ActionBase* action_helper_023e5ae0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x2u);
}
BOTW_EXPORT(0x023e5ae0, &action_helper_023e5ae0);

ksys::act::ai::ActionBase* action_helper_023e5bb4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c3b14u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x3b14u);
    detail::writeGuest<f32>(0x104c3b08u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c3b10u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c3b04u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c3b0cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3b34u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x3b34u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c3b11u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3b24u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x3b24u);
    detail::writeGuest<f32>(0x104c3b50u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3b60u, 1.0f);
    detail::writeGuest<f32>(0x104c3b88u, 0.0f);
    detail::writeGuest<f32>(0x104c3b84u, 1.0f);
    detail::writeGuest<f32>(0x104c3b70u, 0.5f);
    detail::writeGuest<u32>(0x104c3b00u, 0x0u);
    detail::writeGuest<f32>(0x104c3b8cu, 0.0f);
    detail::writeGuest<f32>(0x104c3b90u, 0.5f);
    detail::writeGuest<f32>(0x104c3bb4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3bb4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3b64u, 1.0f);
    detail::writeGuest<f32>(0x104c3b5cu, 1.0f);
    detail::writeGuest<f32>(0x104c3bc4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3bc4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3b98u, 1.0f);
    detail::writeGuest<f32>(0x104c3b9cu, 0.0f);
    detail::writeGuest<f32>(0x104c3b68u, 1.0f);
    detail::writeGuest<f32>(0x104c3b6cu, 1.0f);
    detail::writeGuest<f32>(0x104c3b54u, 1.0f);
    detail::writeGuest<f32>(0x104c3b58u, 1.0f);
    detail::writeGuest<f32>(0x104c3b4cu, 0.5f);
    detail::writeGuest<f32>(0x104c3ba0u, 1.0f);
    detail::writeGuest<f32>(0x104c3b48u, 0.5f);
    detail::writeGuest<f32>(0x104c3b80u, 1.0f);
    detail::writeGuest<f32>(0x104c3b74u, 1.0f);
    detail::writeGuest<f32>(0x104c3b7cu, 0.0f);
    detail::writeGuest<f32>(0x104c3b94u, 0.0f);
    detail::writeGuest<f32>(0x104c3b78u, 0.0f);
    detail::writeGuest<f32>(0x104c3ba4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x3ba4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3bd4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3bd4u);
    detail::writeGuest<f32>(0x104c3b44u, 0.5f);
    detail::writeGuest<f32>(0x104c3c20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3c2cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3c34u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3c34u);
    detail::writeGuest<f32>(0x104c3c10u, 0.5f);
    detail::writeGuest<f32>(0x104c3c4cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3c04u, 1.0f);
    detail::writeGuest<f32>(0x104c3c08u, 0.0f);
    detail::writeGuest<f32>(0x104c3c0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3c48u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3c44u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3c28u, 1.0f);
    detail::writeGuest<f32>(0x104c3c24u, 0.0f);
    detail::writeGuest<f32>(0x104c3c30u, 0.5f);
    detail::writeGuest<f32>(0x104c3bf0u, 0.5f);
    detail::writeGuest<f32>(0x104c3be4u, 1.0f);
    detail::writeGuest<f32>(0x104c3be8u, 1.0f);
    detail::writeGuest<f32>(0x104c3becu, 0.0f);
    detail::writeGuest<f32>(0x104c3c1cu, 1.0f);
    detail::writeGuest<f32>(0x104c3c18u, 1.0f);
    detail::writeGuest<f32>(0x104c3c14u, 0.0f);
    detail::writeGuest<f32>(0x104c3c00u, 1.0f);
    detail::writeGuest<f32>(0x104c3bf4u, 1.0f);
    detail::writeGuest<f32>(0x104c3bfcu, 1.0f);
    detail::writeGuest<f32>(0x104c3bf8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023e5bb4, &action_helper_023e5bb4);

ksys::act::ai::ActionBase* action_helper_023e7380(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c3c74u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x3c74u);
    detail::writeGuest<f32>(0x104c3c68u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c3c70u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c3c64u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c3c6cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3c94u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x3c94u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c3c71u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c3cb0u, 0.5f);
    detail::writeGuest<f32>(0x104c3c84u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x3c84u);
    detail::writeGuest<f32>(0x104c3cc0u, 1.0f);
    detail::writeGuest<f32>(0x104c3ce8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c3cd0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3ce4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c3c50u, 0x0u);
    detail::writeGuest<f32>(0x104c3cc4u, 1.0f);
    detail::writeGuest<f32>(0x104c3d04u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3d04u);
    detail::writeGuest<f32>(0x104c3cf8u, 1.0f);
    detail::writeGuest<f32>(0x104c3cfcu, 0.0f);
    detail::writeGuest<f32>(0x104c3d00u, 1.0f);
    detail::writeGuest<f32>(0x104c3cecu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3d14u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3d14u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c3cc8u, 1.0f);
    detail::writeGuest<f32>(0x104c3cccu, 1.0f);
    detail::writeGuest<f32>(0x104c3d24u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x3d24u);
    detail::writeGuest<f32>(0x104c3cbcu, 1.0f);
    detail::writeGuest<f32>(0x104c3cf0u, 0.5f);
    detail::writeGuest<f32>(0x104c3cb4u, 1.0f);
    detail::writeGuest<f32>(0x104c3cb8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3cf4u, 0.0f);
    detail::writeGuest<f32>(0x104c3cacu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3ce0u, 1.0f);
    detail::writeGuest<f32>(0x104c3d34u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3d34u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3ca8u, 0.5f);
    detail::writeGuest<f32>(0x104c3cd4u, 1.0f);
    detail::writeGuest<f32>(0x104c3cdcu, 0.0f);
    detail::writeGuest<f32>(0x104c3cd8u, 0.0f);
    detail::writeGuest<f32>(0x104c3d50u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c3d80u, 1.0f);
    detail::writeGuest<f32>(0x104c3ca4u, 0.5f);
    detail::writeGuest<f32>(0x104c3d70u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3d94u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3d94u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3d60u, 1.0f);
    detail::writeGuest<f32>(0x104c3d8cu, 1.0f);
    detail::writeGuest<u32>(0x104c3c5cu, 0x0u);
    detail::writeGuest<f32>(0x104c3dacu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c3c58u, 0x0u);
    detail::writeGuest<f32>(0x104c3da8u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c3c54u, 0x0u);
    detail::writeGuest<f32>(0x104c3d7cu, 1.0f);
    detail::writeGuest<f32>(0x104c3d88u, 1.0f);
    detail::writeGuest<f32>(0x104c3d90u, 0.5f);
    detail::writeGuest<f32>(0x104c3d5cu, 1.0f);
    detail::writeGuest<f32>(0x104c3d58u, 0.0f);
    detail::writeGuest<f32>(0x104c3d64u, 1.0f);
    detail::writeGuest<f32>(0x104c3d68u, 0.0f);
    detail::writeGuest<f32>(0x104c3d6cu, 1.0f);
    detail::writeGuest<f32>(0x104c3d78u, 1.0f);
    detail::writeGuest<f32>(0x104c3d74u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3d44u, 1.0f);
    detail::writeGuest<f32>(0x104c3d48u, 1.0f);
    detail::writeGuest<f32>(0x104c3d4cu, 0.0f);
    detail::writeGuest<f32>(0x104c3da4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3d84u, 0.0f);
    detail::writeGuest<u32>(0x104c3c60u, 0x0u);
    detail::writeGuest<f32>(0x104c3d54u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023e7380, &action_helper_023e7380);

ksys::act::ai::ActionBase* action_helper_023e7acc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x40);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x023e7acc, &action_helper_023e7acc);

ksys::act::ai::ActionBase* action_helper_023e7ad4(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x30u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x023e7ad4, &action_helper_023e7ad4);

ksys::act::ai::ActionBase* action_helper_023e7dd0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c3dc4u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x3dc4u);
    detail::writeGuest<f32>(0x104c3db8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c3dc0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c3db4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c3dbcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3de4u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x3de4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c3dc1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c3dd4u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x3dd4u);
    detail::writeGuest<f32>(0x104c3e00u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3e10u, 1.0f);
    detail::writeGuest<f32>(0x104c3e38u, 0.0f);
    detail::writeGuest<f32>(0x104c3e34u, 1.0f);
    detail::writeGuest<f32>(0x104c3e20u, 0.5f);
    detail::writeGuest<u32>(0x104c3db0u, 0x0u);
    detail::writeGuest<f32>(0x104c3e3cu, 0.0f);
    detail::writeGuest<f32>(0x104c3e40u, 0.5f);
    detail::writeGuest<f32>(0x104c3e64u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x3e64u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3e14u, 1.0f);
    detail::writeGuest<f32>(0x104c3e0cu, 1.0f);
    detail::writeGuest<f32>(0x104c3e74u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x3e74u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3e48u, 1.0f);
    detail::writeGuest<f32>(0x104c3e4cu, 0.0f);
    detail::writeGuest<f32>(0x104c3e18u, 1.0f);
    detail::writeGuest<f32>(0x104c3e1cu, 1.0f);
    detail::writeGuest<f32>(0x104c3e04u, 1.0f);
    detail::writeGuest<f32>(0x104c3e08u, 1.0f);
    detail::writeGuest<f32>(0x104c3dfcu, 0.5f);
    detail::writeGuest<f32>(0x104c3e50u, 1.0f);
    detail::writeGuest<f32>(0x104c3df8u, 0.5f);
    detail::writeGuest<f32>(0x104c3e30u, 1.0f);
    detail::writeGuest<f32>(0x104c3e24u, 1.0f);
    detail::writeGuest<f32>(0x104c3e2cu, 0.0f);
    detail::writeGuest<f32>(0x104c3e44u, 0.0f);
    detail::writeGuest<f32>(0x104c3e28u, 0.0f);
    detail::writeGuest<f32>(0x104c3e54u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x3e54u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c3e84u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x3e84u);
    detail::writeGuest<f32>(0x104c3df4u, 0.5f);
    detail::writeGuest<f32>(0x104c3ed0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c3edcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c3ee4u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x3ee4u);
    detail::writeGuest<f32>(0x104c3ec0u, 0.5f);
    detail::writeGuest<f32>(0x104c3efcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3eb4u, 1.0f);
    detail::writeGuest<f32>(0x104c3eb8u, 0.0f);
    detail::writeGuest<f32>(0x104c3ebcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c3ef8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c3ef4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c3ed8u, 1.0f);
    detail::writeGuest<f32>(0x104c3ed4u, 0.0f);
    detail::writeGuest<f32>(0x104c3ee0u, 0.5f);
    detail::writeGuest<f32>(0x104c3ea0u, 0.5f);
    detail::writeGuest<f32>(0x104c3e94u, 1.0f);
    detail::writeGuest<f32>(0x104c3e98u, 1.0f);
    detail::writeGuest<f32>(0x104c3e9cu, 0.0f);
    detail::writeGuest<f32>(0x104c3eccu, 1.0f);
    detail::writeGuest<f32>(0x104c3ec8u, 1.0f);
    detail::writeGuest<f32>(0x104c3ec4u, 0.0f);
    detail::writeGuest<f32>(0x104c3eb0u, 1.0f);
    detail::writeGuest<f32>(0x104c3ea4u, 1.0f);
    detail::writeGuest<f32>(0x104c3eacu, 1.0f);
    detail::writeGuest<f32>(0x104c3ea8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023e7dd0, &action_helper_023e7dd0);

ksys::act::ai::ActionBase* action_helper_023e8098(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x10486444u);
    u32 val_2 = (0x10480000u + 0x6444u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488034u, 0x100a6774u);
    }
    if (!((param_u1 == 0x10488034u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1048634cu);
        u32 val_4 = (0x10480000u + 0x634cu);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x100a0000u + 0x66ecu);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488030u, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x10488030u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x023e8098, &action_helper_023e8098);

ksys::act::ai::ActionBase* action_helper_023e8e00() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023e8e00, &action_helper_023e8e00);

ksys::act::ai::ActionBase* action_helper_023e8e14(void* param_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02100304u, param_p0);
    u32 val_2 = (0x10260000u + 0x3910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a6c30u);
    u32 res_3 = botw::abi::call<u32>(0x030e9be0u, param_p0, detail::addOffset(param_p0, 0x7c),
                                     detail::addOffset(stack_buf.ptr(), 0x8));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x023e8e14, &action_helper_023e8e14);

ksys::act::ai::ActionBase* action_helper_023e90e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023e90e8, &action_helper_023e90e8);

ksys::act::ai::ActionBase* action_helper_023e90f0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023e90f0, &action_helper_023e90f0);

ksys::act::ai::ActionBase* action_helper_023e90f8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023e90f8, &action_helper_023e90f8);

ksys::act::ai::ActionBase* action_helper_023e9100() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023e9100, &action_helper_023e9100);

ksys::act::ai::ActionBase* action_helper_023e9108() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023e9108, &action_helper_023e9108);

ksys::act::ai::ActionBase* action_helper_023e9110() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023e9110, &action_helper_023e9110);

ksys::act::ai::ActionBase* action_helper_023e911c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023e911c, &action_helper_023e911c);

ksys::act::ai::ActionBase* action_helper_023e9124() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023e9124, &action_helper_023e9124);

ksys::act::ai::ActionBase* action_helper_023e912c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023e912c, &action_helper_023e912c);

ksys::act::ai::ActionBase* action_helper_023e9134() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023e9134, &action_helper_023e9134);

ksys::act::ai::ActionBase* action_helper_023e9154() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023e9154, &action_helper_023e9154);

ksys::act::ai::ActionBase* action_helper_023e915c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023e915c, &action_helper_023e915c);

ksys::act::ai::ActionBase* action_helper_023e9164() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023e9164, &action_helper_023e9164);

ksys::act::ai::ActionBase* action_helper_023e916c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048a838u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x100a0000u + 0x6c20u);
        detail::writeGuest<u32>(0x1048a838u, 0x1u);
        detail::writeGuest<u32>(0x1048a83cu, val_2);
    }
    if (!((param_u1 == 0x1048a83cu))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487578u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeGuest<u32>(0x10487578u, 0x1u);
            detail::writeGuest<u32>(0x1048757cu, 0x100a6c10u);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x1048757cu))) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487130u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x10487130u, 0x1u);
                detail::writeGuest<u32>(0x10487158u, 0x100a6c00u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10487158u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed4u);
                u32 val_8 = (0x10480000u + 0x5ed4u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x100a0000u + 0x6bf0u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d3cu, val_9);
                }
                u32 mval_10 = 0u;
                if (!((param_u1 == 0x10486d3cu))) {
                    u32 gval_11 = detail::readGlobal<u32>(0x10485ed0u);
                    u32 val_12 = (0x10480000u + 0x5ed0u);
                    if (!(!((static_cast<s32>(gval_11) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_12), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d38u, 0x100a6be0u);
                    }
                    u32 val_13 = (param_u1 ^ 0x10486d38u);
                    u32 val_14 = detail::countLeadingZeros(val_13);
                    u32 val_15 = ((val_14 >> 5u) & 0xffu);
                    mval_10 = val_15;
                } else {
                    mval_10 = 0x1u;
                }
                mval_6 = mval_10;
            } else {
                mval_6 = 0x1u;
            }
            u32 val_16 = (mval_6 & 0xffu);
            mval_4 = val_16;
        } else {
            mval_4 = 0x1u;
        }
        u32 val_17 = (mval_4 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_17);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x023e916c, &action_helper_023e916c);

ksys::act::ai::ActionBase* action_helper_023ea8b0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023ea8b0, &action_helper_023ea8b0);

ksys::act::ai::ActionBase* action_helper_023eb678() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023eb678, &action_helper_023eb678);

ksys::act::ai::ActionBase* action_helper_023eb680() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023eb680, &action_helper_023eb680);

ksys::act::ai::ActionBase* action_helper_023eb688() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023eb688, &action_helper_023eb688);

ksys::act::ai::ActionBase* action_helper_023eb690() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023eb690, &action_helper_023eb690);

ksys::act::ai::ActionBase* action_helper_023eb698() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023eb698, &action_helper_023eb698);

ksys::act::ai::ActionBase* action_helper_023eb6a0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023eb6a0, &action_helper_023eb6a0);

ksys::act::ai::ActionBase* action_helper_023eb6ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023eb6ac, &action_helper_023eb6ac);

ksys::act::ai::ActionBase* action_helper_023eb6b4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023eb6b4, &action_helper_023eb6b4);

ksys::act::ai::ActionBase* action_helper_023eb6bc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023eb6bc, &action_helper_023eb6bc);

ksys::act::ai::ActionBase* action_helper_023eb6c4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023eb6c4, &action_helper_023eb6c4);

ksys::act::ai::ActionBase* action_helper_023eb6e4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023eb6e4, &action_helper_023eb6e4);

ksys::act::ai::ActionBase* action_helper_023eb87c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023eb87c, &action_helper_023eb87c);

ksys::act::ai::ActionBase* action_helper_023eb884(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048a85cu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x100a0000u + 0x7080u);
        detail::writeGuest<u32>(0x1048a85cu, 0x1u);
        detail::writeGuest<u32>(0x1048a858u, val_2);
    }
    if (!((param_u1 == 0x1048a858u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x100a7070u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x100a7060u);
            }
            u32 val_8 = (param_u1 ^ 0x10486d38u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x023eb884, &action_helper_023eb884);

ksys::act::ai::ActionBase* action_helper_023ebe3c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023ebe3c, &action_helper_023ebe3c);

ksys::act::ai::ActionBase* action_helper_023ec328() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023ec328, &action_helper_023ec328);

ksys::act::ai::ActionBase* action_helper_023ec6c0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023ec6c0, &action_helper_023ec6c0);

ksys::act::ai::ActionBase* action_helper_023ecde8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023ecde8, &action_helper_023ecde8);

ksys::act::ai::ActionBase* action_helper_023edaa0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x2000u);
}
BOTW_EXPORT(0x023edaa0, &action_helper_023edaa0);

ksys::act::ai::ActionBase* action_helper_023edf8c(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x10u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x023edf8c, &action_helper_023edf8c);

ksys::act::ai::ActionBase* action_helper_023f0688(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x120u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0383f67cu, val_1);
}
BOTW_EXPORT(0x023f0688, &action_helper_023f0688);

ksys::act::ai::ActionBase* action_helper_023f11c4(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    if (static_cast<s32>(val_2) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x58);
    if (static_cast<s32>(val_4) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03812e08u, val_4);
}
BOTW_EXPORT(0x023f11c4, &action_helper_023f11c4);

ksys::act::ai::ActionBase* action_helper_023f23e8(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c4034u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x4034u);
    detail::writeGuest<f32>(0x104c4018u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c4030u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c4014u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c401cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4054u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x4054u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c4031u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c4070u, 0.5f);
    detail::writeGuest<f32>(0x104c4044u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x4044u);
    detail::writeGuest<f32>(0x104c4080u, 1.0f);
    detail::writeGuest<f32>(0x104c40a8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c4090u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c40a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c4010u, 0x0u);
    detail::writeGuest<f32>(0x104c4084u, 1.0f);
    detail::writeGuest<f32>(0x104c40c4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x40c4u);
    detail::writeGuest<f32>(0x104c40b8u, 1.0f);
    detail::writeGuest<f32>(0x104c40bcu, 0.0f);
    detail::writeGuest<f32>(0x104c40c0u, 1.0f);
    detail::writeGuest<f32>(0x104c40acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c40d4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x40d4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c4088u, 1.0f);
    detail::writeGuest<f32>(0x104c408cu, 1.0f);
    detail::writeGuest<f32>(0x104c40e4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x40e4u);
    detail::writeGuest<f32>(0x104c407cu, 1.0f);
    detail::writeGuest<f32>(0x104c40b0u, 0.5f);
    detail::writeGuest<f32>(0x104c4074u, 1.0f);
    detail::writeGuest<f32>(0x104c4078u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c40b4u, 0.0f);
    detail::writeGuest<f32>(0x104c406cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c40a0u, 1.0f);
    detail::writeGuest<f32>(0x104c40f4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x40f4u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4068u, 0.5f);
    detail::writeGuest<f32>(0x104c4094u, 1.0f);
    detail::writeGuest<f32>(0x104c409cu, 0.0f);
    detail::writeGuest<f32>(0x104c4098u, 0.0f);
    detail::writeGuest<f32>(0x104c4110u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c4140u, 1.0f);
    detail::writeGuest<f32>(0x104c4064u, 0.5f);
    detail::writeGuest<f32>(0x104c4130u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4154u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x4154u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c4120u, 1.0f);
    detail::writeGuest<f32>(0x104c414cu, 1.0f);
    detail::writeGuest<u32>(0x104c4028u, 0x0u);
    detail::writeGuest<f32>(0x104c416cu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c4024u, 0x0u);
    detail::writeGuest<f32>(0x104c4168u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c4020u, 0x0u);
    detail::writeGuest<f32>(0x104c413cu, 1.0f);
    detail::writeGuest<f32>(0x104c4148u, 1.0f);
    detail::writeGuest<f32>(0x104c4150u, 0.5f);
    detail::writeGuest<f32>(0x104c411cu, 1.0f);
    detail::writeGuest<f32>(0x104c4118u, 0.0f);
    detail::writeGuest<f32>(0x104c4124u, 1.0f);
    detail::writeGuest<f32>(0x104c4128u, 0.0f);
    detail::writeGuest<f32>(0x104c412cu, 1.0f);
    detail::writeGuest<f32>(0x104c4138u, 1.0f);
    detail::writeGuest<f32>(0x104c4134u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c4104u, 1.0f);
    detail::writeGuest<f32>(0x104c4108u, 1.0f);
    detail::writeGuest<f32>(0x104c410cu, 0.0f);
    detail::writeGuest<f32>(0x104c4164u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4144u, 0.0f);
    detail::writeGuest<u32>(0x104c402cu, 0x0u);
    detail::writeGuest<f32>(0x104c4114u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x023f23e8, &action_helper_023f23e8);

ksys::act::ai::ActionBase* action_helper_023f6340(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    if (static_cast<s32>(val_2) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x58);
    if (static_cast<s32>(val_4) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0380f834u, val_4, 0xffffffffu);
}
BOTW_EXPORT(0x023f6340, &action_helper_023f6340);

ksys::act::ai::ActionBase* action_helper_023f78e0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c447cu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x447cu);
    detail::writeGuest<f32>(0x104c4470u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c4478u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c446cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c4474u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c449cu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x449cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c4479u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c448cu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x448cu);
    detail::writeGuest<f32>(0x104c44b8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c44c8u, 1.0f);
    detail::writeGuest<f32>(0x104c44f0u, 0.0f);
    detail::writeGuest<f32>(0x104c44ecu, 1.0f);
    detail::writeGuest<f32>(0x104c44d8u, 0.5f);
    detail::writeGuest<u32>(0x104c4468u, 0x0u);
    detail::writeGuest<f32>(0x104c44f4u, 0.0f);
    detail::writeGuest<f32>(0x104c44f8u, 0.5f);
    detail::writeGuest<f32>(0x104c451cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x451cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c44ccu, 1.0f);
    detail::writeGuest<f32>(0x104c44c4u, 1.0f);
    detail::writeGuest<f32>(0x104c452cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x452cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4500u, 1.0f);
    detail::writeGuest<f32>(0x104c4504u, 0.0f);
    detail::writeGuest<f32>(0x104c44d0u, 1.0f);
    detail::writeGuest<f32>(0x104c44d4u, 1.0f);
    detail::writeGuest<f32>(0x104c44bcu, 1.0f);
    detail::writeGuest<f32>(0x104c44c0u, 1.0f);
    detail::writeGuest<f32>(0x104c44b4u, 0.5f);
    detail::writeGuest<f32>(0x104c4508u, 1.0f);
    detail::writeGuest<f32>(0x104c44b0u, 0.5f);
    detail::writeGuest<f32>(0x104c44e8u, 1.0f);
    detail::writeGuest<f32>(0x104c44dcu, 1.0f);
    detail::writeGuest<f32>(0x104c44e4u, 0.0f);
    detail::writeGuest<f32>(0x104c44fcu, 0.0f);
    detail::writeGuest<f32>(0x104c44e0u, 0.0f);
    detail::writeGuest<f32>(0x104c450cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x450cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c453cu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x453cu);
    detail::writeGuest<f32>(0x104c44acu, 0.5f);
    detail::writeGuest<f32>(0x104c4588u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4594u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c459cu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x459cu);
    detail::writeGuest<f32>(0x104c4578u, 0.5f);
    detail::writeGuest<f32>(0x104c45b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c456cu, 1.0f);
    detail::writeGuest<f32>(0x104c4570u, 0.0f);
    detail::writeGuest<f32>(0x104c4574u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c45b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c45acu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c4590u, 1.0f);
    detail::writeGuest<f32>(0x104c458cu, 0.0f);
    detail::writeGuest<f32>(0x104c4598u, 0.5f);
    detail::writeGuest<f32>(0x104c4558u, 0.5f);
    detail::writeGuest<f32>(0x104c454cu, 1.0f);
    detail::writeGuest<f32>(0x104c4550u, 1.0f);
    detail::writeGuest<f32>(0x104c4554u, 0.0f);
    detail::writeGuest<f32>(0x104c4584u, 1.0f);
    detail::writeGuest<f32>(0x104c4580u, 1.0f);
    detail::writeGuest<f32>(0x104c457cu, 0.0f);
    detail::writeGuest<f32>(0x104c4568u, 1.0f);
    detail::writeGuest<f32>(0x104c455cu, 1.0f);
    detail::writeGuest<f32>(0x104c4564u, 1.0f);
    detail::writeGuest<f32>(0x104c4560u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023f78e0, &action_helper_023f78e0);

ksys::act::ai::ActionBase* action_helper_023f7fb4(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104c45b8u, 0x0u);
    detail::writeGuest<f32>(0x104c45f0u, 0.5f);
    detail::writeGuest<f32>(0x104c45f8u, 0.5f);
    u32 val_1 = (0x104c0000u + 0x45f8u);
    detail::writeGuest<f32>(0x104c45ecu, 0.5f);
    detail::writeGuest<f32>(0x104c45c0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c462cu, 0.0f);
    detail::writeGuest<f32>(0x104c4628u, 1.0f);
    detail::writeGuest<f32>(0x104c4630u, 0.0f);
    detail::writeGuest<f32>(0x104c45e4u, 0.5f);
    detail::writeGuest<f32>(0x104c45e8u, 0.5f);
    detail::writeGuest<f32>(0x104c45f4u, 1.0f);
    detail::writeGuest<f32>(0x104c45e0u, 0.0f);
    detail::writeGuest<f32>(0x104c45d8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c45d0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c45dcu, 0.0f);
    detail::writeGuest<f32>(0x104c4624u, 0.5f);
    detail::writeGuest<f32>(0x104c45bcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104c45c8u, 0.0f);
    detail::writeGuest<f32>(0x104c4620u, 1.0f);
    detail::writeGuest<f32>(0x104c461cu, 1.0f);
    detail::writeGuest<f32>(0x104c45ccu, 0.0f);
    detail::writeGuest<f32>(0x104c4614u, 1.0f);
    detail::writeGuest<f32>(0x104c4638u, 1.0f);
    u32 val_2 = (0x104c0000u + 0x4638u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c45d4u, 1.0f);
    detail::writeGuest<u32>(0x104c45c4u, 0x8004efu);
    detail::writeGuest<f32>(0x104c4608u, 1.0f);
    detail::writeGuest<f32>(0x104c4648u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x4648u);
    detail::writeGuest<f32>(0x104c4618u, 1.0f);
    detail::writeGuest<f32>(0x104c4610u, 1.0f);
    detail::writeGuest<f32>(0x104c460cu, 1.0f);
    detail::writeGuest<f32>(0x104c4634u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c46bcu, 0.0f);
    detail::writeGuest<f32>(0x104c46b8u, 1.0f);
    detail::writeGuest<f32>(0x104c4674u, 1.0f);
    detail::writeGuest<f32>(0x104c4670u, 1.0f);
    detail::writeGuest<f32>(0x104c466cu, 0.0f);
    detail::writeGuest<f32>(0x104c46a4u, 0.5f);
    detail::writeGuest<f32>(0x104c4668u, 0.0f);
    detail::writeGuest<f32>(0x104c4684u, 0.5f);
    detail::writeGuest<f32>(0x104c4658u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x4658u);
    detail::writeGuest<f32>(0x104c46a8u, 1.0f);
    u32 val_5 = (0x104c0000u + 0x46a8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4678u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c4698u, 1.0f);
    detail::writeGuest<f32>(0x104c469cu, 1.0f);
    detail::writeGuest<f32>(0x104c46a0u, 0.0f);
    detail::writeGuest<f32>(0x104c46c8u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x46c8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c467cu, 0.0f);
    detail::writeGuest<f32>(0x104c4680u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c46c0u, 1.0f);
    detail::writeGuest<f32>(0x104c46e8u, 0.0f);
    u32 val_7 = (0x104c0000u + 0x46e8u);
    detail::writeGuest<f32>(0x104c4700u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c46fcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c46f8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4694u, 1.0f);
    detail::writeGuest<f32>(0x104c468cu, 1.0f);
    detail::writeGuest<f32>(0x104c4690u, 0.0f);
    detail::writeGuest<f32>(0x104c4688u, 1.0f);
    detail::writeGuest<f32>(0x104c46d8u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x46d8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c46c4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023f7fb4, &action_helper_023f7fb4);

ksys::act::ai::ActionBase* action_helper_023f8464(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104c4704u, 0x0u);
    detail::writeGuest<f32>(0x104c473cu, 0.5f);
    detail::writeGuest<f32>(0x104c4744u, 0.5f);
    u32 val_1 = (0x104c0000u + 0x4744u);
    detail::writeGuest<f32>(0x104c4738u, 0.5f);
    detail::writeGuest<f32>(0x104c470cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4778u, 0.0f);
    detail::writeGuest<f32>(0x104c4774u, 1.0f);
    detail::writeGuest<f32>(0x104c477cu, 0.0f);
    detail::writeGuest<f32>(0x104c4730u, 0.5f);
    detail::writeGuest<f32>(0x104c4734u, 0.5f);
    detail::writeGuest<f32>(0x104c4740u, 1.0f);
    detail::writeGuest<f32>(0x104c472cu, 0.0f);
    detail::writeGuest<f32>(0x104c4724u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c471cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c4728u, 0.0f);
    detail::writeGuest<f32>(0x104c4770u, 0.5f);
    detail::writeGuest<f32>(0x104c4708u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104c4714u, 0.0f);
    detail::writeGuest<f32>(0x104c476cu, 1.0f);
    detail::writeGuest<f32>(0x104c4768u, 1.0f);
    detail::writeGuest<f32>(0x104c4718u, 0.0f);
    detail::writeGuest<f32>(0x104c4760u, 1.0f);
    detail::writeGuest<f32>(0x104c4784u, 1.0f);
    u32 val_2 = (0x104c0000u + 0x4784u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c4720u, 1.0f);
    detail::writeGuest<u32>(0x104c4710u, 0x8004efu);
    detail::writeGuest<f32>(0x104c4754u, 1.0f);
    detail::writeGuest<f32>(0x104c4794u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x4794u);
    detail::writeGuest<f32>(0x104c4764u, 1.0f);
    detail::writeGuest<f32>(0x104c475cu, 1.0f);
    detail::writeGuest<f32>(0x104c4758u, 1.0f);
    detail::writeGuest<f32>(0x104c4780u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c4808u, 0.0f);
    detail::writeGuest<f32>(0x104c4804u, 1.0f);
    detail::writeGuest<f32>(0x104c47c0u, 1.0f);
    detail::writeGuest<f32>(0x104c47bcu, 1.0f);
    detail::writeGuest<f32>(0x104c47b8u, 0.0f);
    detail::writeGuest<f32>(0x104c47f0u, 0.5f);
    detail::writeGuest<f32>(0x104c47b4u, 0.0f);
    detail::writeGuest<f32>(0x104c47d0u, 0.5f);
    detail::writeGuest<f32>(0x104c47a4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x47a4u);
    detail::writeGuest<f32>(0x104c47f4u, 1.0f);
    u32 val_5 = (0x104c0000u + 0x47f4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c47c4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c47e4u, 1.0f);
    detail::writeGuest<f32>(0x104c47e8u, 1.0f);
    detail::writeGuest<f32>(0x104c47ecu, 0.0f);
    detail::writeGuest<f32>(0x104c4814u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x4814u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c47c8u, 0.0f);
    detail::writeGuest<f32>(0x104c47ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c480cu, 1.0f);
    detail::writeGuest<f32>(0x104c4834u, 0.0f);
    u32 val_7 = (0x104c0000u + 0x4834u);
    detail::writeGuest<f32>(0x104c484cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4848u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4844u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c47e0u, 1.0f);
    detail::writeGuest<f32>(0x104c47d8u, 1.0f);
    detail::writeGuest<f32>(0x104c47dcu, 0.0f);
    detail::writeGuest<f32>(0x104c47d4u, 1.0f);
    detail::writeGuest<f32>(0x104c4824u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x4824u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c4810u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023f8464, &action_helper_023f8464);

ksys::act::ai::ActionBase* action_helper_023f8aa4(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104c4850u, 0x0u);
    detail::writeGuest<f32>(0x104c4888u, 0.5f);
    detail::writeGuest<f32>(0x104c4890u, 0.5f);
    u32 val_1 = (0x104c0000u + 0x4890u);
    detail::writeGuest<f32>(0x104c4884u, 0.5f);
    detail::writeGuest<f32>(0x104c4858u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c48c4u, 0.0f);
    detail::writeGuest<f32>(0x104c48c0u, 1.0f);
    detail::writeGuest<f32>(0x104c48c8u, 0.0f);
    detail::writeGuest<f32>(0x104c487cu, 0.5f);
    detail::writeGuest<f32>(0x104c4880u, 0.5f);
    detail::writeGuest<f32>(0x104c488cu, 1.0f);
    detail::writeGuest<f32>(0x104c4878u, 0.0f);
    detail::writeGuest<f32>(0x104c4870u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4868u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c4874u, 0.0f);
    detail::writeGuest<f32>(0x104c48bcu, 0.5f);
    detail::writeGuest<f32>(0x104c4854u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104c4860u, 0.0f);
    detail::writeGuest<f32>(0x104c48b8u, 1.0f);
    detail::writeGuest<f32>(0x104c48b4u, 1.0f);
    detail::writeGuest<f32>(0x104c4864u, 0.0f);
    detail::writeGuest<f32>(0x104c48acu, 1.0f);
    detail::writeGuest<f32>(0x104c48d0u, 1.0f);
    u32 val_2 = (0x104c0000u + 0x48d0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c486cu, 1.0f);
    detail::writeGuest<u32>(0x104c485cu, 0x8004efu);
    detail::writeGuest<f32>(0x104c48a0u, 1.0f);
    detail::writeGuest<f32>(0x104c48e0u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x48e0u);
    detail::writeGuest<f32>(0x104c48b0u, 1.0f);
    detail::writeGuest<f32>(0x104c48a8u, 1.0f);
    detail::writeGuest<f32>(0x104c48a4u, 1.0f);
    detail::writeGuest<f32>(0x104c48ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c4954u, 0.0f);
    detail::writeGuest<f32>(0x104c4950u, 1.0f);
    detail::writeGuest<f32>(0x104c490cu, 1.0f);
    detail::writeGuest<f32>(0x104c4908u, 1.0f);
    detail::writeGuest<f32>(0x104c4904u, 0.0f);
    detail::writeGuest<f32>(0x104c493cu, 0.5f);
    detail::writeGuest<f32>(0x104c4900u, 0.0f);
    detail::writeGuest<f32>(0x104c491cu, 0.5f);
    detail::writeGuest<f32>(0x104c48f0u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x48f0u);
    detail::writeGuest<f32>(0x104c4940u, 1.0f);
    u32 val_5 = (0x104c0000u + 0x4940u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4910u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c4930u, 1.0f);
    detail::writeGuest<f32>(0x104c4934u, 1.0f);
    detail::writeGuest<f32>(0x104c4938u, 0.0f);
    detail::writeGuest<f32>(0x104c4960u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x4960u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c4914u, 0.0f);
    detail::writeGuest<f32>(0x104c4918u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c4958u, 1.0f);
    detail::writeGuest<f32>(0x104c4980u, 0.0f);
    u32 val_7 = (0x104c0000u + 0x4980u);
    detail::writeGuest<f32>(0x104c4998u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4994u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4990u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c492cu, 1.0f);
    detail::writeGuest<f32>(0x104c4924u, 1.0f);
    detail::writeGuest<f32>(0x104c4928u, 0.0f);
    detail::writeGuest<f32>(0x104c4920u, 1.0f);
    detail::writeGuest<f32>(0x104c4970u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x4970u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c495cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023f8aa4, &action_helper_023f8aa4);

ksys::act::ai::ActionBase* action_helper_023f929c(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104c499cu, 0x0u);
    detail::writeGuest<f32>(0x104c49d4u, 0.5f);
    detail::writeGuest<f32>(0x104c49dcu, 0.5f);
    u32 val_1 = (0x104c0000u + 0x49dcu);
    detail::writeGuest<f32>(0x104c49d0u, 0.5f);
    detail::writeGuest<f32>(0x104c49a4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4a10u, 0.0f);
    detail::writeGuest<f32>(0x104c4a0cu, 1.0f);
    detail::writeGuest<f32>(0x104c4a14u, 0.0f);
    detail::writeGuest<f32>(0x104c49c8u, 0.5f);
    detail::writeGuest<f32>(0x104c49ccu, 0.5f);
    detail::writeGuest<f32>(0x104c49d8u, 1.0f);
    detail::writeGuest<f32>(0x104c49c4u, 0.0f);
    detail::writeGuest<f32>(0x104c49bcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c49b4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c49c0u, 0.0f);
    detail::writeGuest<f32>(0x104c4a08u, 0.5f);
    detail::writeGuest<f32>(0x104c49a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104c49acu, 0.0f);
    detail::writeGuest<f32>(0x104c4a04u, 1.0f);
    detail::writeGuest<f32>(0x104c4a00u, 1.0f);
    detail::writeGuest<f32>(0x104c49b0u, 0.0f);
    detail::writeGuest<f32>(0x104c49f8u, 1.0f);
    detail::writeGuest<f32>(0x104c4a1cu, 1.0f);
    u32 val_2 = (0x104c0000u + 0x4a1cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c49b8u, 1.0f);
    detail::writeGuest<u32>(0x104c49a8u, 0x8004efu);
    detail::writeGuest<f32>(0x104c49ecu, 1.0f);
    detail::writeGuest<f32>(0x104c4a2cu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x4a2cu);
    detail::writeGuest<f32>(0x104c49fcu, 1.0f);
    detail::writeGuest<f32>(0x104c49f4u, 1.0f);
    detail::writeGuest<f32>(0x104c49f0u, 1.0f);
    detail::writeGuest<f32>(0x104c4a18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c4aa0u, 0.0f);
    detail::writeGuest<f32>(0x104c4a9cu, 1.0f);
    detail::writeGuest<f32>(0x104c4a58u, 1.0f);
    detail::writeGuest<f32>(0x104c4a54u, 1.0f);
    detail::writeGuest<f32>(0x104c4a50u, 0.0f);
    detail::writeGuest<f32>(0x104c4a88u, 0.5f);
    detail::writeGuest<f32>(0x104c4a4cu, 0.0f);
    detail::writeGuest<f32>(0x104c4a68u, 0.5f);
    detail::writeGuest<f32>(0x104c4a3cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x4a3cu);
    detail::writeGuest<f32>(0x104c4a8cu, 1.0f);
    u32 val_5 = (0x104c0000u + 0x4a8cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4a5cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c4a7cu, 1.0f);
    detail::writeGuest<f32>(0x104c4a80u, 1.0f);
    detail::writeGuest<f32>(0x104c4a84u, 0.0f);
    detail::writeGuest<f32>(0x104c4aacu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x4aacu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c4a60u, 0.0f);
    detail::writeGuest<f32>(0x104c4a64u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c4aa4u, 1.0f);
    detail::writeGuest<f32>(0x104c4accu, 0.0f);
    u32 val_7 = (0x104c0000u + 0x4accu);
    detail::writeGuest<f32>(0x104c4ae4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4ae0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4adcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4a78u, 1.0f);
    detail::writeGuest<f32>(0x104c4a70u, 1.0f);
    detail::writeGuest<f32>(0x104c4a74u, 0.0f);
    detail::writeGuest<f32>(0x104c4a6cu, 1.0f);
    detail::writeGuest<f32>(0x104c4abcu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x4abcu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c4aa8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023f929c, &action_helper_023f929c);

ksys::act::ai::ActionBase* action_helper_023fae38() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023fae38, &action_helper_023fae38);

ksys::act::ai::ActionBase* action_helper_023fb15c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x2u);
}
BOTW_EXPORT(0x023fb15c, &action_helper_023fb15c);

ksys::act::ai::ActionBase* action_helper_023fcea0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c4b34u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x4b34u);
    detail::writeGuest<f32>(0x104c4b28u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c4b30u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c4b24u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c4b2cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4b54u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x4b54u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c4b31u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c4b44u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x4b44u);
    detail::writeGuest<f32>(0x104c4b70u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4b80u, 1.0f);
    detail::writeGuest<f32>(0x104c4ba8u, 0.0f);
    detail::writeGuest<f32>(0x104c4ba4u, 1.0f);
    detail::writeGuest<f32>(0x104c4b90u, 0.5f);
    detail::writeGuest<u32>(0x104c4b20u, 0x0u);
    detail::writeGuest<f32>(0x104c4bacu, 0.0f);
    detail::writeGuest<f32>(0x104c4bb0u, 0.5f);
    detail::writeGuest<f32>(0x104c4bd4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x4bd4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4b84u, 1.0f);
    detail::writeGuest<f32>(0x104c4b7cu, 1.0f);
    detail::writeGuest<f32>(0x104c4be4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x4be4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4bb8u, 1.0f);
    detail::writeGuest<f32>(0x104c4bbcu, 0.0f);
    detail::writeGuest<f32>(0x104c4b88u, 1.0f);
    detail::writeGuest<f32>(0x104c4b8cu, 1.0f);
    detail::writeGuest<f32>(0x104c4b74u, 1.0f);
    detail::writeGuest<f32>(0x104c4b78u, 1.0f);
    detail::writeGuest<f32>(0x104c4b6cu, 0.5f);
    detail::writeGuest<f32>(0x104c4bc0u, 1.0f);
    detail::writeGuest<f32>(0x104c4b68u, 0.5f);
    detail::writeGuest<f32>(0x104c4ba0u, 1.0f);
    detail::writeGuest<f32>(0x104c4b94u, 1.0f);
    detail::writeGuest<f32>(0x104c4b9cu, 0.0f);
    detail::writeGuest<f32>(0x104c4bb4u, 0.0f);
    detail::writeGuest<f32>(0x104c4b98u, 0.0f);
    detail::writeGuest<f32>(0x104c4bc4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x4bc4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c4bf4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x4bf4u);
    detail::writeGuest<f32>(0x104c4b64u, 0.5f);
    detail::writeGuest<f32>(0x104c4c40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4c4cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4c54u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x4c54u);
    detail::writeGuest<f32>(0x104c4c30u, 0.5f);
    detail::writeGuest<f32>(0x104c4c6cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4c24u, 1.0f);
    detail::writeGuest<f32>(0x104c4c28u, 0.0f);
    detail::writeGuest<f32>(0x104c4c2cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c4c68u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4c64u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c4c48u, 1.0f);
    detail::writeGuest<f32>(0x104c4c44u, 0.0f);
    detail::writeGuest<f32>(0x104c4c50u, 0.5f);
    detail::writeGuest<f32>(0x104c4c10u, 0.5f);
    detail::writeGuest<f32>(0x104c4c04u, 1.0f);
    detail::writeGuest<f32>(0x104c4c08u, 1.0f);
    detail::writeGuest<f32>(0x104c4c0cu, 0.0f);
    detail::writeGuest<f32>(0x104c4c3cu, 1.0f);
    detail::writeGuest<f32>(0x104c4c38u, 1.0f);
    detail::writeGuest<f32>(0x104c4c34u, 0.0f);
    detail::writeGuest<f32>(0x104c4c20u, 1.0f);
    detail::writeGuest<f32>(0x104c4c14u, 1.0f);
    detail::writeGuest<f32>(0x104c4c1cu, 1.0f);
    detail::writeGuest<f32>(0x104c4c18u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x023fcea0, &action_helper_023fcea0);

ksys::act::ai::ActionBase* action_helper_023feb18() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023feb18, &action_helper_023feb18);

ksys::act::ai::ActionBase* action_helper_023feb20() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023feb20, &action_helper_023feb20);

ksys::act::ai::ActionBase* action_helper_023feb28() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023feb28, &action_helper_023feb28);

ksys::act::ai::ActionBase* action_helper_023feb30() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023feb30, &action_helper_023feb30);

ksys::act::ai::ActionBase* action_helper_023feb38() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023feb38, &action_helper_023feb38);

ksys::act::ai::ActionBase* action_helper_023feb40() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023feb40, &action_helper_023feb40);

ksys::act::ai::ActionBase* action_helper_023feb48() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023feb48, &action_helper_023feb48);

ksys::act::ai::ActionBase* action_helper_023feb54() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023feb54, &action_helper_023feb54);

ksys::act::ai::ActionBase* action_helper_023feb5c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023feb5c, &action_helper_023feb5c);

ksys::act::ai::ActionBase* action_helper_023feb64() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023feb64, &action_helper_023feb64);

ksys::act::ai::ActionBase* action_helper_023feb6c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023feb6c, &action_helper_023feb6c);

ksys::act::ai::ActionBase* action_helper_023feb8c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x023feb8c, &action_helper_023feb8c);

ksys::act::ai::ActionBase* action_helper_023feb94() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023feb94, &action_helper_023feb94);

ksys::act::ai::ActionBase* action_helper_023feb9c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487388u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10487388u, 0x1u);
        detail::writeGuest<u32>(0x10487384u, 0x100a9f34u);
    }
    if (!((param_u1 == 0x10487384u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487130u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10487130u, 0x1u);
            detail::writeGuest<u32>(0x10487158u, 0x100a9f24u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10487158u))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x100a9f14u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x100b0000u + 0xffff9f04u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x023feb9c, &action_helper_023feb9c);

ksys::act::ai::ActionBase* action_helper_024024e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x024024e8, &action_helper_024024e8);

ksys::act::ai::ActionBase* action_helper_02402a0c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c4d24u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x4d24u);
    detail::writeGuest<f32>(0x104c4d18u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c4d20u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c4d14u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c4d1cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4d44u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x4d44u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c4d21u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c4d34u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x4d34u);
    detail::writeGuest<f32>(0x104c4d60u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4d70u, 1.0f);
    detail::writeGuest<f32>(0x104c4d98u, 0.0f);
    detail::writeGuest<f32>(0x104c4d94u, 1.0f);
    detail::writeGuest<f32>(0x104c4d80u, 0.5f);
    detail::writeGuest<u32>(0x104c4d10u, 0x0u);
    detail::writeGuest<f32>(0x104c4d9cu, 0.0f);
    detail::writeGuest<f32>(0x104c4da0u, 0.5f);
    detail::writeGuest<f32>(0x104c4dc4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x4dc4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4d74u, 1.0f);
    detail::writeGuest<f32>(0x104c4d6cu, 1.0f);
    detail::writeGuest<f32>(0x104c4dd4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x4dd4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4da8u, 1.0f);
    detail::writeGuest<f32>(0x104c4dacu, 0.0f);
    detail::writeGuest<f32>(0x104c4d78u, 1.0f);
    detail::writeGuest<f32>(0x104c4d7cu, 1.0f);
    detail::writeGuest<f32>(0x104c4d64u, 1.0f);
    detail::writeGuest<f32>(0x104c4d68u, 1.0f);
    detail::writeGuest<f32>(0x104c4d5cu, 0.5f);
    detail::writeGuest<f32>(0x104c4db0u, 1.0f);
    detail::writeGuest<f32>(0x104c4d58u, 0.5f);
    detail::writeGuest<f32>(0x104c4d90u, 1.0f);
    detail::writeGuest<f32>(0x104c4d84u, 1.0f);
    detail::writeGuest<f32>(0x104c4d8cu, 0.0f);
    detail::writeGuest<f32>(0x104c4da4u, 0.0f);
    detail::writeGuest<f32>(0x104c4d88u, 0.0f);
    detail::writeGuest<f32>(0x104c4db4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x4db4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c4de4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x4de4u);
    detail::writeGuest<f32>(0x104c4d54u, 0.5f);
    detail::writeGuest<f32>(0x104c4e30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4e3cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4e44u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x4e44u);
    detail::writeGuest<f32>(0x104c4e20u, 0.5f);
    detail::writeGuest<f32>(0x104c4e5cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4e14u, 1.0f);
    detail::writeGuest<f32>(0x104c4e18u, 0.0f);
    detail::writeGuest<f32>(0x104c4e1cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c4e58u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4e54u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c4e38u, 1.0f);
    detail::writeGuest<f32>(0x104c4e34u, 0.0f);
    detail::writeGuest<f32>(0x104c4e40u, 0.5f);
    detail::writeGuest<f32>(0x104c4e00u, 0.5f);
    detail::writeGuest<f32>(0x104c4df4u, 1.0f);
    detail::writeGuest<f32>(0x104c4df8u, 1.0f);
    detail::writeGuest<f32>(0x104c4dfcu, 0.0f);
    detail::writeGuest<f32>(0x104c4e2cu, 1.0f);
    detail::writeGuest<f32>(0x104c4e28u, 1.0f);
    detail::writeGuest<f32>(0x104c4e24u, 0.0f);
    detail::writeGuest<f32>(0x104c4e10u, 1.0f);
    detail::writeGuest<f32>(0x104c4e04u, 1.0f);
    detail::writeGuest<f32>(0x104c4e0cu, 1.0f);
    detail::writeGuest<f32>(0x104c4e08u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02402a0c, &action_helper_02402a0c);

ksys::act::ai::ActionBase* action_helper_02404b34() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02404b34, &action_helper_02404b34);

ksys::act::ai::ActionBase* action_helper_02405ecc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c4ed0u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x4ed0u);
    detail::writeGuest<f32>(0x104c4ec4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c4eccu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c4ec0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c4ec8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4ef0u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x4ef0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c4ecdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c4ee0u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x4ee0u);
    detail::writeGuest<f32>(0x104c4f0cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4f1cu, 1.0f);
    detail::writeGuest<f32>(0x104c4f44u, 0.0f);
    detail::writeGuest<f32>(0x104c4f40u, 1.0f);
    detail::writeGuest<f32>(0x104c4f2cu, 0.5f);
    detail::writeGuest<u32>(0x104c4ebcu, 0x0u);
    detail::writeGuest<f32>(0x104c4f48u, 0.0f);
    detail::writeGuest<f32>(0x104c4f4cu, 0.5f);
    detail::writeGuest<f32>(0x104c4f70u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x4f70u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4f20u, 1.0f);
    detail::writeGuest<f32>(0x104c4f18u, 1.0f);
    detail::writeGuest<f32>(0x104c4f80u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x4f80u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4f54u, 1.0f);
    detail::writeGuest<f32>(0x104c4f58u, 0.0f);
    detail::writeGuest<f32>(0x104c4f24u, 1.0f);
    detail::writeGuest<f32>(0x104c4f28u, 1.0f);
    detail::writeGuest<f32>(0x104c4f10u, 1.0f);
    detail::writeGuest<f32>(0x104c4f14u, 1.0f);
    detail::writeGuest<f32>(0x104c4f08u, 0.5f);
    detail::writeGuest<f32>(0x104c4f5cu, 1.0f);
    detail::writeGuest<f32>(0x104c4f04u, 0.5f);
    detail::writeGuest<f32>(0x104c4f3cu, 1.0f);
    detail::writeGuest<f32>(0x104c4f30u, 1.0f);
    detail::writeGuest<f32>(0x104c4f38u, 0.0f);
    detail::writeGuest<f32>(0x104c4f50u, 0.0f);
    detail::writeGuest<f32>(0x104c4f34u, 0.0f);
    detail::writeGuest<f32>(0x104c4f60u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x4f60u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c4f90u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x4f90u);
    detail::writeGuest<f32>(0x104c4f00u, 0.5f);
    detail::writeGuest<f32>(0x104c4fdcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c4fe8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c4ff0u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x4ff0u);
    detail::writeGuest<f32>(0x104c4fccu, 0.5f);
    detail::writeGuest<f32>(0x104c5008u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c4fc0u, 1.0f);
    detail::writeGuest<f32>(0x104c4fc4u, 0.0f);
    detail::writeGuest<f32>(0x104c4fc8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c5004u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5000u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c4fe4u, 1.0f);
    detail::writeGuest<f32>(0x104c4fe0u, 0.0f);
    detail::writeGuest<f32>(0x104c4fecu, 0.5f);
    detail::writeGuest<f32>(0x104c4facu, 0.5f);
    detail::writeGuest<f32>(0x104c4fa0u, 1.0f);
    detail::writeGuest<f32>(0x104c4fa4u, 1.0f);
    detail::writeGuest<f32>(0x104c4fa8u, 0.0f);
    detail::writeGuest<f32>(0x104c4fd8u, 1.0f);
    detail::writeGuest<f32>(0x104c4fd4u, 1.0f);
    detail::writeGuest<f32>(0x104c4fd0u, 0.0f);
    detail::writeGuest<f32>(0x104c4fbcu, 1.0f);
    detail::writeGuest<f32>(0x104c4fb0u, 1.0f);
    detail::writeGuest<f32>(0x104c4fb8u, 1.0f);
    detail::writeGuest<f32>(0x104c4fb4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02405ecc, &action_helper_02405ecc);

ksys::act::ai::ActionBase* action_helper_02406ce4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c5020u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x5020u);
    detail::writeGuest<f32>(0x104c5014u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c501cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c5010u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c5018u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5040u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x5040u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c501du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c5030u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x5030u);
    detail::writeGuest<f32>(0x104c505cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c506cu, 1.0f);
    detail::writeGuest<f32>(0x104c5094u, 0.0f);
    detail::writeGuest<f32>(0x104c5090u, 1.0f);
    detail::writeGuest<f32>(0x104c507cu, 0.5f);
    detail::writeGuest<u32>(0x104c500cu, 0x0u);
    detail::writeGuest<f32>(0x104c5098u, 0.0f);
    detail::writeGuest<f32>(0x104c509cu, 0.5f);
    detail::writeGuest<f32>(0x104c50c0u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x50c0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5070u, 1.0f);
    detail::writeGuest<f32>(0x104c5068u, 1.0f);
    detail::writeGuest<f32>(0x104c50d0u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x50d0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c50a4u, 1.0f);
    detail::writeGuest<f32>(0x104c50a8u, 0.0f);
    detail::writeGuest<f32>(0x104c5074u, 1.0f);
    detail::writeGuest<f32>(0x104c5078u, 1.0f);
    detail::writeGuest<f32>(0x104c5060u, 1.0f);
    detail::writeGuest<f32>(0x104c5064u, 1.0f);
    detail::writeGuest<f32>(0x104c5058u, 0.5f);
    detail::writeGuest<f32>(0x104c50acu, 1.0f);
    detail::writeGuest<f32>(0x104c5054u, 0.5f);
    detail::writeGuest<f32>(0x104c508cu, 1.0f);
    detail::writeGuest<f32>(0x104c5080u, 1.0f);
    detail::writeGuest<f32>(0x104c5088u, 0.0f);
    detail::writeGuest<f32>(0x104c50a0u, 0.0f);
    detail::writeGuest<f32>(0x104c5084u, 0.0f);
    detail::writeGuest<f32>(0x104c50b0u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x50b0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c50e0u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x50e0u);
    detail::writeGuest<f32>(0x104c5050u, 0.5f);
    detail::writeGuest<f32>(0x104c512cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5138u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5140u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x5140u);
    detail::writeGuest<f32>(0x104c511cu, 0.5f);
    detail::writeGuest<f32>(0x104c5158u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5110u, 1.0f);
    detail::writeGuest<f32>(0x104c5114u, 0.0f);
    detail::writeGuest<f32>(0x104c5118u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c5154u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5150u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c5134u, 1.0f);
    detail::writeGuest<f32>(0x104c5130u, 0.0f);
    detail::writeGuest<f32>(0x104c513cu, 0.5f);
    detail::writeGuest<f32>(0x104c50fcu, 0.5f);
    detail::writeGuest<f32>(0x104c50f0u, 1.0f);
    detail::writeGuest<f32>(0x104c50f4u, 1.0f);
    detail::writeGuest<f32>(0x104c50f8u, 0.0f);
    detail::writeGuest<f32>(0x104c5128u, 1.0f);
    detail::writeGuest<f32>(0x104c5124u, 1.0f);
    detail::writeGuest<f32>(0x104c5120u, 0.0f);
    detail::writeGuest<f32>(0x104c510cu, 1.0f);
    detail::writeGuest<f32>(0x104c5100u, 1.0f);
    detail::writeGuest<f32>(0x104c5108u, 1.0f);
    detail::writeGuest<f32>(0x104c5104u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02406ce4, &action_helper_02406ce4);

ksys::act::ai::ActionBase* action_helper_02407588(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c5170u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x5170u);
    detail::writeGuest<f32>(0x104c5164u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c516cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c5160u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c5168u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5190u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x5190u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c516du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c5180u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x5180u);
    detail::writeGuest<f32>(0x104c51acu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c51bcu, 1.0f);
    detail::writeGuest<f32>(0x104c51e4u, 0.0f);
    detail::writeGuest<f32>(0x104c51e0u, 1.0f);
    detail::writeGuest<f32>(0x104c51ccu, 0.5f);
    detail::writeGuest<u32>(0x104c515cu, 0x0u);
    detail::writeGuest<f32>(0x104c51e8u, 0.0f);
    detail::writeGuest<f32>(0x104c51ecu, 0.5f);
    detail::writeGuest<f32>(0x104c5210u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x5210u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c51c0u, 1.0f);
    detail::writeGuest<f32>(0x104c51b8u, 1.0f);
    detail::writeGuest<f32>(0x104c5220u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x5220u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c51f4u, 1.0f);
    detail::writeGuest<f32>(0x104c51f8u, 0.0f);
    detail::writeGuest<f32>(0x104c51c4u, 1.0f);
    detail::writeGuest<f32>(0x104c51c8u, 1.0f);
    detail::writeGuest<f32>(0x104c51b0u, 1.0f);
    detail::writeGuest<f32>(0x104c51b4u, 1.0f);
    detail::writeGuest<f32>(0x104c51a8u, 0.5f);
    detail::writeGuest<f32>(0x104c51fcu, 1.0f);
    detail::writeGuest<f32>(0x104c51a4u, 0.5f);
    detail::writeGuest<f32>(0x104c51dcu, 1.0f);
    detail::writeGuest<f32>(0x104c51d0u, 1.0f);
    detail::writeGuest<f32>(0x104c51d8u, 0.0f);
    detail::writeGuest<f32>(0x104c51f0u, 0.0f);
    detail::writeGuest<f32>(0x104c51d4u, 0.0f);
    detail::writeGuest<f32>(0x104c5200u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x5200u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c5230u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x5230u);
    detail::writeGuest<f32>(0x104c51a0u, 0.5f);
    detail::writeGuest<f32>(0x104c527cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5288u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5290u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x5290u);
    detail::writeGuest<f32>(0x104c526cu, 0.5f);
    detail::writeGuest<f32>(0x104c52a8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5260u, 1.0f);
    detail::writeGuest<f32>(0x104c5264u, 0.0f);
    detail::writeGuest<f32>(0x104c5268u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c52a4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c52a0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c5284u, 1.0f);
    detail::writeGuest<f32>(0x104c5280u, 0.0f);
    detail::writeGuest<f32>(0x104c528cu, 0.5f);
    detail::writeGuest<f32>(0x104c524cu, 0.5f);
    detail::writeGuest<f32>(0x104c5240u, 1.0f);
    detail::writeGuest<f32>(0x104c5244u, 1.0f);
    detail::writeGuest<f32>(0x104c5248u, 0.0f);
    detail::writeGuest<f32>(0x104c5278u, 1.0f);
    detail::writeGuest<f32>(0x104c5274u, 1.0f);
    detail::writeGuest<f32>(0x104c5270u, 0.0f);
    detail::writeGuest<f32>(0x104c525cu, 1.0f);
    detail::writeGuest<f32>(0x104c5250u, 1.0f);
    detail::writeGuest<f32>(0x104c5258u, 1.0f);
    detail::writeGuest<f32>(0x104c5254u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02407588, &action_helper_02407588);

ksys::act::ai::ActionBase* action_helper_024088bc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c52c0u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x52c0u);
    detail::writeGuest<f32>(0x104c52b4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c52bcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c52b0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c52b8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c52e0u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x52e0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c52bdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c52d0u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x52d0u);
    detail::writeGuest<f32>(0x104c52fcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c530cu, 1.0f);
    detail::writeGuest<f32>(0x104c5334u, 0.0f);
    detail::writeGuest<f32>(0x104c5330u, 1.0f);
    detail::writeGuest<f32>(0x104c531cu, 0.5f);
    detail::writeGuest<u32>(0x104c52acu, 0x0u);
    detail::writeGuest<f32>(0x104c5338u, 0.0f);
    detail::writeGuest<f32>(0x104c533cu, 0.5f);
    detail::writeGuest<f32>(0x104c5360u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x5360u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5310u, 1.0f);
    detail::writeGuest<f32>(0x104c5308u, 1.0f);
    detail::writeGuest<f32>(0x104c5370u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x5370u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5344u, 1.0f);
    detail::writeGuest<f32>(0x104c5348u, 0.0f);
    detail::writeGuest<f32>(0x104c5314u, 1.0f);
    detail::writeGuest<f32>(0x104c5318u, 1.0f);
    detail::writeGuest<f32>(0x104c5300u, 1.0f);
    detail::writeGuest<f32>(0x104c5304u, 1.0f);
    detail::writeGuest<f32>(0x104c52f8u, 0.5f);
    detail::writeGuest<f32>(0x104c534cu, 1.0f);
    detail::writeGuest<f32>(0x104c52f4u, 0.5f);
    detail::writeGuest<f32>(0x104c532cu, 1.0f);
    detail::writeGuest<f32>(0x104c5320u, 1.0f);
    detail::writeGuest<f32>(0x104c5328u, 0.0f);
    detail::writeGuest<f32>(0x104c5340u, 0.0f);
    detail::writeGuest<f32>(0x104c5324u, 0.0f);
    detail::writeGuest<f32>(0x104c5350u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x5350u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c5380u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x5380u);
    detail::writeGuest<f32>(0x104c52f0u, 0.5f);
    detail::writeGuest<f32>(0x104c53ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c53d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c53e0u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x53e0u);
    detail::writeGuest<f32>(0x104c53bcu, 0.5f);
    detail::writeGuest<f32>(0x104c53f8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c53b0u, 1.0f);
    detail::writeGuest<f32>(0x104c53b4u, 0.0f);
    detail::writeGuest<f32>(0x104c53b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c53f4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c53f0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c53d4u, 1.0f);
    detail::writeGuest<f32>(0x104c53d0u, 0.0f);
    detail::writeGuest<f32>(0x104c53dcu, 0.5f);
    detail::writeGuest<f32>(0x104c539cu, 0.5f);
    detail::writeGuest<f32>(0x104c5390u, 1.0f);
    detail::writeGuest<f32>(0x104c5394u, 1.0f);
    detail::writeGuest<f32>(0x104c5398u, 0.0f);
    detail::writeGuest<f32>(0x104c53c8u, 1.0f);
    detail::writeGuest<f32>(0x104c53c4u, 1.0f);
    detail::writeGuest<f32>(0x104c53c0u, 0.0f);
    detail::writeGuest<f32>(0x104c53acu, 1.0f);
    detail::writeGuest<f32>(0x104c53a0u, 1.0f);
    detail::writeGuest<f32>(0x104c53a8u, 1.0f);
    detail::writeGuest<f32>(0x104c53a4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x024088bc, &action_helper_024088bc);

ksys::act::ai::ActionBase* action_helper_02409408(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c5410u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x5410u);
    detail::writeGuest<f32>(0x104c5404u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c540cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c5400u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c5408u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5430u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x5430u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c540du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c5420u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x5420u);
    detail::writeGuest<f32>(0x104c544cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c545cu, 1.0f);
    detail::writeGuest<f32>(0x104c5484u, 0.0f);
    detail::writeGuest<f32>(0x104c5480u, 1.0f);
    detail::writeGuest<f32>(0x104c546cu, 0.5f);
    detail::writeGuest<u32>(0x104c53fcu, 0x0u);
    detail::writeGuest<f32>(0x104c5488u, 0.0f);
    detail::writeGuest<f32>(0x104c548cu, 0.5f);
    detail::writeGuest<f32>(0x104c54b0u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x54b0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5460u, 1.0f);
    detail::writeGuest<f32>(0x104c5458u, 1.0f);
    detail::writeGuest<f32>(0x104c54c0u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x54c0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5494u, 1.0f);
    detail::writeGuest<f32>(0x104c5498u, 0.0f);
    detail::writeGuest<f32>(0x104c5464u, 1.0f);
    detail::writeGuest<f32>(0x104c5468u, 1.0f);
    detail::writeGuest<f32>(0x104c5450u, 1.0f);
    detail::writeGuest<f32>(0x104c5454u, 1.0f);
    detail::writeGuest<f32>(0x104c5448u, 0.5f);
    detail::writeGuest<f32>(0x104c549cu, 1.0f);
    detail::writeGuest<f32>(0x104c5444u, 0.5f);
    detail::writeGuest<f32>(0x104c547cu, 1.0f);
    detail::writeGuest<f32>(0x104c5470u, 1.0f);
    detail::writeGuest<f32>(0x104c5478u, 0.0f);
    detail::writeGuest<f32>(0x104c5490u, 0.0f);
    detail::writeGuest<f32>(0x104c5474u, 0.0f);
    detail::writeGuest<f32>(0x104c54a0u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x54a0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c54d0u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x54d0u);
    detail::writeGuest<f32>(0x104c5440u, 0.5f);
    detail::writeGuest<f32>(0x104c551cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5528u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5530u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x5530u);
    detail::writeGuest<f32>(0x104c550cu, 0.5f);
    detail::writeGuest<f32>(0x104c5548u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5500u, 1.0f);
    detail::writeGuest<f32>(0x104c5504u, 0.0f);
    detail::writeGuest<f32>(0x104c5508u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c5544u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5540u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c5524u, 1.0f);
    detail::writeGuest<f32>(0x104c5520u, 0.0f);
    detail::writeGuest<f32>(0x104c552cu, 0.5f);
    detail::writeGuest<f32>(0x104c54ecu, 0.5f);
    detail::writeGuest<f32>(0x104c54e0u, 1.0f);
    detail::writeGuest<f32>(0x104c54e4u, 1.0f);
    detail::writeGuest<f32>(0x104c54e8u, 0.0f);
    detail::writeGuest<f32>(0x104c5518u, 1.0f);
    detail::writeGuest<f32>(0x104c5514u, 1.0f);
    detail::writeGuest<f32>(0x104c5510u, 0.0f);
    detail::writeGuest<f32>(0x104c54fcu, 1.0f);
    detail::writeGuest<f32>(0x104c54f0u, 1.0f);
    detail::writeGuest<f32>(0x104c54f8u, 1.0f);
    detail::writeGuest<f32>(0x104c54f4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02409408, &action_helper_02409408);

ksys::act::ai::ActionBase* action_helper_0240a1ec(void* param_p0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_1 = detail::readField<u32>(param_p0, 0xa4);
    detail::writeField<u32>(param_p1, 0x0, val_1);
    u32 val_2 = detail::readField<u32>(param_p0, 0xa8);
    detail::writeField<u32>(param_p1, 0x4, val_2);
    u32 val_3 = detail::readField<u32>(param_p0, 0xac);
    detail::writeField<u32>(param_p1, 0x8, val_3);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x0240a1ec, &action_helper_0240a1ec);

ksys::act::ai::ActionBase* action_helper_0240a244(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c5560u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x5560u);
    detail::writeGuest<f32>(0x104c5554u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c555cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c5550u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c5558u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5580u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x5580u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c555du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c5570u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x5570u);
    detail::writeGuest<f32>(0x104c559cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c55acu, 1.0f);
    detail::writeGuest<f32>(0x104c55d4u, 0.0f);
    detail::writeGuest<f32>(0x104c55d0u, 1.0f);
    detail::writeGuest<f32>(0x104c55bcu, 0.5f);
    detail::writeGuest<u32>(0x104c554cu, 0x0u);
    detail::writeGuest<f32>(0x104c55d8u, 0.0f);
    detail::writeGuest<f32>(0x104c55dcu, 0.5f);
    detail::writeGuest<f32>(0x104c5600u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x5600u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c55b0u, 1.0f);
    detail::writeGuest<f32>(0x104c55a8u, 1.0f);
    detail::writeGuest<f32>(0x104c5610u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x5610u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c55e4u, 1.0f);
    detail::writeGuest<f32>(0x104c55e8u, 0.0f);
    detail::writeGuest<f32>(0x104c55b4u, 1.0f);
    detail::writeGuest<f32>(0x104c55b8u, 1.0f);
    detail::writeGuest<f32>(0x104c55a0u, 1.0f);
    detail::writeGuest<f32>(0x104c55a4u, 1.0f);
    detail::writeGuest<f32>(0x104c5598u, 0.5f);
    detail::writeGuest<f32>(0x104c55ecu, 1.0f);
    detail::writeGuest<f32>(0x104c5594u, 0.5f);
    detail::writeGuest<f32>(0x104c55ccu, 1.0f);
    detail::writeGuest<f32>(0x104c55c0u, 1.0f);
    detail::writeGuest<f32>(0x104c55c8u, 0.0f);
    detail::writeGuest<f32>(0x104c55e0u, 0.0f);
    detail::writeGuest<f32>(0x104c55c4u, 0.0f);
    detail::writeGuest<f32>(0x104c55f0u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x55f0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c5620u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x5620u);
    detail::writeGuest<f32>(0x104c5590u, 0.5f);
    detail::writeGuest<f32>(0x104c566cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5678u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5680u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x5680u);
    detail::writeGuest<f32>(0x104c565cu, 0.5f);
    detail::writeGuest<f32>(0x104c5698u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5650u, 1.0f);
    detail::writeGuest<f32>(0x104c5654u, 0.0f);
    detail::writeGuest<f32>(0x104c5658u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c5694u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5690u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c5674u, 1.0f);
    detail::writeGuest<f32>(0x104c5670u, 0.0f);
    detail::writeGuest<f32>(0x104c567cu, 0.5f);
    detail::writeGuest<f32>(0x104c563cu, 0.5f);
    detail::writeGuest<f32>(0x104c5630u, 1.0f);
    detail::writeGuest<f32>(0x104c5634u, 1.0f);
    detail::writeGuest<f32>(0x104c5638u, 0.0f);
    detail::writeGuest<f32>(0x104c5668u, 1.0f);
    detail::writeGuest<f32>(0x104c5664u, 1.0f);
    detail::writeGuest<f32>(0x104c5660u, 0.0f);
    detail::writeGuest<f32>(0x104c564cu, 1.0f);
    detail::writeGuest<f32>(0x104c5640u, 1.0f);
    detail::writeGuest<f32>(0x104c5648u, 1.0f);
    detail::writeGuest<f32>(0x104c5644u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0240a244, &action_helper_0240a244);

ksys::act::ai::ActionBase* action_helper_0240aaec(u32 param_u0, u32 param_u1) {
    u32 res_1 = botw::abi::call<u32>(0x03bb1508u, param_u0, param_u1);
    if (static_cast<s32>(res_1) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03bc5be0u, res_1);
        if (!((static_cast<s32>(res_2) == 0))) {
            u32 res_3 = botw::abi::call<u32>(0x03bc48e0u, res_2, param_u1);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
        } else {
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
        }
    }
}
BOTW_EXPORT(0x0240aaec, &action_helper_0240aaec);

ksys::act::ai::ActionBase* action_helper_0240c2ec(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c56b0u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x56b0u);
    detail::writeGuest<f32>(0x104c56a4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c56acu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c56a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c56a8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c56d0u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x56d0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c56adu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c56c0u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x56c0u);
    detail::writeGuest<f32>(0x104c56ecu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c56fcu, 1.0f);
    detail::writeGuest<f32>(0x104c5724u, 0.0f);
    detail::writeGuest<f32>(0x104c5720u, 1.0f);
    detail::writeGuest<f32>(0x104c570cu, 0.5f);
    detail::writeGuest<u32>(0x104c569cu, 0x0u);
    detail::writeGuest<f32>(0x104c5728u, 0.0f);
    detail::writeGuest<f32>(0x104c572cu, 0.5f);
    detail::writeGuest<f32>(0x104c5750u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x5750u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5700u, 1.0f);
    detail::writeGuest<f32>(0x104c56f8u, 1.0f);
    detail::writeGuest<f32>(0x104c5760u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x5760u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5734u, 1.0f);
    detail::writeGuest<f32>(0x104c5738u, 0.0f);
    detail::writeGuest<f32>(0x104c5704u, 1.0f);
    detail::writeGuest<f32>(0x104c5708u, 1.0f);
    detail::writeGuest<f32>(0x104c56f0u, 1.0f);
    detail::writeGuest<f32>(0x104c56f4u, 1.0f);
    detail::writeGuest<f32>(0x104c56e8u, 0.5f);
    detail::writeGuest<f32>(0x104c573cu, 1.0f);
    detail::writeGuest<f32>(0x104c56e4u, 0.5f);
    detail::writeGuest<f32>(0x104c571cu, 1.0f);
    detail::writeGuest<f32>(0x104c5710u, 1.0f);
    detail::writeGuest<f32>(0x104c5718u, 0.0f);
    detail::writeGuest<f32>(0x104c5730u, 0.0f);
    detail::writeGuest<f32>(0x104c5714u, 0.0f);
    detail::writeGuest<f32>(0x104c5740u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x5740u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c5770u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x5770u);
    detail::writeGuest<f32>(0x104c56e0u, 0.5f);
    detail::writeGuest<f32>(0x104c57bcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c57c8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c57d0u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x57d0u);
    detail::writeGuest<f32>(0x104c57acu, 0.5f);
    detail::writeGuest<f32>(0x104c57e8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c57a0u, 1.0f);
    detail::writeGuest<f32>(0x104c57a4u, 0.0f);
    detail::writeGuest<f32>(0x104c57a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c57e4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c57e0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c57c4u, 1.0f);
    detail::writeGuest<f32>(0x104c57c0u, 0.0f);
    detail::writeGuest<f32>(0x104c57ccu, 0.5f);
    detail::writeGuest<f32>(0x104c578cu, 0.5f);
    detail::writeGuest<f32>(0x104c5780u, 1.0f);
    detail::writeGuest<f32>(0x104c5784u, 1.0f);
    detail::writeGuest<f32>(0x104c5788u, 0.0f);
    detail::writeGuest<f32>(0x104c57b8u, 1.0f);
    detail::writeGuest<f32>(0x104c57b4u, 1.0f);
    detail::writeGuest<f32>(0x104c57b0u, 0.0f);
    detail::writeGuest<f32>(0x104c579cu, 1.0f);
    detail::writeGuest<f32>(0x104c5790u, 1.0f);
    detail::writeGuest<f32>(0x104c5798u, 1.0f);
    detail::writeGuest<f32>(0x104c5794u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0240c2ec, &action_helper_0240c2ec);

ksys::act::ai::ActionBase* action_helper_0240d330(void* param_p0, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(param_u1) == 0))) {
        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x10),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        u32 val_3 = detail::readField<u32>(param_p0, 0x10);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        f32 fval_5 = static_cast<f32>(static_cast<f64>(fval_4) * static_cast<f64>(0.1f));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_4);
        botw::abi::call<void>(0x037945e8u, param_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                              fval_5);
        u32 res_7 = botw::abi::call<u32>(0x03793fccu, param_u1);
        mval_1 = res_7;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0240d330, &action_helper_0240d330);

ksys::act::ai::ActionBase* action_helper_0240d3a8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c5950u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x5950u);
    detail::writeGuest<f32>(0x104c5944u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c594cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c5940u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c5948u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5970u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x5970u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c594du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c5960u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x5960u);
    detail::writeGuest<f32>(0x104c598cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c599cu, 1.0f);
    detail::writeGuest<f32>(0x104c59c4u, 0.0f);
    detail::writeGuest<f32>(0x104c59c0u, 1.0f);
    detail::writeGuest<f32>(0x104c59acu, 0.5f);
    detail::writeGuest<u32>(0x104c593cu, 0x0u);
    detail::writeGuest<f32>(0x104c59c8u, 0.0f);
    detail::writeGuest<f32>(0x104c59ccu, 0.5f);
    detail::writeGuest<f32>(0x104c59f0u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x59f0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c59a0u, 1.0f);
    detail::writeGuest<f32>(0x104c5998u, 1.0f);
    detail::writeGuest<f32>(0x104c5a00u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x5a00u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c59d4u, 1.0f);
    detail::writeGuest<f32>(0x104c59d8u, 0.0f);
    detail::writeGuest<f32>(0x104c59a4u, 1.0f);
    detail::writeGuest<f32>(0x104c59a8u, 1.0f);
    detail::writeGuest<f32>(0x104c5990u, 1.0f);
    detail::writeGuest<f32>(0x104c5994u, 1.0f);
    detail::writeGuest<f32>(0x104c5988u, 0.5f);
    detail::writeGuest<f32>(0x104c59dcu, 1.0f);
    detail::writeGuest<f32>(0x104c5984u, 0.5f);
    detail::writeGuest<f32>(0x104c59bcu, 1.0f);
    detail::writeGuest<f32>(0x104c59b0u, 1.0f);
    detail::writeGuest<f32>(0x104c59b8u, 0.0f);
    detail::writeGuest<f32>(0x104c59d0u, 0.0f);
    detail::writeGuest<f32>(0x104c59b4u, 0.0f);
    detail::writeGuest<f32>(0x104c59e0u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x59e0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c5a10u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x5a10u);
    detail::writeGuest<f32>(0x104c5980u, 0.5f);
    detail::writeGuest<f32>(0x104c5a5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5a68u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5a70u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x5a70u);
    detail::writeGuest<f32>(0x104c5a4cu, 0.5f);
    detail::writeGuest<f32>(0x104c5a88u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5a40u, 1.0f);
    detail::writeGuest<f32>(0x104c5a44u, 0.0f);
    detail::writeGuest<f32>(0x104c5a48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c5a84u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5a80u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c5a64u, 1.0f);
    detail::writeGuest<f32>(0x104c5a60u, 0.0f);
    detail::writeGuest<f32>(0x104c5a6cu, 0.5f);
    detail::writeGuest<f32>(0x104c5a2cu, 0.5f);
    detail::writeGuest<f32>(0x104c5a20u, 1.0f);
    detail::writeGuest<f32>(0x104c5a24u, 1.0f);
    detail::writeGuest<f32>(0x104c5a28u, 0.0f);
    detail::writeGuest<f32>(0x104c5a58u, 1.0f);
    detail::writeGuest<f32>(0x104c5a54u, 1.0f);
    detail::writeGuest<f32>(0x104c5a50u, 0.0f);
    detail::writeGuest<f32>(0x104c5a3cu, 1.0f);
    detail::writeGuest<f32>(0x104c5a30u, 1.0f);
    detail::writeGuest<f32>(0x104c5a38u, 1.0f);
    detail::writeGuest<f32>(0x104c5a34u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0240d3a8, &action_helper_0240d3a8);

ksys::act::ai::ActionBase* action_helper_0240e11c(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02b62a40u, param_p0, param_p1, param_u2, param_u3, param_u4,
                                     param_p5, param_u6, param_p7);
    u32 val_2 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_6);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_7);
    f32 ps0_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
    f32 ps0_11 = detail::readField<f32>(detail::globalPtr(res_1), 0x0);
    f32 ps1_12 = detail::readField<f32>(detail::globalPtr(res_1), 0x4);
    f32 ps0_13 = static_cast<f32>(static_cast<f64>(ps0_9) - static_cast<f64>(ps0_11));
    f32 ps1_14 = static_cast<f32>(static_cast<f64>(ps1_10) - static_cast<f64>(ps1_12));
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_13);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_14);
    f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_1), 0x8);
    f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_15) - static_cast<f64>(fval_16));
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_19 = static_cast<f32>(static_cast<f64>(fval_17) * static_cast<f64>(fval_17));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_17);
    f32 fval_20 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18), static_cast<f64>(fval_19)));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    f32 fmv_21 = fval_18;
    f32 fmv_22 = 0.0f;
    f32 fmv_23 = fval_17;
    if (!(!((static_cast<f64>(fval_20) > static_cast<f64>(0.0f))))) {
        f64 dval_24 = (1.0 / std::sqrt(static_cast<f64>(fval_20)));
        f32 fval_25 = static_cast<f32>(dval_24 * dval_24);
        f32 fval_26 = static_cast<f32>(dval_24 * static_cast<f64>(0.5f));
        f32 fval_27 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_25), static_cast<f64>(fval_20), -(static_cast<f64>(3.0f))));
        f32 fval_28 = static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(fval_26));
        f32 ps0_29 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_30 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_32 = static_cast<f32>(static_cast<f64>(ps0_29) * static_cast<f64>(fval_28));
        f32 ps1_33 = static_cast<f32>(static_cast<f64>(ps1_30) * static_cast<f64>(fval_28));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_32);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_33);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_35 = static_cast<f32>(static_cast<f64>(fval_31) * static_cast<f64>(fval_28));
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        fmv_21 = fval_34;
        fmv_22 = fval_36;
        fmv_23 = fval_35;
    }
    detail::writeField<f32>(param_p1, 0x4, fmv_22);
    detail::writeField<f32>(param_p1, 0x8, fmv_23);
    detail::writeField<f32>(param_p1, 0x0, fmv_21);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x0240e11c, &action_helper_0240e11c);

ksys::act::ai::ActionBase* action_helper_0240e570(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02b62a40u, param_p0, param_p1, param_u2, param_u3, param_u4,
                                     param_p5);
    u32 val_2 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_5);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_6);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(res_1), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_7);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(res_1), 0x8);
    f32 ps0_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 ps0_12 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_14 = static_cast<f32>(static_cast<f64>(fval_11) - static_cast<f64>(fval_5));
    f32 ps0_15 = static_cast<f32>(static_cast<f64>(ps0_9) - static_cast<f64>(ps0_12));
    f32 ps1_16 = static_cast<f32>(static_cast<f64>(ps1_10) - static_cast<f64>(ps1_13));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_15);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_16);
    f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_14) * static_cast<f64>(fval_14));
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_19 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18), static_cast<f64>(fval_17)));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_14);
    f32 fmv_20 = fval_18;
    f32 fmv_21 = 0.0f;
    f32 fmv_22 = fval_14;
    if (!(!((static_cast<f64>(fval_19) > static_cast<f64>(0.0f))))) {
        f64 dval_23 = (1.0 / std::sqrt(static_cast<f64>(fval_19)));
        f32 fval_24 = static_cast<f32>(dval_23 * dval_23);
        f32 fval_25 = static_cast<f32>(dval_23 * static_cast<f64>(0.5f));
        f32 fval_26 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_24), static_cast<f64>(fval_19), -(static_cast<f64>(3.0f))));
        f32 fval_27 = static_cast<f32>(static_cast<f64>(fval_26) * static_cast<f64>(fval_25));
        f32 ps0_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_29 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_31 = static_cast<f32>(static_cast<f64>(ps0_28) * static_cast<f64>(fval_27));
        f32 ps1_32 = static_cast<f32>(static_cast<f64>(ps1_29) * static_cast<f64>(fval_27));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_31);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_32);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_34 = static_cast<f32>(static_cast<f64>(fval_30) * static_cast<f64>(fval_27));
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        fmv_20 = fval_33;
        fmv_21 = fval_35;
        fmv_22 = fval_34;
    }
    detail::writeField<f32>(param_p1, 0x4, fmv_21);
    detail::writeField<f32>(param_p1, 0x8, fmv_22);
    detail::writeField<f32>(param_p1, 0x0, fmv_20);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x0240e570, &action_helper_0240e570);

ksys::act::ai::ActionBase* action_helper_0240ff70(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7, f32 param_f0,
                                                  f32 param_f1, f32 param_f2, f32 param_f3,
                                                  f32 param_f4) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x78u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0xc, param_f4);
    u32 val_1 = (0x10260000u + 0x3910u);
    u32 val_2 = detail::readField<u32>(param_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_1);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263a00u);
    u32 res_3 = botw::abi::call<u32>(0x02953354u, val_2, 0x2fu,
                                     detail::addOffset(stack_buf.ptr(), 0x18), 0x0u, 0x0u);
    u32 mval_4 = 0u;
    if (static_cast<s32>(res_3) == 0) {
        u32 val_5 = detail::readField<u32>(param_p0, 0x9c);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x037940ecu, detail::addOffset(param_p0, 0x50), fval_6);
        botw::abi::call<void>(0x037941a4u, detail::addOffset(param_p0, 0x50),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        u32 res_9 = botw::abi::call<u32>(0x03793fccu, detail::addOffset(param_p0, 0x50));
        mval_4 = res_9;
    } else {
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        u8 gflag_11 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, param_f2);
        u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_10), 0x0);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        if (!((static_cast<u32>(flag_12) == static_cast<u32>(gflag_11)))) {
            botw::abi::call<void>(0x030b3e24u, detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0x18));
        }
        f32 fval_16 = static_cast<f32>(static_cast<f64>(param_f1) * static_cast<f64>(2.5f));
        u32 mval_17 = 0u;
        if (!((static_cast<f64>(param_f0) > static_cast<f64>(fval_16)))) {
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            u32 mval_19 = 0u;
            if (!((static_cast<f64>(fval_18) < static_cast<f64>(param_f3)))) {
                f32 fval_20 = static_cast<f32>(static_cast<f64>(2.0f) / static_cast<f64>(fval_13));
                f32 fval_21 = static_cast<f32>(static_cast<f64>(1.0f) - static_cast<f64>(fval_20));
                f64 dval_22 = (static_cast<f64>(fval_21) >= 0.0 ? static_cast<f64>(fval_20)
                                                                : static_cast<f64>(1.0f));
                botw::abi::call<void>(0x037941f0u, detail::addOffset(param_p0, 0x50),
                                      detail::addOffset(stack_buf.ptr(), 0x8), dval_22);
                botw::abi::call<void>(0x037941a4u, detail::addOffset(param_p0, 0x50),
                                      detail::addOffset(stack_buf.ptr(), 0xc));
                u32 res_25 = botw::abi::call<u32>(0x03793fccu, detail::addOffset(param_p0, 0x50));
                mval_19 = res_25;
            } else {
                f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_27 = static_cast<f32>(static_cast<f64>(fval_26) * static_cast<f64>(0.33f));
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                botw::abi::call<void>(0x037945e8u, detail::addOffset(param_p0, 0x50),
                                      detail::addOffset(stack_buf.ptr(), 0x14), fval_27);
                botw::abi::call<void>(0x037941a4u, detail::addOffset(param_p0, 0x50),
                                      detail::addOffset(stack_buf.ptr(), 0xc));
                u32 res_30 = botw::abi::call<u32>(0x03793fccu, detail::addOffset(param_p0, 0x50));
                mval_19 = res_30;
            }
            mval_17 = mval_19;
        } else {
            f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_32 = static_cast<f32>(static_cast<f64>(fval_31) * static_cast<f64>(0.5f));
            f32 fval_33 = static_cast<f32>(static_cast<f64>(fval_31) * static_cast<f64>(0.05f));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_32);
            botw::abi::call<void>(0x037945e8u, detail::addOffset(param_p0, 0x50),
                                  detail::addOffset(stack_buf.ptr(), 0x10), fval_33);
            botw::abi::call<void>(0x037941a4u, detail::addOffset(param_p0, 0x50),
                                  detail::addOffset(stack_buf.ptr(), 0xc));
            u32 res_36 = botw::abi::call<u32>(0x03793fccu, detail::addOffset(param_p0, 0x50));
            mval_17 = res_36;
        }
        mval_4 = mval_17;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_4);
}
BOTW_EXPORT(0x0240ff70, &action_helper_0240ff70);

ksys::act::ai::ActionBase* action_helper_024136a8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x024136a8, &action_helper_024136a8);

ksys::act::ai::ActionBase* action_helper_02413af4(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_1 = detail::readField<u32>(param_p0, 0x74);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(param_p1, 0x0, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(param_p1, 0x4, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(param_p1, 0x8, val_4);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02413af4, &action_helper_02413af4);

ksys::act::ai::ActionBase* action_helper_02414384() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02414384, &action_helper_02414384);

ksys::act::ai::ActionBase* action_helper_0241438c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241438c, &action_helper_0241438c);

ksys::act::ai::ActionBase* action_helper_02414394() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02414394, &action_helper_02414394);

ksys::act::ai::ActionBase* action_helper_0241439c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241439c, &action_helper_0241439c);

ksys::act::ai::ActionBase* action_helper_024143a4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x024143a4, &action_helper_024143a4);

ksys::act::ai::ActionBase* action_helper_024143ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x024143ac, &action_helper_024143ac);

ksys::act::ai::ActionBase* action_helper_024143b8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x024143b8, &action_helper_024143b8);

ksys::act::ai::ActionBase* action_helper_024143c0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x024143c0, &action_helper_024143c0);

ksys::act::ai::ActionBase* action_helper_024143c8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x024143c8, &action_helper_024143c8);

ksys::act::ai::ActionBase* action_helper_024143d0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x024143d0, &action_helper_024143d0);

ksys::act::ai::ActionBase* action_helper_024143f0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x024143f0, &action_helper_024143f0);

ksys::act::ai::ActionBase* action_helper_02414588() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02414588, &action_helper_02414588);

ksys::act::ai::ActionBase* action_helper_02414590(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048aaecu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x100b0000u + 0xffffdee8u);
        detail::writeGuest<u32>(0x1048aaecu, 0x1u);
        detail::writeGuest<u32>(0x1048aaf0u, val_2);
    }
    if (!((param_u1 == 0x1048aaf0u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1048aad8u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeGuest<u32>(0x1048aad8u, 0x1u);
            detail::writeGuest<u32>(0x1048aad4u, 0x100aded8u);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x1048aad4u))) {
            u32 gval_5 = detail::readGlobal<u32>(0x104875b8u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x104875b8u, 0x1u);
                detail::writeGuest<u32>(0x104875bcu, 0x100adec8u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x104875bcu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed4u);
                u32 val_8 = (0x10480000u + 0x5ed4u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x100b0000u + 0xffffdeb8u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d3cu, val_9);
                }
                u32 mval_10 = 0u;
                if (!((param_u1 == 0x10486d3cu))) {
                    u32 gval_11 = detail::readGlobal<u32>(0x10485ed0u);
                    u32 val_12 = (0x10480000u + 0x5ed0u);
                    if (!(!((static_cast<s32>(gval_11) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_12), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d38u, 0x100adea8u);
                    }
                    u32 val_13 = (param_u1 ^ 0x10486d38u);
                    u32 val_14 = detail::countLeadingZeros(val_13);
                    u32 val_15 = ((val_14 >> 5u) & 0xffu);
                    mval_10 = val_15;
                } else {
                    mval_10 = 0x1u;
                }
                mval_6 = mval_10;
            } else {
                mval_6 = 0x1u;
            }
            u32 val_16 = (mval_6 & 0xffu);
            mval_4 = val_16;
        } else {
            mval_4 = 0x1u;
        }
        u32 val_17 = (mval_4 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_17);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02414590, &action_helper_02414590);

ksys::act::ai::ActionBase* action_helper_02415b94(void* param_p0, void* param_p1) {
    (void)param_p0;
    u32 val_1 = detail::readField<u32>(param_p1, 0x0);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_3) == static_cast<u32>(gflag_2)) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        u32 gval_4 = detail::readGlobal<u32>(0x10469978u);
        if (!((static_cast<s32>(gval_4) == 0))) {
            return botw::abi::call<ksys::act::ai::ActionBase*>(0x02eb99c4u, gval_4, param_p1, 0x0u,
                                                               0x0u);
        } else {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
        }
    }
}
BOTW_EXPORT(0x02415b94, &action_helper_02415b94);

ksys::act::ai::ActionBase* action_helper_02417024(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c5d24u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x5d24u);
    detail::writeGuest<f32>(0x104c5d18u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c5d20u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c5d14u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c5d1cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5d44u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x5d44u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c5d21u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c5d34u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x5d34u);
    detail::writeGuest<f32>(0x104c5d60u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5d70u, 1.0f);
    detail::writeGuest<f32>(0x104c5d98u, 0.0f);
    detail::writeGuest<f32>(0x104c5d94u, 1.0f);
    detail::writeGuest<f32>(0x104c5d80u, 0.5f);
    detail::writeGuest<u32>(0x104c5d10u, 0x0u);
    detail::writeGuest<f32>(0x104c5d9cu, 0.0f);
    detail::writeGuest<f32>(0x104c5da0u, 0.5f);
    detail::writeGuest<f32>(0x104c5dc4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x5dc4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5d74u, 1.0f);
    detail::writeGuest<f32>(0x104c5d6cu, 1.0f);
    detail::writeGuest<f32>(0x104c5dd4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x5dd4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5da8u, 1.0f);
    detail::writeGuest<f32>(0x104c5dacu, 0.0f);
    detail::writeGuest<f32>(0x104c5d78u, 1.0f);
    detail::writeGuest<f32>(0x104c5d7cu, 1.0f);
    detail::writeGuest<f32>(0x104c5d64u, 1.0f);
    detail::writeGuest<f32>(0x104c5d68u, 1.0f);
    detail::writeGuest<f32>(0x104c5d5cu, 0.5f);
    detail::writeGuest<f32>(0x104c5db0u, 1.0f);
    detail::writeGuest<f32>(0x104c5d58u, 0.5f);
    detail::writeGuest<f32>(0x104c5d90u, 1.0f);
    detail::writeGuest<f32>(0x104c5d84u, 1.0f);
    detail::writeGuest<f32>(0x104c5d8cu, 0.0f);
    detail::writeGuest<f32>(0x104c5da4u, 0.0f);
    detail::writeGuest<f32>(0x104c5d88u, 0.0f);
    detail::writeGuest<f32>(0x104c5db4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x5db4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c5de4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x5de4u);
    detail::writeGuest<f32>(0x104c5d54u, 0.5f);
    detail::writeGuest<f32>(0x104c5e30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5e3cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5e44u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x5e44u);
    detail::writeGuest<f32>(0x104c5e20u, 0.5f);
    detail::writeGuest<f32>(0x104c5e5cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5e14u, 1.0f);
    detail::writeGuest<f32>(0x104c5e18u, 0.0f);
    detail::writeGuest<f32>(0x104c5e1cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c5e58u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5e54u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c5e38u, 1.0f);
    detail::writeGuest<f32>(0x104c5e34u, 0.0f);
    detail::writeGuest<f32>(0x104c5e40u, 0.5f);
    detail::writeGuest<f32>(0x104c5e00u, 0.5f);
    detail::writeGuest<f32>(0x104c5df4u, 1.0f);
    detail::writeGuest<f32>(0x104c5df8u, 1.0f);
    detail::writeGuest<f32>(0x104c5dfcu, 0.0f);
    detail::writeGuest<f32>(0x104c5e2cu, 1.0f);
    detail::writeGuest<f32>(0x104c5e28u, 1.0f);
    detail::writeGuest<f32>(0x104c5e24u, 0.0f);
    detail::writeGuest<f32>(0x104c5e10u, 1.0f);
    detail::writeGuest<f32>(0x104c5e04u, 1.0f);
    detail::writeGuest<f32>(0x104c5e0cu, 1.0f);
    detail::writeGuest<f32>(0x104c5e08u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02417024, &action_helper_02417024);

ksys::act::ai::ActionBase* action_helper_0241a290(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x03399fdcu, val_1);
}
BOTW_EXPORT(0x0241a290, &action_helper_0241a290);

ksys::act::ai::ActionBase* action_helper_0241a298(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c5ebcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c5eb8u, 0x0u);
    detail::writeGuest<f32>(0x104c5efcu, 0.5f);
    u32 val_1 = (0x104c0000u + 0x5efcu);
    detail::writeGuest<u32>(0x104c5ec4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5eccu, 0.0f);
    u32 val_2 = (0x104c0000u + 0x5eccu);
    detail::writeGuest<f32>(0x104c5ec0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c5f18u, 1.0f);
    detail::writeGuest<f32>(0x104c5f0cu, 1.0f);
    detail::writeGuest<f32>(0x104c5f34u, 0.0f);
    detail::writeGuest<f32>(0x104c5f30u, 0.0f);
    detail::writeGuest<f32>(0x104c5ee4u, 0.0f);
    detail::writeGuest<f32>(0x104c5f24u, 1.0f);
    detail::writeGuest<f32>(0x104c5f2cu, 1.0f);
    detail::writeGuest<f32>(0x104c5f20u, 1.0f);
    detail::writeGuest<f32>(0x104c5ee0u, 0.0f);
    detail::writeGuest<f32>(0x104c5f1cu, 1.0f);
    detail::writeGuest<u8>(0x104c5ec9u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c5f14u, 1.0f);
    detail::writeGuest<f32>(0x104c5f10u, 1.0f);
    detail::writeGuest<f32>(0x104c5edcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104c5ec8u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c5ef8u, 1.0f);
    detail::writeGuest<f32>(0x104c5ef4u, 0.5f);
    detail::writeGuest<f32>(0x104c5ef0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c5f3cu, 1.0f);
    u32 val_3 = (0x104c0000u + 0x5f3cu);
    detail::writeGuest<f32>(0x104c5eecu, 0.5f);
    detail::writeGuest<f32>(0x104c5f28u, 0.5f);
    detail::writeGuest<f32>(0x104c5ee8u, 0.5f);
    detail::writeGuest<f32>(0x104c5f78u, 1.0f);
    detail::writeGuest<f32>(0x104c5f4cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x5f4cu);
    detail::writeGuest<f32>(0x104c5f98u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c5facu, 1.0f);
    u32 val_5 = (0x104c0000u + 0x5facu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c5f38u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5f68u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c5f5cu, 0.0f);
    detail::writeGuest<f32>(0x104c5fd4u, 1.0f);
    detail::writeGuest<f32>(0x104c5fd0u, 1.0f);
    detail::writeGuest<f32>(0x104c5fccu, 0.0f);
    detail::writeGuest<f32>(0x104c5fdcu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x5fdcu);
    detail::writeGuest<f32>(0x104c5f94u, 0.0f);
    detail::writeGuest<f32>(0x104c5f60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c5f64u, 0.0f);
    detail::writeGuest<f32>(0x104c5f88u, 0.5f);
    detail::writeGuest<f32>(0x104c5f90u, 1.0f);
    detail::writeGuest<f32>(0x104c5ff4u, 0.0f);
    detail::writeGuest<f32>(0x104c5f8cu, 1.0f);
    detail::writeGuest<f32>(0x104c5f6cu, 0.0f);
    detail::writeGuest<f32>(0x104c5f70u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c5fa4u, 0.0f);
    detail::writeGuest<f32>(0x104c5fa0u, 1.0f);
    detail::writeGuest<f32>(0x104c5f9cu, 1.0f);
    detail::writeGuest<f32>(0x104c5fa8u, 0.5f);
    detail::writeGuest<f32>(0x104c5f74u, 1.0f);
    detail::writeGuest<f32>(0x104c5ff0u, 0.0f);
    detail::writeGuest<f32>(0x104c5fecu, 0.0f);
    detail::writeGuest<f32>(0x104c5f7cu, 0.0f);
    detail::writeGuest<f32>(0x104c5f84u, 1.0f);
    detail::writeGuest<f32>(0x104c5ff8u, 0.0f);
    detail::writeGuest<f32>(0x104c5fc8u, 0.5f);
    detail::writeGuest<f32>(0x104c5ffcu, 3.4028235e+38f);
    u32 val_7 = (0x104c0000u + 0x5ffcu);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c5f80u, 0.0f);
    detail::writeGuest<f32>(0x104c5fc4u, 1.0f);
    detail::writeGuest<f32>(0x104c5fc0u, 0.0f);
    detail::writeGuest<f32>(0x104c5fbcu, 1.0f);
    detail::writeGuest<f32>(0x104c5fd8u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0241a298, &action_helper_0241a298);

ksys::act::ai::ActionBase* action_helper_0241f35c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241f35c, &action_helper_0241f35c);

ksys::act::ai::ActionBase* action_helper_0241f364() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241f364, &action_helper_0241f364);

ksys::act::ai::ActionBase* action_helper_0241f36c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0241f36c, &action_helper_0241f36c);

ksys::act::ai::ActionBase* action_helper_0241f374() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241f374, &action_helper_0241f374);

ksys::act::ai::ActionBase* action_helper_0241f37c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241f37c, &action_helper_0241f37c);

ksys::act::ai::ActionBase* action_helper_0241f384() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0241f384, &action_helper_0241f384);

ksys::act::ai::ActionBase* action_helper_0241f390() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241f390, &action_helper_0241f390);

ksys::act::ai::ActionBase* action_helper_0241f398() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241f398, &action_helper_0241f398);

ksys::act::ai::ActionBase* action_helper_0241f3a0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0241f3a0, &action_helper_0241f3a0);

ksys::act::ai::ActionBase* action_helper_0241f3a8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241f3a8, &action_helper_0241f3a8);

ksys::act::ai::ActionBase* action_helper_0241f3c8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0241f3c8, &action_helper_0241f3c8);

ksys::act::ai::ActionBase* action_helper_0241f6f0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0241f6f0, &action_helper_0241f6f0);

ksys::act::ai::ActionBase* action_helper_0241f6f8(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104892e0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x100b0000u + 0xffffff68u);
        detail::writeGuest<u32>(0x104892e0u, 0x1u);
        detail::writeGuest<u32>(0x104892e4u, val_2);
    }
    if (!((param_u1 == 0x104892e4u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x100aff58u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x100aff48u);
            }
            u32 val_8 = (param_u1 ^ 0x10486d38u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0241f6f8, &action_helper_0241f6f8);

ksys::act::ai::ActionBase* action_helper_0241fa48(void* param_p0) {
    (void)detail::readField<f32>(param_p0, 0x64);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x0241fa48, &action_helper_0241fa48);

ksys::act::ai::ActionBase* action_helper_02420b68(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x10u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02420b68, &action_helper_02420b68);

ksys::act::ai::ActionBase* action_helper_02420e40(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x50u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02420e40, &action_helper_02420e40);

ksys::act::ai::ActionBase* action_helper_02420f3c() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02421c94u);
}
BOTW_EXPORT(0x02420f3c, &action_helper_02420f3c);

ksys::act::ai::ActionBase* action_helper_02420f40() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02421c94u);
}
BOTW_EXPORT(0x02420f40, &action_helper_02420f40);

ksys::act::ai::ActionBase* action_helper_02421c94(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x28);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02421c94, &action_helper_02421c94);

ksys::act::ai::ActionBase* action_helper_02422a2c(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x5c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02422a2c, &action_helper_02422a2c);

ksys::act::ai::ActionBase* action_helper_02422a34(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x5c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02422a34, &action_helper_02422a34);

ksys::act::ai::ActionBase* action_helper_02424bc0(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::abi::call<void>(0x023fe95cu, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_2), 0x104);
    detail::vcallAt<void>(param_p0, 0xc, 0x104);
    u8 flag_5 = detail::readField<u8>(param_p0, 0xb);
    u32 val_6 = detail::readField<u32>(param_p0, 0x20);
    u32 val_7 = (static_cast<u32>(flag_5) & 0xfffffffbu);
    detail::writeField<u8>(param_p0, 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u8>(param_p0, 0xb, static_cast<u8>(val_7));
    (void)detail::readField<u32>(detail::globalPtr(val_6), 0x44);
    u32 res_9 = detail::vcallWithThis<u32>(param_p0, 0x20, 0x44, detail::addOffset(param_p0, 0x18),
                                           param_u1);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_9);
}
BOTW_EXPORT(0x02424bc0, &action_helper_02424bc0);

ksys::act::ai::ActionBase* action_helper_02424c9c(void* param_p0) {
    botw::abi::call<void>(0x023fea2cu, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x20);
    (void)detail::readField<u32>(detail::globalPtr(val_2), 0x5c);
    u32 res_4 = detail::vcallWithThis<u32>(param_p0, 0x20, 0x5c, detail::addOffset(param_p0, 0x18));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_4);
}
BOTW_EXPORT(0x02424c9c, &action_helper_02424c9c);

ksys::act::ai::ActionBase* action_helper_02424e28() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02424e28, &action_helper_02424e28);

ksys::act::ai::ActionBase* action_helper_02424e40() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02424e40, &action_helper_02424e40);

ksys::act::ai::ActionBase* action_helper_02427e68(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c647cu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x647cu);
    detail::writeGuest<f32>(0x104c6470u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c6478u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c646cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c6474u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c649cu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x649cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c6479u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c648cu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x648cu);
    detail::writeGuest<f32>(0x104c64b8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c64c8u, 1.0f);
    detail::writeGuest<f32>(0x104c64f0u, 0.0f);
    detail::writeGuest<f32>(0x104c64ecu, 1.0f);
    detail::writeGuest<f32>(0x104c64d8u, 0.5f);
    detail::writeGuest<u32>(0x104c6468u, 0x0u);
    detail::writeGuest<f32>(0x104c64f4u, 0.0f);
    detail::writeGuest<f32>(0x104c64f8u, 0.5f);
    detail::writeGuest<f32>(0x104c651cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x651cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c64ccu, 1.0f);
    detail::writeGuest<f32>(0x104c64c4u, 1.0f);
    detail::writeGuest<f32>(0x104c652cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x652cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6500u, 1.0f);
    detail::writeGuest<f32>(0x104c6504u, 0.0f);
    detail::writeGuest<f32>(0x104c64d0u, 1.0f);
    detail::writeGuest<f32>(0x104c64d4u, 1.0f);
    detail::writeGuest<f32>(0x104c64bcu, 1.0f);
    detail::writeGuest<f32>(0x104c64c0u, 1.0f);
    detail::writeGuest<f32>(0x104c64b4u, 0.5f);
    detail::writeGuest<f32>(0x104c6508u, 1.0f);
    detail::writeGuest<f32>(0x104c64b0u, 0.5f);
    detail::writeGuest<f32>(0x104c64e8u, 1.0f);
    detail::writeGuest<f32>(0x104c64dcu, 1.0f);
    detail::writeGuest<f32>(0x104c64e4u, 0.0f);
    detail::writeGuest<f32>(0x104c64fcu, 0.0f);
    detail::writeGuest<f32>(0x104c64e0u, 0.0f);
    detail::writeGuest<f32>(0x104c650cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x650cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c653cu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x653cu);
    detail::writeGuest<f32>(0x104c64acu, 0.5f);
    detail::writeGuest<f32>(0x104c6588u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6594u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c659cu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x659cu);
    detail::writeGuest<f32>(0x104c6578u, 0.5f);
    detail::writeGuest<f32>(0x104c65b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c656cu, 1.0f);
    detail::writeGuest<f32>(0x104c6570u, 0.0f);
    detail::writeGuest<f32>(0x104c6574u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c65b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c65acu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c6590u, 1.0f);
    detail::writeGuest<f32>(0x104c658cu, 0.0f);
    detail::writeGuest<f32>(0x104c6598u, 0.5f);
    detail::writeGuest<f32>(0x104c6558u, 0.5f);
    detail::writeGuest<f32>(0x104c654cu, 1.0f);
    detail::writeGuest<f32>(0x104c6550u, 1.0f);
    detail::writeGuest<f32>(0x104c6554u, 0.0f);
    detail::writeGuest<f32>(0x104c6584u, 1.0f);
    detail::writeGuest<f32>(0x104c6580u, 1.0f);
    detail::writeGuest<f32>(0x104c657cu, 0.0f);
    detail::writeGuest<f32>(0x104c6568u, 1.0f);
    detail::writeGuest<f32>(0x104c655cu, 1.0f);
    detail::writeGuest<f32>(0x104c6564u, 1.0f);
    detail::writeGuest<f32>(0x104c6560u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02427e68, &action_helper_02427e68);

ksys::act::ai::ActionBase* action_helper_024293b4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c65ccu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x65ccu);
    detail::writeGuest<f32>(0x104c65c0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c65c8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c65bcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c65c4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c65ecu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x65ecu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c65c9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c65dcu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x65dcu);
    detail::writeGuest<f32>(0x104c6608u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6618u, 1.0f);
    detail::writeGuest<f32>(0x104c6640u, 0.0f);
    detail::writeGuest<f32>(0x104c663cu, 1.0f);
    detail::writeGuest<f32>(0x104c6628u, 0.5f);
    detail::writeGuest<u32>(0x104c65b8u, 0x0u);
    detail::writeGuest<f32>(0x104c6644u, 0.0f);
    detail::writeGuest<f32>(0x104c6648u, 0.5f);
    detail::writeGuest<f32>(0x104c666cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x666cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c661cu, 1.0f);
    detail::writeGuest<f32>(0x104c6614u, 1.0f);
    detail::writeGuest<f32>(0x104c667cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x667cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6650u, 1.0f);
    detail::writeGuest<f32>(0x104c6654u, 0.0f);
    detail::writeGuest<f32>(0x104c6620u, 1.0f);
    detail::writeGuest<f32>(0x104c6624u, 1.0f);
    detail::writeGuest<f32>(0x104c660cu, 1.0f);
    detail::writeGuest<f32>(0x104c6610u, 1.0f);
    detail::writeGuest<f32>(0x104c6604u, 0.5f);
    detail::writeGuest<f32>(0x104c6658u, 1.0f);
    detail::writeGuest<f32>(0x104c6600u, 0.5f);
    detail::writeGuest<f32>(0x104c6638u, 1.0f);
    detail::writeGuest<f32>(0x104c662cu, 1.0f);
    detail::writeGuest<f32>(0x104c6634u, 0.0f);
    detail::writeGuest<f32>(0x104c664cu, 0.0f);
    detail::writeGuest<f32>(0x104c6630u, 0.0f);
    detail::writeGuest<f32>(0x104c665cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x665cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c668cu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x668cu);
    detail::writeGuest<f32>(0x104c65fcu, 0.5f);
    detail::writeGuest<f32>(0x104c66d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c66e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c66ecu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x66ecu);
    detail::writeGuest<f32>(0x104c66c8u, 0.5f);
    detail::writeGuest<f32>(0x104c6704u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c66bcu, 1.0f);
    detail::writeGuest<f32>(0x104c66c0u, 0.0f);
    detail::writeGuest<f32>(0x104c66c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c6700u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c66fcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c66e0u, 1.0f);
    detail::writeGuest<f32>(0x104c66dcu, 0.0f);
    detail::writeGuest<f32>(0x104c66e8u, 0.5f);
    detail::writeGuest<f32>(0x104c66a8u, 0.5f);
    detail::writeGuest<f32>(0x104c669cu, 1.0f);
    detail::writeGuest<f32>(0x104c66a0u, 1.0f);
    detail::writeGuest<f32>(0x104c66a4u, 0.0f);
    detail::writeGuest<f32>(0x104c66d4u, 1.0f);
    detail::writeGuest<f32>(0x104c66d0u, 1.0f);
    detail::writeGuest<f32>(0x104c66ccu, 0.0f);
    detail::writeGuest<f32>(0x104c66b8u, 1.0f);
    detail::writeGuest<f32>(0x104c66acu, 1.0f);
    detail::writeGuest<f32>(0x104c66b4u, 1.0f);
    detail::writeGuest<f32>(0x104c66b0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x024293b4, &action_helper_024293b4);

ksys::act::ai::ActionBase* action_helper_02429638() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02429638, &action_helper_02429638);

ksys::act::ai::ActionBase* action_helper_02429640() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02429640, &action_helper_02429640);

ksys::act::ai::ActionBase* action_helper_02429648() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02429648, &action_helper_02429648);

ksys::act::ai::ActionBase* action_helper_02429650() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02429650, &action_helper_02429650);

ksys::act::ai::ActionBase* action_helper_02429658() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02429658, &action_helper_02429658);

ksys::act::ai::ActionBase* action_helper_02429660() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02429660, &action_helper_02429660);

ksys::act::ai::ActionBase* action_helper_02429668() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02429668, &action_helper_02429668);

ksys::act::ai::ActionBase* action_helper_02429674() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02429674, &action_helper_02429674);

ksys::act::ai::ActionBase* action_helper_0242967c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0242967c, &action_helper_0242967c);

ksys::act::ai::ActionBase* action_helper_02429684() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02429684, &action_helper_02429684);

ksys::act::ai::ActionBase* action_helper_0242968c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x0242968c, &action_helper_0242968c);

ksys::act::ai::ActionBase* action_helper_024296ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x024296ac, &action_helper_024296ac);

ksys::act::ai::ActionBase* action_helper_02429844() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02429844, &action_helper_02429844);

ksys::act::ai::ActionBase* action_helper_0242989c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048ac78u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x1048ac78u, 0x1u);
        detail::writeGuest<u32>(0x1048ac74u, 0x100b1fe4u);
    }
    if (!((param_u1 == 0x1048ac74u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x1048739cu);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            u32 val_3 = (0x100b0000u + 0x1fd4u);
            detail::writeGuest<u32>(0x1048739cu, 0x1u);
            detail::writeGuest<u32>(0x104873a0u, val_3);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x104873a0u))) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487388u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x10487388u, 0x1u);
                detail::writeGuest<u32>(0x10487384u, 0x100b1fc4u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10487384u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10487130u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    detail::writeGuest<u32>(0x10487130u, 0x1u);
                    detail::writeGuest<u32>(0x10487158u, 0x100b1fb4u);
                }
                u32 mval_8 = 0u;
                if (!((param_u1 == 0x10487158u))) {
                    u32 gval_9 = detail::readGlobal<u32>(0x10485ed4u);
                    u32 val_10 = (0x10480000u + 0x5ed4u);
                    if (!(!((static_cast<s32>(gval_9) == 0)))) {
                        u32 val_11 = (0x100b0000u + 0x1fa4u);
                        detail::writeField<u32>(detail::globalPtr(val_10), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d3cu, val_11);
                    }
                    u32 mval_12 = 0u;
                    if (!((param_u1 == 0x10486d3cu))) {
                        u32 gval_13 = detail::readGlobal<u32>(0x10485ed0u);
                        u32 val_14 = (0x10480000u + 0x5ed0u);
                        if (!(!((static_cast<s32>(gval_13) == 0)))) {
                            detail::writeField<u32>(detail::globalPtr(val_14), 0x0, 0x1u);
                            detail::writeGuest<u32>(0x10486d38u, 0x100b1f94u);
                        }
                        u32 val_15 = (param_u1 ^ 0x10486d38u);
                        u32 val_16 = detail::countLeadingZeros(val_15);
                        u32 val_17 = ((val_16 >> 5u) & 0xffu);
                        mval_12 = val_17;
                    } else {
                        mval_12 = 0x1u;
                    }
                    mval_8 = mval_12;
                } else {
                    mval_8 = 0x1u;
                }
                u32 val_18 = (mval_8 & 0xffu);
                mval_6 = val_18;
            } else {
                mval_6 = 0x1u;
            }
            mval_4 = mval_6;
        } else {
            mval_4 = 0x1u;
        }
        u32 val_19 = (mval_4 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_19);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0242989c, &action_helper_0242989c);

ksys::act::ai::ActionBase* action_helper_02429d24(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c671cu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x671cu);
    detail::writeGuest<f32>(0x104c6710u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c6718u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c670cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c6714u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c673cu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x673cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c6719u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c672cu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x672cu);
    detail::writeGuest<f32>(0x104c6758u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6768u, 1.0f);
    detail::writeGuest<f32>(0x104c6790u, 0.0f);
    detail::writeGuest<f32>(0x104c678cu, 1.0f);
    detail::writeGuest<f32>(0x104c6778u, 0.5f);
    detail::writeGuest<u32>(0x104c6708u, 0x0u);
    detail::writeGuest<f32>(0x104c6794u, 0.0f);
    detail::writeGuest<f32>(0x104c6798u, 0.5f);
    detail::writeGuest<f32>(0x104c67bcu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x67bcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c676cu, 1.0f);
    detail::writeGuest<f32>(0x104c6764u, 1.0f);
    detail::writeGuest<f32>(0x104c67ccu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x67ccu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c67a0u, 1.0f);
    detail::writeGuest<f32>(0x104c67a4u, 0.0f);
    detail::writeGuest<f32>(0x104c6770u, 1.0f);
    detail::writeGuest<f32>(0x104c6774u, 1.0f);
    detail::writeGuest<f32>(0x104c675cu, 1.0f);
    detail::writeGuest<f32>(0x104c6760u, 1.0f);
    detail::writeGuest<f32>(0x104c6754u, 0.5f);
    detail::writeGuest<f32>(0x104c67a8u, 1.0f);
    detail::writeGuest<f32>(0x104c6750u, 0.5f);
    detail::writeGuest<f32>(0x104c6788u, 1.0f);
    detail::writeGuest<f32>(0x104c677cu, 1.0f);
    detail::writeGuest<f32>(0x104c6784u, 0.0f);
    detail::writeGuest<f32>(0x104c679cu, 0.0f);
    detail::writeGuest<f32>(0x104c6780u, 0.0f);
    detail::writeGuest<f32>(0x104c67acu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x67acu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c67dcu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x67dcu);
    detail::writeGuest<f32>(0x104c674cu, 0.5f);
    detail::writeGuest<f32>(0x104c6828u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6834u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c683cu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x683cu);
    detail::writeGuest<f32>(0x104c6818u, 0.5f);
    detail::writeGuest<f32>(0x104c6854u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c680cu, 1.0f);
    detail::writeGuest<f32>(0x104c6810u, 0.0f);
    detail::writeGuest<f32>(0x104c6814u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c6850u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c684cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c6830u, 1.0f);
    detail::writeGuest<f32>(0x104c682cu, 0.0f);
    detail::writeGuest<f32>(0x104c6838u, 0.5f);
    detail::writeGuest<f32>(0x104c67f8u, 0.5f);
    detail::writeGuest<f32>(0x104c67ecu, 1.0f);
    detail::writeGuest<f32>(0x104c67f0u, 1.0f);
    detail::writeGuest<f32>(0x104c67f4u, 0.0f);
    detail::writeGuest<f32>(0x104c6824u, 1.0f);
    detail::writeGuest<f32>(0x104c6820u, 1.0f);
    detail::writeGuest<f32>(0x104c681cu, 0.0f);
    detail::writeGuest<f32>(0x104c6808u, 1.0f);
    detail::writeGuest<f32>(0x104c67fcu, 1.0f);
    detail::writeGuest<f32>(0x104c6804u, 1.0f);
    detail::writeGuest<f32>(0x104c6800u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02429d24, &action_helper_02429d24);

ksys::act::ai::ActionBase* action_helper_0242a690() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x024469e8u);
}
BOTW_EXPORT(0x0242a690, &action_helper_0242a690);

ksys::act::ai::ActionBase* action_helper_0242b2e4(void* param_p0) {
    (void)detail::readField<f32>(param_p0, 0x50);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x0242b2e4, &action_helper_0242b2e4);

ksys::act::ai::ActionBase* action_helper_0242d708(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02c19940u, val_1);
}
BOTW_EXPORT(0x0242d708, &action_helper_0242d708);

ksys::act::ai::ActionBase* action_helper_0242ee94(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c6a9cu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x6a9cu);
    detail::writeGuest<f32>(0x104c6a90u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c6a98u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c6a8cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c6a94u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6abcu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x6abcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c6a99u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c6aacu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x6aacu);
    detail::writeGuest<f32>(0x104c6ad8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6ae8u, 1.0f);
    detail::writeGuest<f32>(0x104c6b10u, 0.0f);
    detail::writeGuest<f32>(0x104c6b0cu, 1.0f);
    detail::writeGuest<f32>(0x104c6af8u, 0.5f);
    detail::writeGuest<u32>(0x104c6a88u, 0x0u);
    detail::writeGuest<f32>(0x104c6b14u, 0.0f);
    detail::writeGuest<f32>(0x104c6b18u, 0.5f);
    detail::writeGuest<f32>(0x104c6b3cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x6b3cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6aecu, 1.0f);
    detail::writeGuest<f32>(0x104c6ae4u, 1.0f);
    detail::writeGuest<f32>(0x104c6b4cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x6b4cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6b20u, 1.0f);
    detail::writeGuest<f32>(0x104c6b24u, 0.0f);
    detail::writeGuest<f32>(0x104c6af0u, 1.0f);
    detail::writeGuest<f32>(0x104c6af4u, 1.0f);
    detail::writeGuest<f32>(0x104c6adcu, 1.0f);
    detail::writeGuest<f32>(0x104c6ae0u, 1.0f);
    detail::writeGuest<f32>(0x104c6ad4u, 0.5f);
    detail::writeGuest<f32>(0x104c6b28u, 1.0f);
    detail::writeGuest<f32>(0x104c6ad0u, 0.5f);
    detail::writeGuest<f32>(0x104c6b08u, 1.0f);
    detail::writeGuest<f32>(0x104c6afcu, 1.0f);
    detail::writeGuest<f32>(0x104c6b04u, 0.0f);
    detail::writeGuest<f32>(0x104c6b1cu, 0.0f);
    detail::writeGuest<f32>(0x104c6b00u, 0.0f);
    detail::writeGuest<f32>(0x104c6b2cu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x6b2cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c6b5cu, 1.0f);
    u32 val_7 = (0x104c0000u + 0x6b5cu);
    detail::writeGuest<f32>(0x104c6accu, 0.5f);
    detail::writeGuest<f32>(0x104c6ba8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6bb4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6bbcu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x6bbcu);
    detail::writeGuest<f32>(0x104c6b98u, 0.5f);
    detail::writeGuest<f32>(0x104c6bd4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c6b8cu, 1.0f);
    detail::writeGuest<f32>(0x104c6b90u, 0.0f);
    detail::writeGuest<f32>(0x104c6b94u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c6bd0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c6bccu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c6bb0u, 1.0f);
    detail::writeGuest<f32>(0x104c6bacu, 0.0f);
    detail::writeGuest<f32>(0x104c6bb8u, 0.5f);
    detail::writeGuest<f32>(0x104c6b78u, 0.5f);
    detail::writeGuest<f32>(0x104c6b6cu, 1.0f);
    detail::writeGuest<f32>(0x104c6b70u, 1.0f);
    detail::writeGuest<f32>(0x104c6b74u, 0.0f);
    detail::writeGuest<f32>(0x104c6ba4u, 1.0f);
    detail::writeGuest<f32>(0x104c6ba0u, 1.0f);
    detail::writeGuest<f32>(0x104c6b9cu, 0.0f);
    detail::writeGuest<f32>(0x104c6b88u, 1.0f);
    detail::writeGuest<f32>(0x104c6b7cu, 1.0f);
    detail::writeGuest<f32>(0x104c6b84u, 1.0f);
    detail::writeGuest<f32>(0x104c6b80u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0242ee94, &action_helper_0242ee94);

ksys::act::ai::ActionBase* action_helper_0242f998(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c6c00u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x6c00u);
    detail::writeGuest<f32>(0x104c6bf4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c6bfcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c6bf0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c6bf8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6c20u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x6c20u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c6bfdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c6c10u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x6c10u);
    detail::writeGuest<f32>(0x104c6c3cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6c4cu, 1.0f);
    detail::writeGuest<f32>(0x104c6c74u, 0.0f);
    detail::writeGuest<f32>(0x104c6c70u, 1.0f);
    detail::writeGuest<f32>(0x104c6c5cu, 0.5f);
    detail::writeGuest<u32>(0x104c6becu, 0x0u);
    detail::writeGuest<f32>(0x104c6c78u, 0.0f);
    detail::writeGuest<f32>(0x104c6c7cu, 0.5f);
    detail::writeGuest<f32>(0x104c6ca0u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x6ca0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6c50u, 1.0f);
    detail::writeGuest<f32>(0x104c6c48u, 1.0f);
    detail::writeGuest<f32>(0x104c6cb0u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x6cb0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6c84u, 1.0f);
    detail::writeGuest<f32>(0x104c6c88u, 0.0f);
    detail::writeGuest<f32>(0x104c6c54u, 1.0f);
    detail::writeGuest<f32>(0x104c6c58u, 1.0f);
    detail::writeGuest<f32>(0x104c6c40u, 1.0f);
    detail::writeGuest<f32>(0x104c6c44u, 1.0f);
    detail::writeGuest<f32>(0x104c6c38u, 0.5f);
    detail::writeGuest<f32>(0x104c6c8cu, 1.0f);
    detail::writeGuest<f32>(0x104c6c34u, 0.5f);
    detail::writeGuest<f32>(0x104c6c6cu, 1.0f);
    detail::writeGuest<f32>(0x104c6c60u, 1.0f);
    detail::writeGuest<f32>(0x104c6c68u, 0.0f);
    detail::writeGuest<f32>(0x104c6c80u, 0.0f);
    detail::writeGuest<f32>(0x104c6c64u, 0.0f);
    detail::writeGuest<f32>(0x104c6c90u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x6c90u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c6cc0u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x6cc0u);
    detail::writeGuest<f32>(0x104c6c30u, 0.5f);
    detail::writeGuest<f32>(0x104c6d0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6d18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6d20u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x6d20u);
    detail::writeGuest<f32>(0x104c6cfcu, 0.5f);
    detail::writeGuest<f32>(0x104c6d38u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c6cf0u, 1.0f);
    detail::writeGuest<f32>(0x104c6cf4u, 0.0f);
    detail::writeGuest<f32>(0x104c6cf8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c6d34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c6d30u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c6d14u, 1.0f);
    detail::writeGuest<f32>(0x104c6d10u, 0.0f);
    detail::writeGuest<f32>(0x104c6d1cu, 0.5f);
    detail::writeGuest<f32>(0x104c6cdcu, 0.5f);
    detail::writeGuest<f32>(0x104c6cd0u, 1.0f);
    detail::writeGuest<f32>(0x104c6cd4u, 1.0f);
    detail::writeGuest<f32>(0x104c6cd8u, 0.0f);
    detail::writeGuest<f32>(0x104c6d08u, 1.0f);
    detail::writeGuest<f32>(0x104c6d04u, 1.0f);
    detail::writeGuest<f32>(0x104c6d00u, 0.0f);
    detail::writeGuest<f32>(0x104c6cecu, 1.0f);
    detail::writeGuest<f32>(0x104c6ce0u, 1.0f);
    detail::writeGuest<f32>(0x104c6ce8u, 1.0f);
    detail::writeGuest<f32>(0x104c6ce4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0242f998, &action_helper_0242f998);

ksys::act::ai::ActionBase* action_helper_0243022c(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x037966a8u, val_1);
}
BOTW_EXPORT(0x0243022c, &action_helper_0243022c);

ksys::act::ai::ActionBase* action_helper_0243075c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c6d50u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x6d50u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104c6d4du, static_cast<u8>(0xfeu));
    detail::writeGuest<u32>(0x104c6d3cu, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c6d48u, 0x8004efu);
    detail::writeGuest<u8>(0x104c6d4cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c6d44u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c6d40u, detail::bitsToFloat(0x7f800000u));
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0243075c, &action_helper_0243075c);

ksys::act::ai::ActionBase* action_helper_02430b0c(u32 param_u0, void* param_p1) {
    f32 fval_1 = detail::readField<f32>(param_p1, 0x8);
    f32 fval_2 = detail::readField<f32>(param_p1, 0x0);
    f32 fval_3 = static_cast<f32>(static_cast<f64>(fval_1) * static_cast<f64>(fval_1));
    f32 fval_4 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2), static_cast<f64>(fval_3)));
    detail::writeField<f32>(param_p1, 0x4, 0.0f);
    if (!((static_cast<f64>(fval_4) > static_cast<f64>(0.0f)))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    f64 dval_5 = (1.0 / std::sqrt(static_cast<f64>(fval_4)));
    f32 fval_6 = static_cast<f32>(dval_5 * dval_5);
    f32 fval_7 = static_cast<f32>(dval_5 * static_cast<f64>(0.5f));
    f32 fval_8 = static_cast<f32>(
        -std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_4), -(static_cast<f64>(3.0f))));
    f32 fval_9 = static_cast<f32>(static_cast<f64>(fval_8) * static_cast<f64>(fval_7));
    f32 fval_10 = detail::readField<f32>(param_p1, 0x8);
    f32 ps0_11 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_12 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_10) * static_cast<f64>(fval_9));
    f32 ps0_14 = static_cast<f32>(static_cast<f64>(ps0_11) * static_cast<f64>(fval_9));
    f32 ps1_15 = static_cast<f32>(static_cast<f64>(ps1_12) * static_cast<f64>(fval_9));
    detail::writeField<f32>(param_p1, 0x8, fval_13);
    detail::writeField<f32>(param_p1, 0x0, ps0_14);
    detail::writeField<f32>(param_p1, 0x4, ps1_15);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02430b0c, &action_helper_02430b0c);

ksys::act::ai::ActionBase* action_helper_02430b70() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02430b70, &action_helper_02430b70);

ksys::act::ai::ActionBase* action_helper_024320c0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c6d84u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x6d84u);
    detail::writeGuest<f32>(0x104c6d78u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c6d80u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c6d74u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c6d7cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6da4u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x6da4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c6d81u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c6d94u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x6d94u);
    detail::writeGuest<f32>(0x104c6dc0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6dd0u, 1.0f);
    detail::writeGuest<f32>(0x104c6df8u, 0.0f);
    detail::writeGuest<f32>(0x104c6df4u, 1.0f);
    detail::writeGuest<f32>(0x104c6de0u, 0.5f);
    detail::writeGuest<u32>(0x104c6d70u, 0x0u);
    detail::writeGuest<f32>(0x104c6dfcu, 0.0f);
    detail::writeGuest<f32>(0x104c6e00u, 0.5f);
    detail::writeGuest<f32>(0x104c6e24u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x6e24u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6dd4u, 1.0f);
    detail::writeGuest<f32>(0x104c6dccu, 1.0f);
    detail::writeGuest<f32>(0x104c6e34u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x6e34u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6e08u, 1.0f);
    detail::writeGuest<f32>(0x104c6e0cu, 0.0f);
    detail::writeGuest<f32>(0x104c6dd8u, 1.0f);
    detail::writeGuest<f32>(0x104c6ddcu, 1.0f);
    detail::writeGuest<f32>(0x104c6dc4u, 1.0f);
    detail::writeGuest<f32>(0x104c6dc8u, 1.0f);
    detail::writeGuest<f32>(0x104c6dbcu, 0.5f);
    detail::writeGuest<f32>(0x104c6e10u, 1.0f);
    detail::writeGuest<f32>(0x104c6db8u, 0.5f);
    detail::writeGuest<f32>(0x104c6df0u, 1.0f);
    detail::writeGuest<f32>(0x104c6de4u, 1.0f);
    detail::writeGuest<f32>(0x104c6decu, 0.0f);
    detail::writeGuest<f32>(0x104c6e04u, 0.0f);
    detail::writeGuest<f32>(0x104c6de8u, 0.0f);
    detail::writeGuest<f32>(0x104c6e14u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x6e14u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c6e44u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x6e44u);
    detail::writeGuest<f32>(0x104c6db4u, 0.5f);
    detail::writeGuest<f32>(0x104c6e90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c6e9cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c6ea4u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x6ea4u);
    detail::writeGuest<f32>(0x104c6e80u, 0.5f);
    detail::writeGuest<f32>(0x104c6ebcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c6e74u, 1.0f);
    detail::writeGuest<f32>(0x104c6e78u, 0.0f);
    detail::writeGuest<f32>(0x104c6e7cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c6eb8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c6eb4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c6e98u, 1.0f);
    detail::writeGuest<f32>(0x104c6e94u, 0.0f);
    detail::writeGuest<f32>(0x104c6ea0u, 0.5f);
    detail::writeGuest<f32>(0x104c6e60u, 0.5f);
    detail::writeGuest<f32>(0x104c6e54u, 1.0f);
    detail::writeGuest<f32>(0x104c6e58u, 1.0f);
    detail::writeGuest<f32>(0x104c6e5cu, 0.0f);
    detail::writeGuest<f32>(0x104c6e8cu, 1.0f);
    detail::writeGuest<f32>(0x104c6e88u, 1.0f);
    detail::writeGuest<f32>(0x104c6e84u, 0.0f);
    detail::writeGuest<f32>(0x104c6e70u, 1.0f);
    detail::writeGuest<f32>(0x104c6e64u, 1.0f);
    detail::writeGuest<f32>(0x104c6e6cu, 1.0f);
    detail::writeGuest<f32>(0x104c6e68u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x024320c0, &action_helper_024320c0);

ksys::act::ai::ActionBase* action_helper_02432558(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x7c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02432558, &action_helper_02432558);

ksys::act::ai::ActionBase* action_helper_02435538(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x7c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02435538, &action_helper_02435538);

ksys::act::ai::ActionBase* action_helper_02435580(void* param_p0, void* param_p1, void* param_p2) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x03c6fc8cu, param_p1, param_p2,
                          detail::addOffset(stack_buf.ptr(), 0x18));
    f32 ps0_2 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_3 = detail::readField<f32>(param_p1, 0x4);
    f32 ps0_4 = detail::readField<f32>(param_p2, 0x0);
    f32 ps1_5 = detail::readField<f32>(param_p2, 0x4);
    f32 ps0_6 = static_cast<f32>(static_cast<f64>(ps0_2) * static_cast<f64>(ps0_4));
    f32 ps1_7 = static_cast<f32>(static_cast<f64>(ps1_3) * static_cast<f64>(ps1_5));
    f32 fval_8 = detail::readField<f32>(param_p1, 0x8);
    f32 ps0_9 = static_cast<f32>(static_cast<f64>(ps0_6) + static_cast<f64>(ps1_7));
    f32 fval_11 = detail::readField<f32>(param_p2, 0x8);
    f32 fval_12 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_11), static_cast<f64>(ps0_9)));
    f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_12) + static_cast<f64>(1.0f));
    if (!((static_cast<f64>(fval_13) > static_cast<f64>(1.1920929e-06f)))) {
        detail::writeField<f32>(param_p0, 0x0, 1.0f);
        detail::writeField<f32>(param_p0, 0x4, 0.0f);
        detail::writeField<f32>(param_p0, 0x8, 0.0f);
        detail::writeField<f32>(param_p0, 0xc, 0.0f);
        detail::writeField<f32>(param_p0, 0x18, 0.0f);
        detail::writeField<f32>(param_p0, 0x1c, 0.0f);
        detail::writeField<f32>(param_p0, 0x10, 0.0f);
        detail::writeField<f32>(param_p0, 0x14, 1.0f);
        detail::writeField<f32>(param_p0, 0x20, 0.0f);
        detail::writeField<f32>(param_p0, 0x24, 0.0f);
        detail::writeField<f32>(param_p0, 0x28, 1.0f);
        detail::writeField<f32>(param_p0, 0x2c, 0.0f);
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        f32 fval_14 = static_cast<f32>(static_cast<f64>(fval_13) + static_cast<f64>(fval_13));
        f32 fmv_15 = 0.0f;
        if (!(!((static_cast<f64>(fval_14) > static_cast<f64>(0.0f))))) {
            f64 dval_17 = (1.0 / std::sqrt(static_cast<f64>(fval_14)));
            f32 fval_18 = static_cast<f32>(dval_17 * dval_17);
            f32 fval_19 = static_cast<f32>(dval_17 * static_cast<f64>(0.5f));
            f32 fval_20 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_18), static_cast<f64>(fval_14), -(static_cast<f64>(3.0f))));
            f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_20) * static_cast<f64>(fval_19));
            fmv_15 = fval_21;
        }
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_23 = static_cast<f32>(static_cast<f64>(fval_14) * static_cast<f64>(fmv_15));
        f32 ps0_24 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 ps1_25 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_26 = static_cast<f32>(static_cast<f64>(fval_22) * static_cast<f64>(fmv_15));
        f32 ps0_27 = static_cast<f32>(static_cast<f64>(ps0_24) * static_cast<f64>(fmv_15));
        f32 ps1_28 = static_cast<f32>(static_cast<f64>(ps1_25) * static_cast<f64>(fmv_15));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_26);
        f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_23) * static_cast<f64>(0.5f));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_27);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_28);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_29);
        botw::abi::call<void>(0x02017754u, param_p0, detail::addOffset(stack_buf.ptr(), 0x8));
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02435580, &action_helper_02435580);

ksys::act::ai::ActionBase* action_helper_024363bc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c7024u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x7024u);
    detail::writeGuest<f32>(0x104c7018u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c7020u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c7014u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c701cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c7044u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x7044u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c7021u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c7034u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x7034u);
    detail::writeGuest<f32>(0x104c7060u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c7070u, 1.0f);
    detail::writeGuest<f32>(0x104c7098u, 0.0f);
    detail::writeGuest<f32>(0x104c7094u, 1.0f);
    detail::writeGuest<f32>(0x104c7080u, 0.5f);
    detail::writeGuest<u32>(0x104c7010u, 0x0u);
    detail::writeGuest<f32>(0x104c709cu, 0.0f);
    detail::writeGuest<f32>(0x104c70a0u, 0.5f);
    detail::writeGuest<f32>(0x104c70c4u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x70c4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7074u, 1.0f);
    detail::writeGuest<f32>(0x104c706cu, 1.0f);
    detail::writeGuest<f32>(0x104c70d4u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x70d4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c70a8u, 1.0f);
    detail::writeGuest<f32>(0x104c70acu, 0.0f);
    detail::writeGuest<f32>(0x104c7078u, 1.0f);
    detail::writeGuest<f32>(0x104c707cu, 1.0f);
    detail::writeGuest<f32>(0x104c7064u, 1.0f);
    detail::writeGuest<f32>(0x104c7068u, 1.0f);
    detail::writeGuest<f32>(0x104c705cu, 0.5f);
    detail::writeGuest<f32>(0x104c70b0u, 1.0f);
    detail::writeGuest<f32>(0x104c7058u, 0.5f);
    detail::writeGuest<f32>(0x104c7090u, 1.0f);
    detail::writeGuest<f32>(0x104c7084u, 1.0f);
    detail::writeGuest<f32>(0x104c708cu, 0.0f);
    detail::writeGuest<f32>(0x104c70a4u, 0.0f);
    detail::writeGuest<f32>(0x104c7088u, 0.0f);
    detail::writeGuest<f32>(0x104c70b4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x70b4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c70e4u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x70e4u);
    detail::writeGuest<f32>(0x104c7054u, 0.5f);
    detail::writeGuest<f32>(0x104c7130u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c713cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c7144u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x7144u);
    detail::writeGuest<f32>(0x104c7120u, 0.5f);
    detail::writeGuest<f32>(0x104c715cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7114u, 1.0f);
    detail::writeGuest<f32>(0x104c7118u, 0.0f);
    detail::writeGuest<f32>(0x104c711cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7158u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7154u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c7138u, 1.0f);
    detail::writeGuest<f32>(0x104c7134u, 0.0f);
    detail::writeGuest<f32>(0x104c7140u, 0.5f);
    detail::writeGuest<f32>(0x104c7100u, 0.5f);
    detail::writeGuest<f32>(0x104c70f4u, 1.0f);
    detail::writeGuest<f32>(0x104c70f8u, 1.0f);
    detail::writeGuest<f32>(0x104c70fcu, 0.0f);
    detail::writeGuest<f32>(0x104c712cu, 1.0f);
    detail::writeGuest<f32>(0x104c7128u, 1.0f);
    detail::writeGuest<f32>(0x104c7124u, 0.0f);
    detail::writeGuest<f32>(0x104c7110u, 1.0f);
    detail::writeGuest<f32>(0x104c7104u, 1.0f);
    detail::writeGuest<f32>(0x104c710cu, 1.0f);
    detail::writeGuest<f32>(0x104c7108u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x024363bc, &action_helper_024363bc);

ksys::act::ai::ActionBase* action_helper_02436854(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x7c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02436854, &action_helper_02436854);

ksys::act::ai::ActionBase* action_helper_024378b4(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c717cu, 0.0f);
    u32 val_1 = (0x104c0000u + 0x717cu);
    detail::writeGuest<f32>(0x104c7170u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c7178u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c716cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c7174u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c719cu, 0.5f);
    u32 val_2 = (0x104c0000u + 0x719cu);
    detail::writeGuest<u8>(0x104c7179u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c71b8u, 0.5f);
    detail::writeGuest<f32>(0x104c71c8u, 1.0f);
    detail::writeGuest<f32>(0x104c718cu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x718cu);
    detail::writeGuest<f32>(0x104c71f0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c71d8u, 0.5f);
    detail::writeGuest<f32>(0x104c71ecu, 1.0f);
    detail::writeGuest<u32>(0x104c7160u, 0x0u);
    detail::writeGuest<f32>(0x104c71f4u, 0.0f);
    detail::writeGuest<f32>(0x104c71f8u, 0.5f);
    detail::writeGuest<f32>(0x104c721cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x721cu);
    detail::writeGuest<f32>(0x104c71e8u, 1.0f);
    detail::writeGuest<f32>(0x104c71dcu, 1.0f);
    detail::writeGuest<f32>(0x104c720cu, 0.0f);
    u32 val_5 = (0x104c0000u + 0x720cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c71e4u, 0.0f);
    detail::writeGuest<f32>(0x104c71e0u, 0.0f);
    detail::writeGuest<f32>(0x104c7200u, 1.0f);
    detail::writeGuest<f32>(0x104c7204u, 0.0f);
    detail::writeGuest<f32>(0x104c7208u, 1.0f);
    detail::writeGuest<f32>(0x104c71fcu, 0.0f);
    detail::writeGuest<f32>(0x104c71b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c71b0u, 0.5f);
    detail::writeGuest<f32>(0x104c71acu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c71c4u, 1.0f);
    detail::writeGuest<f32>(0x104c71bcu, 1.0f);
    detail::writeGuest<f32>(0x104c71ccu, 1.0f);
    detail::writeGuest<f32>(0x104c71d0u, 1.0f);
    detail::writeGuest<f32>(0x104c71d4u, 1.0f);
    detail::writeGuest<f32>(0x104c723cu, 1.0f);
    u32 val_6 = (0x104c0000u + 0x723cu);
    detail::writeGuest<f32>(0x104c71c0u, 1.0f);
    detail::writeGuest<f32>(0x104c722cu, 0.0f);
    u32 val_7 = (0x104c0000u + 0x722cu);
    detail::writeGuest<f32>(0x104c7258u, 0.5f);
    detail::writeGuest<f32>(0x104c7268u, 1.0f);
    detail::writeGuest<f32>(0x104c7278u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7288u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c729cu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x729cu);
    detail::writeGuest<f32>(0x104c7294u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7290u, 1.0f);
    detail::writeGuest<f32>(0x104c7280u, 1.0f);
    detail::writeGuest<f32>(0x104c7254u, 0.0f);
    detail::writeGuest<f32>(0x104c7164u, 0.008726646f);
    detail::writeGuest<f32>(0x104c72b8u, 1.0f);
    u32 val_9 = (0x104c0000u + 0x72b8u);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x10, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x14, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x18, 0.0f);
    detail::writeGuest<f32>(0x104c7250u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x44, -1.0f);
    detail::writeGuest<f32>(0x104c728cu, 0.0f);
    detail::writeGuest<f32>(0x104c7298u, 0.5f);
    detail::writeGuest<f32>(0x104c72b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7274u, 1.0f);
    detail::writeGuest<f32>(0x104c726cu, 1.0f);
    detail::writeGuest<f32>(0x104c7284u, 1.0f);
    detail::writeGuest<f32>(0x104c727cu, 0.0f);
    detail::writeGuest<f32>(0x104c72b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c72acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7270u, 0.0f);
    detail::writeGuest<f32>(0x104c724cu, 1.0f);
    detail::writeGuest<f32>(0x104c7168u, 2.7925267f);
    detail::writeGuest<f32>(0x104c725cu, 1.0f);
    detail::writeGuest<f32>(0x104c7260u, 0.0f);
    detail::writeGuest<f32>(0x104c7264u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x24, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x30, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x38, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x3c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x40, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x20, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x1c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_9);
}
BOTW_EXPORT(0x024378b4, &action_helper_024378b4);

ksys::act::ai::ActionBase* action_helper_02437dcc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x7c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02437dcc, &action_helper_02437dcc);

ksys::act::ai::ActionBase* action_helper_0243b630(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c7398u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x7398u);
    detail::writeGuest<f32>(0x104c738cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c7394u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c7388u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c7390u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c73b8u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x73b8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c7395u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c73d4u, 0.5f);
    detail::writeGuest<f32>(0x104c73a8u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x73a8u);
    detail::writeGuest<f32>(0x104c73e4u, 1.0f);
    detail::writeGuest<f32>(0x104c740cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c73f4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c7408u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c7374u, 0x0u);
    detail::writeGuest<f32>(0x104c73e8u, 1.0f);
    detail::writeGuest<f32>(0x104c7428u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x7428u);
    detail::writeGuest<f32>(0x104c741cu, 1.0f);
    detail::writeGuest<f32>(0x104c7420u, 0.0f);
    detail::writeGuest<f32>(0x104c7424u, 1.0f);
    detail::writeGuest<f32>(0x104c7410u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c7438u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x7438u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c73ecu, 1.0f);
    detail::writeGuest<f32>(0x104c73f0u, 1.0f);
    detail::writeGuest<f32>(0x104c7448u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x7448u);
    detail::writeGuest<f32>(0x104c73e0u, 1.0f);
    detail::writeGuest<f32>(0x104c7414u, 0.5f);
    detail::writeGuest<f32>(0x104c73d8u, 1.0f);
    detail::writeGuest<f32>(0x104c73dcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7418u, 0.0f);
    detail::writeGuest<f32>(0x104c73d0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7404u, 1.0f);
    detail::writeGuest<f32>(0x104c7458u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x7458u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c73ccu, 0.5f);
    detail::writeGuest<f32>(0x104c73f8u, 1.0f);
    detail::writeGuest<f32>(0x104c7400u, 0.0f);
    detail::writeGuest<f32>(0x104c73fcu, 0.0f);
    detail::writeGuest<f32>(0x104c7474u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c74a4u, 1.0f);
    detail::writeGuest<f32>(0x104c73c8u, 0.5f);
    detail::writeGuest<f32>(0x104c7494u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c74b8u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x74b8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7484u, 1.0f);
    detail::writeGuest<f32>(0x104c74b0u, 1.0f);
    detail::writeGuest<u32>(0x104c7380u, 0x0u);
    detail::writeGuest<f32>(0x104c74d0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c737cu, 0x0u);
    detail::writeGuest<f32>(0x104c74ccu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c7378u, 0x0u);
    detail::writeGuest<f32>(0x104c74a0u, 1.0f);
    detail::writeGuest<f32>(0x104c74acu, 1.0f);
    detail::writeGuest<f32>(0x104c74b4u, 0.5f);
    detail::writeGuest<f32>(0x104c7480u, 1.0f);
    detail::writeGuest<f32>(0x104c747cu, 0.0f);
    detail::writeGuest<f32>(0x104c7488u, 1.0f);
    detail::writeGuest<f32>(0x104c748cu, 0.0f);
    detail::writeGuest<f32>(0x104c7490u, 1.0f);
    detail::writeGuest<f32>(0x104c749cu, 1.0f);
    detail::writeGuest<f32>(0x104c7498u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c7468u, 1.0f);
    detail::writeGuest<f32>(0x104c746cu, 1.0f);
    detail::writeGuest<f32>(0x104c7470u, 0.0f);
    detail::writeGuest<f32>(0x104c74c8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c74a8u, 0.0f);
    detail::writeGuest<u32>(0x104c7384u, 0x0u);
    detail::writeGuest<f32>(0x104c7478u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x0243b630, &action_helper_0243b630);

ksys::act::ai::ActionBase* action_helper_0243bae4(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xdcu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x0243bae4, &action_helper_0243bae4);

ksys::act::ai::ActionBase* action_helper_0243bd80(u32 param_u0, void* param_p1) {
    f32 fval_1 = detail::readField<f32>(param_p1, 0x8);
    f32 fval_2 = detail::readField<f32>(param_p1, 0x0);
    f32 fval_3 = static_cast<f32>(static_cast<f64>(fval_1) * static_cast<f64>(fval_1));
    f32 fval_4 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2), static_cast<f64>(fval_3)));
    detail::writeField<f32>(param_p1, 0x4, 0.0f);
    if (!((static_cast<f64>(fval_4) > static_cast<f64>(0.0f)))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    f64 dval_5 = (1.0 / std::sqrt(static_cast<f64>(fval_4)));
    f32 fval_6 = static_cast<f32>(dval_5 * dval_5);
    f32 fval_7 = static_cast<f32>(dval_5 * static_cast<f64>(0.5f));
    f32 fval_8 = static_cast<f32>(
        -std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_4), -(static_cast<f64>(3.0f))));
    f32 fval_9 = static_cast<f32>(static_cast<f64>(fval_8) * static_cast<f64>(fval_7));
    f32 fval_10 = detail::readField<f32>(param_p1, 0x8);
    f32 ps0_11 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_12 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_10) * static_cast<f64>(fval_9));
    f32 ps0_14 = static_cast<f32>(static_cast<f64>(ps0_11) * static_cast<f64>(fval_9));
    f32 ps1_15 = static_cast<f32>(static_cast<f64>(ps1_12) * static_cast<f64>(fval_9));
    detail::writeField<f32>(param_p1, 0x8, fval_13);
    detail::writeField<f32>(param_p1, 0x0, ps0_14);
    detail::writeField<f32>(param_p1, 0x4, ps1_15);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0243bd80, &action_helper_0243bd80);

ksys::act::ai::ActionBase* action_helper_0243bde4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0243bde4, &action_helper_0243bde4);

ksys::act::ai::ActionBase* action_helper_0243f86c(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    botw::abi::call<void>(0x0243f850u, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_2), 0x114);
    detail::vcallAt<void>(param_p0, 0xc, 0x114);
    u32 val_5 = detail::readField<u32>(param_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    u32 mval_7 = res_6;
    if (!((static_cast<s32>(res_6) == 0))) {
        u32 val_9 = detail::readField<u32>(param_p0, 0x0);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x25c);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_9), 0x260);
        f32 fval_12 = static_cast<f32>(static_cast<f64>(fval_11) * static_cast<f64>(fval_11));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_9), 0x264);
        f32 fval_14 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_10), static_cast<f64>(fval_10), static_cast<f64>(fval_12)));
        f32 fval_15 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_13), static_cast<f64>(fval_13), static_cast<f64>(fval_14)));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
        f32 fmv_16 = fval_15;
        if (!(!((static_cast<f64>(fval_15) > static_cast<f64>(0.0f))))) {
            f64 dval_17 = (1.0 / std::sqrt(static_cast<f64>(fval_15)));
            f32 fval_18 = static_cast<f32>(dval_17 * dval_17);
            f32 fval_19 = static_cast<f32>(dval_17 * static_cast<f64>(0.5f));
            f32 fval_20 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_18), static_cast<f64>(fval_15), -(static_cast<f64>(3.0f))));
            f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_20) * static_cast<f64>(fval_19));
            f32 ps0_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_23 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 ps0_25 = static_cast<f32>(static_cast<f64>(ps0_22) * static_cast<f64>(fval_21));
            f32 ps1_26 = static_cast<f32>(static_cast<f64>(ps1_23) * static_cast<f64>(fval_21));
            f32 fval_27 = static_cast<f32>(static_cast<f64>(fval_24) * static_cast<f64>(fval_21));
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_25);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_26);
            f32 fval_28 = static_cast<f32>(static_cast<f64>(fval_15) * static_cast<f64>(fval_21));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_27);
            fmv_16 = fval_28;
        }
        detail::writeField<f32>(param_p0, 0x50, fmv_16);
        detail::writeField<f32>(param_p0, 0x54, fmv_16);
        u32 res_29 =
            botw::abi::call<u32>(0x02b63230u, res_6, detail::addOffset(stack_buf.ptr(), 0x8));
        mval_7 = res_29;
    }
    u32 val_30 = detail::readField<u32>(param_p0, 0x34);
    f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_30), 0x0);
    detail::writeField<f32>(param_p0, 0x80, fval_31);
    f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_30), 0x4);
    u32 val_33 = detail::readField<u32>(param_p0, 0x0);
    detail::writeField<f32>(param_p0, 0x84, fval_32);
    f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_30), 0x8);
    detail::writeField<f32>(param_p0, 0x88, fval_34);
    f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_33), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_35);
    f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_33), 0x214);
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_36);
    f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_33), 0x224);
    u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_37);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_39);
    f32 ps0_40 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 ps1_41 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_38);
    u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    f32 ps0_43 = detail::readField<f32>(param_p0, 0x80);
    f32 ps1_44 = detail::readField<f32>(param_p0, 0x84);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_42);
    f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 ps0_46 = static_cast<f32>(static_cast<f64>(ps0_43) - static_cast<f64>(ps0_40));
    f32 ps1_47 = static_cast<f32>(static_cast<f64>(ps1_44) - static_cast<f64>(ps1_41));
    f32 fval_48 = static_cast<f32>(static_cast<f64>(fval_34) - static_cast<f64>(fval_45));
    detail::writeField<f32>(param_p0, 0x80, ps0_46);
    detail::writeField<f32>(param_p0, 0x84, ps1_47);
    f32 fval_49 = detail::readField<f32>(param_p0, 0x80);
    f32 fval_50 = static_cast<f32>(static_cast<f64>(fval_48) * static_cast<f64>(fval_48));
    detail::writeField<f32>(param_p0, 0x88, fval_48);
    f32 fval_51 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_49), static_cast<f64>(fval_49), static_cast<f64>(fval_50)));
    detail::writeField<f32>(param_p0, 0x84, 0.0f);
    if (!(!((static_cast<f64>(fval_51) > static_cast<f64>(0.0f))))) {
        f64 dval_54 = (1.0 / std::sqrt(static_cast<f64>(fval_51)));
        f32 fval_55 = static_cast<f32>(dval_54 * dval_54);
        f32 fval_56 = static_cast<f32>(dval_54 * static_cast<f64>(0.5f));
        f32 fval_57 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_55), static_cast<f64>(fval_51), -(static_cast<f64>(3.0f))));
        f32 fval_58 = static_cast<f32>(static_cast<f64>(fval_57) * static_cast<f64>(fval_56));
        f32 fval_59 = detail::readField<f32>(param_p0, 0x88);
        f32 ps0_60 = detail::readField<f32>(param_p0, 0x80);
        f32 ps1_61 = detail::readField<f32>(param_p0, 0x84);
        f32 fval_62 = static_cast<f32>(static_cast<f64>(fval_59) * static_cast<f64>(fval_58));
        f32 ps0_63 = static_cast<f32>(static_cast<f64>(ps0_60) * static_cast<f64>(fval_58));
        f32 ps1_64 = static_cast<f32>(static_cast<f64>(ps1_61) * static_cast<f64>(fval_58));
        detail::writeField<f32>(param_p0, 0x88, fval_62);
        detail::writeField<f32>(param_p0, 0x80, ps0_63);
        detail::writeField<f32>(param_p0, 0x84, ps1_64);
    }
    u32 val_65 = detail::readField<u32>(param_p0, 0x30);
    detail::writeField<u8>(param_p0, 0x94, static_cast<u8>(0x0u));
    u8 flag_66 = detail::readField<u8>(detail::globalPtr(val_65), 0x0);
    u32 mval_67 = mval_7;
    if (!((static_cast<s32>(static_cast<u32>(flag_66)) == 0))) {
        u32 val_68 = detail::readField<u32>(param_p0, 0x0);
        u32 res_69 =
            botw::abi::call<u32>(0x0294f720u, val_68, 0x4u, detail::addOffset(param_p0, 0x38));
        mval_67 = res_69;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_67);
}
BOTW_EXPORT(0x0243f86c, &action_helper_0243f86c);

ksys::act::ai::ActionBase* action_helper_02440458(void* param_p0) {
    botw::abi::call<void>(0x024403e8u, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x0294f828u, val_2, detail::addOffset(param_p0, 0x38));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x02440458, &action_helper_02440458);

ksys::act::ai::ActionBase* action_helper_02440b8c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x4000u);
}
BOTW_EXPORT(0x02440b8c, &action_helper_02440b8c);

ksys::act::ai::ActionBase* action_helper_024455fc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c78a0u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x78a0u);
    detail::writeGuest<f32>(0x104c7894u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c789cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c7890u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c7898u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c78c0u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x78c0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c789du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c78b0u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x78b0u);
    detail::writeGuest<f32>(0x104c78dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c78ecu, 1.0f);
    detail::writeGuest<f32>(0x104c7914u, 0.0f);
    detail::writeGuest<f32>(0x104c7910u, 1.0f);
    detail::writeGuest<f32>(0x104c78fcu, 0.5f);
    detail::writeGuest<u32>(0x104c788cu, 0x0u);
    detail::writeGuest<f32>(0x104c7918u, 0.0f);
    detail::writeGuest<f32>(0x104c791cu, 0.5f);
    detail::writeGuest<f32>(0x104c7940u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x7940u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c78f0u, 1.0f);
    detail::writeGuest<f32>(0x104c78e8u, 1.0f);
    detail::writeGuest<f32>(0x104c7950u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x7950u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7924u, 1.0f);
    detail::writeGuest<f32>(0x104c7928u, 0.0f);
    detail::writeGuest<f32>(0x104c78f4u, 1.0f);
    detail::writeGuest<f32>(0x104c78f8u, 1.0f);
    detail::writeGuest<f32>(0x104c78e0u, 1.0f);
    detail::writeGuest<f32>(0x104c78e4u, 1.0f);
    detail::writeGuest<f32>(0x104c78d8u, 0.5f);
    detail::writeGuest<f32>(0x104c792cu, 1.0f);
    detail::writeGuest<f32>(0x104c78d4u, 0.5f);
    detail::writeGuest<f32>(0x104c790cu, 1.0f);
    detail::writeGuest<f32>(0x104c7900u, 1.0f);
    detail::writeGuest<f32>(0x104c7908u, 0.0f);
    detail::writeGuest<f32>(0x104c7920u, 0.0f);
    detail::writeGuest<f32>(0x104c7904u, 0.0f);
    detail::writeGuest<f32>(0x104c7930u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x7930u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c7960u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x7960u);
    detail::writeGuest<f32>(0x104c78d0u, 0.5f);
    detail::writeGuest<f32>(0x104c79acu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c79b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c79c0u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x79c0u);
    detail::writeGuest<f32>(0x104c799cu, 0.5f);
    detail::writeGuest<f32>(0x104c79d8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7990u, 1.0f);
    detail::writeGuest<f32>(0x104c7994u, 0.0f);
    detail::writeGuest<f32>(0x104c7998u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c79d4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c79d0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c79b4u, 1.0f);
    detail::writeGuest<f32>(0x104c79b0u, 0.0f);
    detail::writeGuest<f32>(0x104c79bcu, 0.5f);
    detail::writeGuest<f32>(0x104c797cu, 0.5f);
    detail::writeGuest<f32>(0x104c7970u, 1.0f);
    detail::writeGuest<f32>(0x104c7974u, 1.0f);
    detail::writeGuest<f32>(0x104c7978u, 0.0f);
    detail::writeGuest<f32>(0x104c79a8u, 1.0f);
    detail::writeGuest<f32>(0x104c79a4u, 1.0f);
    detail::writeGuest<f32>(0x104c79a0u, 0.0f);
    detail::writeGuest<f32>(0x104c798cu, 1.0f);
    detail::writeGuest<f32>(0x104c7980u, 1.0f);
    detail::writeGuest<f32>(0x104c7988u, 1.0f);
    detail::writeGuest<f32>(0x104c7984u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x024455fc, &action_helper_024455fc);

ksys::act::ai::ActionBase* action_helper_02446a80() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02446a80, &action_helper_02446a80);

ksys::act::ai::ActionBase* action_helper_02446a88() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02446a88, &action_helper_02446a88);

ksys::act::ai::ActionBase* action_helper_02446a90() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02446a90, &action_helper_02446a90);

ksys::act::ai::ActionBase* action_helper_02446a98() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02446a98, &action_helper_02446a98);

ksys::act::ai::ActionBase* action_helper_02446aa0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02446aa0, &action_helper_02446aa0);

ksys::act::ai::ActionBase* action_helper_02446aa8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02446aa8, &action_helper_02446aa8);

ksys::act::ai::ActionBase* action_helper_02446ab0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02446ab0, &action_helper_02446ab0);

ksys::act::ai::ActionBase* action_helper_02446abc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02446abc, &action_helper_02446abc);

ksys::act::ai::ActionBase* action_helper_02446ac4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02446ac4, &action_helper_02446ac4);

ksys::act::ai::ActionBase* action_helper_02446acc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02446acc, &action_helper_02446acc);

ksys::act::ai::ActionBase* action_helper_02446ad4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02446ad4, &action_helper_02446ad4);

ksys::act::ai::ActionBase* action_helper_02446af4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02446af4, &action_helper_02446af4);

ksys::act::ai::ActionBase* action_helper_02446afc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02446afc, &action_helper_02446afc);

ksys::act::ai::ActionBase* action_helper_02446b04(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104876f0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x100b0000u + 0x7060u);
        detail::writeGuest<u32>(0x104876f0u, 0x1u);
        detail::writeGuest<u32>(0x104876f4u, val_2);
    }
    if (!((param_u1 == 0x104876f4u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487388u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeGuest<u32>(0x10487388u, 0x1u);
            detail::writeGuest<u32>(0x10487384u, 0x100b7050u);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x10487384u))) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487130u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x10487130u, 0x1u);
                detail::writeGuest<u32>(0x10487158u, 0x100b7040u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10487158u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed4u);
                u32 val_8 = (0x10480000u + 0x5ed4u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x100b0000u + 0x7030u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d3cu, val_9);
                }
                u32 mval_10 = 0u;
                if (!((param_u1 == 0x10486d3cu))) {
                    u32 gval_11 = detail::readGlobal<u32>(0x10485ed0u);
                    u32 val_12 = (0x10480000u + 0x5ed0u);
                    if (!(!((static_cast<s32>(gval_11) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_12), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d38u, 0x100b7020u);
                    }
                    u32 val_13 = (param_u1 ^ 0x10486d38u);
                    u32 val_14 = detail::countLeadingZeros(val_13);
                    u32 val_15 = ((val_14 >> 5u) & 0xffu);
                    mval_10 = val_15;
                } else {
                    mval_10 = 0x1u;
                }
                mval_6 = mval_10;
            } else {
                mval_6 = 0x1u;
            }
            u32 val_16 = (mval_6 & 0xffu);
            mval_4 = val_16;
        } else {
            mval_4 = 0x1u;
        }
        u32 val_17 = (mval_4 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_17);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02446b04, &action_helper_02446b04);

ksys::act::ai::ActionBase* action_helper_02446de0(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104c79ecu, 0x0u);
    detail::writeGuest<f32>(0x104c7a24u, 0.5f);
    detail::writeGuest<f32>(0x104c7a2cu, 0.5f);
    u32 val_1 = (0x104c0000u + 0x7a2cu);
    detail::writeGuest<f32>(0x104c7a20u, 0.5f);
    detail::writeGuest<f32>(0x104c79f4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7a60u, 0.0f);
    detail::writeGuest<f32>(0x104c7a5cu, 1.0f);
    detail::writeGuest<f32>(0x104c7a64u, 0.0f);
    detail::writeGuest<f32>(0x104c7a18u, 0.5f);
    detail::writeGuest<f32>(0x104c7a1cu, 0.5f);
    detail::writeGuest<f32>(0x104c7a28u, 1.0f);
    detail::writeGuest<f32>(0x104c7a14u, 0.0f);
    detail::writeGuest<f32>(0x104c7a0cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7a04u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c7a10u, 0.0f);
    detail::writeGuest<f32>(0x104c7a58u, 0.5f);
    detail::writeGuest<f32>(0x104c79f0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104c79fcu, 0.0f);
    detail::writeGuest<f32>(0x104c7a54u, 1.0f);
    detail::writeGuest<f32>(0x104c7a50u, 1.0f);
    detail::writeGuest<f32>(0x104c7a00u, 0.0f);
    detail::writeGuest<f32>(0x104c7a48u, 1.0f);
    detail::writeGuest<f32>(0x104c7a6cu, 1.0f);
    u32 val_2 = (0x104c0000u + 0x7a6cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c7a08u, 1.0f);
    detail::writeGuest<u32>(0x104c79f8u, 0x8004efu);
    detail::writeGuest<f32>(0x104c7a3cu, 1.0f);
    detail::writeGuest<f32>(0x104c7a7cu, 0.0f);
    u32 val_3 = (0x104c0000u + 0x7a7cu);
    detail::writeGuest<f32>(0x104c7a4cu, 1.0f);
    detail::writeGuest<f32>(0x104c7a44u, 1.0f);
    detail::writeGuest<f32>(0x104c7a40u, 1.0f);
    detail::writeGuest<f32>(0x104c7a68u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c7af0u, 0.0f);
    detail::writeGuest<f32>(0x104c7aecu, 1.0f);
    detail::writeGuest<f32>(0x104c7aa8u, 1.0f);
    detail::writeGuest<f32>(0x104c7aa4u, 1.0f);
    detail::writeGuest<f32>(0x104c7aa0u, 0.0f);
    detail::writeGuest<f32>(0x104c7ad8u, 0.5f);
    detail::writeGuest<f32>(0x104c7a9cu, 0.0f);
    detail::writeGuest<f32>(0x104c7ab8u, 0.5f);
    detail::writeGuest<f32>(0x104c7a8cu, 0.0f);
    u32 val_4 = (0x104c0000u + 0x7a8cu);
    detail::writeGuest<f32>(0x104c7adcu, 1.0f);
    u32 val_5 = (0x104c0000u + 0x7adcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7aacu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7accu, 1.0f);
    detail::writeGuest<f32>(0x104c7ad0u, 1.0f);
    detail::writeGuest<f32>(0x104c7ad4u, 0.0f);
    detail::writeGuest<f32>(0x104c7afcu, 0.0f);
    u32 val_6 = (0x104c0000u + 0x7afcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c7ab0u, 0.0f);
    detail::writeGuest<f32>(0x104c7ab4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c7af4u, 1.0f);
    detail::writeGuest<f32>(0x104c7b1cu, 0.0f);
    u32 val_7 = (0x104c0000u + 0x7b1cu);
    detail::writeGuest<f32>(0x104c7b34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7b30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7b2cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7ac8u, 1.0f);
    detail::writeGuest<f32>(0x104c7ac0u, 1.0f);
    detail::writeGuest<f32>(0x104c7ac4u, 0.0f);
    detail::writeGuest<f32>(0x104c7abcu, 1.0f);
    detail::writeGuest<f32>(0x104c7b0cu, 0.0f);
    u32 val_8 = (0x104c0000u + 0x7b0cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7af8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02446de0, &action_helper_02446de0);

ksys::act::ai::ActionBase* action_helper_0244b14c(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104c7bb4u, 0x0u);
    detail::writeGuest<f32>(0x104c7becu, 0.5f);
    detail::writeGuest<f32>(0x104c7bf4u, 0.5f);
    u32 val_1 = (0x104c0000u + 0x7bf4u);
    detail::writeGuest<f32>(0x104c7be8u, 0.5f);
    detail::writeGuest<f32>(0x104c7bbcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7c28u, 0.0f);
    detail::writeGuest<f32>(0x104c7c24u, 1.0f);
    detail::writeGuest<f32>(0x104c7c2cu, 0.0f);
    detail::writeGuest<f32>(0x104c7be0u, 0.5f);
    detail::writeGuest<f32>(0x104c7be4u, 0.5f);
    detail::writeGuest<f32>(0x104c7bf0u, 1.0f);
    detail::writeGuest<f32>(0x104c7bdcu, 0.0f);
    detail::writeGuest<f32>(0x104c7bd4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7bccu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c7bd8u, 0.0f);
    detail::writeGuest<f32>(0x104c7c20u, 0.5f);
    detail::writeGuest<f32>(0x104c7bb8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104c7bc4u, 0.0f);
    detail::writeGuest<f32>(0x104c7c1cu, 1.0f);
    detail::writeGuest<f32>(0x104c7c18u, 1.0f);
    detail::writeGuest<f32>(0x104c7bc8u, 0.0f);
    detail::writeGuest<f32>(0x104c7c10u, 1.0f);
    detail::writeGuest<f32>(0x104c7c34u, 1.0f);
    u32 val_2 = (0x104c0000u + 0x7c34u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c7bd0u, 1.0f);
    detail::writeGuest<u32>(0x104c7bc0u, 0x8004efu);
    detail::writeGuest<f32>(0x104c7c04u, 1.0f);
    detail::writeGuest<f32>(0x104c7c44u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x7c44u);
    detail::writeGuest<f32>(0x104c7c14u, 1.0f);
    detail::writeGuest<f32>(0x104c7c0cu, 1.0f);
    detail::writeGuest<f32>(0x104c7c08u, 1.0f);
    detail::writeGuest<f32>(0x104c7c30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c7cb8u, 0.0f);
    detail::writeGuest<f32>(0x104c7cb4u, 1.0f);
    detail::writeGuest<f32>(0x104c7c70u, 1.0f);
    detail::writeGuest<f32>(0x104c7c6cu, 1.0f);
    detail::writeGuest<f32>(0x104c7c68u, 0.0f);
    detail::writeGuest<f32>(0x104c7ca0u, 0.5f);
    detail::writeGuest<f32>(0x104c7c64u, 0.0f);
    detail::writeGuest<f32>(0x104c7c80u, 0.5f);
    detail::writeGuest<f32>(0x104c7c54u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x7c54u);
    detail::writeGuest<f32>(0x104c7ca4u, 1.0f);
    u32 val_5 = (0x104c0000u + 0x7ca4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7c74u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7c94u, 1.0f);
    detail::writeGuest<f32>(0x104c7c98u, 1.0f);
    detail::writeGuest<f32>(0x104c7c9cu, 0.0f);
    detail::writeGuest<f32>(0x104c7cc4u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x7cc4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c7c78u, 0.0f);
    detail::writeGuest<f32>(0x104c7c7cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c7cbcu, 1.0f);
    detail::writeGuest<f32>(0x104c7ce4u, 0.0f);
    u32 val_7 = (0x104c0000u + 0x7ce4u);
    detail::writeGuest<f32>(0x104c7cfcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7cf8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7cf4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7c90u, 1.0f);
    detail::writeGuest<f32>(0x104c7c88u, 1.0f);
    detail::writeGuest<f32>(0x104c7c8cu, 0.0f);
    detail::writeGuest<f32>(0x104c7c84u, 1.0f);
    detail::writeGuest<f32>(0x104c7cd4u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x7cd4u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7cc0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0244b14c, &action_helper_0244b14c);

ksys::act::ai::ActionBase* action_helper_0244b604(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104c7d00u, 0x0u);
    detail::writeGuest<f32>(0x104c7d38u, 0.5f);
    detail::writeGuest<f32>(0x104c7d40u, 0.5f);
    u32 val_1 = (0x104c0000u + 0x7d40u);
    detail::writeGuest<f32>(0x104c7d34u, 0.5f);
    detail::writeGuest<f32>(0x104c7d08u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7d74u, 0.0f);
    detail::writeGuest<f32>(0x104c7d70u, 1.0f);
    detail::writeGuest<f32>(0x104c7d78u, 0.0f);
    detail::writeGuest<f32>(0x104c7d2cu, 0.5f);
    detail::writeGuest<f32>(0x104c7d30u, 0.5f);
    detail::writeGuest<f32>(0x104c7d3cu, 1.0f);
    detail::writeGuest<f32>(0x104c7d28u, 0.0f);
    detail::writeGuest<f32>(0x104c7d20u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7d18u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c7d24u, 0.0f);
    detail::writeGuest<f32>(0x104c7d6cu, 0.5f);
    detail::writeGuest<f32>(0x104c7d04u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104c7d10u, 0.0f);
    detail::writeGuest<f32>(0x104c7d68u, 1.0f);
    detail::writeGuest<f32>(0x104c7d64u, 1.0f);
    detail::writeGuest<f32>(0x104c7d14u, 0.0f);
    detail::writeGuest<f32>(0x104c7d5cu, 1.0f);
    detail::writeGuest<f32>(0x104c7d80u, 1.0f);
    u32 val_2 = (0x104c0000u + 0x7d80u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c7d1cu, 1.0f);
    detail::writeGuest<u32>(0x104c7d0cu, 0x8004efu);
    detail::writeGuest<f32>(0x104c7d50u, 1.0f);
    detail::writeGuest<f32>(0x104c7d90u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x7d90u);
    detail::writeGuest<f32>(0x104c7d60u, 1.0f);
    detail::writeGuest<f32>(0x104c7d58u, 1.0f);
    detail::writeGuest<f32>(0x104c7d54u, 1.0f);
    detail::writeGuest<f32>(0x104c7d7cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c7e04u, 0.0f);
    detail::writeGuest<f32>(0x104c7e00u, 1.0f);
    detail::writeGuest<f32>(0x104c7dbcu, 1.0f);
    detail::writeGuest<f32>(0x104c7db8u, 1.0f);
    detail::writeGuest<f32>(0x104c7db4u, 0.0f);
    detail::writeGuest<f32>(0x104c7decu, 0.5f);
    detail::writeGuest<f32>(0x104c7db0u, 0.0f);
    detail::writeGuest<f32>(0x104c7dccu, 0.5f);
    detail::writeGuest<f32>(0x104c7da0u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x7da0u);
    detail::writeGuest<f32>(0x104c7df0u, 1.0f);
    u32 val_5 = (0x104c0000u + 0x7df0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7dc0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7de0u, 1.0f);
    detail::writeGuest<f32>(0x104c7de4u, 1.0f);
    detail::writeGuest<f32>(0x104c7de8u, 0.0f);
    detail::writeGuest<f32>(0x104c7e10u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x7e10u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c7dc4u, 0.0f);
    detail::writeGuest<f32>(0x104c7dc8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c7e08u, 1.0f);
    detail::writeGuest<f32>(0x104c7e30u, 0.0f);
    u32 val_7 = (0x104c0000u + 0x7e30u);
    detail::writeGuest<f32>(0x104c7e48u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7e44u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7e40u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7ddcu, 1.0f);
    detail::writeGuest<f32>(0x104c7dd4u, 1.0f);
    detail::writeGuest<f32>(0x104c7dd8u, 0.0f);
    detail::writeGuest<f32>(0x104c7dd0u, 1.0f);
    detail::writeGuest<f32>(0x104c7e20u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x7e20u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7e0cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0244b604, &action_helper_0244b604);

ksys::act::ai::ActionBase* action_helper_0244e4b8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c7eb0u, 0.0f);
    u32 val_1 = (0x104c0000u + 0x7eb0u);
    detail::writeGuest<f32>(0x104c7ea4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c7eacu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c7ea0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c7ea8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c7ed0u, 0.5f);
    u32 val_2 = (0x104c0000u + 0x7ed0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c7eadu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c7ec0u, 0.0f);
    u32 val_3 = (0x104c0000u + 0x7ec0u);
    detail::writeGuest<f32>(0x104c7eecu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c7efcu, 1.0f);
    detail::writeGuest<f32>(0x104c7f24u, 0.0f);
    detail::writeGuest<f32>(0x104c7f20u, 1.0f);
    detail::writeGuest<f32>(0x104c7f0cu, 0.5f);
    detail::writeGuest<u32>(0x104c7e9cu, 0x0u);
    detail::writeGuest<f32>(0x104c7f28u, 0.0f);
    detail::writeGuest<f32>(0x104c7f2cu, 0.5f);
    detail::writeGuest<f32>(0x104c7f50u, 0.0f);
    u32 val_4 = (0x104c0000u + 0x7f50u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7f00u, 1.0f);
    detail::writeGuest<f32>(0x104c7ef8u, 1.0f);
    detail::writeGuest<f32>(0x104c7f60u, 0.0f);
    u32 val_5 = (0x104c0000u + 0x7f60u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7f34u, 1.0f);
    detail::writeGuest<f32>(0x104c7f38u, 0.0f);
    detail::writeGuest<f32>(0x104c7f04u, 1.0f);
    detail::writeGuest<f32>(0x104c7f08u, 1.0f);
    detail::writeGuest<f32>(0x104c7ef0u, 1.0f);
    detail::writeGuest<f32>(0x104c7ef4u, 1.0f);
    detail::writeGuest<f32>(0x104c7ee8u, 0.5f);
    detail::writeGuest<f32>(0x104c7f3cu, 1.0f);
    detail::writeGuest<f32>(0x104c7ee4u, 0.5f);
    detail::writeGuest<f32>(0x104c7f1cu, 1.0f);
    detail::writeGuest<f32>(0x104c7f10u, 1.0f);
    detail::writeGuest<f32>(0x104c7f18u, 0.0f);
    detail::writeGuest<f32>(0x104c7f30u, 0.0f);
    detail::writeGuest<f32>(0x104c7f14u, 0.0f);
    detail::writeGuest<f32>(0x104c7f40u, 0.0f);
    u32 val_6 = (0x104c0000u + 0x7f40u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c7f70u, 1.0f);
    u32 val_7 = (0x104c0000u + 0x7f70u);
    detail::writeGuest<f32>(0x104c7ee0u, 0.5f);
    detail::writeGuest<f32>(0x104c7fbcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c7fc8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c7fd0u, 0.0f);
    u32 val_8 = (0x104c0000u + 0x7fd0u);
    detail::writeGuest<f32>(0x104c7facu, 0.5f);
    detail::writeGuest<f32>(0x104c7fe8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7fa0u, 1.0f);
    detail::writeGuest<f32>(0x104c7fa4u, 0.0f);
    detail::writeGuest<f32>(0x104c7fa8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c7fe4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c7fe0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c7fc4u, 1.0f);
    detail::writeGuest<f32>(0x104c7fc0u, 0.0f);
    detail::writeGuest<f32>(0x104c7fccu, 0.5f);
    detail::writeGuest<f32>(0x104c7f8cu, 0.5f);
    detail::writeGuest<f32>(0x104c7f80u, 1.0f);
    detail::writeGuest<f32>(0x104c7f84u, 1.0f);
    detail::writeGuest<f32>(0x104c7f88u, 0.0f);
    detail::writeGuest<f32>(0x104c7fb8u, 1.0f);
    detail::writeGuest<f32>(0x104c7fb4u, 1.0f);
    detail::writeGuest<f32>(0x104c7fb0u, 0.0f);
    detail::writeGuest<f32>(0x104c7f9cu, 1.0f);
    detail::writeGuest<f32>(0x104c7f90u, 1.0f);
    detail::writeGuest<f32>(0x104c7f98u, 1.0f);
    detail::writeGuest<f32>(0x104c7f94u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0244e4b8, &action_helper_0244e4b8);

ksys::act::ai::ActionBase* action_helper_0244ffa4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c8150u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffff8150u);
    detail::writeGuest<f32>(0x104c8144u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c814cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c8140u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c8148u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8170u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffff8170u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c814du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c8160u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff8160u);
    detail::writeGuest<f32>(0x104c818cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c819cu, 1.0f);
    detail::writeGuest<f32>(0x104c81c4u, 0.0f);
    detail::writeGuest<f32>(0x104c81c0u, 1.0f);
    detail::writeGuest<f32>(0x104c81acu, 0.5f);
    detail::writeGuest<u32>(0x104c813cu, 0x0u);
    detail::writeGuest<f32>(0x104c81c8u, 0.0f);
    detail::writeGuest<f32>(0x104c81ccu, 0.5f);
    detail::writeGuest<f32>(0x104c81f0u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff81f0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c81a0u, 1.0f);
    detail::writeGuest<f32>(0x104c8198u, 1.0f);
    detail::writeGuest<f32>(0x104c8200u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffff8200u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c81d4u, 1.0f);
    detail::writeGuest<f32>(0x104c81d8u, 0.0f);
    detail::writeGuest<f32>(0x104c81a4u, 1.0f);
    detail::writeGuest<f32>(0x104c81a8u, 1.0f);
    detail::writeGuest<f32>(0x104c8190u, 1.0f);
    detail::writeGuest<f32>(0x104c8194u, 1.0f);
    detail::writeGuest<f32>(0x104c8188u, 0.5f);
    detail::writeGuest<f32>(0x104c81dcu, 1.0f);
    detail::writeGuest<f32>(0x104c8184u, 0.5f);
    detail::writeGuest<f32>(0x104c81bcu, 1.0f);
    detail::writeGuest<f32>(0x104c81b0u, 1.0f);
    detail::writeGuest<f32>(0x104c81b8u, 0.0f);
    detail::writeGuest<f32>(0x104c81d0u, 0.0f);
    detail::writeGuest<f32>(0x104c81b4u, 0.0f);
    detail::writeGuest<f32>(0x104c81e0u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff81e0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c8210u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffff8210u);
    detail::writeGuest<f32>(0x104c8180u, 0.5f);
    detail::writeGuest<f32>(0x104c825cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8268u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8270u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffff8270u);
    detail::writeGuest<f32>(0x104c824cu, 0.5f);
    detail::writeGuest<f32>(0x104c8288u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c8240u, 1.0f);
    detail::writeGuest<f32>(0x104c8244u, 0.0f);
    detail::writeGuest<f32>(0x104c8248u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c8284u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c8280u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c8264u, 1.0f);
    detail::writeGuest<f32>(0x104c8260u, 0.0f);
    detail::writeGuest<f32>(0x104c826cu, 0.5f);
    detail::writeGuest<f32>(0x104c822cu, 0.5f);
    detail::writeGuest<f32>(0x104c8220u, 1.0f);
    detail::writeGuest<f32>(0x104c8224u, 1.0f);
    detail::writeGuest<f32>(0x104c8228u, 0.0f);
    detail::writeGuest<f32>(0x104c8258u, 1.0f);
    detail::writeGuest<f32>(0x104c8254u, 1.0f);
    detail::writeGuest<f32>(0x104c8250u, 0.0f);
    detail::writeGuest<f32>(0x104c823cu, 1.0f);
    detail::writeGuest<f32>(0x104c8230u, 1.0f);
    detail::writeGuest<f32>(0x104c8238u, 1.0f);
    detail::writeGuest<f32>(0x104c8234u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0244ffa4, &action_helper_0244ffa4);

ksys::act::ai::ActionBase* action_helper_024507c4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x024507c4, &action_helper_024507c4);

ksys::act::ai::ActionBase* action_helper_024514f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x024514f4, &action_helper_024514f4);

ksys::act::ai::ActionBase* action_helper_02451d34(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c82b0u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffff82b0u);
    detail::writeGuest<f32>(0x104c82a4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c82acu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c82a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c82a8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c82d0u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffff82d0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c82adu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c82c0u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff82c0u);
    detail::writeGuest<f32>(0x104c82ecu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c82fcu, 1.0f);
    detail::writeGuest<f32>(0x104c8324u, 0.0f);
    detail::writeGuest<f32>(0x104c8320u, 1.0f);
    detail::writeGuest<f32>(0x104c830cu, 0.5f);
    detail::writeGuest<u32>(0x104c829cu, 0x0u);
    detail::writeGuest<f32>(0x104c8328u, 0.0f);
    detail::writeGuest<f32>(0x104c832cu, 0.5f);
    detail::writeGuest<f32>(0x104c8350u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff8350u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8300u, 1.0f);
    detail::writeGuest<f32>(0x104c82f8u, 1.0f);
    detail::writeGuest<f32>(0x104c8360u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffff8360u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8334u, 1.0f);
    detail::writeGuest<f32>(0x104c8338u, 0.0f);
    detail::writeGuest<f32>(0x104c8304u, 1.0f);
    detail::writeGuest<f32>(0x104c8308u, 1.0f);
    detail::writeGuest<f32>(0x104c82f0u, 1.0f);
    detail::writeGuest<f32>(0x104c82f4u, 1.0f);
    detail::writeGuest<f32>(0x104c82e8u, 0.5f);
    detail::writeGuest<f32>(0x104c833cu, 1.0f);
    detail::writeGuest<f32>(0x104c82e4u, 0.5f);
    detail::writeGuest<f32>(0x104c831cu, 1.0f);
    detail::writeGuest<f32>(0x104c8310u, 1.0f);
    detail::writeGuest<f32>(0x104c8318u, 0.0f);
    detail::writeGuest<f32>(0x104c8330u, 0.0f);
    detail::writeGuest<f32>(0x104c8314u, 0.0f);
    detail::writeGuest<f32>(0x104c8340u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff8340u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c8370u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffff8370u);
    detail::writeGuest<f32>(0x104c82e0u, 0.5f);
    detail::writeGuest<f32>(0x104c83bcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c83c8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c83d0u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffff83d0u);
    detail::writeGuest<f32>(0x104c83acu, 0.5f);
    detail::writeGuest<f32>(0x104c83e8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c83a0u, 1.0f);
    detail::writeGuest<f32>(0x104c83a4u, 0.0f);
    detail::writeGuest<f32>(0x104c83a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c83e4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c83e0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c83c4u, 1.0f);
    detail::writeGuest<f32>(0x104c83c0u, 0.0f);
    detail::writeGuest<f32>(0x104c83ccu, 0.5f);
    detail::writeGuest<f32>(0x104c838cu, 0.5f);
    detail::writeGuest<f32>(0x104c8380u, 1.0f);
    detail::writeGuest<f32>(0x104c8384u, 1.0f);
    detail::writeGuest<f32>(0x104c8388u, 0.0f);
    detail::writeGuest<f32>(0x104c83b8u, 1.0f);
    detail::writeGuest<f32>(0x104c83b4u, 1.0f);
    detail::writeGuest<f32>(0x104c83b0u, 0.0f);
    detail::writeGuest<f32>(0x104c839cu, 1.0f);
    detail::writeGuest<f32>(0x104c8390u, 1.0f);
    detail::writeGuest<f32>(0x104c8398u, 1.0f);
    detail::writeGuest<f32>(0x104c8394u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02451d34, &action_helper_02451d34);

ksys::act::ai::ActionBase* action_helper_02452984() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02452984, &action_helper_02452984);

ksys::act::ai::ActionBase* action_helper_02453568(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c8420u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffff8420u);
    detail::writeGuest<f32>(0x104c8414u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c841cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c8410u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c8418u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8440u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffff8440u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c841du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c8430u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff8430u);
    detail::writeGuest<f32>(0x104c845cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c846cu, 1.0f);
    detail::writeGuest<f32>(0x104c8494u, 0.0f);
    detail::writeGuest<f32>(0x104c8490u, 1.0f);
    detail::writeGuest<f32>(0x104c847cu, 0.5f);
    detail::writeGuest<u32>(0x104c840cu, 0x0u);
    detail::writeGuest<f32>(0x104c8498u, 0.0f);
    detail::writeGuest<f32>(0x104c849cu, 0.5f);
    detail::writeGuest<f32>(0x104c84c0u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff84c0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8470u, 1.0f);
    detail::writeGuest<f32>(0x104c8468u, 1.0f);
    detail::writeGuest<f32>(0x104c84d0u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffff84d0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c84a4u, 1.0f);
    detail::writeGuest<f32>(0x104c84a8u, 0.0f);
    detail::writeGuest<f32>(0x104c8474u, 1.0f);
    detail::writeGuest<f32>(0x104c8478u, 1.0f);
    detail::writeGuest<f32>(0x104c8460u, 1.0f);
    detail::writeGuest<f32>(0x104c8464u, 1.0f);
    detail::writeGuest<f32>(0x104c8458u, 0.5f);
    detail::writeGuest<f32>(0x104c84acu, 1.0f);
    detail::writeGuest<f32>(0x104c8454u, 0.5f);
    detail::writeGuest<f32>(0x104c848cu, 1.0f);
    detail::writeGuest<f32>(0x104c8480u, 1.0f);
    detail::writeGuest<f32>(0x104c8488u, 0.0f);
    detail::writeGuest<f32>(0x104c84a0u, 0.0f);
    detail::writeGuest<f32>(0x104c8484u, 0.0f);
    detail::writeGuest<f32>(0x104c84b0u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff84b0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c84e0u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffff84e0u);
    detail::writeGuest<f32>(0x104c8450u, 0.5f);
    detail::writeGuest<f32>(0x104c852cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8538u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8540u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffff8540u);
    detail::writeGuest<f32>(0x104c851cu, 0.5f);
    detail::writeGuest<f32>(0x104c8558u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c8510u, 1.0f);
    detail::writeGuest<f32>(0x104c8514u, 0.0f);
    detail::writeGuest<f32>(0x104c8518u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c8554u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c8550u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c8534u, 1.0f);
    detail::writeGuest<f32>(0x104c8530u, 0.0f);
    detail::writeGuest<f32>(0x104c853cu, 0.5f);
    detail::writeGuest<f32>(0x104c84fcu, 0.5f);
    detail::writeGuest<f32>(0x104c84f0u, 1.0f);
    detail::writeGuest<f32>(0x104c84f4u, 1.0f);
    detail::writeGuest<f32>(0x104c84f8u, 0.0f);
    detail::writeGuest<f32>(0x104c8528u, 1.0f);
    detail::writeGuest<f32>(0x104c8524u, 1.0f);
    detail::writeGuest<f32>(0x104c8520u, 0.0f);
    detail::writeGuest<f32>(0x104c850cu, 1.0f);
    detail::writeGuest<f32>(0x104c8500u, 1.0f);
    detail::writeGuest<f32>(0x104c8508u, 1.0f);
    detail::writeGuest<f32>(0x104c8504u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02453568, &action_helper_02453568);

ksys::act::ai::ActionBase* action_helper_0245408c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c8570u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffff8570u);
    detail::writeGuest<f32>(0x104c8564u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c856cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c8560u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c8568u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8590u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffff8590u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c856du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c8580u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff8580u);
    detail::writeGuest<f32>(0x104c85acu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c85bcu, 1.0f);
    detail::writeGuest<f32>(0x104c85e4u, 0.0f);
    detail::writeGuest<f32>(0x104c85e0u, 1.0f);
    detail::writeGuest<f32>(0x104c85ccu, 0.5f);
    detail::writeGuest<u32>(0x104c855cu, 0x0u);
    detail::writeGuest<f32>(0x104c85e8u, 0.0f);
    detail::writeGuest<f32>(0x104c85ecu, 0.5f);
    detail::writeGuest<f32>(0x104c8610u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff8610u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c85c0u, 1.0f);
    detail::writeGuest<f32>(0x104c85b8u, 1.0f);
    detail::writeGuest<f32>(0x104c8620u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffff8620u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c85f4u, 1.0f);
    detail::writeGuest<f32>(0x104c85f8u, 0.0f);
    detail::writeGuest<f32>(0x104c85c4u, 1.0f);
    detail::writeGuest<f32>(0x104c85c8u, 1.0f);
    detail::writeGuest<f32>(0x104c85b0u, 1.0f);
    detail::writeGuest<f32>(0x104c85b4u, 1.0f);
    detail::writeGuest<f32>(0x104c85a8u, 0.5f);
    detail::writeGuest<f32>(0x104c85fcu, 1.0f);
    detail::writeGuest<f32>(0x104c85a4u, 0.5f);
    detail::writeGuest<f32>(0x104c85dcu, 1.0f);
    detail::writeGuest<f32>(0x104c85d0u, 1.0f);
    detail::writeGuest<f32>(0x104c85d8u, 0.0f);
    detail::writeGuest<f32>(0x104c85f0u, 0.0f);
    detail::writeGuest<f32>(0x104c85d4u, 0.0f);
    detail::writeGuest<f32>(0x104c8600u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff8600u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c8630u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffff8630u);
    detail::writeGuest<f32>(0x104c85a0u, 0.5f);
    detail::writeGuest<f32>(0x104c867cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8688u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8690u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffff8690u);
    detail::writeGuest<f32>(0x104c866cu, 0.5f);
    detail::writeGuest<f32>(0x104c86a8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c8660u, 1.0f);
    detail::writeGuest<f32>(0x104c8664u, 0.0f);
    detail::writeGuest<f32>(0x104c8668u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c86a4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c86a0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c8684u, 1.0f);
    detail::writeGuest<f32>(0x104c8680u, 0.0f);
    detail::writeGuest<f32>(0x104c868cu, 0.5f);
    detail::writeGuest<f32>(0x104c864cu, 0.5f);
    detail::writeGuest<f32>(0x104c8640u, 1.0f);
    detail::writeGuest<f32>(0x104c8644u, 1.0f);
    detail::writeGuest<f32>(0x104c8648u, 0.0f);
    detail::writeGuest<f32>(0x104c8678u, 1.0f);
    detail::writeGuest<f32>(0x104c8674u, 1.0f);
    detail::writeGuest<f32>(0x104c8670u, 0.0f);
    detail::writeGuest<f32>(0x104c865cu, 1.0f);
    detail::writeGuest<f32>(0x104c8650u, 1.0f);
    detail::writeGuest<f32>(0x104c8658u, 1.0f);
    detail::writeGuest<f32>(0x104c8654u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0245408c, &action_helper_0245408c);

ksys::act::ai::ActionBase* action_helper_0245b0c0(u32 param_u0, void* param_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    botw::abi::call<void>(0x030b3e24u, detail::addOffset(stack_buf.ptr(), 0x8), param_p1);
    f32 fval_2 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_3 = detail::readField<f32>(param_p1, 0x8);
    u32 res_4 = botw::abi::call<u32>(0x0245af14u, param_u0, fval_2, fval_3);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_4);
}
BOTW_EXPORT(0x0245b0c0, &action_helper_0245b0c0);

ksys::act::ai::ActionBase* action_helper_0245d21c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c88f0u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffff88f0u);
    detail::writeGuest<f32>(0x104c88e4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c88ecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c88e0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c88e8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8910u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffff8910u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c88edu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c8900u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff8900u);
    detail::writeGuest<f32>(0x104c892cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c893cu, 1.0f);
    detail::writeGuest<f32>(0x104c8964u, 0.0f);
    detail::writeGuest<f32>(0x104c8960u, 1.0f);
    detail::writeGuest<f32>(0x104c894cu, 0.5f);
    detail::writeGuest<u32>(0x104c88dcu, 0x0u);
    detail::writeGuest<f32>(0x104c8968u, 0.0f);
    detail::writeGuest<f32>(0x104c896cu, 0.5f);
    detail::writeGuest<f32>(0x104c8990u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff8990u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8940u, 1.0f);
    detail::writeGuest<f32>(0x104c8938u, 1.0f);
    detail::writeGuest<f32>(0x104c89a0u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffff89a0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8974u, 1.0f);
    detail::writeGuest<f32>(0x104c8978u, 0.0f);
    detail::writeGuest<f32>(0x104c8944u, 1.0f);
    detail::writeGuest<f32>(0x104c8948u, 1.0f);
    detail::writeGuest<f32>(0x104c8930u, 1.0f);
    detail::writeGuest<f32>(0x104c8934u, 1.0f);
    detail::writeGuest<f32>(0x104c8928u, 0.5f);
    detail::writeGuest<f32>(0x104c897cu, 1.0f);
    detail::writeGuest<f32>(0x104c8924u, 0.5f);
    detail::writeGuest<f32>(0x104c895cu, 1.0f);
    detail::writeGuest<f32>(0x104c8950u, 1.0f);
    detail::writeGuest<f32>(0x104c8958u, 0.0f);
    detail::writeGuest<f32>(0x104c8970u, 0.0f);
    detail::writeGuest<f32>(0x104c8954u, 0.0f);
    detail::writeGuest<f32>(0x104c8980u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff8980u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c89b0u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffff89b0u);
    detail::writeGuest<f32>(0x104c8920u, 0.5f);
    detail::writeGuest<f32>(0x104c89fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8a08u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8a10u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffff8a10u);
    detail::writeGuest<f32>(0x104c89ecu, 0.5f);
    detail::writeGuest<f32>(0x104c8a28u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c89e0u, 1.0f);
    detail::writeGuest<f32>(0x104c89e4u, 0.0f);
    detail::writeGuest<f32>(0x104c89e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c8a24u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c8a20u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c8a04u, 1.0f);
    detail::writeGuest<f32>(0x104c8a00u, 0.0f);
    detail::writeGuest<f32>(0x104c8a0cu, 0.5f);
    detail::writeGuest<f32>(0x104c89ccu, 0.5f);
    detail::writeGuest<f32>(0x104c89c0u, 1.0f);
    detail::writeGuest<f32>(0x104c89c4u, 1.0f);
    detail::writeGuest<f32>(0x104c89c8u, 0.0f);
    detail::writeGuest<f32>(0x104c89f8u, 1.0f);
    detail::writeGuest<f32>(0x104c89f4u, 1.0f);
    detail::writeGuest<f32>(0x104c89f0u, 0.0f);
    detail::writeGuest<f32>(0x104c89dcu, 1.0f);
    detail::writeGuest<f32>(0x104c89d0u, 1.0f);
    detail::writeGuest<f32>(0x104c89d8u, 1.0f);
    detail::writeGuest<f32>(0x104c89d4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0245d21c, &action_helper_0245d21c);

ksys::act::ai::ActionBase* action_helper_0245da94(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c8a30u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c8a2cu, 0x0u);
    detail::writeGuest<f32>(0x104c8a70u, 0.5f);
    u32 val_1 = (0x104d0000u + 0xffff8a70u);
    detail::writeGuest<u32>(0x104c8a38u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8a40u, 0.0f);
    u32 val_2 = (0x104d0000u + 0xffff8a40u);
    detail::writeGuest<f32>(0x104c8a34u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c8a8cu, 1.0f);
    detail::writeGuest<f32>(0x104c8a80u, 1.0f);
    detail::writeGuest<f32>(0x104c8aa8u, 0.0f);
    detail::writeGuest<f32>(0x104c8aa4u, 0.0f);
    detail::writeGuest<f32>(0x104c8a58u, 0.0f);
    detail::writeGuest<f32>(0x104c8a98u, 1.0f);
    detail::writeGuest<f32>(0x104c8aa0u, 1.0f);
    detail::writeGuest<f32>(0x104c8a94u, 1.0f);
    detail::writeGuest<f32>(0x104c8a54u, 0.0f);
    detail::writeGuest<f32>(0x104c8a90u, 1.0f);
    detail::writeGuest<u8>(0x104c8a3du, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c8a88u, 1.0f);
    detail::writeGuest<f32>(0x104c8a84u, 1.0f);
    detail::writeGuest<f32>(0x104c8a50u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104c8a3cu, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8a6cu, 1.0f);
    detail::writeGuest<f32>(0x104c8a68u, 0.5f);
    detail::writeGuest<f32>(0x104c8a64u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c8ab0u, 1.0f);
    u32 val_3 = (0x104d0000u + 0xffff8ab0u);
    detail::writeGuest<f32>(0x104c8a60u, 0.5f);
    detail::writeGuest<f32>(0x104c8a9cu, 0.5f);
    detail::writeGuest<f32>(0x104c8a5cu, 0.5f);
    detail::writeGuest<f32>(0x104c8aecu, 1.0f);
    detail::writeGuest<f32>(0x104c8ac0u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff8ac0u);
    detail::writeGuest<f32>(0x104c8b0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c8b20u, 1.0f);
    u32 val_5 = (0x104d0000u + 0xffff8b20u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c8aacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8adcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c8ad0u, 0.0f);
    detail::writeGuest<f32>(0x104c8b48u, 1.0f);
    detail::writeGuest<f32>(0x104c8b44u, 1.0f);
    detail::writeGuest<f32>(0x104c8b40u, 0.0f);
    detail::writeGuest<f32>(0x104c8b50u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff8b50u);
    detail::writeGuest<f32>(0x104c8b08u, 0.0f);
    detail::writeGuest<f32>(0x104c8ad4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c8ad8u, 0.0f);
    detail::writeGuest<f32>(0x104c8afcu, 0.5f);
    detail::writeGuest<f32>(0x104c8b04u, 1.0f);
    detail::writeGuest<f32>(0x104c8b68u, 0.0f);
    detail::writeGuest<f32>(0x104c8b00u, 1.0f);
    detail::writeGuest<f32>(0x104c8ae0u, 0.0f);
    detail::writeGuest<f32>(0x104c8ae4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8b18u, 0.0f);
    detail::writeGuest<f32>(0x104c8b14u, 1.0f);
    detail::writeGuest<f32>(0x104c8b10u, 1.0f);
    detail::writeGuest<f32>(0x104c8b1cu, 0.5f);
    detail::writeGuest<f32>(0x104c8ae8u, 1.0f);
    detail::writeGuest<f32>(0x104c8b64u, 0.0f);
    detail::writeGuest<f32>(0x104c8b60u, 0.0f);
    detail::writeGuest<f32>(0x104c8af0u, 0.0f);
    detail::writeGuest<f32>(0x104c8af8u, 1.0f);
    detail::writeGuest<f32>(0x104c8b6cu, 0.0f);
    detail::writeGuest<f32>(0x104c8b3cu, 0.5f);
    detail::writeGuest<f32>(0x104c8b70u, 3.4028235e+38f);
    u32 val_7 = (0x104d0000u + 0xffff8b70u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c8af4u, 0.0f);
    detail::writeGuest<f32>(0x104c8b38u, 1.0f);
    detail::writeGuest<f32>(0x104c8b34u, 0.0f);
    detail::writeGuest<f32>(0x104c8b30u, 1.0f);
    detail::writeGuest<f32>(0x104c8b4cu, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0245da94, &action_helper_0245da94);

ksys::act::ai::ActionBase* action_helper_0245ff0c(void* param_p0, u32 param_u1, u32 param_u2,
                                                  void* param_p3, u32 param_u4, void* param_p5) {
    (void)param_u1;
    (void)param_u2;
    (void)param_p3;
    (void)param_u4;
    (void)param_p5;
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x437);
    u32 mval_3 = 0x0u;
    if (!((static_cast<s32>(static_cast<u32>(flag_2)) == 0))) {
        (void)detail::readField<u8>(detail::globalPtr(val_1), 0x437);
        u32 val_7 = detail::readField<u32>(param_p0, 0x10);
        u32 mval_8 = 0u;
        if (!((static_cast<s32>(static_cast<u32>(flag_2)) == 0))) {
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_1), 0x474);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
            f32 fval_11 = static_cast<f32>(static_cast<f64>(fval_9) - static_cast<f64>(fval_10));
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
            u32 mval_13 = 0x0u;
            if (!((static_cast<f64>(fval_11) < static_cast<f64>(fval_12)))) {
                u32 val_14 = detail::readField<u32>(param_p0, 0x6c);
                f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
                u32 mval_16 = 0x0u;
                if (!(!((static_cast<f64>(fval_15) > static_cast<f64>(1.1920929e-07f))))) {
                    mval_16 = 0x1u;
                }
                mval_13 = mval_16;
            }
            mval_8 = mval_13;
        } else {
            f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
            u32 mval_18 = 0x0u;
            if (!((static_cast<f64>(0.0f) < static_cast<f64>(fval_17)))) {
                u32 val_19 = detail::readField<u32>(param_p0, 0x6c);
                f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
                u32 mval_21 = 0x0u;
                if (!(!((static_cast<f64>(fval_20) > static_cast<f64>(1.1920929e-07f))))) {
                    mval_21 = 0x1u;
                }
                mval_18 = mval_21;
            }
            mval_8 = mval_18;
        }
        mval_3 = mval_8;
    }
    u32 val_22 = (mval_3 & 0xffu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_22);
}
BOTW_EXPORT(0x0245ff0c, &action_helper_0245ff0c);

ksys::act::ai::ActionBase* action_helper_0246395c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c8e34u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c8e30u, 0x0u);
    detail::writeGuest<f32>(0x104c8e74u, 0.5f);
    u32 val_1 = (0x104d0000u + 0xffff8e74u);
    detail::writeGuest<u32>(0x104c8e3cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8e44u, 0.0f);
    u32 val_2 = (0x104d0000u + 0xffff8e44u);
    detail::writeGuest<f32>(0x104c8e38u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c8e90u, 1.0f);
    detail::writeGuest<f32>(0x104c8e84u, 1.0f);
    detail::writeGuest<f32>(0x104c8eacu, 0.0f);
    detail::writeGuest<f32>(0x104c8ea8u, 0.0f);
    detail::writeGuest<f32>(0x104c8e5cu, 0.0f);
    detail::writeGuest<f32>(0x104c8e9cu, 1.0f);
    detail::writeGuest<f32>(0x104c8ea4u, 1.0f);
    detail::writeGuest<f32>(0x104c8e98u, 1.0f);
    detail::writeGuest<f32>(0x104c8e58u, 0.0f);
    detail::writeGuest<f32>(0x104c8e94u, 1.0f);
    detail::writeGuest<u8>(0x104c8e41u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c8e8cu, 1.0f);
    detail::writeGuest<f32>(0x104c8e88u, 1.0f);
    detail::writeGuest<f32>(0x104c8e54u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104c8e40u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c8e70u, 1.0f);
    detail::writeGuest<f32>(0x104c8e6cu, 0.5f);
    detail::writeGuest<f32>(0x104c8e68u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c8eb4u, 1.0f);
    u32 val_3 = (0x104d0000u + 0xffff8eb4u);
    detail::writeGuest<f32>(0x104c8e64u, 0.5f);
    detail::writeGuest<f32>(0x104c8ea0u, 0.5f);
    detail::writeGuest<f32>(0x104c8e60u, 0.5f);
    detail::writeGuest<f32>(0x104c8ef0u, 1.0f);
    detail::writeGuest<f32>(0x104c8ec4u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff8ec4u);
    detail::writeGuest<f32>(0x104c8f10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c8f24u, 1.0f);
    u32 val_5 = (0x104d0000u + 0xffff8f24u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c8eb0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8ee0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c8ed4u, 0.0f);
    detail::writeGuest<f32>(0x104c8f4cu, 1.0f);
    detail::writeGuest<f32>(0x104c8f48u, 1.0f);
    detail::writeGuest<f32>(0x104c8f44u, 0.0f);
    detail::writeGuest<f32>(0x104c8f54u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff8f54u);
    detail::writeGuest<f32>(0x104c8f0cu, 0.0f);
    detail::writeGuest<f32>(0x104c8ed8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c8edcu, 0.0f);
    detail::writeGuest<f32>(0x104c8f00u, 0.5f);
    detail::writeGuest<f32>(0x104c8f08u, 1.0f);
    detail::writeGuest<f32>(0x104c8f6cu, 0.0f);
    detail::writeGuest<f32>(0x104c8f04u, 1.0f);
    detail::writeGuest<f32>(0x104c8ee4u, 0.0f);
    detail::writeGuest<f32>(0x104c8ee8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c8f1cu, 0.0f);
    detail::writeGuest<f32>(0x104c8f18u, 1.0f);
    detail::writeGuest<f32>(0x104c8f14u, 1.0f);
    detail::writeGuest<f32>(0x104c8f20u, 0.5f);
    detail::writeGuest<f32>(0x104c8eecu, 1.0f);
    detail::writeGuest<f32>(0x104c8f68u, 0.0f);
    detail::writeGuest<f32>(0x104c8f64u, 0.0f);
    detail::writeGuest<f32>(0x104c8ef4u, 0.0f);
    detail::writeGuest<f32>(0x104c8efcu, 1.0f);
    detail::writeGuest<f32>(0x104c8f70u, 0.0f);
    detail::writeGuest<f32>(0x104c8f40u, 0.5f);
    detail::writeGuest<f32>(0x104c8f74u, 3.4028235e+38f);
    u32 val_7 = (0x104d0000u + 0xffff8f74u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c8ef8u, 0.0f);
    detail::writeGuest<f32>(0x104c8f3cu, 1.0f);
    detail::writeGuest<f32>(0x104c8f38u, 0.0f);
    detail::writeGuest<f32>(0x104c8f34u, 1.0f);
    detail::writeGuest<f32>(0x104c8f50u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0246395c, &action_helper_0246395c);

ksys::act::ai::ActionBase* action_helper_02466fd4(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x34);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    f32 fval_4 = detail::readField<f32>(param_p0, 0x54);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_3);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    f32 fval_7 = static_cast<f32>(static_cast<f64>(fval_5) + static_cast<f64>(fval_4));
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_6);
    u32 val_8 = detail::readField<u32>(param_p0, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_7);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_8), 0x214);
    f32 ps0_11 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 ps1_12 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_10);
    f32 ps0_13 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_8), 0x224);
    f32 ps0_16 = static_cast<f32>(static_cast<f64>(ps0_13) - static_cast<f64>(ps0_11));
    f32 ps1_17 = static_cast<f32>(static_cast<f64>(ps1_14) - static_cast<f64>(ps1_12));
    f32 ps0_18 = detail::readField<f32>(param_p0, 0x38);
    f32 ps1_19 = detail::readField<f32>(param_p0, 0x3c);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_16);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_17);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 fval_22 = (-(fval_20));
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    f32 fval_25 = (-(fval_23));
    detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_22);
    u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x38);
    f32 fval_27 = static_cast<f32>(static_cast<f64>(fval_15) - static_cast<f64>(fval_21));
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_26);
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_25);
    u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    f32 fval_30 = (-(fval_27));
    u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_29);
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_30);
    u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_32);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_33);
    f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
    u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_31);
    f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_35);
    f32 fval_37 = detail::readField<f32>(param_p0, 0x40);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_24);
    f32 ps0_38 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 ps1_39 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_28);
    f32 ps0_40 = static_cast<f32>(static_cast<f64>(ps0_38) - static_cast<f64>(ps0_18));
    f32 ps1_41 = static_cast<f32>(static_cast<f64>(ps1_39) - static_cast<f64>(ps1_19));
    f32 fval_42 = static_cast<f32>(static_cast<f64>(fval_36) - static_cast<f64>(fval_37));
    detail::writeField<f32>(stack_buf.ptr(), 0x20, ps0_40);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, ps1_41);
    f32 fval_43 = static_cast<f32>(static_cast<f64>(fval_34) * static_cast<f64>(fval_34));
    f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_45 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_44), static_cast<f64>(fval_44), static_cast<f64>(fval_43)));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_34);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_42);
    f32 mfv_46 = 0.0f;
    f32 mfv_47 = 0.0f;
    f32 mfv_48 = 0.0f;
    f32 mfv_49 = 0.0f;
    f32 mfv_50 = 0.0f;
    if (static_cast<f64>(fval_45) > static_cast<f64>(0.0f)) {
        f64 dval_51 = (1.0 / std::sqrt(static_cast<f64>(fval_45)));
        f32 fval_52 = static_cast<f32>(dval_51 * dval_51);
        f32 fval_53 = static_cast<f32>(dval_51 * static_cast<f64>(0.5f));
        f32 fval_54 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_52), static_cast<f64>(fval_45), -(static_cast<f64>(3.0f))));
        f32 fval_55 = static_cast<f32>(static_cast<f64>(fval_54) * static_cast<f64>(fval_53));
        f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_58 = static_cast<f32>(static_cast<f64>(fval_56) * static_cast<f64>(fval_56));
        f32 fval_59 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_57), static_cast<f64>(fval_57), static_cast<f64>(fval_58)));
        f32 fval_60 = static_cast<f32>(static_cast<f64>(fval_55) * static_cast<f64>(fval_45));
        f32 mfv_61 = 0.0f;
        f32 mfv_62 = 0.0f;
        f32 mfv_63 = 0.0f;
        f32 mfv_64 = 0.0f;
        if (static_cast<f64>(fval_59) > static_cast<f64>(0.0f)) {
            f64 dval_65 = (1.0 / std::sqrt(static_cast<f64>(fval_59)));
            f32 fval_66 = static_cast<f32>(dval_65 * dval_65);
            f32 fval_67 = static_cast<f32>(dval_65 * static_cast<f64>(0.5f));
            f32 fval_68 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_66), static_cast<f64>(fval_59), -(static_cast<f64>(3.0f))));
            f32 fval_69 = static_cast<f32>(static_cast<f64>(fval_68) * static_cast<f64>(fval_67));
            u32 val_70 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_71 = detail::readField<u32>(param_p0, 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_70);
            u32 val_72 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_72);
            f32 fval_74 = static_cast<f32>(static_cast<f64>(fval_69) * static_cast<f64>(fval_59));
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_73);
            u8 flag_75 = detail::readField<u8>(detail::globalPtr(val_71), 0x0);
            f32 fval_76 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_77 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_78 = static_cast<f32>(static_cast<f64>(fval_60) / static_cast<f64>(fval_74));
            f32 mfv_79 = 0.0f;
            f32 mfv_80 = 0.0f;
            f32 mfv_81 = 0.0f;
            if (!((static_cast<s32>(static_cast<u32>(flag_75)) == 0))) {
                f32 fval_82 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(0.0f));
                f32 fval_83 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_76), static_cast<f64>(fval_76),
                                              static_cast<f64>(fval_82)));
                f32 fval_84 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_77), static_cast<f64>(fval_77),
                                              static_cast<f64>(fval_83)));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                f32 fmv_85 = fval_76;
                f32 fmv_86 = 0.0f;
                f32 fmv_87 = fval_77;
                if (!(!((static_cast<f64>(fval_84) > static_cast<f64>(0.0f))))) {
                    f64 dval_88 = (1.0 / std::sqrt(static_cast<f64>(fval_84)));
                    f32 fval_89 = static_cast<f32>(dval_88 * dval_88);
                    f32 fval_90 = static_cast<f32>(dval_88 * static_cast<f64>(0.5f));
                    f32 fval_91 = static_cast<f32>(-std::fma(static_cast<f64>(fval_89),
                                                             static_cast<f64>(fval_84),
                                                             -(static_cast<f64>(3.0f))));
                    f32 fval_92 =
                        static_cast<f32>(static_cast<f64>(fval_91) * static_cast<f64>(fval_90));
                    f32 ps0_93 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 ps1_94 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_95 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 ps0_96 =
                        static_cast<f32>(static_cast<f64>(ps0_93) * static_cast<f64>(fval_92));
                    f32 ps1_97 =
                        static_cast<f32>(static_cast<f64>(ps1_94) * static_cast<f64>(fval_92));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_96);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_97);
                    f32 fval_98 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_99 =
                        static_cast<f32>(static_cast<f64>(fval_95) * static_cast<f64>(fval_92));
                    f32 fval_100 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    fmv_85 = fval_98;
                    fmv_86 = fval_100;
                    fmv_87 = fval_99;
                }
                mfv_79 = fmv_85;
                mfv_80 = fmv_86;
                mfv_81 = fmv_87;
            } else {
                f32 fval_101 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_102 =
                    static_cast<f32>(static_cast<f64>(fval_101) * static_cast<f64>(fval_101));
                f32 fval_103 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_76), static_cast<f64>(fval_76),
                                              static_cast<f64>(fval_102)));
                f32 fval_104 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_77), static_cast<f64>(fval_77),
                                              static_cast<f64>(fval_103)));
                f32 fmv_105 = fval_76;
                f32 fmv_106 = fval_101;
                f32 fmv_107 = fval_77;
                if (!(!((static_cast<f64>(fval_104) > static_cast<f64>(0.0f))))) {
                    f64 dval_108 = (1.0 / std::sqrt(static_cast<f64>(fval_104)));
                    f32 fval_109 = static_cast<f32>(dval_108 * dval_108);
                    f32 fval_110 = static_cast<f32>(dval_108 * static_cast<f64>(0.5f));
                    f32 fval_111 = static_cast<f32>(-std::fma(static_cast<f64>(fval_109),
                                                              static_cast<f64>(fval_104),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_112 =
                        static_cast<f32>(static_cast<f64>(fval_111) * static_cast<f64>(fval_110));
                    f32 ps0_113 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 ps1_114 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_115 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 ps0_116 =
                        static_cast<f32>(static_cast<f64>(ps0_113) * static_cast<f64>(fval_112));
                    f32 ps1_117 =
                        static_cast<f32>(static_cast<f64>(ps1_114) * static_cast<f64>(fval_112));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_116);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_117);
                    f32 fval_118 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_119 =
                        static_cast<f32>(static_cast<f64>(fval_115) * static_cast<f64>(fval_112));
                    f32 fval_120 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    fmv_105 = fval_118;
                    fmv_106 = fval_120;
                    fmv_107 = fval_119;
                }
                mfv_79 = fmv_105;
                mfv_80 = fmv_106;
                mfv_81 = fmv_107;
            }
            mfv_61 = fval_78;
            mfv_62 = mfv_79;
            mfv_63 = mfv_80;
            mfv_64 = mfv_81;
        } else {
            u32 val_121 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_122 = detail::readField<u32>(param_p0, 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_121);
            u32 val_123 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 val_124 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_123);
            f32 fval_125 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_59));
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_124);
            u8 flag_126 = detail::readField<u8>(detail::globalPtr(val_122), 0x0);
            f32 fval_127 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_128 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_129 = static_cast<f32>(static_cast<f64>(fval_60) / static_cast<f64>(fval_125));
            f32 mfv_130 = 0.0f;
            f32 mfv_131 = 0.0f;
            f32 mfv_132 = 0.0f;
            if (static_cast<s32>(static_cast<u32>(flag_126)) == 0) {
                f32 fval_133 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_134 =
                    static_cast<f32>(static_cast<f64>(fval_133) * static_cast<f64>(fval_133));
                f32 fval_135 = static_cast<f32>(std::fma(static_cast<f64>(fval_127),
                                                         static_cast<f64>(fval_127),
                                                         static_cast<f64>(fval_134)));
                f32 fval_136 = static_cast<f32>(std::fma(static_cast<f64>(fval_128),
                                                         static_cast<f64>(fval_128),
                                                         static_cast<f64>(fval_135)));
                f32 fmv_137 = fval_127;
                f32 fmv_138 = fval_133;
                f32 fmv_139 = fval_128;
                if (!(!((static_cast<f64>(fval_136) > static_cast<f64>(0.0f))))) {
                    f64 dval_140 = (1.0 / std::sqrt(static_cast<f64>(fval_136)));
                    f32 fval_141 = static_cast<f32>(dval_140 * dval_140);
                    f32 fval_142 = static_cast<f32>(dval_140 * static_cast<f64>(0.5f));
                    f32 fval_143 = static_cast<f32>(-std::fma(static_cast<f64>(fval_141),
                                                              static_cast<f64>(fval_136),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_144 =
                        static_cast<f32>(static_cast<f64>(fval_143) * static_cast<f64>(fval_142));
                    f32 ps0_145 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 ps1_146 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_147 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 ps0_148 =
                        static_cast<f32>(static_cast<f64>(ps0_145) * static_cast<f64>(fval_144));
                    f32 ps1_149 =
                        static_cast<f32>(static_cast<f64>(ps1_146) * static_cast<f64>(fval_144));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_148);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_149);
                    f32 fval_150 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_151 =
                        static_cast<f32>(static_cast<f64>(fval_147) * static_cast<f64>(fval_144));
                    f32 fval_152 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    fmv_137 = fval_150;
                    fmv_138 = fval_152;
                    fmv_139 = fval_151;
                }
                mfv_130 = fmv_137;
                mfv_131 = fmv_138;
                mfv_132 = fmv_139;
            } else {
                f32 fval_153 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(0.0f));
                f32 fval_154 = static_cast<f32>(std::fma(static_cast<f64>(fval_127),
                                                         static_cast<f64>(fval_127),
                                                         static_cast<f64>(fval_153)));
                f32 fval_155 = static_cast<f32>(std::fma(static_cast<f64>(fval_128),
                                                         static_cast<f64>(fval_128),
                                                         static_cast<f64>(fval_154)));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                f32 fmv_156 = fval_127;
                f32 fmv_157 = 0.0f;
                f32 fmv_158 = fval_128;
                if (!(!((static_cast<f64>(fval_155) > static_cast<f64>(0.0f))))) {
                    f64 dval_159 = (1.0 / std::sqrt(static_cast<f64>(fval_155)));
                    f32 fval_160 = static_cast<f32>(dval_159 * dval_159);
                    f32 fval_161 = static_cast<f32>(dval_159 * static_cast<f64>(0.5f));
                    f32 fval_162 = static_cast<f32>(-std::fma(static_cast<f64>(fval_160),
                                                              static_cast<f64>(fval_155),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_163 =
                        static_cast<f32>(static_cast<f64>(fval_162) * static_cast<f64>(fval_161));
                    f32 ps0_164 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 ps1_165 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_166 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 ps0_167 =
                        static_cast<f32>(static_cast<f64>(ps0_164) * static_cast<f64>(fval_163));
                    f32 ps1_168 =
                        static_cast<f32>(static_cast<f64>(ps1_165) * static_cast<f64>(fval_163));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_167);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_168);
                    f32 fval_169 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_170 =
                        static_cast<f32>(static_cast<f64>(fval_166) * static_cast<f64>(fval_163));
                    f32 fval_171 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    fmv_156 = fval_169;
                    fmv_157 = fval_171;
                    fmv_158 = fval_170;
                }
                mfv_130 = fmv_156;
                mfv_131 = fmv_157;
                mfv_132 = fmv_158;
            }
            mfv_61 = fval_129;
            mfv_62 = mfv_130;
            mfv_63 = mfv_131;
            mfv_64 = mfv_132;
        }
        mfv_46 = fval_60;
        mfv_47 = mfv_61;
        mfv_48 = mfv_62;
        mfv_49 = mfv_63;
        mfv_50 = mfv_64;
    } else {
        f32 fval_172 = static_cast<f32>(static_cast<f64>(fval_42) * static_cast<f64>(fval_42));
        f32 fval_173 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_174 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_173), static_cast<f64>(fval_173), static_cast<f64>(fval_172)));
        f32 fval_175 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_45));
        f32 mfv_176 = 0.0f;
        f32 mfv_177 = 0.0f;
        f32 mfv_178 = 0.0f;
        f32 mfv_179 = 0.0f;
        if (!((static_cast<f64>(fval_174) > static_cast<f64>(0.0f)))) {
            u32 val_180 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_181 = detail::readField<u32>(param_p0, 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_180);
            u32 val_182 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 val_183 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_182);
            f32 fval_184 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_174));
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_183);
            u8 flag_185 = detail::readField<u8>(detail::globalPtr(val_181), 0x0);
            f32 fval_186 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_187 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_188 =
                static_cast<f32>(static_cast<f64>(fval_175) / static_cast<f64>(fval_184));
            f32 mfv_189 = 0.0f;
            f32 mfv_190 = 0.0f;
            f32 mfv_191 = 0.0f;
            if (static_cast<s32>(static_cast<u32>(flag_185)) == 0) {
                f32 fval_192 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_193 =
                    static_cast<f32>(static_cast<f64>(fval_192) * static_cast<f64>(fval_192));
                f32 fval_194 = static_cast<f32>(std::fma(static_cast<f64>(fval_186),
                                                         static_cast<f64>(fval_186),
                                                         static_cast<f64>(fval_193)));
                f32 fval_195 = static_cast<f32>(std::fma(static_cast<f64>(fval_187),
                                                         static_cast<f64>(fval_187),
                                                         static_cast<f64>(fval_194)));
                f32 fmv_196 = fval_186;
                f32 fmv_197 = fval_192;
                f32 fmv_198 = fval_187;
                if (!(!((static_cast<f64>(fval_195) > static_cast<f64>(0.0f))))) {
                    f64 dval_199 = (1.0 / std::sqrt(static_cast<f64>(fval_195)));
                    f32 fval_200 = static_cast<f32>(dval_199 * dval_199);
                    f32 fval_201 = static_cast<f32>(dval_199 * static_cast<f64>(0.5f));
                    f32 fval_202 = static_cast<f32>(-std::fma(static_cast<f64>(fval_200),
                                                              static_cast<f64>(fval_195),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_203 =
                        static_cast<f32>(static_cast<f64>(fval_202) * static_cast<f64>(fval_201));
                    f32 ps0_204 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 ps1_205 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_206 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 ps0_207 =
                        static_cast<f32>(static_cast<f64>(ps0_204) * static_cast<f64>(fval_203));
                    f32 ps1_208 =
                        static_cast<f32>(static_cast<f64>(ps1_205) * static_cast<f64>(fval_203));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_207);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_208);
                    f32 fval_209 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_210 =
                        static_cast<f32>(static_cast<f64>(fval_206) * static_cast<f64>(fval_203));
                    f32 fval_211 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    fmv_196 = fval_209;
                    fmv_197 = fval_211;
                    fmv_198 = fval_210;
                }
                mfv_189 = fmv_196;
                mfv_190 = fmv_197;
                mfv_191 = fmv_198;
            } else {
                f32 fval_212 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(0.0f));
                f32 fval_213 = static_cast<f32>(std::fma(static_cast<f64>(fval_186),
                                                         static_cast<f64>(fval_186),
                                                         static_cast<f64>(fval_212)));
                f32 fval_214 = static_cast<f32>(std::fma(static_cast<f64>(fval_187),
                                                         static_cast<f64>(fval_187),
                                                         static_cast<f64>(fval_213)));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                f32 fmv_215 = fval_186;
                f32 fmv_216 = 0.0f;
                f32 fmv_217 = fval_187;
                if (!(!((static_cast<f64>(fval_214) > static_cast<f64>(0.0f))))) {
                    f64 dval_218 = (1.0 / std::sqrt(static_cast<f64>(fval_214)));
                    f32 fval_219 = static_cast<f32>(dval_218 * dval_218);
                    f32 fval_220 = static_cast<f32>(dval_218 * static_cast<f64>(0.5f));
                    f32 fval_221 = static_cast<f32>(-std::fma(static_cast<f64>(fval_219),
                                                              static_cast<f64>(fval_214),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_222 =
                        static_cast<f32>(static_cast<f64>(fval_221) * static_cast<f64>(fval_220));
                    f32 ps0_223 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 ps1_224 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_225 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 ps0_226 =
                        static_cast<f32>(static_cast<f64>(ps0_223) * static_cast<f64>(fval_222));
                    f32 ps1_227 =
                        static_cast<f32>(static_cast<f64>(ps1_224) * static_cast<f64>(fval_222));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_226);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_227);
                    f32 fval_228 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_229 =
                        static_cast<f32>(static_cast<f64>(fval_225) * static_cast<f64>(fval_222));
                    f32 fval_230 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    fmv_215 = fval_228;
                    fmv_216 = fval_230;
                    fmv_217 = fval_229;
                }
                mfv_189 = fmv_215;
                mfv_190 = fmv_216;
                mfv_191 = fmv_217;
            }
            mfv_176 = fval_188;
            mfv_177 = mfv_189;
            mfv_178 = mfv_190;
            mfv_179 = mfv_191;
        } else {
            f64 dval_231 = (1.0 / std::sqrt(static_cast<f64>(fval_174)));
            f32 fval_232 = static_cast<f32>(dval_231 * dval_231);
            f32 fval_233 = static_cast<f32>(dval_231 * static_cast<f64>(0.5f));
            f32 fval_234 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_232), static_cast<f64>(fval_174), -(static_cast<f64>(3.0f))));
            f32 fval_235 =
                static_cast<f32>(static_cast<f64>(fval_234) * static_cast<f64>(fval_233));
            u32 val_236 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_237 = detail::readField<u32>(param_p0, 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_236);
            u32 val_238 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 val_239 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_238);
            f32 fval_240 =
                static_cast<f32>(static_cast<f64>(fval_235) * static_cast<f64>(fval_174));
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_239);
            u8 flag_241 = detail::readField<u8>(detail::globalPtr(val_237), 0x0);
            f32 fval_242 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_243 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_244 =
                static_cast<f32>(static_cast<f64>(fval_175) / static_cast<f64>(fval_240));
            f32 mfv_245 = 0.0f;
            f32 mfv_246 = 0.0f;
            f32 mfv_247 = 0.0f;
            if (!((static_cast<s32>(static_cast<u32>(flag_241)) == 0))) {
                f32 fval_248 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(0.0f));
                f32 fval_249 = static_cast<f32>(std::fma(static_cast<f64>(fval_242),
                                                         static_cast<f64>(fval_242),
                                                         static_cast<f64>(fval_248)));
                f32 fval_250 = static_cast<f32>(std::fma(static_cast<f64>(fval_243),
                                                         static_cast<f64>(fval_243),
                                                         static_cast<f64>(fval_249)));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                f32 fmv_251 = fval_242;
                f32 fmv_252 = 0.0f;
                f32 fmv_253 = fval_243;
                if (!(!((static_cast<f64>(fval_250) > static_cast<f64>(0.0f))))) {
                    f64 dval_254 = (1.0 / std::sqrt(static_cast<f64>(fval_250)));
                    f32 fval_255 = static_cast<f32>(dval_254 * dval_254);
                    f32 fval_256 = static_cast<f32>(dval_254 * static_cast<f64>(0.5f));
                    f32 fval_257 = static_cast<f32>(-std::fma(static_cast<f64>(fval_255),
                                                              static_cast<f64>(fval_250),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_258 =
                        static_cast<f32>(static_cast<f64>(fval_257) * static_cast<f64>(fval_256));
                    f32 ps0_259 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 ps1_260 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_261 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 ps0_262 =
                        static_cast<f32>(static_cast<f64>(ps0_259) * static_cast<f64>(fval_258));
                    f32 ps1_263 =
                        static_cast<f32>(static_cast<f64>(ps1_260) * static_cast<f64>(fval_258));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_262);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_263);
                    f32 fval_264 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_265 =
                        static_cast<f32>(static_cast<f64>(fval_261) * static_cast<f64>(fval_258));
                    f32 fval_266 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    fmv_251 = fval_264;
                    fmv_252 = fval_266;
                    fmv_253 = fval_265;
                }
                mfv_245 = fmv_251;
                mfv_246 = fmv_252;
                mfv_247 = fmv_253;
            } else {
                f32 fval_267 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_268 =
                    static_cast<f32>(static_cast<f64>(fval_267) * static_cast<f64>(fval_267));
                f32 fval_269 = static_cast<f32>(std::fma(static_cast<f64>(fval_242),
                                                         static_cast<f64>(fval_242),
                                                         static_cast<f64>(fval_268)));
                f32 fval_270 = static_cast<f32>(std::fma(static_cast<f64>(fval_243),
                                                         static_cast<f64>(fval_243),
                                                         static_cast<f64>(fval_269)));
                f32 fmv_271 = fval_242;
                f32 fmv_272 = fval_267;
                f32 fmv_273 = fval_243;
                if (!(!((static_cast<f64>(fval_270) > static_cast<f64>(0.0f))))) {
                    f64 dval_274 = (1.0 / std::sqrt(static_cast<f64>(fval_270)));
                    f32 fval_275 = static_cast<f32>(dval_274 * dval_274);
                    f32 fval_276 = static_cast<f32>(dval_274 * static_cast<f64>(0.5f));
                    f32 fval_277 = static_cast<f32>(-std::fma(static_cast<f64>(fval_275),
                                                              static_cast<f64>(fval_270),
                                                              -(static_cast<f64>(3.0f))));
                    f32 fval_278 =
                        static_cast<f32>(static_cast<f64>(fval_277) * static_cast<f64>(fval_276));
                    f32 ps0_279 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 ps1_280 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_281 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 ps0_282 =
                        static_cast<f32>(static_cast<f64>(ps0_279) * static_cast<f64>(fval_278));
                    f32 ps1_283 =
                        static_cast<f32>(static_cast<f64>(ps1_280) * static_cast<f64>(fval_278));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_282);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_283);
                    f32 fval_284 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_285 =
                        static_cast<f32>(static_cast<f64>(fval_281) * static_cast<f64>(fval_278));
                    f32 fval_286 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    fmv_271 = fval_284;
                    fmv_272 = fval_286;
                    fmv_273 = fval_285;
                }
                mfv_245 = fmv_271;
                mfv_246 = fmv_272;
                mfv_247 = fmv_273;
            }
            mfv_176 = fval_244;
            mfv_177 = mfv_245;
            mfv_178 = mfv_246;
            mfv_179 = mfv_247;
        }
        mfv_46 = fval_175;
        mfv_47 = mfv_176;
        mfv_48 = mfv_177;
        mfv_49 = mfv_178;
        mfv_50 = mfv_179;
    }
    detail::writeField<f32>(param_p1, 0x0, mfv_48);
    detail::writeField<f32>(param_p1, 0x4, mfv_49);
    detail::writeField<f32>(param_p1, 0x8, mfv_50);
    detail::writeField<f32>(param_p2, 0x0, mfv_46);
    detail::writeField<f32>(param_p3, 0x0, mfv_47);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02466fd4, &action_helper_02466fd4);

ksys::act::ai::ActionBase* action_helper_02469394(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02182310u, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x6c);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    u32 mval_4 = res_1;
    if (!((static_cast<s32>(static_cast<u32>(flag_3)) == 0))) {
        u32 val_5 = (res_1 | 0x40000000u);
        mval_4 = val_5;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_4);
}
BOTW_EXPORT(0x02469394, &action_helper_02469394);

ksys::act::ai::ActionBase* action_helper_0246b9a4(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c90b0u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffff90b0u);
    detail::writeGuest<f32>(0x104c90a4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c90acu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c90a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c90a8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c90d0u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffff90d0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c90adu, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104c90ecu, 0.5f);
    detail::writeGuest<f32>(0x104c90c0u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff90c0u);
    detail::writeGuest<f32>(0x104c90fcu, 1.0f);
    detail::writeGuest<f32>(0x104c9124u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c910cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c9120u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c908cu, 0x0u);
    detail::writeGuest<f32>(0x104c9100u, 1.0f);
    detail::writeGuest<f32>(0x104c9140u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff9140u);
    detail::writeGuest<f32>(0x104c9134u, 1.0f);
    detail::writeGuest<f32>(0x104c9138u, 0.0f);
    detail::writeGuest<f32>(0x104c913cu, 1.0f);
    detail::writeGuest<f32>(0x104c9128u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c9150u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffff9150u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c9104u, 1.0f);
    detail::writeGuest<f32>(0x104c9108u, 1.0f);
    detail::writeGuest<f32>(0x104c9160u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff9160u);
    detail::writeGuest<f32>(0x104c90f8u, 1.0f);
    detail::writeGuest<f32>(0x104c912cu, 0.5f);
    detail::writeGuest<f32>(0x104c90f0u, 1.0f);
    detail::writeGuest<f32>(0x104c90f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c9130u, 0.0f);
    detail::writeGuest<f32>(0x104c90e8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c911cu, 1.0f);
    detail::writeGuest<f32>(0x104c9170u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffff9170u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c90e4u, 0.5f);
    detail::writeGuest<f32>(0x104c9110u, 1.0f);
    detail::writeGuest<f32>(0x104c9118u, 0.0f);
    detail::writeGuest<f32>(0x104c9114u, 0.0f);
    detail::writeGuest<f32>(0x104c918cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c91bcu, 1.0f);
    detail::writeGuest<f32>(0x104c90e0u, 0.5f);
    detail::writeGuest<f32>(0x104c91acu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c91d0u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffff91d0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c919cu, 1.0f);
    detail::writeGuest<f32>(0x104c91c8u, 1.0f);
    detail::writeGuest<u32>(0x104c9098u, 0x0u);
    detail::writeGuest<f32>(0x104c91e8u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c9094u, 0x0u);
    detail::writeGuest<f32>(0x104c91e4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104c9090u, 0x0u);
    detail::writeGuest<f32>(0x104c91b8u, 1.0f);
    detail::writeGuest<f32>(0x104c91c4u, 1.0f);
    detail::writeGuest<f32>(0x104c91ccu, 0.5f);
    detail::writeGuest<f32>(0x104c9198u, 1.0f);
    detail::writeGuest<f32>(0x104c9194u, 0.0f);
    detail::writeGuest<f32>(0x104c91a0u, 1.0f);
    detail::writeGuest<f32>(0x104c91a4u, 0.0f);
    detail::writeGuest<f32>(0x104c91a8u, 1.0f);
    detail::writeGuest<f32>(0x104c91b4u, 1.0f);
    detail::writeGuest<f32>(0x104c91b0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c9180u, 1.0f);
    detail::writeGuest<f32>(0x104c9184u, 1.0f);
    detail::writeGuest<f32>(0x104c9188u, 0.0f);
    detail::writeGuest<f32>(0x104c91e0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c91c0u, 0.0f);
    detail::writeGuest<u32>(0x104c909cu, 0x0u);
    detail::writeGuest<f32>(0x104c9190u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x0246b9a4, &action_helper_0246b9a4);

ksys::act::ai::ActionBase* action_helper_0246c0e8(void* param_p0) {
    botw::abi::call<void>(0x0246b590u, param_p0);
    return static_cast<ksys::act::ai::ActionBase*>(detail::addOffset(param_p0, 0x98));
}
BOTW_EXPORT(0x0246c0e8, &action_helper_0246c0e8);

ksys::act::ai::ActionBase* action_helper_0246c3bc(u32 param_u0, void* param_p1) {
    f32 fval_1 = detail::readField<f32>(param_p1, 0x8);
    f32 fval_2 = detail::readField<f32>(param_p1, 0x0);
    f32 fval_3 = static_cast<f32>(static_cast<f64>(fval_1) * static_cast<f64>(fval_1));
    f32 fval_4 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2), static_cast<f64>(fval_3)));
    detail::writeField<f32>(param_p1, 0x4, 0.0f);
    if (!((static_cast<f64>(fval_4) > static_cast<f64>(0.0f)))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    f64 dval_5 = (1.0 / std::sqrt(static_cast<f64>(fval_4)));
    f32 fval_6 = static_cast<f32>(dval_5 * dval_5);
    f32 fval_7 = static_cast<f32>(dval_5 * static_cast<f64>(0.5f));
    f32 fval_8 = static_cast<f32>(
        -std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_4), -(static_cast<f64>(3.0f))));
    f32 fval_9 = static_cast<f32>(static_cast<f64>(fval_8) * static_cast<f64>(fval_7));
    f32 fval_10 = detail::readField<f32>(param_p1, 0x8);
    f32 ps0_11 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_12 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_10) * static_cast<f64>(fval_9));
    f32 ps0_14 = static_cast<f32>(static_cast<f64>(ps0_11) * static_cast<f64>(fval_9));
    f32 ps1_15 = static_cast<f32>(static_cast<f64>(ps1_12) * static_cast<f64>(fval_9));
    detail::writeField<f32>(param_p1, 0x8, fval_13);
    detail::writeField<f32>(param_p1, 0x0, ps0_14);
    detail::writeField<f32>(param_p1, 0x4, ps1_15);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0246c3bc, &action_helper_0246c3bc);

ksys::act::ai::ActionBase* action_helper_0246cb50(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7, f32 param_f0) {
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x8, param_f0);
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    } else {
        u32 val_1 = detail::readField<u32>(param_p0, 0xe8);
        u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
        if (!((static_cast<s32>(static_cast<u32>(flag_2)) == 0))) {
            botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x14),
                                  detail::addOffset(stack_buf.ptr(), 0x10), param_u2, param_u3,
                                  0x10549de8u);
            u32 val_4 = detail::readField<u32>(param_p0, 0x10);
            f32 fval_5 = detail::readField<f32>(param_p1, 0x0);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
            f32 fval_7 = static_cast<f32>(static_cast<f64>(fval_6) - static_cast<f64>(fval_5));
            f64 dval_8 = (static_cast<f64>(fval_7) >= 0.0 ? static_cast<f64>(fval_6)
                                                          : static_cast<f64>(fval_5));
            f32 fval_9 = static_cast<f32>(dval_8 * static_cast<f64>(0.1f));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
            botw::abi::call<void>(0x037945e8u, param_p1, detail::addOffset(stack_buf.ptr(), 0xc),
                                  fval_9);
            botw::abi::call<void>(0x037941a4u, param_p1, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 res_12 = botw::abi::call<u32>(0x03793fccu, param_p1);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_12);
        } else {
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            u32 res_14 = botw::abi::call<u32>(0x022e30d0u, param_p0, param_p1, fval_13);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_14);
        }
    }
}
BOTW_EXPORT(0x0246cb50, &action_helper_0246cb50);

ksys::act::ai::ActionBase* action_helper_0246d2b0(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104c9220u, 0x0u);
    detail::writeGuest<f32>(0x104c9258u, 0.5f);
    detail::writeGuest<f32>(0x104c9260u, 0.5f);
    u32 val_1 = (0x104d0000u + 0xffff9260u);
    detail::writeGuest<f32>(0x104c9254u, 0.5f);
    detail::writeGuest<f32>(0x104c9228u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c9294u, 0.0f);
    detail::writeGuest<f32>(0x104c9290u, 1.0f);
    detail::writeGuest<f32>(0x104c9298u, 0.0f);
    detail::writeGuest<f32>(0x104c924cu, 0.5f);
    detail::writeGuest<f32>(0x104c9250u, 0.5f);
    detail::writeGuest<f32>(0x104c925cu, 1.0f);
    detail::writeGuest<f32>(0x104c9248u, 0.0f);
    detail::writeGuest<f32>(0x104c9240u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c9238u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c9244u, 0.0f);
    detail::writeGuest<f32>(0x104c928cu, 0.5f);
    detail::writeGuest<f32>(0x104c9224u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104c9230u, 0.0f);
    detail::writeGuest<f32>(0x104c9288u, 1.0f);
    detail::writeGuest<f32>(0x104c9284u, 1.0f);
    detail::writeGuest<f32>(0x104c9234u, 0.0f);
    detail::writeGuest<f32>(0x104c927cu, 1.0f);
    detail::writeGuest<f32>(0x104c92a0u, 1.0f);
    u32 val_2 = (0x104d0000u + 0xffff92a0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c923cu, 1.0f);
    detail::writeGuest<u32>(0x104c922cu, 0x8004efu);
    detail::writeGuest<f32>(0x104c9270u, 1.0f);
    detail::writeGuest<f32>(0x104c92b0u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff92b0u);
    detail::writeGuest<f32>(0x104c9280u, 1.0f);
    detail::writeGuest<f32>(0x104c9278u, 1.0f);
    detail::writeGuest<f32>(0x104c9274u, 1.0f);
    detail::writeGuest<f32>(0x104c929cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c9324u, 0.0f);
    detail::writeGuest<f32>(0x104c9320u, 1.0f);
    detail::writeGuest<f32>(0x104c92dcu, 1.0f);
    detail::writeGuest<f32>(0x104c92d8u, 1.0f);
    detail::writeGuest<f32>(0x104c92d4u, 0.0f);
    detail::writeGuest<f32>(0x104c930cu, 0.5f);
    detail::writeGuest<f32>(0x104c92d0u, 0.0f);
    detail::writeGuest<f32>(0x104c92ecu, 0.5f);
    detail::writeGuest<f32>(0x104c92c0u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff92c0u);
    detail::writeGuest<f32>(0x104c9310u, 1.0f);
    u32 val_5 = (0x104d0000u + 0xffff9310u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c92e0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c9300u, 1.0f);
    detail::writeGuest<f32>(0x104c9304u, 1.0f);
    detail::writeGuest<f32>(0x104c9308u, 0.0f);
    detail::writeGuest<f32>(0x104c9330u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff9330u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c92e4u, 0.0f);
    detail::writeGuest<f32>(0x104c92e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104c9328u, 1.0f);
    detail::writeGuest<f32>(0x104c9350u, 0.0f);
    u32 val_7 = (0x104d0000u + 0xffff9350u);
    detail::writeGuest<f32>(0x104c9368u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c9364u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c9360u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c92fcu, 1.0f);
    detail::writeGuest<f32>(0x104c92f4u, 1.0f);
    detail::writeGuest<f32>(0x104c92f8u, 0.0f);
    detail::writeGuest<f32>(0x104c92f0u, 1.0f);
    detail::writeGuest<f32>(0x104c9340u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffff9340u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c932cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0246d2b0, &action_helper_0246d2b0);

ksys::act::ai::ActionBase* action_helper_0246ddec(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104c9388u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffff9388u);
    detail::writeGuest<f32>(0x104c937cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c9384u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c9378u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c9380u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c93a8u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffff93a8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104c9385u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c9398u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff9398u);
    detail::writeGuest<f32>(0x104c93c4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c93d4u, 1.0f);
    detail::writeGuest<f32>(0x104c93fcu, 0.0f);
    detail::writeGuest<f32>(0x104c93f8u, 1.0f);
    detail::writeGuest<f32>(0x104c93e4u, 0.5f);
    detail::writeGuest<u32>(0x104c9374u, 0x0u);
    detail::writeGuest<f32>(0x104c9400u, 0.0f);
    detail::writeGuest<f32>(0x104c9404u, 0.5f);
    detail::writeGuest<f32>(0x104c9428u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff9428u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c93c0u, 0.5f);
    detail::writeGuest<f32>(0x104c93bcu, 0.5f);
    detail::writeGuest<f32>(0x104c93b8u, 0.5f);
    detail::writeGuest<f32>(0x104c9438u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffff9438u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c9418u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff9418u);
    detail::writeGuest<f32>(0x104c9448u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffff9448u);
    detail::writeGuest<f32>(0x104c93d0u, 1.0f);
    detail::writeGuest<f32>(0x104c93c8u, 1.0f);
    detail::writeGuest<f32>(0x104c93ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c93d8u, 1.0f);
    detail::writeGuest<f32>(0x104c93dcu, 1.0f);
    detail::writeGuest<f32>(0x104c93e0u, 1.0f);
    detail::writeGuest<f32>(0x104c940cu, 1.0f);
    detail::writeGuest<f32>(0x104c9410u, 0.0f);
    detail::writeGuest<f32>(0x104c9414u, 1.0f);
    detail::writeGuest<f32>(0x104c9408u, 0.0f);
    detail::writeGuest<f32>(0x104c93f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c93e8u, 1.0f);
    detail::writeGuest<f32>(0x104c93f0u, 0.0f);
    detail::writeGuest<f32>(0x104c9474u, 1.0f);
    detail::writeGuest<f32>(0x104c9494u, 1.0f);
    detail::writeGuest<f32>(0x104c93ecu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c94a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c94b8u, 3.4028235e+38f);
    u32 val_8 = (0x104d0000u + 0xffff94b8u);
    detail::writeGuest<f32>(0x104c946cu, 0.0f);
    detail::writeGuest<f32>(0x104c94a8u, 0.0f);
    u32 val_9 = (0x104d0000u + 0xffff94a8u);
    detail::writeGuest<f32>(0x104c949cu, 1.0f);
    detail::writeGuest<f32>(0x104c9464u, 0.5f);
    detail::writeGuest<f32>(0x104c9484u, 0.5f);
    detail::writeGuest<f32>(0x104c947cu, 0.0f);
    detail::writeGuest<f32>(0x104c9478u, 1.0f);
    detail::writeGuest<f32>(0x104c9458u, 1.0f);
    detail::writeGuest<f32>(0x104c945cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c9470u, 1.0f);
    detail::writeGuest<f32>(0x104c9468u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c9488u, 0.0f);
    detail::writeGuest<f32>(0x104c9490u, 1.0f);
    detail::writeGuest<f32>(0x104c9480u, 1.0f);
    detail::writeGuest<f32>(0x104c948cu, 1.0f);
    detail::writeGuest<f32>(0x104c9498u, 0.0f);
    detail::writeGuest<u32>(0x104c936cu, 0x100be3d4u);
    u32 val_10 = (0x104d0000u + 0xffff936cu);
    detail::writeGuest<f32>(0x104c9460u, 0.0f);
    detail::writeField<u32>(detail::globalPtr(val_10), 0x4, 0x10263910u);
    detail::writeGuest<f32>(0x104c94a4u, 0.5f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104c9458u);
}
BOTW_EXPORT(0x0246ddec, &action_helper_0246ddec);

ksys::act::ai::ActionBase* action_helper_0246e298(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x10u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x0246e298, &action_helper_0246e298);

ksys::act::ai::ActionBase* action_helper_0246f4a4(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    detail::writeGuest<f32>(0x104c9514u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffff9514u);
    detail::writeGuest<f32>(0x104c9508u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104c9510u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104c9504u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104c950cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c9534u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffff9534u);
    detail::writeGuest<u8>(0x104c9511u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104c9524u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffff9524u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104c9588u, 0.0f);
    detail::writeGuest<f32>(0x104c9560u, 1.0f);
    detail::writeGuest<f32>(0x104c9570u, 0.5f);
    detail::writeGuest<f32>(0x104c9584u, 1.0f);
    detail::writeGuest<f32>(0x104c9550u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104c94f0u, 0x0u);
    detail::writeGuest<f32>(0x104c9598u, 1.0f);
    detail::writeGuest<f32>(0x104c959cu, 0.0f);
    detail::writeGuest<f32>(0x104c955cu, 1.0f);
    detail::writeGuest<f32>(0x104c958cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c95a0u, 1.0f);
    detail::writeGuest<f32>(0x104c9594u, 0.0f);
    detail::writeGuest<f32>(0x104c9580u, 1.0f);
    detail::writeGuest<f32>(0x104c9574u, 1.0f);
    detail::writeGuest<f32>(0x104c957cu, 0.0f);
    detail::writeGuest<f32>(0x104c9578u, 0.0f);
    detail::writeGuest<f32>(0x104c954cu, 0.5f);
    detail::writeGuest<f32>(0x104c9548u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c9554u, 1.0f);
    detail::writeGuest<f32>(0x104c95b4u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffff95b4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c9558u, 1.0f);
    detail::writeGuest<f32>(0x104c9590u, 0.5f);
    detail::writeGuest<f32>(0x104c95c4u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffff95c4u);
    detail::writeGuest<f32>(0x104c95a4u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffff95a4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104c9544u, 0.5f);
    detail::writeGuest<f32>(0x104c9564u, 1.0f);
    detail::writeGuest<f32>(0x104c9568u, 1.0f);
    detail::writeGuest<f32>(0x104c956cu, 1.0f);
    detail::writeGuest<f32>(0x104c962cu, 1.0f);
    detail::writeGuest<f32>(0x104c95d4u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffff95d4u);
    detail::writeGuest<f32>(0x104c9620u, 1.0f);
    detail::writeGuest<f32>(0x104c9614u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104c9624u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104c9600u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c9634u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffff9634u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104c95f0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104c9610u, 0.5f);
    detail::writeGuest<u32>(0x104c94f8u, 0x0u);
    detail::writeGuest<f32>(0x104c95f4u, 1.0f);
    detail::writeGuest<u32>(0x104c94fcu, 0x0u);
    detail::writeGuest<f32>(0x104c9630u, 0.5f);
    detail::writeGuest<f32>(0x104c9628u, 1.0f);
    detail::writeGuest<u32>(0x104c94ecu, 0x10263910u);
    detail::writeGuest<u32>(0x104c94e8u, 0x100be6e0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104c9644u, 3.4028235e+38f);
    u32 val_9 = (0x104d0000u + 0xffff9644u);
    detail::writeGuest<f32>(0x104c960cu, 1.0f);
    detail::writeGuest<f32>(0x104c9604u, 1.0f);
    detail::writeGuest<f32>(0x104c9618u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x4, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c95e4u, 1.0f);
    detail::writeGuest<f32>(0x104c95e8u, 1.0f);
    detail::writeGuest<f32>(0x104c95f8u, 0.0f);
    detail::writeGuest<f32>(0x104c95fcu, 1.0f);
    detail::writeGuest<u32>(0x104c94f4u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104c95ecu, 0.0f);
    detail::writeGuest<f32>(0x104c961cu, 1.0f);
    detail::writeGuest<u32>(0x104c9500u, 0x0u);
    detail::writeGuest<f32>(0x104c9608u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104c95e4u);
}
BOTW_EXPORT(0x0246f4a4, &action_helper_0246f4a4);

ksys::act::ai::ActionBase* action_helper_02472f44(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x033a5e98u, detail::addOffset(param_p0, 0x10));
    if (static_cast<s32>(res_1) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x033a63d0u, detail::addOffset(param_p0, 0x10));
        if (!(!((static_cast<s32>(res_2) == 0)))) {
            u32 res_3 = botw::abi::call<u32>(0x033a633cu, detail::addOffset(param_p0, 0x10));
            if (!((static_cast<s32>(res_3) == 0))) {
                u32 val_4 = detail::readField<u32>(param_p0, 0xc);
                (void)detail::readField<u32>(detail::globalPtr(val_4), 0x12c);
                u32 res_6 = detail::vcallAt<u32>(param_p0, 0xc, 0x12c);
                if (!((static_cast<s32>(res_6) == 0))) {
                    u8 flag_7 = detail::readField<u8>(param_p0, 0x50);
                    u32 val_8 = static_cast<u32>(
                        static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_7))));
                    u32 val_9 = (0u - val_8);
                    botw::abi::call<void>(0x033a6174u, detail::addOffset(param_p0, 0x10), val_9);
                }
            }
        }
        u32 res_11 = botw::abi::call<u32>(0x02470538u, param_p0);
        if (static_cast<s32>(res_11) == 0) {
            u32 val_12 = detail::readField<u32>(param_p0, 0x54);
            (void)detail::readField<u32>(detail::globalPtr(val_12), 0x24);
            u32 res_14 = detail::vcallWithThis<u32>(
                param_p0, 0x54, 0x24, detail::addOffset(param_p0, 0x10), 0x0u, 0x0u, -1.0f);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_14);
        } else {
            u32 val_15 = detail::readField<u32>(param_p0, 0xc);
            u32 gval_16 = detail::readGlobal<u32>(0x1047c258u);
            u32 val_17 = (val_15 + 0x100u);
            u32 res_18 = botw::abi::call<u32>(0x0434c300u, res_11);
            u32 val_19 = (res_18 << 2u);
            u32 val_20 = (val_19 + 0x10550000u);
            u32 val_21 = detail::readField<u32>(detail::globalPtr(val_20), -0x5460);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_21);
            u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_23 = (gval_16 + 0xc0u);
            u32 mval_24 = val_23;
            if (!(!((val_22 < 0x3u)))) {
                u32 val_25 = (val_22 << 2u);
                u32 val_26 = (val_23 + val_25);
                mval_24 = val_26;
            }
            u32 val_27 = detail::readField<u32>(detail::globalPtr(val_17), 0x4);
            u32 val_28 = detail::readField<u32>(detail::globalPtr(mval_24), 0x0);
            f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_28), 0x0);
            f32 fres_30 = botw::abi::call<f32>(val_27, param_p0);
            u32 val_31 = detail::readField<u32>(param_p0, 0x54);
            (void)detail::readField<u32>(detail::globalPtr(val_31), 0x24);
            f32 fval_33 = static_cast<f32>(static_cast<f64>(fres_30) * static_cast<f64>(fval_29));
            u32 res_34 = detail::vcallWithThis<u32>(
                param_p0, 0x54, 0x24, detail::addOffset(param_p0, 0x10), 0x0u, 0x0u, fval_33);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_34);
        }
    }
}
BOTW_EXPORT(0x02472f44, &action_helper_02472f44);

ksys::act::ai::ActionBase* action_helper_024f1924(void* param_p0) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x1c8);
    return detail::globalPtr<ksys::act::ai::ActionBase>(static_cast<u32>(flag_1));
}
BOTW_EXPORT(0x024f1924, &action_helper_024f1924);

ksys::act::ai::ActionBase* action_helper_024f1f08(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ccd44u, 0.0f);
    u32 val_1 = (0x104d0000u + 0xffffcd44u);
    detail::writeGuest<f32>(0x104ccd38u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ccd40u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ccd34u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ccd3cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ccd64u, 0.5f);
    u32 val_2 = (0x104d0000u + 0xffffcd64u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ccd41u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ccd54u, 0.0f);
    u32 val_3 = (0x104d0000u + 0xffffcd54u);
    detail::writeGuest<f32>(0x104ccd80u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ccd90u, 1.0f);
    detail::writeGuest<f32>(0x104ccdb8u, 0.0f);
    detail::writeGuest<f32>(0x104ccdb4u, 1.0f);
    detail::writeGuest<f32>(0x104ccda0u, 0.5f);
    detail::writeGuest<u32>(0x104ccd30u, 0x0u);
    detail::writeGuest<f32>(0x104ccdbcu, 0.0f);
    detail::writeGuest<f32>(0x104ccdc0u, 0.5f);
    detail::writeGuest<f32>(0x104ccde4u, 0.0f);
    u32 val_4 = (0x104d0000u + 0xffffcde4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ccd94u, 1.0f);
    detail::writeGuest<f32>(0x104ccd8cu, 1.0f);
    detail::writeGuest<f32>(0x104ccdf4u, 0.0f);
    u32 val_5 = (0x104d0000u + 0xffffcdf4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ccdc8u, 1.0f);
    detail::writeGuest<f32>(0x104ccdccu, 0.0f);
    detail::writeGuest<f32>(0x104ccd98u, 1.0f);
    detail::writeGuest<f32>(0x104ccd9cu, 1.0f);
    detail::writeGuest<f32>(0x104ccd84u, 1.0f);
    detail::writeGuest<f32>(0x104ccd88u, 1.0f);
    detail::writeGuest<f32>(0x104ccd7cu, 0.5f);
    detail::writeGuest<f32>(0x104ccdd0u, 1.0f);
    detail::writeGuest<f32>(0x104ccd78u, 0.5f);
    detail::writeGuest<f32>(0x104ccdb0u, 1.0f);
    detail::writeGuest<f32>(0x104ccda4u, 1.0f);
    detail::writeGuest<f32>(0x104ccdacu, 0.0f);
    detail::writeGuest<f32>(0x104ccdc4u, 0.0f);
    detail::writeGuest<f32>(0x104ccda8u, 0.0f);
    detail::writeGuest<f32>(0x104ccdd4u, 0.0f);
    u32 val_6 = (0x104d0000u + 0xffffcdd4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104cce04u, 1.0f);
    u32 val_7 = (0x104d0000u + 0xffffce04u);
    detail::writeGuest<f32>(0x104ccd74u, 0.5f);
    detail::writeGuest<f32>(0x104cce50u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104cce5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104cce64u, 0.0f);
    u32 val_8 = (0x104d0000u + 0xffffce64u);
    detail::writeGuest<f32>(0x104cce40u, 0.5f);
    detail::writeGuest<f32>(0x104cce7cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104cce34u, 1.0f);
    detail::writeGuest<f32>(0x104cce38u, 0.0f);
    detail::writeGuest<f32>(0x104cce3cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104cce78u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104cce74u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104cce58u, 1.0f);
    detail::writeGuest<f32>(0x104cce54u, 0.0f);
    detail::writeGuest<f32>(0x104cce60u, 0.5f);
    detail::writeGuest<f32>(0x104cce20u, 0.5f);
    detail::writeGuest<f32>(0x104cce14u, 1.0f);
    detail::writeGuest<f32>(0x104cce18u, 1.0f);
    detail::writeGuest<f32>(0x104cce1cu, 0.0f);
    detail::writeGuest<f32>(0x104cce4cu, 1.0f);
    detail::writeGuest<f32>(0x104cce48u, 1.0f);
    detail::writeGuest<f32>(0x104cce44u, 0.0f);
    detail::writeGuest<f32>(0x104cce30u, 1.0f);
    detail::writeGuest<f32>(0x104cce24u, 1.0f);
    detail::writeGuest<f32>(0x104cce2cu, 1.0f);
    detail::writeGuest<f32>(0x104cce28u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x024f1f08, &action_helper_024f1f08);

ksys::act::ai::ActionBase* action_helper_028fc42c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104efbe8u, 0.0f);
    u32 val_1 = (0x104f0000u + 0xfffffbe8u);
    detail::writeGuest<f32>(0x104efbdcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104efbe4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104efbd8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104efbe0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104efc08u, 0.5f);
    u32 val_2 = (0x104f0000u + 0xfffffc08u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104efbe5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104efbf8u, 0.0f);
    u32 val_3 = (0x104f0000u + 0xfffffbf8u);
    detail::writeGuest<f32>(0x104efc24u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104efc34u, 1.0f);
    detail::writeGuest<f32>(0x104efc5cu, 0.0f);
    detail::writeGuest<f32>(0x104efc58u, 1.0f);
    detail::writeGuest<f32>(0x104efc44u, 0.5f);
    detail::writeGuest<u32>(0x104efbd4u, 0x0u);
    detail::writeGuest<f32>(0x104efc60u, 0.0f);
    detail::writeGuest<f32>(0x104efc64u, 0.5f);
    detail::writeGuest<f32>(0x104efc88u, 0.0f);
    u32 val_4 = (0x104f0000u + 0xfffffc88u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104efc38u, 1.0f);
    detail::writeGuest<f32>(0x104efc30u, 1.0f);
    detail::writeGuest<f32>(0x104efc98u, 0.0f);
    u32 val_5 = (0x104f0000u + 0xfffffc98u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104efc6cu, 1.0f);
    detail::writeGuest<f32>(0x104efc70u, 0.0f);
    detail::writeGuest<f32>(0x104efc3cu, 1.0f);
    detail::writeGuest<f32>(0x104efc40u, 1.0f);
    detail::writeGuest<f32>(0x104efc28u, 1.0f);
    detail::writeGuest<f32>(0x104efc2cu, 1.0f);
    detail::writeGuest<f32>(0x104efc20u, 0.5f);
    detail::writeGuest<f32>(0x104efc74u, 1.0f);
    detail::writeGuest<f32>(0x104efc1cu, 0.5f);
    detail::writeGuest<f32>(0x104efc54u, 1.0f);
    detail::writeGuest<f32>(0x104efc48u, 1.0f);
    detail::writeGuest<f32>(0x104efc50u, 0.0f);
    detail::writeGuest<f32>(0x104efc68u, 0.0f);
    detail::writeGuest<f32>(0x104efc4cu, 0.0f);
    detail::writeGuest<f32>(0x104efc78u, 0.0f);
    u32 val_6 = (0x104f0000u + 0xfffffc78u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104efca8u, 1.0f);
    u32 val_7 = (0x104f0000u + 0xfffffca8u);
    detail::writeGuest<f32>(0x104efc18u, 0.5f);
    detail::writeGuest<f32>(0x104efcf4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104efd00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104efd08u, 0.0f);
    u32 val_8 = (0x104f0000u + 0xfffffd08u);
    detail::writeGuest<f32>(0x104efce4u, 0.5f);
    detail::writeGuest<f32>(0x104efd20u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104efcd8u, 1.0f);
    detail::writeGuest<f32>(0x104efcdcu, 0.0f);
    detail::writeGuest<f32>(0x104efce0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104efd1cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104efd18u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104efcfcu, 1.0f);
    detail::writeGuest<f32>(0x104efcf8u, 0.0f);
    detail::writeGuest<f32>(0x104efd04u, 0.5f);
    detail::writeGuest<f32>(0x104efcc4u, 0.5f);
    detail::writeGuest<f32>(0x104efcb8u, 1.0f);
    detail::writeGuest<f32>(0x104efcbcu, 1.0f);
    detail::writeGuest<f32>(0x104efcc0u, 0.0f);
    detail::writeGuest<f32>(0x104efcf0u, 1.0f);
    detail::writeGuest<f32>(0x104efcecu, 1.0f);
    detail::writeGuest<f32>(0x104efce8u, 0.0f);
    detail::writeGuest<f32>(0x104efcd4u, 1.0f);
    detail::writeGuest<f32>(0x104efcc8u, 1.0f);
    detail::writeGuest<f32>(0x104efcd0u, 1.0f);
    detail::writeGuest<f32>(0x104efcccu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x028fc42c, &action_helper_028fc42c);

ksys::act::ai::ActionBase* action_helper_02b8e7a4(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    u32 val_1 = detail::readField<u32>(param_p5, 0x0);
    if (static_cast<s32>(val_1) == -1) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_2 = detail::readField<u32>(param_p0, 0x14);
    if (!((static_cast<s32>(val_1) < static_cast<s32>(val_2)))) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    detail::writeField<u32>(param_p5, 0x0, 0x2u);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02b8e7a4, &action_helper_02b8e7a4);

ksys::act::ai::ActionBase* action_helper_02b8f1ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b8f1ac, &action_helper_02b8f1ac);

ksys::act::ai::ActionBase* action_helper_02b8f1b8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b8f1b8, &action_helper_02b8f1b8);

ksys::act::ai::ActionBase* action_helper_02b8f1c0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b8f1c0, &action_helper_02b8f1c0);

ksys::act::ai::ActionBase* action_helper_02b8f4e0(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02e54e50u, param_p0, param_u1, param_u2, param_u3, param_u4, param_p5,
                          param_p6, param_p7);
    botw::abi::call<void>(0x02b8f4acu, detail::addOffset(param_p0, 0x24));
    u32 res_3 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10));
    u32 mval_4 = 0x0u;
    if (!((static_cast<s32>(res_3) == 0))) {
        u32 val_5 = (res_3 + 0x550u);
        if (!((static_cast<s32>(val_5) == 0))) {
            u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x170);
            if (!(!((static_cast<s32>(static_cast<u32>(flag_6)) == 0)))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10549dd0u);
                u32 gval_8 = detail::readGlobal<u32>(0x10549dd8u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_7);
                u32 gval_9 = detail::readGlobal<u32>(0x10549dd4u);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_8);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_9);
                f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_5), 0x248);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
                f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_5), 0x258);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_5), 0x268);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_12);
                detail::writeField<f32>(detail::globalPtr(val_5), 0x16c, fval_12);
                detail::writeField<u8>(detail::globalPtr(val_5), 0x170, static_cast<u8>(0x1u));
                detail::writeField<f32>(detail::globalPtr(val_5), 0x168, fval_11);
                detail::writeField<f32>(detail::globalPtr(val_5), 0x164, fval_10);
            }
            u8 flag_13 = detail::readField<u8>(detail::globalPtr(val_5), 0x180);
            if (!(!((static_cast<s32>(static_cast<u32>(flag_13)) == 0)))) {
                f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_5), 0x294);
                f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_5), 0x290);
                detail::writeField<f32>(detail::globalPtr(val_5), 0x178, fval_14);
                f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_5), 0x298);
                detail::writeField<f32>(detail::globalPtr(val_5), 0x174, fval_15);
                detail::writeField<f32>(detail::globalPtr(val_5), 0x17c, fval_16);
                detail::writeField<u8>(detail::globalPtr(val_5), 0x180, static_cast<u8>(0x1u));
            }
            u32 val_17 = detail::readField<u32>(param_p0, 0xc);
            (void)detail::readField<u32>(detail::globalPtr(val_17), 0x12c);
            u32 res_19 = detail::vcallAt<u32>(param_p0, 0xc, 0x12c);
            detail::writeField<u32>(detail::globalPtr(val_5), 0x69c, res_19);
            u32 val_20 = detail::readField<u32>(param_p0, 0xc);
            (void)detail::readField<u32>(detail::globalPtr(val_20), 0x13c);
            u32 res_22 = detail::vcallAt<u32>(param_p0, 0xc, 0x13c);
            if (!((static_cast<s32>(res_22) == 0))) {
                u32 val_23 = (val_5 + 0x768u);
                botw::abi::call<void>(0x02c0f260u, val_23, 0x4000u);
            }
        }
        mval_4 = val_5;
    }
    u32 val_25 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_25), 0x134);
    u32 res_27 = detail::vcallAt<u32>(param_p0, 0xc, 0x134);
    if (!(!((static_cast<s32>(res_27) == 1)))) {
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1u);
        botw::abi::call<void>(0x02b8f4b8u, param_p0, detail::addOffset(stack_buf.ptr(), 0x14));
    }
    if (!((static_cast<s32>(mval_4) == 0))) {
        u32 val_29 = (mval_4 + 0x768u);
        botw::abi::call<void>(0x02c0f2d0u, val_29, 0x80000u);
    }
    u32 val_31 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_31), 0x10c);
    u32 res_33 = detail::vcallAt<u32>(param_p0, 0xc, 0x10c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_33);
}
BOTW_EXPORT(0x02b8f4e0, &action_helper_02b8f4e0);

ksys::act::ai::ActionBase* action_helper_02b8fdb8(void* param_p0, u32 param_u1) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x0);
    u32 val_2 = (param_u1 & 0xffu);
    u32 val_3 = (static_cast<u32>(flag_1) & val_2);
    u32 val_4 = (val_3 + 0xffffffffu);
    u32 val_5 =
        (~(val_4) + val_3 + static_cast<u32>(((static_cast<u64>(val_3) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x02b8fdb8, &action_helper_02b8fdb8);

ksys::act::ai::ActionBase* action_helper_02b901f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b901f4, &action_helper_02b901f4);

ksys::act::ai::ActionBase* action_helper_02b90580() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b90580, &action_helper_02b90580);

ksys::act::ai::ActionBase* action_helper_02b90588() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b90588, &action_helper_02b90588);

ksys::act::ai::ActionBase* action_helper_02b90590() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b90590, &action_helper_02b90590);

ksys::act::ai::ActionBase* action_helper_02b90598() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b90598, &action_helper_02b90598);

ksys::act::ai::ActionBase* action_helper_02b905a0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b905a0, &action_helper_02b905a0);

ksys::act::ai::ActionBase* action_helper_02b905a8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b905a8, &action_helper_02b905a8);

ksys::act::ai::ActionBase* action_helper_02b905b4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b905b4, &action_helper_02b905b4);

ksys::act::ai::ActionBase* action_helper_02b905bc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b905bc, &action_helper_02b905bc);

ksys::act::ai::ActionBase* action_helper_02b905c4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b905c4, &action_helper_02b905c4);

ksys::act::ai::ActionBase* action_helper_02b905cc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b905cc, &action_helper_02b905cc);

ksys::act::ai::ActionBase* action_helper_02b905ec() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b905ec, &action_helper_02b905ec);

ksys::act::ai::ActionBase* action_helper_02b905f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b905f4, &action_helper_02b905f4);

ksys::act::ai::ActionBase* action_helper_02b905fc(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048fbdcu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x101b0000u + 0x27b8u);
        detail::writeGuest<u32>(0x1048fbdcu, 0x1u);
        detail::writeGuest<u32>(0x10490534u, val_2);
    }
    if (!((param_u1 == 0x10490534u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x101b27a8u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x101b2798u);
            }
            u32 val_8 = (param_u1 ^ 0x10486d38u);
            u32 val_9 = detail::countLeadingZeros(val_8);
            u32 val_10 = ((val_9 >> 5u) & 0xffu);
            mval_5 = val_10;
        } else {
            mval_5 = 0x1u;
        }
        u32 val_11 = (mval_5 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_11);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02b905fc, &action_helper_02b905fc);

ksys::act::ai::ActionBase* action_helper_02b906b8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b906b8, &action_helper_02b906b8);

ksys::act::ai::ActionBase* action_helper_02b906d0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b906d0, &action_helper_02b906d0);

ksys::act::ai::ActionBase* action_helper_02b906d8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b906d8, &action_helper_02b906d8);

ksys::act::ai::ActionBase* action_helper_02b922dc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x1ec);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    } else {
        if (!((static_cast<s32>(val_2) == 1))) {
            if (!((static_cast<s32>(val_2) == 2))) {
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
            } else {
                return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e5c308u, param_p0);
            }
        } else {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
        }
    }
}
BOTW_EXPORT(0x02b922dc, &action_helper_02b922dc);

ksys::act::ai::ActionBase* action_helper_02b932a0(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    detail::writeGuest<f32>(0x1050dcc4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050dcb0u, 0x0u);
    detail::writeGuest<f32>(0x1050dd04u, 0.5f);
    u32 val_1 = (0x10510000u + 0xffffdd04u);
    detail::writeGuest<u32>(0x1050dcccu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1050dcd4u, 0.0f);
    u32 val_2 = (0x10510000u + 0xffffdcd4u);
    detail::writeGuest<f32>(0x1050dd3cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050dcecu, 0.0f);
    detail::writeGuest<f32>(0x1050dd20u, 1.0f);
    detail::writeGuest<f32>(0x1050dd2cu, 1.0f);
    detail::writeGuest<f32>(0x1050dd28u, 1.0f);
    detail::writeGuest<f32>(0x1050dd14u, 1.0f);
    detail::writeGuest<f32>(0x1050dd38u, 0.0f);
    detail::writeGuest<f32>(0x1050dd34u, 1.0f);
    detail::writeGuest<f32>(0x1050dcc8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050dd24u, 1.0f);
    detail::writeGuest<f32>(0x1050dce8u, 0.0f);
    detail::writeGuest<u8>(0x1050dcd1u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050dd1cu, 1.0f);
    detail::writeGuest<f32>(0x1050dd18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050dce4u, 0.0f);
    detail::writeGuest<u8>(0x1050dcd0u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050dcf0u, 0.5f);
    detail::writeGuest<f32>(0x1050dd00u, 1.0f);
    detail::writeGuest<f32>(0x1050dcfcu, 0.5f);
    detail::writeGuest<f32>(0x1050dd30u, 0.5f);
    detail::writeGuest<f32>(0x1050dd44u, 1.0f);
    u32 val_3 = (0x10510000u + 0xffffdd44u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050dcf8u, 0.5f);
    detail::writeGuest<f32>(0x1050dd54u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffdd54u);
    detail::writeGuest<f32>(0x1050dcf4u, 0.5f);
    detail::writeGuest<f32>(0x1050dd80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050dd40u, 1.0f);
    detail::writeGuest<f32>(0x1050dda0u, 1.0f);
    detail::writeGuest<f32>(0x1050dd70u, 0.5f);
    detail::writeGuest<f32>(0x1050ddd0u, 0.5f);
    detail::writeGuest<f32>(0x1050dddcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050dde4u, 0.0f);
    u32 val_5 = (0x10510000u + 0xffffdde4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050ddb4u, 1.0f);
    u32 val_6 = (0x10510000u + 0xffffddb4u);
    detail::writeGuest<f32>(0x1050ddd8u, 1.0f);
    detail::writeGuest<f32>(0x1050ddd4u, 0.0f);
    detail::writeGuest<f32>(0x1050ddccu, 1.0f);
    detail::writeGuest<f32>(0x1050ddc8u, 0.0f);
    detail::writeGuest<f32>(0x1050dd9cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050dd90u, 0.5f);
    detail::writeGuest<f32>(0x1050dd64u, 0.0f);
    detail::writeGuest<f32>(0x1050dd68u, 1.0f);
    detail::writeGuest<f32>(0x1050dd6cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050ddacu, 0.0f);
    detail::writeGuest<f32>(0x1050dda8u, 1.0f);
    detail::writeGuest<f32>(0x1050dda4u, 1.0f);
    detail::writeGuest<u32>(0x1050dcc0u, 0x0u);
    detail::writeGuest<u32>(0x1050dcb8u, 0x0u);
    detail::writeGuest<f32>(0x1050de04u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xffffde04u);
    detail::writeGuest<u32>(0x1050dcbcu, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeGuest<u32>(0x1050dcb4u, 0x0u);
    detail::writeGuest<f32>(0x1050dde0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050ddb0u, 0.5f);
    detail::writeGuest<f32>(0x1050dd88u, 0.0f);
    detail::writeGuest<f32>(0x1050dd8cu, 1.0f);
    detail::writeGuest<f32>(0x1050ddfcu, 0.0f);
    detail::writeGuest<f32>(0x1050ddf8u, 0.0f);
    detail::writeGuest<f32>(0x1050ddf4u, 0.0f);
    detail::writeGuest<f32>(0x1050de00u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050dd74u, 0.0f);
    detail::writeGuest<f32>(0x1050dd7cu, 1.0f);
    detail::writeGuest<f32>(0x1050dd78u, 0.0f);
    detail::writeGuest<f32>(0x1050dd98u, 1.0f);
    detail::writeGuest<f32>(0x1050dd94u, 1.0f);
    detail::writeGuest<f32>(0x1050dd84u, 0.0f);
    detail::writeGuest<f32>(0x1050ddc4u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1050dd84u);
}
BOTW_EXPORT(0x02b932a0, &action_helper_02b932a0);

ksys::act::ai::ActionBase* action_helper_02b93624() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b93624, &action_helper_02b93624);

ksys::act::ai::ActionBase* action_helper_02b9362c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b9362c, &action_helper_02b9362c);

ksys::act::ai::ActionBase* action_helper_02b93634() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b93634, &action_helper_02b93634);

ksys::act::ai::ActionBase* action_helper_02b93c30(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    f32 fval_1 = detail::readField<f32>(param_p0, 0x1e0);
    f32 fval_2 = detail::readField<f32>(param_p0, 0x1e4);
    u32 mval_3 = 0x1u;
    if (!(!((static_cast<f64>(fval_1) == static_cast<f64>(fval_2))))) {
        u32 val_4 = detail::readField<u32>(param_p0, 0x1bc);
        u32 val_5 = detail::readField<u32>(param_p0, 0x1c0);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        u32 mval_8 = 0x1u;
        if (!((static_cast<f64>(fval_6) == static_cast<f64>(fval_7)))) {
            mval_8 = 0x0u;
        }
        mval_3 = mval_8;
    }
    u32 val_9 = (mval_3 & 0xffu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_9);
}
BOTW_EXPORT(0x02b93c30, &action_helper_02b93c30);

ksys::act::ai::ActionBase* action_helper_02b940a0(void* param_p0) {
    f32 fval_1 = detail::readField<f32>(param_p0, 0x34);
    f32 fmv_2 = 0.0f;
    if (!((static_cast<f64>(0.0f) == static_cast<f64>(fval_1)))) {
        f32 fval_3 = static_cast<f32>(std::fabs(static_cast<f64>(fval_1)));
        f32 fval_4 = static_cast<f32>(static_cast<f64>(fval_3) * static_cast<f64>(0.5f));
        f32 fmv_5 = 0.0f;
        if (!(!((static_cast<f64>(0.0f) < static_cast<f64>(fval_4))))) {
            fmv_5 = fval_4;
        }
        fmv_2 = fmv_5;
    }
    f32 fval_6 = detail::readField<f32>(param_p0, 0x44);
    f32 mfv_13 = 0.0f;
    if (!((static_cast<f64>(fval_6) == static_cast<f64>(0.0f)))) {
        f32 fres_29 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(param_p0, 0x44));
        f32 fmv_30 = fmv_2;
        if (!(!((static_cast<f64>(fmv_2) < static_cast<f64>(fres_29))))) {
            fmv_30 = fres_29;
        }
        mfv_13 = fmv_30;
    } else {
        f32 fval_31 = detail::readField<f32>(param_p0, 0x48);
        f32 mfv_38 = 0.0f;
        if (!((static_cast<f64>(fval_31) == static_cast<f64>(0.0f)))) {
            f32 fres_54 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(param_p0, 0x44));
            f32 fmv_55 = fmv_2;
            if (!(!((static_cast<f64>(fmv_2) < static_cast<f64>(fres_54))))) {
                fmv_55 = fres_54;
            }
            mfv_38 = fmv_55;
        } else {
            f32 fval_56 = detail::readField<f32>(param_p0, 0x4c);
            f32 fmv_57 = fmv_2;
            if (!((static_cast<f64>(fval_56) == static_cast<f64>(0.0f)))) {
                f32 fres_58 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(param_p0, 0x44));
                f32 fmv_59 = fmv_2;
                if (!(!((static_cast<f64>(fmv_2) < static_cast<f64>(fres_58))))) {
                    fmv_59 = fres_58;
                }
                fmv_57 = fmv_59;
            }
            mfv_38 = fmv_57;
        }
        mfv_13 = mfv_38;
    }
    f32 fval_60 = detail::readField<f32>(param_p0, 0x54);
    f32 fmv_61 = mfv_13;
    if (!((static_cast<f64>(0.0f) == static_cast<f64>(fval_60)))) {
        f32 fval_62 = static_cast<f32>(std::fabs(static_cast<f64>(fval_60)));
        f32 fval_63 = static_cast<f32>(static_cast<f64>(fval_62) * static_cast<f64>(10.0f));
        f32 fmv_64 = mfv_13;
        if (!(!((static_cast<f64>(mfv_13) < static_cast<f64>(fval_63))))) {
            fmv_64 = fval_63;
        }
        fmv_61 = fmv_64;
    }
    f32 fmv_65 = fmv_61;
    if (!(!((static_cast<f64>(0.0f) < static_cast<f64>(fmv_61))))) {
        f32 fmv_66 = fmv_61;
        if (!(!((static_cast<f64>(fmv_61) < static_cast<f64>(5.0f))))) {
            fmv_66 = 5.0f;
        }
        fmv_65 = fmv_66;
    }
    u32 res_67 =
        botw::abi::call<u32>(0x02c11354u, detail::addOffset(param_p0, 0x15c), fmv_65, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_67);
}
BOTW_EXPORT(0x02b940a0, &action_helper_02b940a0);

ksys::act::ai::ActionBase* action_helper_02b94c14(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x20c);
    if (static_cast<s32>(val_1) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    } else {
        if (!((static_cast<s32>(val_1) == 1))) {
            if (!((static_cast<s32>(val_1) == 2))) {
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
            } else {
                return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e5c308u, param_p0);
            }
        } else {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
        }
    }
}
BOTW_EXPORT(0x02b94c14, &action_helper_02b94c14);

ksys::act::ai::ActionBase* action_helper_02b95f78(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050de14u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050de10u, 0x0u);
    detail::writeGuest<f32>(0x1050de54u, 0.5f);
    u32 val_1 = (0x10510000u + 0xffffde54u);
    detail::writeGuest<u32>(0x1050de1cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050de24u, 0.0f);
    u32 val_2 = (0x10510000u + 0xffffde24u);
    detail::writeGuest<f32>(0x1050de18u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050de70u, 1.0f);
    detail::writeGuest<f32>(0x1050de64u, 1.0f);
    detail::writeGuest<f32>(0x1050de8cu, 0.0f);
    detail::writeGuest<f32>(0x1050de88u, 0.0f);
    detail::writeGuest<f32>(0x1050de3cu, 0.0f);
    detail::writeGuest<f32>(0x1050de7cu, 1.0f);
    detail::writeGuest<f32>(0x1050de84u, 1.0f);
    detail::writeGuest<f32>(0x1050de78u, 1.0f);
    detail::writeGuest<f32>(0x1050de38u, 0.0f);
    detail::writeGuest<f32>(0x1050de74u, 1.0f);
    detail::writeGuest<u8>(0x1050de21u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050de6cu, 1.0f);
    detail::writeGuest<f32>(0x1050de68u, 1.0f);
    detail::writeGuest<f32>(0x1050de34u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050de20u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050de50u, 1.0f);
    detail::writeGuest<f32>(0x1050de4cu, 0.5f);
    detail::writeGuest<f32>(0x1050de48u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050de94u, 1.0f);
    u32 val_3 = (0x10510000u + 0xffffde94u);
    detail::writeGuest<f32>(0x1050de44u, 0.5f);
    detail::writeGuest<f32>(0x1050de80u, 0.5f);
    detail::writeGuest<f32>(0x1050de40u, 0.5f);
    detail::writeGuest<f32>(0x1050ded0u, 1.0f);
    detail::writeGuest<f32>(0x1050dea4u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffdea4u);
    detail::writeGuest<f32>(0x1050def0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050df04u, 1.0f);
    u32 val_5 = (0x10510000u + 0xffffdf04u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050de90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050dec0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050deb4u, 0.0f);
    detail::writeGuest<f32>(0x1050df2cu, 1.0f);
    detail::writeGuest<f32>(0x1050df28u, 1.0f);
    detail::writeGuest<f32>(0x1050df24u, 0.0f);
    detail::writeGuest<f32>(0x1050df34u, 0.0f);
    u32 val_6 = (0x10510000u + 0xffffdf34u);
    detail::writeGuest<f32>(0x1050deecu, 0.0f);
    detail::writeGuest<f32>(0x1050deb8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050debcu, 0.0f);
    detail::writeGuest<f32>(0x1050dee0u, 0.5f);
    detail::writeGuest<f32>(0x1050dee8u, 1.0f);
    detail::writeGuest<f32>(0x1050df4cu, 0.0f);
    detail::writeGuest<f32>(0x1050dee4u, 1.0f);
    detail::writeGuest<f32>(0x1050dec4u, 0.0f);
    detail::writeGuest<f32>(0x1050dec8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050defcu, 0.0f);
    detail::writeGuest<f32>(0x1050def8u, 1.0f);
    detail::writeGuest<f32>(0x1050def4u, 1.0f);
    detail::writeGuest<f32>(0x1050df00u, 0.5f);
    detail::writeGuest<f32>(0x1050deccu, 1.0f);
    detail::writeGuest<f32>(0x1050df48u, 0.0f);
    detail::writeGuest<f32>(0x1050df44u, 0.0f);
    detail::writeGuest<f32>(0x1050ded4u, 0.0f);
    detail::writeGuest<f32>(0x1050dedcu, 1.0f);
    detail::writeGuest<f32>(0x1050df50u, 0.0f);
    detail::writeGuest<f32>(0x1050df20u, 0.5f);
    detail::writeGuest<f32>(0x1050df54u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xffffdf54u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050ded8u, 0.0f);
    detail::writeGuest<f32>(0x1050df1cu, 1.0f);
    detail::writeGuest<f32>(0x1050df18u, 0.0f);
    detail::writeGuest<f32>(0x1050df14u, 1.0f);
    detail::writeGuest<f32>(0x1050df30u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02b95f78, &action_helper_02b95f78);

ksys::act::ai::ActionBase* action_helper_02b962c4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b962c4, &action_helper_02b962c4);

ksys::act::ai::ActionBase* action_helper_02b962cc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b962cc, &action_helper_02b962cc);

ksys::act::ai::ActionBase* action_helper_02b962d4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b962d4, &action_helper_02b962d4);

ksys::act::ai::ActionBase* action_helper_02b96758(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7, f32 param_f0) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_2 = detail::readField<u32>(param_p0, 0x144);
    f32 fval_3 = detail::readField<f32>(param_p0, 0xbc);
    f32 fval_4 = detail::readField<f32>(param_p0, 0xc0);
    u32 val_5 = detail::readField<u32>(param_p0, 0x148);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    (void)detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), fval_3, fval_3,
                          fval_4, fval_4, fval_6);
    f32 fres_9 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, param_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_11 = detail::readField<u32>(param_p0, 0x13c);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
    botw::abi::call<void>(0x02b96718u, fval_12);
    u32 val_14 = detail::readField<u32>(param_p0, 0x140);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
    botw::abi::call<void>(0x02b96718u, fval_15);
    u32 val_17 = detail::readField<u32>(param_p0, 0x144);
    u32 val_18 = detail::readField<u32>(param_p0, 0x148);
    (void)detail::readField<f32>(detail::globalPtr(val_18), 0x0);
    (void)detail::readField<f32>(detail::globalPtr(val_17), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), 0.0f);
    u32 res_23 =
        botw::abi::call<u32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_9);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_23);
}
BOTW_EXPORT(0x02b96758, &action_helper_02b96758);

ksys::act::ai::ActionBase* action_helper_02b96b28(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10));
    if (!((static_cast<s32>(res_1) == 0))) {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x7a8);
        detail::writeField<f32>(param_p0, 0x128, fval_2);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x02b96b28, &action_helper_02b96b28);

ksys::act::ai::ActionBase* action_helper_02b971ec(void* param_p0) {
    (void)detail::readField<f32>(param_p0, 0x8c);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02b971ec, &action_helper_02b971ec);

ksys::act::ai::ActionBase* action_helper_02b976dc(void* param_p0, u32 param_u1) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x0);
    u32 val_2 = (param_u1 & 0xffu);
    u32 val_3 = (static_cast<u32>(flag_1) & val_2);
    u32 val_4 = (val_3 + 0xffffffffu);
    u32 val_5 =
        (~(val_4) + val_3 + static_cast<u32>(((static_cast<u64>(val_3) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x02b976dc, &action_helper_02b976dc);

ksys::act::ai::ActionBase* action_helper_02b979b0(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7, f32 param_f0) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_2 = detail::readField<u32>(param_p0, 0x188);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    botw::abi::call<void>(0x02b96718u, fval_3);
    u32 val_5 = detail::readField<u32>(param_p0, 0x18c);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    botw::abi::call<void>(0x02b96718u, fval_6);
    u32 val_8 = detail::readField<u32>(param_p0, 0x190);
    u32 val_9 = detail::readField<u32>(param_p0, 0x194);
    (void)detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    (void)detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f);
    f32 fres_14 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, param_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_16 = detail::readField<u32>(param_p0, 0x194);
    u32 val_17 = detail::readField<u32>(param_p0, 0x184);
    u32 val_18 = detail::readField<u32>(param_p0, 0x180);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
    f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
    u32 val_21 = detail::readField<u32>(param_p0, 0x190);
    f32 fval_22 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
    (void)detail::readField<f32>(detail::globalPtr(val_21), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_19, fval_19,
                          fval_20, fval_20, fval_22);
    u32 res_25 =
        botw::abi::call<u32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_14);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_25);
}
BOTW_EXPORT(0x02b979b0, &action_helper_02b979b0);

} // namespace uking::action
